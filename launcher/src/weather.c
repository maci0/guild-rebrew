#include "weather.h"

#include "light.h"
#include "sound.h"
#include "sparks.h"

#include <emmintrin.h>
#include <math.h>

#define DROPS 520
#define FLAKES 190
#define RAINBOW 26 /* seconds that it stays */

float bolt_light;

static struct {
	float shower;  /* seconds that it still rains */
	float rainbow; /* seconds that it still stands */
	float bolt_in;
	float bolt_x;
	float thunder; /* seconds until it is heard */
} weather;

/* ---- Fog ---- */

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

/* ---- Shower ---- */

void weather_rainbow(Gfx* g)
{
	static const u32 colors[7] =
		{HEX(0xe04040), HEX(0xf08a30), HEX(0xf6d84a), HEX(0x58b858), HEX(0x3f9ad0), HEX(0x4a60c0), HEX(0x8a50b0)};
	float power = clampf(weather.rainbow, 0, 1) * clampf((RAINBOW - weather.rainbow) / 4, 0, 1) *
				  (1 - clampf(town.now.night * 2, 0, 1));
	float cx = 900;
	float cy = 590;
	int x;
	int y;

	if (weather.rainbow <= 0 || power < 0.02f) {
		return;
	}
	for (y = g->clip.y0; y < g->clip.y1 && y < (int) (566 * town.zoom); y++) {
		u32* o = g->im->px + y * g->im->w;
		float dy = (float) y / town.zoom - cy;

		for (x = g->clip.x0; x < g->clip.x1; x++) {
			float dx = ((float) x / town.zoom - cx) * 0.94f;
			float d = dx * dx + dy * dy;
			float t;

			if (d < 380 * 380 || d > 416 * 416) {
				continue;
			}
			t = (416 - (float) sqrt(d)) / 36 * 6;
			o[x] = color_mix(
				o[x],
				color_mix(colors[(int) t], colors[(int) t + 1 > 6 ? 6 : (int) t + 1], t - (float) (int) t),
				0.42f * power * (float) sin(t / 6 * PI)
			);
		}
	}
}

void weather_lightning(Gfx* g)
{
	u32 state = (u32) (int) (weather.bolt_x * 31);
	float x = weather.bolt_x;
	float y = 262;
	int i;

	if (bolt_light <= 0) {
		return;
	}
	gfx_move(g, x, y);
	for (i = 0; i < 9; i++) {
		x += rnd_float(&state, -15, 13);
		y += rnd_float(&state, 12, 24);
		gfx_line(g, x, y);
	}
	gfx_pen(g, 3, 2, 0.6f, color_alpha(HEX(0xf4f2ff), clampf(bolt_light * 2.4f, 0, 1)));
	light_glow(g, weather.bolt_x, 270, 170, HEX(0xb8c0ff), 0.6f * bolt_light);
}

/* ---- What falls ---- */

typedef struct {
	float x, y;
	float size, phase, tone;
} Flake;

typedef struct {
	float x, y;
	float start_x, start_y;
	float thick, power;
} Drop;

static Flake flakes[FLAKES];
static Drop drops[DROPS];
static int flake_count;
static int drop_count;

/* These paths repeat over whole scene units. Keep the quotient in int range. */
static double weather_wrap(double value, double span)
{
	double turns = value / span;

	if (turns > -2147483648.0 && turns < 2147483648.0) {
		return value - (int) turns * span;
	}
	return fmod(value, span);
}

