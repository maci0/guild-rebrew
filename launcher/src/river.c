#include "river.h"

#include "ripples.h"
#include "weather.h"

#include <emmintrin.h>
#include <math.h>

float river_wave(float d, float seconds)
{
	float depth = d / (SCENE_H - WATER_Y);

	return ((float) sin(d * (0.62f - 0.34f * depth) + seconds * 1.5f) +
			0.7f * (float) sin(d * (0.27f - 0.12f * depth) - seconds * 1.05f)) *
		   (0.5f + 3.2f * depth);
}

/* ---- Colors ---- */

/* A trough darkens the reflection. A crest adds the sky color. */
enum {
	TROUGH = 110,
	CREST = 150
};
typedef struct {
	u32 keep, rb, green;
} ReflectionLight;

static ReflectionLight reflection_light[TROUGH + CREST + 1];
static u32 water_deep, water_shine;

static void prepare_water_colors(void)
{
	u32 deep = color_mul(HEX(0x2f5560), color_mix(town.now.light, HEX(0xffffff), 0.1f));
	u32 shine = color_mix(town.now.sky[3], HEX(0xffffff), 0.35f);
	int i;

	/* By day the depth takes some blue from above. */
	deep = color_mix(deep, town.now.sky[1], 0.34f * (1 - town.now.night) * (1 - 0.6f * town.rain));
	deep = color_mix(deep, HEX(0x0c1624), town.dim * 0.7f);
	shine = color_mix(shine, HEX(0x1c2638), town.dim * 0.8f);
	water_deep = deep;
	/* Reuse the packed products until the highlights change. */
	if (water_shine == shine && reflection_light[TROUGH].keep) {
		return;
	}
	water_shine = shine;
	for (i = -TROUGH; i <= CREST; i++) {
		ReflectionLight* p = reflection_light + (i + TROUGH);
		u32 k = (u32) (i > 0 ? i : -i);

		p->keep = 256 - k;
		p->rb = i > 0 ? (shine & 0x00ff00ffu) * k : 0;
		p->green = i > 0 ? (shine >> 8 & 0xffu) * k : 0;
	}
}

void river_ready(int width)
{
	prepare_water_colors();
	ripples_ready(width);
}

int river_margin(void)
{
	/* river_wave peaks below 6.3 units. Allow rounding and the adjacent sample. */
	return ripples_reach() + (int) (7 * town.zoom) + 2;
}

/* ---- The reflection ---- */

static u32 mean(u32 a, u32 b)
{
	return ((a ^ b) >> 1 & 0x7f7f7f7fu) + (a & b);
}

static void glints(Gfx* g, float seconds)
{
	u32 state = 99;
	u32 c = color_mix(town.moon ? HEX(0xfdf6dc) : HEX(0xfff1c0), town.now.sky[3], 0.2f);
	int i;

	/* A path of light under the sun or the moon, and scattered sparks. */
	for (i = 0; i < 64; i++) {
		float y = rnd_float(&state, 4, 150);
		float spread = 9 + y * 0.42f;
		float x = i < 46 ? town.lamp_x + rnd_float(&state, -1, 1) * spread : rnd_float(&state, 640, SCENE_W);
		float w = rnd_float(&state, 3, 7 + y * 0.12f);
		float phase = rnd_float(&state, 0, 6.28f);
		float a = (float) sin(seconds * rnd_float(&state, 0.9f, 2.1f) + phase);

		if (a > 0 && seen(g, x - w, WATER_Y + y - 2, 2 * w, 4)) {
			gfx_ellipse(g, x, WATER_Y + y, w, 0.5f + y * 0.006f);
			gfx_fill(g, color_alpha(c, a * (i < 46 ? 0.62f : 0.3f) * (1 - town.rain * 0.8f)));
		}
	}
}

static __m128i water_tint(__m128i color, __m128i keep, __m128i add)
{
	return _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(color, keep), add), 8);
}

/* How one row of the river mirrors the town. Four rows of the picture give one, further apart toward the viewer:
 * the reflection gets soft. */
typedef struct {
	const u32* source[4];
	int shift; /* of the wave, in pixels */
	int tint;  /* share of the deep color, in 256ths */
	int crest; /* light on the wave */
} Mirror;

