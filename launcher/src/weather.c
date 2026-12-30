#include "weather.h"

#include "light.h"
#include "sound.h"
#include "sparks.h"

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

/* Where each flake starts and how fast it falls. */
static struct {
	float x, y, fall;
} flake_path[FLAKES];

static void scatter_flakes(void)
{
	u32 state = 4242;
	int i;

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
		flake_path[i].x = x0;
		flake_path[i].y = y0;
		flake_path[i].fall = fall;
		flakes[i].size = size;
		flakes[i].phase = phase;
		flakes[i].tone = tone;
	}
}

static void place_flakes(float seconds)
{
	static int season = -1;
	int i;

	if (season != town.season) {
		season = town.season;
		scatter_flakes();
	}
	for (i = 0; i < flake_count; i++) {
		Flake* f = flakes + i;

		f->y = (float) weather_wrap(flake_path[i].y + seconds * flake_path[i].fall, SCENE_H + 20) - 10;
		/* Near flakes shift most with the mouse. */
		f->x = (float) weather_wrap(
				   flake_path[i].x - seconds * 5 + 12 * (float) sin(seconds * 0.5f + f->phase) +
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

static struct {
	double y; /* the full starting height returned on the x87 stack */
	float x, len, lean, speed, period;
} drop_path[DROPS];

static void scatter_drops(void)
{
	u32 state = 77;
	int i;

	for (i = 0; i < DROPS; i++) {
		/* Far drops are many, short, slow and faint. Few fall close by. */
		int close = i % 13 == 0;
		int middle = !close && i % 4 == 0;
		float len = close ? rnd_float(&state, 19, 27) : middle ? rnd_float(&state, 10, 16) : rnd_float(&state, 4, 8);
		float speed = close ? 760.0f : middle ? 560.0f : 400.0f;
		float lean = 0.2f + rnd_float(&state, -0.05f, 0.05f);
		float x0 = rnd_float(&state, 600, SCENE_W + 160);
		double y0 = rnd_float(&state, 0, 640);
		float power = (close ? 0.42f : middle ? 0.40f : 0.26f) * rnd_float(&state, 0.7f, 1.2f);
		float thick = close ? 1.3f : middle ? 0.9f : 0.6f;

		drop_path[i].x = x0;
		drop_path[i].y = y0;
		drop_path[i].len = len;
		drop_path[i].lean = lean;
		drop_path[i].speed = speed;
		drop_path[i].period = close ? 640.0f : 520.0f;
		drops[i].thick = thick;
		drops[i].power = power;
	}
}

static void place_drops(float seconds)
{
	static int ready;
	int i;

	drop_count = 0;
	if (!(town.rain >= 0.03f)) {
		return;
	}
	if (!ready) {
		scatter_drops();
		ready = 1;
	}
	/* Include the last whole index without rounding a partial drop up. */
	drop_count = town.rain >= 1 ? DROPS : (int) (DROPS * (double) town.rain) + 1;
	for (i = 0; i < drop_count; i++) {
		float y = (float) weather_wrap(drop_path[i].y + seconds * drop_path[i].speed, drop_path[i].period) + 200;

		drops[i].x = drop_path[i].x - (y - 200) * drop_path[i].lean;
		drops[i].y = y;
	}
	/* Anchor the streaks to the rounded positions, even on x87. */
	for (i = 0; i < drop_count; i++) {
		drops[i].start_x = drops[i].x + drop_path[i].len * drop_path[i].lean;
		drops[i].start_y = drops[i].y - drop_path[i].len;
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
