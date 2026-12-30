#include "river.h"

#include "life.h"
#include "sound.h"
#include "sparks.h"
#include "weather.h"

#include <emmintrin.h>
#include <math.h>
#include <string.h>

#define WAKE_HZ 60
#define WAVE_HZ 50
/* Cells of the surface: 3 units wide and 1 unit deep, so round waves look flat. */
#define POOL_W 402
#define POOL_H 158
#define WIDEST 4096 /* pixels of a row that have a cell of their own */

static struct {
	float pool[2][POOL_H][POOL_W];
	int front;
	double wake_due; /* fractional wake ticks */
	double wake_time;
	int wave_phase;
	u32 rain_seed;
	unsigned char stirred[POOL_H];
	int ripples_dirty;
	int left[POOL_H]; /* the pixels of each row that ripple */
	int right[POOL_H];
} river;

/* ---- Ripples ---- */

/* Tables for the drawing, which runs in several threads at once. */
static u16 cell[WIDEST];     /* column of the pool for each pixel */
static int cell_end[POOL_W]; /* first pixel past each visible column */

static int pixel_at_cell(int width, int value)
{
	int left = 0;
	int right = width;

	while (left < right) {
		int middle = left + (right - left) / 2;

		if (cell[middle < WIDEST ? middle : WIDEST - 1] < value) {
			left = middle + 1;
		}
		else {
			right = middle;
		}
	}
	return left;
}

/* Between wake ticks, reuse the slopes until a touch or resize. The wave
 * and reflected scene still move every frame. Signed shorts cover the full
 * window and the light range even before the final clamps. */
typedef struct {
	short offset;
	short light;
} Ripple;

static Ripple ripple[POOL_H][POOL_W];

#ifdef _MSC_VER
/* Match the Windows renderer's unrounded slopes and factored bend. */
static __forceinline __m128i ripple_pair(__m128 right, __m128 left, __m128 below, __m128 above, __m128d bend)
{
	__m128d dx = _mm_sub_pd(_mm_cvtps_pd(right), _mm_cvtps_pd(left));
	__m128d dy = _mm_sub_pd(_mm_cvtps_pd(below), _mm_cvtps_pd(above));
	__m128d offset = _mm_mul_pd(_mm_add_pd(_mm_mul_pd(dx, _mm_set1_pd(2.4f)), dy), bend);
	__m128d light = _mm_mul_pd(_mm_sub_pd(dy, _mm_mul_pd(dx, _mm_set1_pd(0.5))), _mm_set1_pd(105));

	return _mm_unpacklo_epi32(_mm_cvttpd_epi32(offset), _mm_cvttpd_epi32(light));
}
#endif

#define ROWS_PER_JOB 13
#define WATER_JOBS ((POOL_H - 2 + ROWS_PER_JOB - 1) / ROWS_PER_JOB)
static int displacement[WATER_JOBS];

static void water_rows(void* data, int job)
{
	int width = *(const int*) data;
	int start = 1 + job * ROWS_PER_JOB;
	__m128i low_offset = _mm_setzero_si128();
	__m128i high_offset = _mm_setzero_si128();
	Ripple low_cell[4], high_cell[4];
	int reach = 0;
	int i;
	int y;
#ifdef _MSC_VER
	__m128d bend = _mm_cvtps_pd(_mm_set1_ps(2.2f * town.zoom));
#else
	__m128 bend = _mm_set1_ps(2.2f * town.zoom);
#endif

	for (y = start; y < start + ROWS_PER_JOB && y < POOL_H - 1; y++) {
		const float* row = river.pool[river.front][y];
		int first = POOL_W - 1;
		int last = 1;
		int x;

		if (!river.stirred[y]) {
			continue;
		}
		/* Four cells at a time across the 400 interior columns. */
		for (x = 1; x < POOL_W - 1; x += 4) {
			__m128 left = _mm_loadu_ps(row + x - 1);
			__m128 right = _mm_loadu_ps(row + x + 1);
			__m128 above = _mm_loadu_ps(river.pool[river.front][y - 1] + x);
			__m128 below = _mm_loadu_ps(river.pool[river.front][y + 1] + x);
#ifdef _MSC_VER
			__m128i low = ripple_pair(right, left, below, above, bend);
			__m128i high = ripple_pair(
				_mm_movehl_ps(right, right),
				_mm_movehl_ps(left, left),
				_mm_movehl_ps(below, below),
				_mm_movehl_ps(above, above),
				bend
			);
#else
			__m128 dx = _mm_sub_ps(right, left);
			__m128 dy = _mm_sub_ps(below, above);
			__m128i offset =
				_mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(dx, bend), _mm_set1_ps(2.4f)), _mm_mul_ps(dy, bend)));
			__m128i light =
				_mm_cvttps_epi32(_mm_mul_ps(_mm_sub_ps(dy, _mm_mul_ps(dx, _mm_set1_ps(0.5f))), _mm_set1_ps(105)));
			__m128i low = _mm_unpacklo_epi32(offset, light);
			__m128i high = _mm_unpackhi_epi32(offset, light);
