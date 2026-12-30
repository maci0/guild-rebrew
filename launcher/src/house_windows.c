#include "house_windows.h"

#include "light.h"

#include <math.h>

#define KNOCK_TIME 4 /* seconds */

static float knock; /* seconds that are left of the wave */
static Point door;

int window_at(float x, float y)
{
	int i;

	for (i = 0; i < town.lamps; i++) {
		const Lamp* l = town.lamp + i;
		float dx = x - town.off[l->layer] - l->x;

		if (dx > -3 && dx < l->w + 3 && y > l->y - 3 && y < l->y + l->h + 3) {
			return 1;
		}
	}
	return 0;
}

/* People light a candle, and put it out when they go to bed. 0 to 1. */
static float window_light(const Lamp* l, int i)
{
	float late = clampf((town.hour > 12 ? town.hour - 21 : town.hour + 3) / 5, 0, 1); /* 9 to 2 o'clock */
	float share = town.now.night > 0.3f ? 0.30f - 0.24f * late : 0;
	float span = 40 + (float) (i * 53 % 37);
	float at = (town.seconds + l->phase * 7) / span;
	int turn = (int) at;
	float t = at - (float) turn;
	u32 state = (u32) (i * 7919 + turn * 104729 + 17);

	rnd(&state);
	if (rnd_float(&state, 0, 1) > share) {
		return 0;
	}
	return clampf(t * span * 0.8f, 0, 1) * clampf((1 - t) * span * 0.8f, 0, 1) * clampf(town.now.night * 2, 0, 1);
}

/* The wave travels down the street, then fades back to the usual lights. */
static float knock_light(const Lamp* l)
{
	float dx = l->x + l->w / 2 + town.off[l->layer] - door.x;
	float dy = l->y + l->h / 2 - door.y;
	float distance = (float) sqrt(dx * dx + dy * dy);
	float age = KNOCK_TIME - knock - distance / 110;
	float glow = smooth(clampf(age * 5, 0, 1)) * smooth(clampf(2.2f - age, 0, 1));

	return glow * clampf((198 - distance) / 60, 0, 1);
}

void windows_draw(Gfx* g, int layer)
{
	const LampRange* range = town.windows + layer;
	int i;

	if (town.now.night == 0 || g->clip.y1 <= range->top || g->clip.y0 >= range->bottom) {
		return;
	}
	for (i = range->first; i < range->end; i++) {
		const Lamp* l = town.lamp + i;
		float power;
		float r = l->w * 2.6f;
		float cx = l->x + l->w / 2;
		float cy = l->y + l->h / 2;

		if (l->layer != layer || !seen(g, cx - r, cy - r, 2 * r, 2 * r)) {
			continue;
		}
		power = window_light(l, i);
		if (knock > 0) {
			power += (1 - power) * knock_light(l);
		}
		if (power <= 0) {
			continue;
		}
		power *= 0.86f + 0.14f * noise1(town.seconds * 2.2f + l->phase, i);
		gfx_rect(g, l->x, l->y, l->w, l->h);
		gfx_fill_linear(
			g,
			0,
			l->y,
			color_alpha(HEX(0xb86a22), power * 0.8f),
			0,
			l->y + l->h,
			color_alpha(HEX(0xffcf78), power * 0.95f)
		);
		/* The cross of the window. */
		gfx_rect(g, cx - 0.2f, l->y, 0.4f, l->h);
		gfx_fill(g, color_alpha(HEX(0x1c120c), 0.7f * power));
		light_glow(g, cx, cy, r, HEX(0xff9c30), 0.22f * power);
	}
}

void windows_knock(float x, float y)
{
	knock = KNOCK_TIME;
	door.x = x;
	door.y = y;
}

void windows_step(float step)
{
	knock = clampf(knock - step, 0, KNOCK_TIME);
}
