#include "rings.h"

#define RINGS 8
#define RING_TIME 1.4f /* seconds */

static struct {
	float x, y;
	float left; /* seconds */
} ring[RINGS];
static int next;

void rings_add(float x, float y)
{
	int i = next;

	next = (i + 1) % RINGS;
	ring[i].x = x;
	ring[i].y = y;
	ring[i].left = RING_TIME;
}

void rings_step(float step)
{
	int i;

	for (i = 0; i < RINGS; i++) {
		if (ring[i].left > 0) {
			ring[i].left -= step;
		}
	}
}

void rings_draw(Gfx* g)
{
	Box clip = g->clip;
	int i, j;

	gfx_clip(g, 0, WATER_Y + 2, SCENE_W, SCENE_H - WATER_Y - 2);
	for (i = 0; i < RINGS; i++) {
		float x = ring[i].x;
		float y = ring[i].y;
		float age = RING_TIME - ring[i].left;

		if (ring[i].left <= 0 || !seen(g, x - 74, y - 21, 148, 42)) {
			continue;
		}
		for (j = 0; j < 3; j++) {
			float t = age - 0.16f * (float) j;
			float r = 5 + 48 * t;
			float a = 0.8f * (1 - age / RING_TIME);

			if (t < 0) {
				break;
			}
			gfx_ellipse(g, x, y + 1, r, r * 0.26f);
			gfx_stroke(g, 1.5f, color_alpha(HEX(0x203649), a * 0.65f));
			gfx_ellipse(g, x, y, r, r * 0.26f);
			gfx_stroke(g, 1.1f, color_alpha(HEX(0xfff5d4), a));
		}
	}
	g->clip = clip;
}