#endif
			__m128i values = _mm_packs_epi32(low, high);

			_mm_storeu_si128((__m128i*) (ripple[y] + x), values);
			low_offset = _mm_min_epi16(low_offset, values);
			high_offset = _mm_max_epi16(high_offset, values);
			if (_mm_movemask_epi8(_mm_cmpeq_epi32(values, _mm_setzero_si128())) != 0xffff) {
				if (x < first) {
					first = x;
				}
				last = x + 4;
			}
		}
		river.left[y] = pixel_at_cell(width, first);
		river.right[y] = pixel_at_cell(width, last > first ? last : first);
	}
	_mm_storeu_si128((__m128i*) low_cell, low_offset);
	_mm_storeu_si128((__m128i*) high_cell, high_offset);
	for (i = 0; i < 4; i++) {
		if (-low_cell[i].offset > reach) {
			reach = -low_cell[i].offset;
		}
		if (high_cell[i].offset > reach) {
			reach = high_cell[i].offset;
		}
	}
	displacement[job] = reach;
}

static void prepare_ripples(int width)
{
	gfx_each(water_rows, &width, WATER_JOBS);
	river.ripples_dirty = 0;
}

int river_margin(void)
{
	int reach = 0;
	int i;

	for (i = 0; i < WATER_JOBS; i++) {
		if (displacement[i] > reach) {
			reach = displacement[i];
		}
	}
	/* water_wave peaks below 6.3 units. Allow rounding and the adjacent sample. */
	return reach + (int) (7 * town.zoom) + 2;
}

float river_wave(float d, float seconds)
{
	float depth = d / (SCENE_H - WATER_Y);

	return ((float) sin(d * (0.62f - 0.34f * depth) + seconds * 1.5f) +
			0.7f * (float) sin(d * (0.27f - 0.12f * depth) - seconds * 1.05f)) *
		   (0.5f + 3.2f * depth);
}

void river_touch(float x, float y, float force)
{
	int cx = (int) (x / 3) + 1;
	int cy = (int) (y - WATER_Y) + 1;
	int i;
	int j;

	if (cx < 3 || cx > POOL_W - 4 || cy < 3 || cy > POOL_H - 4) {
		return;
	}
	for (j = -2; j <= 2; j++) {
		for (i = -1; i <= 1; i++) {
			river.pool[river.front][cy + j][cx + i] -= force * (1 - (float) (i * i) * 0.4f - (float) (j * j) * 0.16f);
		}
		river.stirred[cy + j] = 1;
	}
	river.ripples_dirty = 1;
}

void river_splash(float x, float y)
{
	int i;

	river_touch(x, y, 3.4f);
	sound_play(SOUND_SPLASH, 0.3f, sound_pan(x));
	for (i = 0; i < 12; i++) {
		spark_new(
			SPARK_DROP,
			x + roll(-3, 3),
			y,
			roll(-26, 26),
			roll(-84, -34),
			roll(0.4f, 0.75f),
			roll(0.8f, 1.5f),
			HEX(0xbfdbe4)
		);
	}
}

/* ---- Waves ---- */

