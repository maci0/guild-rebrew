#include "birds.h"

#include "sound.h"

#include <math.h>

/* Birds fly around the face of the sun or the moon. Returns where `y` moves to at `x`. */
static float around_lamp(float x, float y)
{
	float dx = (x - town.lamp_x) / 92;
	float dy = y - town.lamp_y;
	float room = dx * dx < 1 ? 50 * (1 - dx * dx) * (1 - dx * dx) : 0;

	return dy < 0 ? (dy > -room ? town.lamp_y - room : y) : dy < room ? town.lamp_y + room : y;
}

static float doves_out = -1; /* seconds since they left, or negative */

void doves_release(void)
{
	doves_out = 0;
	town.ring = 5;
	sound_play(SOUND_DOVES, 0.5f, sound_pan(935));
	sound_play(SOUND_BELL, 0.55f, sound_pan(935));
}

/* `flap` runs from -1, wings down, to 1. */
static void dove(Gfx* g, float x, float y, float dir, float s, float flap)
{
	Matrix keep = g->m;
	u32 white = lit(HEX(0xfdfbf4), 0, 0);
	u32 grey = lit(HEX(0xb9c0cc), 0, 0);
	float up = -1.2f - 5.4f * flap;

	gfx_translate(g, x, y);
	gfx_scale(g, dir, s);
	gfx_rotate(g, -0.16f);
	/* The far wing, the fan of the tail, body and head in one line, then the near wing. */
	gfx_move(g, 1.8f, -0.4f);
	gfx_quad(g, 2.8f, up * 0.62f, 1.4f, up * 0.95f);
	gfx_quad(g, -0.6f, up * 0.5f, -0.8f, -0.2f);
	gfx_fill(g, grey);
	gfx_move(g, -2.2f, 0);
	gfx_line(g, -5.8f, -0.9f);
	gfx_quad(g, -6.2f, 0.4f, -5.4f, 1.3f);
	gfx_fill(g, color_mix(white, grey, 0.4f));
	gfx_move(g, -3, 0.2f);
	gfx_cubic(g, -1.4f, -1.5f, 1.6f, -1.3f, 2.7f, -1.3f);
	gfx_cubic(g, 3.2f, -2.1f, 4.5f, -1.8f, 4.4f, -0.8f);
	gfx_cubic(g, 4.1f, 0.6f, 1.4f, 2, -3, 0.2f);
	gfx_fill_linear(g, 0, -1.6f, white, 0, 1.6f, color_mix(white, grey, 0.75f));
	gfx_move(g, 4.3f, -1.1f);
	gfx_line(g, 5.2f, -0.6f);
	gfx_line(g, 4.3f, -0.5f);
	gfx_fill(g, lit(HEX(0xd98a5a), 0, 0));
	gfx_move(g, 1.9f, -0.3f);
	gfx_quad(g, 1.4f, up * 0.7f, -1.6f, up);
	gfx_quad(g, -2.8f, up * 0.62f, -2.1f, up * 0.3f + 0.3f);
	gfx_quad(g, -0.8f, 0.7f, 1.9f, -0.3f);
	gfx_fill_linear(g, 0, 0, white, -1.6f, up, color_mix(white, grey, 0.5f));
	g->m = keep;
}

void doves_draw(Gfx* g)
{
	u32 state = 5;
	int i;

	if (doves_out < 0 || doves_out > 9 || town.now.night > 0.6f) {
		return;
	}
	for (i = 0; i < 18; i++) {
		float t = doves_out - rnd_float(&state, 0, 0.7f);
		float a = rnd_float(&state, 0, 6.28f);
		float turn = rnd_float(&state, 0.5f, 0.9f) * (i & 1 ? 1.0f : -1.0f);
		float r = rnd_float(&state, 26, 46);
		float s = rnd_float(&state, 0.8f, 1.25f);
		float x;
		float y;
		float flap;
		float face;

		if (t < 0) {
			continue;
		}
		x = 935 + r * t * 0.7f * (float) cos(a + turn * t) + t * t * 6;
		y = around_lamp(x, 300 - t * 25 + r * 0.45f * clampf(t, 0, 2) * (float) sin(a + turn * t));
		/* They turn off below the title. */
		if (y < 206) {
			y = 206 - (206 - y) * 0.12f;
		}
		face = (float) sin(a + turn * t) * turn < 0 ? 1.0f : -1.0f;
		flap = (float) sin(t * 21 + a) * 4.6f * s;
		if (!seen(g, x - 8, y - 8, 16, 16)) {
			continue;
		}
		dove(g, x, y, face * s, s, flap / (4.6f * s));
	}
}

void birds_draw(Gfx* g)
{
	/* Each has its place in the flock, its size and the pace of its wings. */
	static const float bird[4][4] =
		{{0, 0, 1.32f, 5.2f}, {-19, 7, 1.1f, 6.1f}, {-31, -4, 0.96f, 6.7f}, {-57, 12, 1.18f, 5.6f}};
	int i;

	if (town.now.night > 0.6f || town.rain > 0.4f || town.dim > 0.6f) {
		return;
	}
	for (i = 0; i < 4; i++) {
		float t = (float) fmod(town.seconds * 0.017f + 0.55f, 1);
		float x = 610 + t * 680 + bird[i][0] + 3 * (float) sin(town.seconds * 0.31f + (float) i * 2);
		float y = 268 - t * 34 + bird[i][1] + 4 * (float) sin(town.seconds * 0.7f + (float) i * 1.3f);
		float beat = town.seconds * bird[i][3] + (float) i * 1.7f;
		/* They glide between two bouts of wing beats. */
		float work = clampf(1.4f + 2 * (float) sin(town.seconds * 0.6f + (float) i * 1.9f), 0.12f, 1);
		float flap = (float) sin(beat) * 3 * work - 0.9f;
		float s = bird[i][2];
		u32 c = color_alpha(ink(0.25f), 0.88f * (1 - clampf(town.dim * 1.7f, 0, 1)));

		y = around_lamp(x, y);
		if (!seen(g, x - 12, y - 8, 24, 16)) {
			continue;
		}
		gfx_move(g, x - 2.9f * s, y + 0.5f * s);
		gfx_quad(g, x, y - 0.7f * s, x + 3.1f * s, y - 0.1f * s);
		gfx_pen(g, 0.6f, 1.7f * s, 0.5f, c);
		gfx_move(g, x - 7 * s, y - flap * s);
		gfx_quad(g, x - 3.4f * s, y - (2.2f + flap * 0.9f) * s, x, y);
		gfx_quad(g, x + 2.8f * s, y - (2.5f + flap * 0.9f) * s, x + 6 * s, y - (flap + 0.5f) * s);
		gfx_pen(g, 0.4f, 1.6f, 0.4f, c);
	}
}

void birds_step(float step)
{
	if (doves_out >= 0) {
		doves_out += step;
	}
}
