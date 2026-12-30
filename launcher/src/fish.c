#include "fish.h"

#include "light.h"
#include "rings.h"
#include "river.h"
#include "sparks.h"

#include <math.h>

#define LEAP_TIME 0.9f

static float leap_in = 5; /* seconds until the next leap ends */
static float fish_x = 960;
static float fish_dir = 1;
static float gilded; /* where in its leap the fish was caught, or 0 */

static Point fish_position(float t)
{
	Point p;

	p.x = fish_x + fish_dir * (t - 0.45f) * 34;
	p.y = 640 - 72 * t * (LEAP_TIME - t) * 1.4f;
	/* The extra arc starts at the catch and lands at the original splash. */
	if (gilded > 0) {
		p.y -= 220 * leap_in * (gilded - leap_in);
	}
	return p;
}

void fish_draw(Gfx* g)
{
	float t = LEAP_TIME - leap_in;
	Point p;
	float a;
	Matrix keep = g->m;

	if (t < 0 || t > LEAP_TIME) {
		return;
	}
	p = fish_position(t);
	if (gilded > 0) {
		light_glow(g, p.x, p.y, 18, HEX(0xffbd32), 0.66f);
	}
	if (!seen(g, p.x - 10, p.y - 10, 20, 20)) {
		return;
	}
	a = (t - 0.45f) * 2.6f;
	gfx_translate(g, p.x, p.y);
	gfx_scale(g, fish_dir, 1);
	gfx_rotate(g, a);
	gfx_move(g, 6, 0);
	gfx_quad(g, 0, -3.4f, -5, -0.4f);
	gfx_line(g, -8, -2.6f);
	gfx_line(g, -7.4f, 2.6f);
	gfx_line(g, -5, 0.6f);
	gfx_quad(g, 0, 3, 6, 0);
	if (gilded > 0) {
		gfx_fill_linear(g, 0, -2, HEX(0xf58616), 0, 2, HEX(0xfff5ac));
	}
	else {
		gfx_fill_linear(g, 0, -2, lit(HEX(0x6c8a96), 0, 0), 0, 2, lit(HEX(0xe9eef0), 0, 0));
	}
	g->m = keep;
}

int fish_at(float x, float y)
{
	Point p;

	if (leap_in <= 0 || leap_in > LEAP_TIME || gilded != 0) {
		return 0;
	}
	p = fish_position(LEAP_TIME - leap_in);
	return fabs(x - p.x) < 13 && fabs(y - p.y) < 11;
}

void fish_gild(void)
{
	gilded = leap_in;
}

void fish_flee(void)
{
	gilded = 0;
	fish_x = 942;
	leap_in = LEAP_TIME;
	fish_dir = -1;
	river_splash(957, 640);
	rings_add(957, 640);
}

void fish_step(float step)
{
	leap_in -= step;
	if (leap_in < LEAP_TIME && leap_in + step >= LEAP_TIME && fish_dir > 0) {
		fish_x = 700 + (float) fmod(town.seconds * 137, 420);
		river_splash(fish_x - 15, 640);
	}
	if (leap_in < 0) {
		float landing = fish_x + fish_dir * 15;

		river_splash(landing, 640);
		if (gilded > 0) {
			gilded = 0;
			rings_add(landing, 640);
			sparks_gold(landing, 640, 30, 86);
		}
		fish_dir = 1;
		leap_in = 7 + (float) fmod(town.seconds * 3.7f, 9);
	}
}