static void move_water(void)
{
	/* The wave equation on a grid: each cell follows the mean of its neighbors. */
	float (*now)[POOL_W] = river.pool[river.front];
	float (*old)[POOL_W] = river.pool[!river.front];
	const __m128 zero = _mm_setzero_ps();
	const __m128 half = _mm_set1_ps(0.5f);
	const __m128 drag = _mm_set1_ps(0.978f);
	const __m128 quiet = _mm_set1_ps(0.0008f);
	const __m128 negative = _mm_set1_ps(-0.0008f);
	unsigned char next[POOL_H];
	int x;
	int y;

	memset(next, 0, sizeof(next));
	for (y = 1; y < POOL_H - 1; y++) {
		int stirred = 0;

		if (!river.stirred[y] && !river.stirred[y - 1] && !river.stirred[y + 1]) {
			continue;
		}
		for (x = 1; x + 4 <= POOL_W - 1; x += 4) {
			__m128 left = _mm_loadu_ps(now[y] + x - 1);
			__m128 right = _mm_loadu_ps(now[y] + x + 1);
			__m128 above = _mm_loadu_ps(now[y - 1] + x);
			__m128 below = _mm_loadu_ps(now[y + 1] + x);
			__m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(left, right), above), below);
			__m128 v = _mm_mul_ps(_mm_sub_ps(_mm_mul_ps(sum, half), _mm_loadu_ps(old[y] + x)), drag);

			v = _mm_andnot_ps(_mm_and_ps(_mm_cmplt_ps(v, quiet), _mm_cmpgt_ps(v, negative)), v);
			stirred |= _mm_movemask_ps(_mm_cmpneq_ps(v, zero));
			_mm_storeu_ps(old[y] + x, v);
		}
		for (; x < POOL_W - 1; x++) {
			float v = (now[y][x - 1] + now[y][x + 1] + now[y - 1][x] + now[y + 1][x]) * 0.5f - old[y][x];

			v *= 0.978f;
			if (v < 0.0008f && v > -0.0008f) {
				v = 0;
			}
			old[y][x] = v;
			stirred |= v != 0;
		}
		next[y] = (u8) (stirred != 0);
	}
	memcpy(river.stirred, next, sizeof(next));
	river.front = !river.front;
	river.ripples_dirty = 1;
}

/* Sample wakes at the reference 60 Hz and advance the wave grid at 50 Hz.
 * Catch up at most a tenth of a second after a pause. */
void river_step(float step)
{
	float active = clampf(step, 0, 0.1f);

	river.wake_time += step - active;
	river.wake_due += (double) active * WAKE_HZ;
	/* Float steps can undershoot a tick boundary by a fraction of a microsecond. */
	while (river.wake_due >= 1 - 0.00001) {
		int i;

		river.wake_due -= 1;
		river.wake_time += 1.0 / WAKE_HZ;
		life_wake((float) river.wake_time);
		river.wave_phase += WAVE_HZ;
		if (river.wave_phase >= WAKE_HZ) {
			river.wave_phase -= WAKE_HZ;
			move_water();
		}
		for (i = 0; i < (int) (town.rain * 7); i++) {
			float x = rnd_float(&river.rain_seed, 600, SCENE_W);
			float y = rnd_float(&river.rain_seed, WATER_Y + 4, SCENE_H - 4);

			river_touch(x, y, 0.75f);
		}
	}
}

/* ---- The reflection ---- */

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

/* Finds the cell of each pixel for this size. */
static void place_cells(int width)
{
	int i;

	memset(cell_end, 0, sizeof(cell_end));
	for (i = 0; i < width && i < WIDEST; i++) {
		int c = (int) ((float) i / town.zoom / 3) + 1;

		cell[i] = (u16) (c > POOL_W - 2 ? POOL_W - 2 : c);
		cell_end[cell[i]] = i + 1;
	}
}

void river_ready(int width)
{
	static float zoom;
	static int last_width;
	int resized = zoom != town.zoom || width != last_width;

	prepare_water_colors();
	if (resized) {
		zoom = town.zoom;
		last_width = width;
		place_cells(width);
	}
	if (resized || river.ripples_dirty) {
		prepare_ripples(width);
	}
}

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
	int column = cell[x];

	for (; column < POOL_W - 1 && !ripples[column].offset; column++) {
		int next = cell_end[column];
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
	int live = river.stirred[y];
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
		left_end = calm_span(o, m, first, river.left[y] < last ? river.left[y] : last, m->crest);
		right_start = river.right[y] > first ? river.right[y] : first;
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
			int column = cell[x < WIDEST ? x : WIDEST - 1];

			if (cell_end[column] < end && cell_end[column] > x) {
				end = cell_end[column];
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
