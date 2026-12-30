#include "ferry.h"

#include "light.h"
#include "people.h"
#include "river.h"

#include <math.h>

static float hurry; /* seconds that he still rows faster */
static float lead;  /* seconds that he has gained that way */

float ferry_x(float seconds)
{
	return wrap(1130 - (seconds + lead) * 8.5f, 570, 1290);
}

void ferry_draw(Gfx* g)
{
	Matrix keep = g->m;
	float x = ferry_x(town.seconds);
	float y = FERRY_Y + 0.6f * (float) sin(town.seconds * 1.3f);
	float stroke = (town.seconds + lead) * 2.2f;
	float ox, oy, pose;
	int flip;
	static const Look ferryman = {HEX(0x4c5f7c), HEX(0x5a4636), HAT_BRIM, 0, ITEM_NONE, 104};
	static const Look traveler = {HEX(0x8c3a34), HEX(0x5a4636), HAT_HOOD, 1, ITEM_NONE, 88};

	/* The lantern reaches 26 units beyond its post at x - 22. */
	if (!seen(g, x - 48, y - 40, 88, 80)) {
		return;
	}
	/* Keep the oar and ferryman in the same pose on both sides. */
	ox = 17 + 5 * (float) cos(stroke);
	oy = 2 - 3 * (float) sin(stroke);
	pose = 0.5f + 0.4f * (float) sin(stroke);
	for (flip = 1; flip >= 0; flip--) {
		/* The tip of the oar dips below the hull. */
		if (!water_side(g, y, 9, flip)) {
			continue;
		}
		gfx_translate(g, x, y + (flip ? 3.0f : 0));
		if (flip) {
			gfx_scale(g, 1, -1);
		}
		g->alpha = flip ? 0.3f : 1;
		person(g, 9, -1, -1, pose, &ferryman, 0);
		person(g, -9, 2.4f, -1, 0, &traveler, 0);
		beam(g, 5.6f, -9.6f, ox, oy, 1, lit(HEX(0x8a6440), 0, 0));
		gfx_ellipse(g, ox, oy, 1.6f, 2.4f);
		gfx_fill(g, lit(HEX(0x8a6440), 0, 0));
		gfx_move(g, -25, -5);
		gfx_quad(g, -14, -1.4f, 0, -1.4f);
		gfx_quad(g, 14, -1.4f, 23, -4.4f);
		gfx_quad(g, 21, 3, 15, 3.4f);
		gfx_line(g, -15, 3.4f);
		gfx_quad(g, -22, 2, -25, -5);
		gfx_fill_linear(g, 0, -5, lit(HEX(0x9a6d42), 0, 0), 0, 4, lit(HEX(0x4f3320), 0, 0));
		gfx_move(g, -23, -2.6f);
		gfx_quad(g, 0, 1.4f, 21.6f, -2);
		gfx_stroke(g, 0.7f, color_alpha(ink(0), 0.5f));
		if (town.now.night > 0.4f) {
			beam(g, -22, -4, -22, -14, 0.9f, lit(TIMBER, 0, 0));
			gfx_rect(g, -23.6f, -14, 3.2f, 4);
			gfx_fill(g, HEX(0xffd98a));
		}
		g->m = keep;
	}
	g->alpha = 1;
	if (town.now.night > 0.4f) {
		light_glow(g, x - 22, y - 12, 26, HEX(0xffa844), 0.5f * town.now.night);
		light_glow(g, x - 22, y + 16, 18, HEX(0xffa844), 0.2f * town.now.night);
	}
}

void ferry_hurry(void)
{
	hurry = 2;
}

void ferry_wake(float seconds)
{
	float stroke = (seconds + lead) * 2.2f;

	river_touch(ferry_x(seconds) - 24, FERRY_Y + 3, 0.5f);
	river_touch(ferry_x(seconds) + 17 + 5 * (float) cos(stroke), FERRY_Y + 4, 0.7f * clampf((float) sin(stroke), 0, 1));
}

void ferry_step(float step)
{
	if (hurry > 0) {
		lead += step * hurry * 1.6f;
		hurry -= step;
	}
}