static void place_flakes(float seconds)
{
	static struct {
		float x, y, fall;
	} path[FLAKES];
	static int season = -1;
	int i;

	if (season != town.season) {
		u32 state = 4242;

		season = town.season;
		flake_count = town.season == WINTER ? FLAKES : town.season == AUTUMN ? 26 : town.season == SPRING ? 20 : 0;
		for (i = 0; i < flake_count; i++) {
			float x0 = rnd_float(&state, 0, SCENE_W + 60);
			float y0 = rnd_float(&state, 0, SCENE_H);
			float size = rnd_float(&state, 0.7f, 2.1f);
			float phase = rnd_float(&state, 0, 6.28f);
			float tone = rnd_float(&state, 0, 1);
			float fall = town.season == WINTER ? 14 + size * 13 : 20 + size * 9;

			if (i % 12 == 5 && town.season == WINTER) {
				size *= 1.9f; /* a few close to the eye */
			}
			path[i].x = x0;
			path[i].y = y0;
			path[i].fall = fall;
			flakes[i].size = size;
			flakes[i].phase = phase;
			flakes[i].tone = tone;
		}
	}
	for (i = 0; i < flake_count; i++) {
		Flake* f = flakes + i;

		f->y = (float) weather_wrap(path[i].y + seconds * path[i].fall, SCENE_H + 20) - 10;
		/* Near flakes shift most with the mouse. */
		f->x = (float) weather_wrap(
				   path[i].x - seconds * 5 + 12 * (float) sin(seconds * 0.5f + f->phase) +
					   town.off[LAYER_FRONT] * f->size + SCENE_W * 40,
				   SCENE_W + 20
			   ) -
			   10;
	}
}

static void falling(Gfx* g, float seconds)
{
	int i;

	for (i = 0; i < flake_count; i++) {
		const Flake* f = flakes + i;
		float x = f->x;
		float y = f->y;
		float size = f->size;

		if (!seen(g, x - 5, y - 5, 10, 10)) {
			continue;
		}
		if (town.season == WINTER) {
			gfx_ellipse(g, x, y, size, size);
			gfx_fill(
				g,
				color_alpha(color_mix(HEX(0xffffff), town.now.light, 0.25f), size > 2.2f ? 0.4f : 0.45f + size * 0.2f)
			);
		}
		else {
			float turn = seconds * (1 + size) + f->phase;
			float wide = (float) fabs(cos(turn)) * 2.6f + 0.6f;
			Matrix keep = g->m;
			u32 c = town.season == AUTUMN ? color_mix(HEX(0xc9622a), HEX(0xe0a63a), f->tone) : HEX(0xf6cfd6);

			gfx_translate(g, x, y);
			gfx_rotate(g, 0.7f * (float) sin(turn * 0.7f));
			gfx_ellipse(g, 0, 0, wide * (0.7f + size * 0.2f), 1.6f + size * 0.3f);
			gfx_fill(g, color_alpha(color_mul(c, town.now.light), 0.9f));
			g->m = keep;
		}
	}
}

static void place_drops(float seconds)
{
	static struct {
		double y; /* Keep the full starting height returned on the x87 stack. */
		float x, len, lean, speed, period;
	} path[DROPS];
	static int ready;
	int i;

	drop_count = 0;
	if (!(town.rain >= 0.03f)) {
		return;
	}
	if (!ready) {
		u32 state = 77;

		for (i = 0; i < DROPS; i++) {
			/* Far drops are many, short, slow and faint. Few fall close by. */
			int close = i % 13 == 0;
			int middle = !close && i % 4 == 0;
			float len = close    ? rnd_float(&state, 19, 27)
						: middle ? rnd_float(&state, 10, 16)
								 : rnd_float(&state, 4, 8);
			float speed = close ? 760.0f : middle ? 560.0f : 400.0f;
			float lean = 0.2f + rnd_float(&state, -0.05f, 0.05f);
			float x0 = rnd_float(&state, 600, SCENE_W + 160);
			double y0 = rnd_float(&state, 0, 640);
			float power = (close ? 0.42f : middle ? 0.40f : 0.26f) * rnd_float(&state, 0.7f, 1.2f);
			float thick = close ? 1.3f : middle ? 0.9f : 0.6f;

			path[i].x = x0;
			path[i].y = y0;
			path[i].len = len;
			path[i].lean = lean;
			path[i].speed = speed;
			path[i].period = close ? 640.0f : 520.0f;
			drops[i].thick = thick;
			drops[i].power = power;
		}
		ready = 1;
	}
	/* Include the last whole index without rounding a partial drop up. */
	drop_count = town.rain >= 1 ? DROPS : (int) (DROPS * (double) town.rain) + 1;
	for (i = 0; i < drop_count; i++) {
		float y = (float) weather_wrap(path[i].y + seconds * path[i].speed, path[i].period) + 200;

		drops[i].x = path[i].x - (y - 200) * path[i].lean;
		drops[i].y = y;
	}
	/* Anchor the streaks to the rounded positions, even on x87. */
	for (i = 0; i < drop_count; i++) {
		drops[i].start_x = drops[i].x + path[i].len * path[i].lean;
		drops[i].start_y = drops[i].y - path[i].len;
	}
}

