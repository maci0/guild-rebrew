#include "aurora.h"

#include <emmintrin.h>
#include <math.h>

static u32 brighter(u32 d, u32 r, u32 g, u32 b)
{
	r += d >> 16 & 255;
	g += d >> 8 & 255;
	b += d & 255;
	return (d & 0xff000000u) | (r > 255 ? 255 : r) << 16 | (g > 255 ? 255 : g) << 8 | (b > 255 ? 255 : b);
}

/* Each vertical fold crosses several drawing bands. Sample the moving
 * curtains once per column before those bands start drawing. */
#define FOLD_WIDTH 4096
#define FOLD_JOB 128

typedef struct {
	float low, tall, light;
	int y0, y1;
} Fold;

static Fold folds[2][FOLD_WIDTH];
static float aurora_power;
static u8 curtain[256];
static float fold_height[256]; /* maximum visible fraction for each light level */

static void prepare_curtain(void)
{
	int i;
	int top = 255;

	for (i = 0; i < 256; i++) {
		float t = (float) i / 255;

		/* Sharp below, fading far above. */
		curtain[i] = (u8) (255 * (t < 0.06f ? t / 0.06f : (float) exp(-(t - 0.06f) * 3.1f)) * (1 - t));
	}
	/* The RGB factors are at most one. Round the light up and keep
	 * the last entry that can add one color unit. Above full light
	 * only zero entries can be skipped. */
	for (i = 255; i >= 0; i--) {
		while (top > 0 && (i + 1) * curtain[top] < 256) {
			top--;
		}
		fold_height[i] = (float) (top + 1) / 255;
	}
}

/* VC6 used a rounded reciprocal for both axes in the original inner loop. */
#ifdef _MSC_VER
static float aurora_unit;
#define SKY_UNIT(pixel) ((pixel) * aurora_unit)
#else
#define SKY_UNIT(pixel) ((pixel) / town.zoom)
#endif

static void sample_fold(Fold* f, float ux, int band)
{
	float z = town.zoom;
	float t = town.seconds * 0.11f + (float) band * 40;
	float light = noise1(ux / 70 - t * 0.7f, 85 + band);

	f->light =
		light * light * (0.45f + 0.75f * noise1(ux / 6 + t * 2.2f, 87 + band)) * aurora_power * (band ? 0.75f : 1.0f);
	if (f->light < 0.02f) {
		f->y0 = f->y1 = 0;
	}
	else {
		float low = 286 - (float) band * 52 + 26 * (float) sin(ux * 0.011f + t * 0.8f) +
					34 * (noise1(ux / 90 + t * 0.5f, 81 + band) - 0.5f);
		float tall = 150 + 70 * noise1(ux / 40 - t, 83 + band);
		int level = (int) (f->light * 256);

		f->low = low;
		f->tall = tall;
		f->y0 = (int) ((low - tall * fold_height[level < 255 ? level : 255]) * z);
		f->y1 = (int) (low * z);
	}
}

static void sample_folds(void* data, int job)
{
	int width = *(const int*) data;
	int band = job & 1;
	int first = job / 2 * FOLD_JOB;
	int x;

	for (x = first; x < first + FOLD_JOB && x < width; x++) {
		sample_fold(&folds[band][x], SKY_UNIT(x), band);
	}
}

void aurora_ready(int width)
{
	aurora_power = town.season == WINTER ? clampf((town.now.night - 0.75f) * 4, 0, 1) * (1 - town.rain) : 0;
	if (aurora_power >= 0.02f) {
		if (fold_height[255] == 0) {
			prepare_curtain();
		}
#ifdef _MSC_VER
		aurora_unit = 1 / town.zoom;
#endif
		width = width > FOLD_WIDTH ? FOLD_WIDTH : width;
		gfx_each(sample_folds, &width, 2 * ((width + FOLD_JOB - 1) / FOLD_JOB));
	}
}

#ifdef _MSC_VER
/* Match the color ramps of the Windows renderer with double precision. Work
 * down two pixels at a time, truncating only at the table and RGB lookups. */
