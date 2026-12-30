#include "light.h"
#include "people.h"
#include "town_map.h"

#include <math.h>

/* One of the brothers, seen from behind. The torch lights one side of the cloak. */
static void brother(Gfx* g, int i, float x, float y, float s, float nod, float a)
{
	static const u32 cloak[4] = {HEX(0x4a2f24), HEX(0x3d3a4c), HEX(0x5a4630), HEX(0x4c2230)};
	float side = i & 1 ? 1.0f : -1.0f;
	u32 dark = color_alpha(color_mix(cloak[i % 4], HEX(0x0c0a14), 0.62f), a);
	u32 warm = color_alpha(color_mix(cloak[i % 4], HEX(0xffa04a), 0.34f), a);

	light_glow(
		g,
		x + 3.6f * side * s,
		y - 10.6f * s,
		8 * s,
		HEX(0xffa840),
		a * (0.5f + 0.1f * noise1(town.seconds * 5, i))
	);
	/* The cloak falls from the shoulders to the ground. */
	gfx_move(g, x - 2.3f * s, y);
	gfx_quad(g, x - 1.9f * s, y - 3 * s, x - 2.1f * s, y - 5.4f * s);
	gfx_quad(g, x - 1.9f * s, y - 6.9f * s, x, y - 7.1f * s);
	gfx_quad(g, x + 1.9f * s, y - 6.9f * s, x + 2.1f * s, y - 5.4f * s);
	gfx_quad(g, x + 1.9f * s, y - 3 * s, x + (2.3f + 0.3f * nod) * s, y);
	gfx_fill_linear(g, x - 1.6f * s * side, 0, dark, x + 2.6f * s * side, 0, warm);
	gfx_ellipse(g, x, y - 7 * s, 1.3f * s, 0.6f * s);
	gfx_fill(g, color_alpha(HEX(0x0c0a14), 0.7f * a));
	gfx_ellipse(g, x + 0.15f * side, y - 8.5f * s, 1.5f * s, 1.6f * s);
	gfx_fill_linear(
		g,
		x - 1.0f * s * side,
		0,
		color_alpha(HEX(0x1c120e), a),
		x + 1.7f * s * side,
		0,
		color_alpha(i % 3 ? HEX(0xe0a063) : HEX(0xb8683c), a)
	);
	/* The arm holds the torch away from the body. */
	gfx_move(g, x + 1.6f * side * s, y - 5.8f * s);
	gfx_line(g, x + 3.4f * side * s, y - 6.2f * s);
	gfx_pen(g, 1.1f * s, 0.9f * s, 0.7f * s, warm);
	gfx_move(g, x + 3.2f * side * s, y - 4.6f * s);
	gfx_line(g, x + 3.6f * side * s, y - 9.4f * s);
	gfx_pen(g, 0.6f, 0.6f, 0.7f, color_alpha(HEX(0x2a1a10), a));
	gfx_ellipse(g, x + 3.6f * side * s, y - 10.6f * s, 0.8f * s, 1.4f * s);
	gfx_fill(g, color_alpha(HEX(0xfff0c0), a));
}

void procession_draw(Gfx* g, int layer)
{
	/* They keep no exact step: each has his distance, his side and his height. */
	static const signed char late[9] = {0, 6, -5, 7, 2, -7, 4, -3, 7};
	static const signed char aside[9] = {-38, 30, -20, 42, -44, 18, -30, 40, -24};
	float power = clampf((town.now.night - 0.3f) * 3, 0, 1) * (1 - town.rain);
	int i;

	if (power < 0.05f || !seen(g, 900, 420, 80, 120)) {
		return;
	}
	for (i = 0; i < 9; i++) {
		float t = (float) fmod(town.seconds * 0.021f + (float) i * 0.042f + (float) late[i] * 0.001f, 1.25f);
		float at = t * (float) (STEPS_AT_COUNT - 1);
		int k = (int) at;
		int above_the_bend = t > 0.60f;

		if (k < STEPS_AT_COUNT - 1 && above_the_bend == (layer == LAYER_BACK)) {
			float f = at - (float) k;
			float s = (1 - 0.26f * t) * (0.92f + 0.03f * (float) (i * 5 % 6));
			float nod = (float) sin(town.seconds * 3 + (float) i * 1.9f);
			float x = steps_at[k].x + (steps_at[k + 1].x - steps_at[k].x) * f + (float) aside[i] * 0.1f * s;
			float y = steps_at[k].y + (steps_at[k + 1].y - steps_at[k].y) * f - 0.5f * (float) fabs(nod);

			brother(g, i, x, y, s, nod, power * clampf(t * 12, 0, 1) * clampf((1 - t) * 14, 0, 1));
		}
	}
}