static void rain(Gfx* g)
{
	int i;

	for (i = 0; i < drop_count; i++) {
		const Drop* d = drops + i;

		if (!seen(g, d->x - 8, d->y - 30, 16, 34)) {
			continue;
		}
		gfx_move(g, d->start_x, d->start_y);
		gfx_line(g, d->x, d->y);
		gfx_pen(
			g,
			0.2f,
			d->thick * 0.7f,
			d->thick,
			color_alpha(color_mix(HEX(0xe6eef4), town.now.light, 0.35f), d->power)
		);
	}
}

static void fireflies(Gfx* g, float seconds)
{
	int i;

	if (town.season != SUMMER || town.now.night < 0.7f || town.rain > 0.3f) {
		return;
	}
	for (i = 0; i < 20; i++) {
		float t = seconds * 0.23f + (float) i * 7.3f;
		float x = (i < 11 ? 1080.0f : 900.0f) + 110 * (float) sin(t * 0.7f + (float) i) + 18 * (float) sin(t * 2.3f);
		float y = (i < 11 ? 668.0f : 512.0f) + 22 * (float) sin(t * 1.1f + (float) i * 2) + 7 * (float) sin(t * 3.7f);
		float a = clampf(1.6f * (float) sin(seconds * 1.7f + (float) i * 1.9f), 0, 1);

		light_glow(g, x, y, 9, HEX(0xc6f04a), 0.3f * a);
		light_glow(g, x, y, 2, HEX(0xf4ffb0), a);
	}
}

void weather_ready(void)
{
	place_flakes(town.seconds);
	place_drops(town.seconds);
}

void weather_draw(Gfx* g)
{
	falling(g, town.seconds);
	rain(g);
	fireflies(g, town.seconds);
}

/* ---- Time ---- */

void weather_shower(void)
{
	weather.shower = town.rain > 0.5f ? 0.01f : 17;
	weather.bolt_in = 1.6f;
}

/* A shower brings lightning, and a rainbow follows it by day. */
static void rain_on(float step)
{
	weather.shower -= step;
	if (weather.shower <= 0 && town.now.night < 0.4f) {
		weather.rainbow = RAINBOW;
	}
	weather.bolt_in -= step;
	if (weather.bolt_in < 0 && town.rain > 0.6f) {
		bolt_light = 1;
		weather.bolt_x = roll(690, 1160);
		weather.bolt_in = roll(2.4f, 6);
		/* Sound is slower than light. */
		weather.thunder = roll(0.25f, 1.1f);
	}
}

void weather_step(float step)
{
	if (weather.shower > 0) {
		rain_on(step);
	}
	else if (weather.rainbow > 0) {
		weather.rainbow -= step;
	}
	if (weather.thunder > 0) {
		weather.thunder -= step;
		if (weather.thunder <= 0) {
			sound_play(SOUND_THUNDER, 0.75f, sound_pan(weather.bolt_x));
		}
	}
	town.rain = toward(town.rain, weather.shower > 0 ? 1.0f : 0.0f, step * 0.55f);
}