/* The source columns in calm water advance one pixel at a time. */
static void calm_water(u32* out, const u32* const* rows, int count, u32 deep, int tint, u32 shine, int crest)
{
	const __m128i zero = _mm_setzero_si128();
	const __m128i inverse = _mm_cmpeq_epi8(zero, zero);
	const __m128i opaque = _mm_set1_epi32((int) 0xff000000u);
	const __m128i keep = _mm_set1_epi16((short) (256 - tint));
	const __m128i highlight = _mm_set1_epi16((short) (256 - crest));
	const __m128i tint_add =
		_mm_mullo_epi16(_mm_unpacklo_epi8(_mm_set1_epi32((int) deep), zero), _mm_set1_epi16((short) tint));
	const __m128i shine_add =
		_mm_mullo_epi16(_mm_unpacklo_epi8(_mm_set1_epi32((int) shine), zero), _mm_set1_epi16((short) crest));
	int x;

	for (x = 0; x < count; x += 4) {
		__m128i a = _mm_loadu_si128((const __m128i*) (rows[0] + x));
		__m128i b = _mm_loadu_si128((const __m128i*) (rows[1] + x));
		__m128i c = _mm_loadu_si128((const __m128i*) (rows[2] + x));
		__m128i d = _mm_loadu_si128((const __m128i*) (rows[3] + x));
		/* Inverting before and after both SSE2 averages rounds down at each step like mean(). */
		__m128i ab = _mm_avg_epu8(_mm_xor_si128(a, inverse), _mm_xor_si128(b, inverse));
		__m128i cd = _mm_avg_epu8(_mm_xor_si128(c, inverse), _mm_xor_si128(d, inverse));
		__m128i color = _mm_xor_si128(_mm_avg_epu8(ab, cd), inverse);
		__m128i low = water_tint(_mm_unpacklo_epi8(color, zero), keep, tint_add);
		__m128i high = water_tint(_mm_unpackhi_epi8(color, zero), keep, tint_add);

		if (crest) {
			low = water_tint(low, highlight, shine_add);
			high = water_tint(high, highlight, shine_add);
		}
		_mm_storeu_si128((__m128i*) (out + x), _mm_or_si128(opaque, _mm_packus_epi16(low, high)));
	}
}

/* Mirrors whole groups of four pixels between two columns. Returns where it stopped. */
static int calm_span(u32* out, const Mirror* m, int first, int last, int crest)
{
	int count = last > first ? (last - first) & ~3 : 0;

	if (count) {
		const u32* rows[4];
		int sx = first + m->shift;

		rows[0] = m->source[0] + sx;
		rows[1] = m->source[1] + sx + 1;
		rows[2] = m->source[2] + sx - 1;
		rows[3] = m->source[3] + sx;
		calm_water(out + first, rows, count, water_deep, m->tint, water_shine, crest);
	}
	return first + count;
}

static void shade_water(u32* o, int x, int limit, int light)
{
	int level = light > CREST ? CREST : light < -TROUGH ? -TROUGH : light;
	const ReflectionLight* p = reflection_light + (level + TROUGH);
	u32 keep = p->keep;
	u32 rb_add = p->rb;
	u32 gg_add = p->green;

	for (; x < limit; x++) {
		u32 c = o[x];
		u32 rb = ((c & 0x00ff00ffu) * keep + rb_add) >> 8 & 0x00ff00ffu;
		u32 gg = ((c >> 8 & 0xffu) * keep + gg_add) >> 8 & 0xffu;

		o[x] = 0xff000000u | rb | gg << 8;
	}
}

static int bounded(int v, int low, int high)
{
	return v < low ? low : v > high ? high : v;
}

static Mirror mirror_at(const Image* im, u32* const* rows, int top, int y)
{
	Mirror m;
	float d = (float) (y - top) / town.zoom;
	float depth = d / (SCENE_H - WATER_Y);
	int from =
		top - 1 - (int) ((d * 1.14f + (float) sin(d * 0.4f - town.seconds * 1.4f) * (0.4f + 1.4f * depth)) * town.zoom);
	int reach = (int) ((0.8f + 4.2f * depth) * town.zoom);
	int apart = (reach * 2 + 1) / 3;
	float crest = (float) sin(d * (1.15f - 0.72f * depth) - town.seconds * 0.9f) +
				  0.5f * (float) sin(d * 0.31f + town.seconds * 0.5f);
	int i;

	m.shift = below(river_wave(d, town.seconds) * town.zoom + 0.5f);
	m.tint = (int) ((0.24f + 0.34f * depth) * 256);
	m.crest = (int) (clampf(crest - 0.9f, 0, 1) * 90 * (1 - depth * 0.3f));
	for (i = 0; i < 4; i++) {
		int row = bounded(from - reach + i * apart, 0, top - 1);

		m.source[i] = rows ? rows[row] : im->px + row * im->w;
	}
	return m;
}

