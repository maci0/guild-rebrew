#include "ripples.h"

#include "life.h"
#include "river.h"
#include "sound.h"
#include "sparks.h"

#include <emmintrin.h>
#include <math.h>
#include <string.h>

#define WAKE_HZ 60
#define WAVE_HZ 50

static struct {
	float height[2][POOL_H][POOL_W];
	int front;
	double wake_due; /* fractional wake ticks */
	double wake_time;
	int wave_phase;
	u32 rain_seed;
	int ripples_dirty;
} pool;

Ripple ripple[POOL_H][POOL_W];
RippleRow ripple_row[POOL_H];
u16 ripple_cell[WIDEST];
int ripple_cell_end[POOL_W];

/* ---- From waves to ripples ---- */

static int pixel_at_cell(int width, int value)
{
	int left = 0;
	int right = width;

	while (left < right) {
		int middle = left + (right - left) / 2;

		if (ripple_cell[middle < WIDEST ? middle : WIDEST - 1] < value) {
			left = middle + 1;
		}
		else {
			right = middle;
		}
	}
	return left;
}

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
		const float* row = pool.height[pool.front][y];
		int first = POOL_W - 1;
		int last = 1;
		int x;

		if (!ripple_row[y].stirred) {
			continue;
		}
		/* Four cells at a time across the 400 interior columns. */
		for (x = 1; x < POOL_W - 1; x += 4) {
			__m128 left = _mm_loadu_ps(row + x - 1);
			__m128 right = _mm_loadu_ps(row + x + 1);
			__m128 above = _mm_loadu_ps(pool.height[pool.front][y - 1] + x);
			__m128 below = _mm_loadu_ps(pool.height[pool.front][y + 1] + x);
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
		ripple_row[y].left = pixel_at_cell(width, first);
		ripple_row[y].right = pixel_at_cell(width, last > first ? last : first);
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
	pool.ripples_dirty = 0;
}

int ripples_reach(void)
{
	int reach = 0;
	int i;

	for (i = 0; i < WATER_JOBS; i++) {
		if (displacement[i] > reach) {
			reach = displacement[i];
		}
	}
	return reach;
}

/* Finds the cell of each pixel for this size. */
static void place_cells(int width)
{
	int i;

	memset(ripple_cell_end, 0, sizeof(ripple_cell_end));
	for (i = 0; i < width && i < WIDEST; i++) {
		int c = (int) ((float) i / town.zoom / 3) + 1;

		ripple_cell[i] = (u16) (c > POOL_W - 2 ? POOL_W - 2 : c);
		ripple_cell_end[ripple_cell[i]] = i + 1;
	}
}

void ripples_ready(int width)
{
	static float zoom;
	static int last_width;
	int resized = zoom != town.zoom || width != last_width;

	if (resized) {
		zoom = town.zoom;
		last_width = width;
		place_cells(width);
	}
	if (resized || pool.ripples_dirty) {
		prepare_ripples(width);
	}
}

/* ---- Waves ---- */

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
			pool.height[pool.front][cy + j][cx + i] -= force * (1 - (float) (i * i) * 0.4f - (float) (j * j) * 0.16f);
		}
		ripple_row[cy + j].stirred = 1;
	}
	pool.ripples_dirty = 1;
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

static void move_water(void)
{
	/* The wave equation on a grid: each cell follows the mean of its neighbors. */
	float (*now)[POOL_W] = pool.height[pool.front];
	float (*old)[POOL_W] = pool.height[!pool.front];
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

		if (!ripple_row[y].stirred && !ripple_row[y - 1].stirred && !ripple_row[y + 1].stirred) {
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
	for (y = 0; y < POOL_H; y++) {
		ripple_row[y].stirred = next[y];
	}
	pool.front = !pool.front;
	pool.ripples_dirty = 1;
}

/* Sample wakes at the reference 60 Hz and advance the wave grid at 50 Hz.
 * Catch up at most a tenth of a second after a pause. */
void river_step(float step)
{
	float active = clampf(step, 0, 0.1f);

	pool.wake_time += step - active;
	pool.wake_due += (double) active * WAKE_HZ;
	/* Float steps can undershoot a tick boundary by a fraction of a microsecond. */
	while (pool.wake_due >= 1 - 0.00001) {
		int i;

		pool.wake_due -= 1;
		pool.wake_time += 1.0 / WAKE_HZ;
		life_wake((float) pool.wake_time);
		pool.wave_phase += WAVE_HZ;
		if (pool.wave_phase >= WAKE_HZ) {
			pool.wave_phase -= WAKE_HZ;
			move_water();
		}
		for (i = 0; i < (int) (town.rain * 7); i++) {
			float x = rnd_float(&pool.rain_seed, 600, SCENE_W);
			float y = rnd_float(&pool.rain_seed, WATER_Y + 4, SCENE_H - 4);

			river_touch(x, y, 0.75f);
		}
	}
}