static __forceinline void light_fold(const Fold* f, u32* pixel, int stride, int y, int end)
{
	__m128d row = _mm_cvtepi32_pd(_mm_set_epi32(0, 0, y + 1, y));
	__m128d low = _mm_cvtps_pd(_mm_set1_ps(f->low));
	__m128d tall = _mm_cvtps_pd(_mm_set1_ps(f->tall));
	__m128d light = _mm_cvtps_pd(_mm_set1_ps(f->light));
	__m128d unit = _mm_cvtps_pd(_mm_set1_ps(aurora_unit));

	for (; y + 1 < end; y += 2) {
		__m128d up = _mm_div_pd(_mm_sub_pd(low, _mm_mul_pd(row, unit)), tall);
		__m128i index = _mm_cvttpd_epi32(_mm_mul_pd(up, _mm_set1_pd(255)));
		__m128d a;
		__m128i r, g, b, add, current;
		int i, j;

		row = _mm_add_pd(row, _mm_set1_pd(2));
		index = _mm_min_epi16(_mm_max_epi16(index, _mm_setzero_si128()), _mm_set1_epi16(255));
		i = _mm_cvtsi128_si32(index);
		j = _mm_cvtsi128_si32(_mm_srli_si128(index, 4));
		a = _mm_mul_pd(light, _mm_cvtepi32_pd(_mm_set_epi32(0, 0, curtain[j], curtain[i])));
		r = _mm_cvttpd_epi32(_mm_mul_pd(a, _mm_add_pd(_mm_set1_pd(0.1f), _mm_mul_pd(_mm_set1_pd(0.62f), up))));
		g = _mm_cvttpd_epi32(_mm_mul_pd(a, _mm_sub_pd(_mm_set1_pd(0.92f), _mm_mul_pd(_mm_set1_pd(0.6f), up))));
		b = _mm_cvttpd_epi32(_mm_mul_pd(a, _mm_add_pd(_mm_set1_pd(0.42f), _mm_mul_pd(_mm_set1_pd(0.36f), up))));
		add = _mm_unpacklo_epi32(_mm_or_si128(b, _mm_slli_epi32(g, 16)), r);
		current = _mm_set_epi32(0, 0, (int) pixel[stride], (int) pixel[0]);
		add = _mm_adds_epu8(current, _mm_packus_epi16(add, add));
		pixel[0] = (u32) _mm_cvtsi128_si32(add);
		pixel[stride] = (u32) _mm_cvtsi128_si32(_mm_srli_si128(add, 4));
		if (y + 3 < end) {
			pixel += stride * 2;
		}
	}
}
#endif

void aurora_draw(Gfx* g)
{
	const Box* cover = g->covered;
	int band;

	if (aurora_power < 0.02f || g->clip.y0 > (int) (330 * town.zoom)) {
		return;
	}
	if (cover && (g->clip.y0 < cover->y0 || g->clip.y1 > cover->y1)) {
		cover = 0;
	}
	for (band = 0; band < 2; band++) {
		int x;

		for (x = g->clip.x0; x < g->clip.x1; x++) {
			Fold extra;
			const Fold* f;
			int y, end;

			if (cover && x >= cover->x0 && x < cover->x1) {
				x = cover->x1 - 1;
				continue;
			}
			if (x < FOLD_WIDTH) {
				f = &folds[band][x];
			}
			else {
				sample_fold(&extra, SKY_UNIT(x), band);
				f = &extra;
			}
			end = f->y1 < g->clip.y1 ? f->y1 : g->clip.y1;
			y = f->y0 < g->clip.y0 ? g->clip.y0 : f->y0;
#ifdef _MSC_VER
			if (y + 1 < end) {
				light_fold(f, g->im->px + y * g->im->w + x, g->im->w, y, end);
				y = end - ((end - y) & 1);
			}
#endif
			for (; y < end; y++) {
				float up = (f->low - SKY_UNIT(y)) / f->tall;
				int index = (int) (up * 255);
				float a = (float) curtain[index < 0 ? 0 : index > 255 ? 255 : index] * f->light;
				u32* o = g->im->px + y * g->im->w + x;

				*o = brighter(
					*o,
					(u32) (int) (a * (0.1f + 0.62f * up)),
					(u32) (int) (a * (0.92f - 0.6f * up)),
					(u32) (int) (a * (0.42f + 0.36f * up))
				);
			}
		}
	}
}
