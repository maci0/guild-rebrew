#include "light.h"
#include "weather.h"

#include <emmintrin.h>
#include <math.h>

/* Like color_mix, round the signed channel change toward zero after adding
 * half a unit. Separate increases and decreases to keep products in 16 bits. */
static __m128i mist_pair(__m128i pixel, __m128i color, __m128i weight)
{
	const __m128i half = _mm_set1_epi16(128);
	__m128i up = _mm_mullo_epi16(_mm_subs_epu16(color, pixel), weight);
	__m128i down = _mm_mullo_epi16(_mm_subs_epu16(pixel, color), weight);

	up = _mm_srli_epi16(_mm_add_epi16(up, half), 8);
	down = _mm_srli_epi16(_mm_subs_epu16(down, half), 8);
	return _mm_sub_epi16(_mm_add_epi16(pixel, up), down);
}

#ifdef _MSC_VER
/* Keep the rounded slope and the extra precision VC6 uses until the clamp. */
static __forceinline __m128d mist_level(__m128d i, float a, float slope, int step)
{
	__m128d delta = _mm_mul_pd(i, _mm_cvtps_pd(_mm_set1_ps(slope)));
	__m128d sample = _mm_add_pd(_mm_cvtps_pd(_mm_set1_ps(a)), _mm_div_pd(delta, _mm_cvtepi32_pd(_mm_set1_epi32(step))));

	return _mm_mul_pd(_mm_sub_pd(sample, _mm_set1_pd(0.24f)), _mm_set1_pd(1.7f));
}
#endif

static void mist_span(u32* o, int first, int end, int step, float a, float b, float k, u32 c)
{
	const __m128i zero = _mm_setzero_si128();
	const __m128i color = _mm_unpacklo_epi8(_mm_set1_epi32((int) c), zero);
	int i;

	for (i = first; i + 4 <= end; i += 4) {
		__m128i index = _mm_set_epi32(i + 3, i + 2, i + 1, i);
#ifdef _MSC_VER
		__m128 low = _mm_cvtpd_ps(mist_level(_mm_cvtepi32_pd(index), a, b - a, step));
		__m128 high = _mm_cvtpd_ps(mist_level(_mm_cvtepi32_pd(_mm_srli_si128(index, 8)), a, b - a, step));
		__m128 level = _mm_movelh_ps(low, high);
#else
		__m128 delta = _mm_mul_ps(_mm_cvtepi32_ps(index), _mm_set1_ps(b - a));
		__m128 sample = _mm_add_ps(_mm_set1_ps(a), _mm_div_ps(delta, _mm_set1_ps((float) step)));
		__m128 level = _mm_mul_ps(_mm_sub_ps(sample, _mm_set1_ps(0.24f)), _mm_set1_ps(1.7f));
#endif
		__m128 amount = _mm_mul_ps(_mm_set1_ps(k), _mm_min_ps(_mm_set1_ps(1), _mm_max_ps(level, _mm_setzero_ps())));
#ifdef _MSC_VER
		/* Round half up without first rounding the addition to float. */
		__m128i units = _mm_cvttps_epi32(_mm_mul_ps(_mm_min_ps(amount, _mm_set1_ps(1)), _mm_set1_ps(512)));
		__m128i weight = _mm_srli_epi32(_mm_add_epi32(units, _mm_set1_epi32(1)), 1);
#else
		__m128i weight = _mm_cvttps_epi32(
			_mm_add_ps(_mm_mul_ps(_mm_min_ps(amount, _mm_set1_ps(1)), _mm_set1_ps(256)), _mm_set1_ps(0.5f))
		);
#endif
		__m128i pixels = _mm_loadu_si128((const __m128i*) (o + i));
		__m128i lo, hi;

		weight = _mm_or_si128(weight, _mm_slli_epi32(weight, 16));
		lo = mist_pair(_mm_unpacklo_epi8(pixels, zero), color, _mm_unpacklo_epi32(weight, weight));
		hi = mist_pair(_mm_unpackhi_epi8(pixels, zero), color, _mm_unpackhi_epi32(weight, weight));
		_mm_storeu_si128((__m128i*) (o + i), _mm_packus_epi16(lo, hi));
	}
	for (; i < end; i++) {
		float opacity = k * clampf(((a + (b - a) * (float) i / (float) step) - 0.24f) * 1.7f, 0, 1);

		if (opacity > 0) {
			o[i] = color_mix(o[i], c, opacity);
		}
	}
}

static float fog_power(void)
{
	float h = town.now.hour;
	float dawn = h > 4.5f && h < 9.5f ? 1 - (float) fabs(h - 6.8f) / 2.6f : 0;

	return clampf(dawn, 0, 1) * (town.season == AUTUMN   ? 0.85f
								 : town.season == SUMMER ? 0.34f
														 : 0.56f) +
		   town.rain * 0.24f;
}

void weather_fog(Gfx* g, float from, float to)
{
	float power = fog_power();
	int y;
	int y0 = (int) (from * town.zoom);
	int y1 = (int) (to * town.zoom);
	int step = (int) (12 * town.zoom);
	u32 c = color_mix(town.now.haze, HEX(0xffffff), 0.35f);

	if (power < 0.02f) {
		return;
	}
	for (y = y0 > g->clip.y0 ? y0 : g->clip.y0; y < y1 && y < g->clip.y1; y++) {
		u32* o = g->im->px + y * g->im->w;
		float uy = (float) y / town.zoom;
		float k = 1 - (float) fabs(uy - 562) / 62;
		int x = g->clip.x0 / step * step;
		float a;

		if (k <= 0) {
			continue;
		}
		k = smooth(k) * power;
		a = noise2((float) x / town.zoom / 88 + town.seconds * 0.06f, uy / 15 - town.seconds * 0.02f, 71);
		for (; x < g->clip.x1; x += step) {
			float b =
				noise2((float) (x + step) / town.zoom / 88 + town.seconds * 0.06f, uy / 15 - town.seconds * 0.02f, 71);
			int first = x < g->clip.x0 ? g->clip.x0 - x : 0;
			int end = x + step > g->clip.x1 ? g->clip.x1 - x : step;

			if (a > 0.24f || b > 0.24f) {
				mist_span(o + x, first, end, step, a, b, k, c);
			}
			a = b;
		}
	}
}