/* Mirrors single pixels, for displaced cells and the ends of a row. */
static void mirror_pixels(u32* o, const Mirror* m, int x, int end, int offset, int width)
{
	u32 tint = (u32) m->tint;
	u32 keep = 256 - tint;
	u32 deep_rb = (water_deep & 0x00ff00ffu) * tint;
	u32 deep_green = (water_deep >> 8 & 0xffu) * tint;

	for (; x < end; x++) {
		int sx = bounded(x + offset, 1, width - 2);
		u32 c = mean(mean(m->source[0][sx], m->source[1][sx + 1]), mean(m->source[2][sx - 1], m->source[3][sx]));
		u32 rb = ((c & 0x00ff00ffu) * keep + deep_rb) >> 8 & 0x00ff00ffu;
		u32 green = ((c >> 8 & 0xffu) * keep + deep_green) >> 8 & 0xffu;

		o[x] = 0xff000000u | rb | green << 8;
	}
}

/* Lights the prepared cells from x on, up to a displaced or partial one. Returns where it stopped. */
static int shade_still_cells(u32* o, const Ripple* ripples, int x, int end, int crest)
{
	int column = ripple_cell[x];

	for (; column < POOL_W - 1 && !ripples[column].offset; column++) {
		int next = ripple_cell_end[column];
		int level = crest + ripples[column].light;

		if (next > end || next <= x) {
			break;
		}
		if (level) {
			shade_water(o, x, next, level);
		}
		x = next;
		if (x == end) {
			break;
		}
	}
	return x;
}

/* `y` counts the rows of the pool. The calm ends of a row are finished first, four pixels at a time. Most ripples
 * change the light without shifting a whole pixel, so the middle is prepared the same way, still without its light.
 * The walk from left to right skips the ends, shades the middle and samples what is left. */
static void mirror_row(u32* o, const Mirror* m, const Box* clip, int width, int y)
{
	const Ripple* ripples = ripple[y];
	int live = ripple_row[y].stirred;
	int first = 1 - m->shift > clip->x0 ? 1 - m->shift : clip->x0;
	int last = width - 1 - m->shift < clip->x1 ? width - 1 - m->shift : clip->x1;
	int left_end;
	int right_start = clip->x1;
	int right_end = right_start;
	int middle_end;
	int skip_start;
	int skip_end;
	int x = clip->x0;

	if (live) {
		left_end = calm_span(o, m, first, ripple_row[y].left < last ? ripple_row[y].left : last, m->crest);
		right_start = ripple_row[y].right > first ? ripple_row[y].right : first;
		right_end = calm_span(o, m, right_start, last, m->crest);
	}
	else {
		left_end = calm_span(o, m, first, last, m->crest);
	}
	middle_end = calm_span(o, m, left_end, right_start < last ? right_start : last, 0);
	if (right_end == right_start) {
		right_start = clip->x1;
	}
	skip_start = left_end > first ? first : right_start;
	skip_end = left_end > first ? left_end : right_end;
	while (x < clip->x1) {
		int end;
		int offset = m->shift;
		int light = m->crest;

		if (x == skip_start) {
			x = skip_end;
			skip_start = right_start;
			skip_end = right_end;
			continue;
		}
		if (live && x >= left_end && x < middle_end && x < WIDEST) {
			x = shade_still_cells(o, ripples, x, middle_end, m->crest);
			if (x == middle_end) {
				continue;
			}
		}
		end = x < skip_start ? skip_start : clip->x1;
		if (live) {
			int column = ripple_cell[x < WIDEST ? x : WIDEST - 1];

			if (ripple_cell_end[column] < end && ripple_cell_end[column] > x) {
				end = ripple_cell_end[column];
			}
			offset += ripples[column].offset;
			light += ripples[column].light;
		}
		/* A displaced cell or an incomplete vector needs individual samples. */
		if (offset != m->shift || x < left_end || end > middle_end) {
			mirror_pixels(o, m, x, end, offset, width);
		}
		if (light) {
			shade_water(o, x, end, light);
		}
		x = end;
	}
}

void river_draw_from(Gfx* g, u32* const* rows)
{
	const Image* im = g->im;
	int top = (int) (WATER_Y * town.zoom);
	int y;

	for (y = top > g->clip.y0 ? top : g->clip.y0; y < g->clip.y1; y++) {
		Mirror m = mirror_at(im, rows, top, y);
		int cy = (int) ((float) (y - top) / town.zoom) + 1;

		mirror_row(im->px + y * im->w, &m, &g->clip, im->w, cy > POOL_H - 2 ? POOL_H - 2 : cy);
	}
	glints(g, town.seconds);
	weather_fog(g, WATER_Y, 624);
}

void river_draw(Gfx* g)
{
	river_draw_from(g, 0);
}

int water_side(const Gfx* g, float y, float overlap, int mirrored)
{
	return mirrored ? (y - overlap) * town.zoom < g->clip.y1 : (y + overlap) * town.zoom > g->clip.y0;
}
