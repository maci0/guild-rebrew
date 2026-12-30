#include "waterfowl.h"

#include "river.h"

#include <math.h>

static float quack; /* seconds that are left of the calls */
static float honk[SWANS];

/* ---- The mallard ---- */

/* It keeps to the open water in front of the swans. */
float duck_x(float seconds)
{
	return 810 + 85 * (float) sin(seconds * 0.12f);
}

void mallard_draw(Gfx* g)
{
	float x = duck_x(town.seconds);
	float dir = cos(town.seconds * 0.12f) < 0 ? -1.0f : 1.0f;
	float bob = (float) sin(town.seconds * 2.7f);
	float t = 1 - quack;
	float call = clampf(1 - (float) fabs((t < 0.4f ? t : t - 0.5f) - 0.14f) * 7, 0, 1);
	float h = -15 + bob - 4 * call;
	Matrix keep = g->m;
	u32 cream = lit(HEX(0xfff3ce), 0, 0);
	u32 bill = lit(HEX(0xffbe27), 0, 0);
	u32 dark = lit(HEX(0x172a30), 0, 0);
	int flip;

	if (!seen(g, 699, DUCK_Y - 26, 222, 48)) {
		return;
	}
	for (flip = 1; flip >= 0; flip--) {
		if (!water_side(g, DUCK_Y, 6, flip)) {
			continue;
		}
		gfx_translate(g, x, DUCK_Y + (flip ? 1 : 0));
		gfx_scale(g, dir, flip ? -0.76f : 1);
		g->alpha = flip ? 0.24f : 1;
		/* Tail curl, pale flank and chestnut breast. */
		gfx_move(g, -9, -5);
		gfx_quad(g, -18, -6, -19, -12);
		gfx_quad(g, -16, -9, -10, -10);
		gfx_fill(g, dark);
		gfx_move(g, -16, -8);
		gfx_cubic(g, -8, -13, 4, -10, 11, -10);
		gfx_cubic(g, 20, 2, -13, 5, -16, -8);
		gfx_fill_linear(g, 0, -10, cream, 0, 0, lit(HEX(0x9b9c99), 0, 0));
		gfx_move(g, 5, -11);
		gfx_quad(g, 16, -13, 14, -5);
		gfx_quad(g, 13, -1, 5, 0);
		gfx_quad(g, 8, -5, 5, -11);
		gfx_fill(g, lit(HEX(0x9e4929), 0, 0));
		/* The blue wing lifts on both calls. */
		gfx_move(g, -15, -9 - 9 * call);
		gfx_quad(g, -2, -13 - 5 * call, 4, -7);
		gfx_quad(g, -2, -1, -15, -9 - 9 * call);
		gfx_fill_linear(g, 0, -12, lit(HEX(0x947559), 0, 0), 0, -5, dark);
		beam(g, -11, -7 - 7 * call, -4, -5 - 2 * call, 2.5f, cream);
		beam(g, -11, -7 - 7 * call, -4, -5 - 2 * call, 1.6f, lit(HEX(0x2653ad), 0, 0));
		beam(g, 9, -10, 10, h, 6, dark);
		beam(g, 6, -10, 12, -9.5f, 1.6f, cream);
		gfx_ellipse(g, 10, h, 5.6f, 5.3f);
		gfx_fill_linear(g, 10, h - 5, lit(HEX(0x199768), 0, 0), 10, h + 5, dark);
		gfx_ellipse(g, 12, h - 1, 1.2f, 1.2f);
		gfx_fill(g, cream);
		gfx_ellipse(g, 12.2f, h - 1, 0.85f, 0.85f);
		gfx_fill(g, INK);
		gfx_move(g, 14, h - 1);
		gfx_quad(g, 17, h + 0.5f, 22, h);
		gfx_quad(g, 22, h + 3, 14, h + 2);
		gfx_fill(g, bill);
		beam(g, 14, h + 2, 21, h + 2 + 3 * call, 1.2f, bill);
		g->m = keep;
	}
	g->alpha = 1;
	gfx_move(g, x - 21, DUCK_Y - 1);
	gfx_quad(g, x, DUCK_Y + 3, x + 21, DUCK_Y - 1);
	gfx_pen(g, 0.2f, 1.1f, 0.2f, color_alpha(cream, 0.68f));
}

/* ---- Swans ---- */

/* Two bends of a neck and the place of the head. */
typedef struct {
	Point bend[2];
	Point head;
} Neck;

static const Neck neck_up = {{{11, -6.4f}, {3, -10.6f}}, {7.6f, -15.4f}};
static const Neck neck_rest = {{{13.4f, -6}, {-3.4f, -8.4f}}, {5, -11}};
static const Neck neck_down = {{{7, -10}, {11.6f, -10.6f}}, {13, -4.2f}};
static const Neck neck_young = {{{8, -4.4f}, {7, -7}}, {7.8f, -9.2f}};

static Point point_mix(Point a, Point b, float t)
{
	a.x += (b.x - a.x) * t;
	a.y += (b.y - a.y) * t;
	return a;
}

static Neck neck_mix(const Neck* a, const Neck* b, float t)
{
	Neck n;

	n.head = point_mix(a->head, b->head, t);
	n.bend[0] = point_mix(a->bend[0], b->bend[0], t);
	n.bend[1] = point_mix(a->bend[1], b->bend[1], t);
	return n;
}

/* The folded wing, its shadow and three rows of feathers. A call lifts it. */
static void swan_wing(Gfx* g, float call, u32 white, u32 shade)
{
	gfx_move(g, -9.4f, -5.2f);
	gfx_quad(g, -4, -10 - call * 12, 3.2f, -6);
	gfx_quad(g, 1, -1.6f, -4, -2.2f);
	gfx_quad(g, -7.6f, -2.8f, -9.4f, -5.2f);
	gfx_fill_linear(g, 0, -8, color_mix(white, HEX(0xffffff), 0.2f), 0, -1.6f, color_mix(white, shade, 0.85f));
	gfx_move(g, -8.6f, -4.4f);
	gfx_quad(g, -4, -1.4f, 2.4f, -4);
	gfx_pen(g, 0.3f, 0.9f, 0.3f, color_mix(shade, ink(0), 0.18f));
	gfx_move(g, -7.4f, -5);
	gfx_quad(g, -3.6f, -3, 1, -5);
	gfx_pen(g, 0.2f, 0.5f, 0.2f, color_mix(shade, ink(0), 0.06f));
}

static void swan_neck(Gfx* g, const Neck* n, float drop, float sway, u32 white, int young)
{
	gfx_move(g, 5, -2.8f);
	gfx_cubic(g, n->bend[0].x + sway, n->bend[0].y, n->bend[1].x - sway, n->bend[1].y, n->head.x - 0.4f, n->head.y);
	gfx_pen(g, 3, 1.9f, 1.9f, white);
	gfx_ellipse(g, n->head.x + 0.2f, n->head.y - 0.1f, 1.8f, 1.35f);
	gfx_fill(g, white);
	gfx_move(g, n->head.x + 1.2f, n->head.y - 0.7f);
	gfx_line(g, n->head.x + 4.4f - drop * 0.5f, n->head.y + 0.9f + drop);
	gfx_line(g, n->head.x + 1.1f, n->head.y + 0.9f);
	gfx_fill(g, lit(young ? HEX(0x4a4440) : HEX(0xe0802a), 0, 0));
	if (!young) {
		/* The black patch between the bill and the eye. */
		gfx_move(g, n->head.x + 0.5f, n->head.y - 0.6f);
		gfx_quad(g, n->head.x + 1.5f, n->head.y - 1.2f, n->head.x + 2, n->head.y - 0.2f);
		gfx_quad(g, n->head.x + 1.4f, n->head.y + 0.1f, n->head.x + 0.5f, n->head.y - 0.6f);
		gfx_fill(g, ink(0));
	}
}

static void swan(Gfx* g, float x, float y, float s, float call, int young)
{
	Matrix keep = g->m;
	u32 white = lit(young ? HEX(0xb9ab98) : HEX(0xf4f1e8), 0, 0);
	u32 shade = lit(young ? HEX(0x8b7d6c) : HEX(0xaab6c4), 0, 0.04f);
	float bob = 0.4f * (float) sin(town.seconds * 1.7f + x * 0.1f);
	/* The large one keeps watch and dips its head at times, the other one rests. */
	const Neck* one = young ? &neck_young : s > 1.2f ? &neck_up : &neck_rest;
	const Neck* two = young ? &neck_young : s > 1.2f ? &neck_down : &neck_up;
	float dip = smooth(clampf(4 * (float) sin(town.seconds * 0.21f + s * 9) - 2.2f, 0, 1));
	Neck neck = neck_mix(one, two, dip);
	float drop = !young && s > 1.2f ? 2.2f * dip : 0; /* of the bill */
	int flip;

	if (call > 0) {
		float lift = (float) sin(call * PI);

		neck = neck_mix(&neck, &neck_up, lift);
		neck.head.y -= 4 * lift;
		drop *= 1 - lift;
	}
	for (flip = 1; flip >= 0; flip--) {
		/* The mirrored bird sways with the waves. */
		float sway = flip ? 0.7f * (float) sin(town.seconds * 2.3f + x * 0.2f) : 0;

		if (!water_side(g, y, 3, flip)) {
			continue;
		}
		gfx_translate(g, x, y + (flip ? 0.6f : bob));
		gfx_scale(g, s, flip ? -s : s);
		g->alpha = flip ? 0.23f : 1;
		gfx_move(g, -10.2f, -5.4f);
		gfx_quad(g, -7.4f, -4.8f, -6.2f, -7.4f);
		gfx_quad(g, -3, -9 + sway, 1, -7.4f);
		gfx_quad(g, 6.4f, -6.6f, 6.8f, -2.4f);
		gfx_quad(g, 5.4f, 0.4f, 0, 0.4f);
		gfx_quad(g, -7, 0.4f, -10.2f, -5.4f);
		gfx_fill_linear(g, 0, -8, white, 0, 0.6f, shade);
		if (!young) {
			swan_wing(g, call, white, shade);
		}
		swan_neck(g, &neck, drop, sway, white, young);
		g->m = keep;
	}
	g->alpha = 1;
	/* A ring of light where the bird meets the water. */
	gfx_move(g, x - 9 * s, y + 0.5f);
	gfx_quad(g, x, y + 2.2f * s, x + 8 * s, y + 0.4f);
	gfx_pen(g, 0.2f, 0.7f, 0.2f, color_alpha(white, 0.5f));
}

float swan_x(int i, float seconds)
{
	return wrap(690 + seconds * 3.1f + (float) (i == 0 ? 0 : i == 1 ? -28 : -44 - i * 9), 590, 1240);
}

float swan_y(int i, float seconds)
{
	return 664 + (float) (i * 5 % 9) + 2 * (float) sin(seconds * 0.2f + (float) i);
}

int swan_at(float x, float y)
{
	int best = -1;
	float distance = 1000;
	int i;

	for (i = 0; i < SWANS; i++) {
		float dx = x - swan_x(i, town.seconds);
		float dy = y - swan_y(i, town.seconds);
		float d = dx * dx + (dy + 5) * (dy + 5);

		if (dx > -14 && dx < 22 && dy > (i < 2 ? -26 : -11) && dy < 7 && d < distance) {
			best = i;
			distance = d;
		}
	}
	return best;
}

void swans_draw(Gfx* g)
{
	int i;

	for (i = 0; i < SWANS; i++) {
		float x = swan_x(i, town.seconds);
		float y = swan_y(i, town.seconds);
		float reach = i < 2 ? 28.0f : honk[i] > 0 ? 15.0f : 9.0f;

		if (seen(g, x - 17, y - reach, 40, 2 * reach)) {
			swan(g, x, y, i == 0 ? 1.28f : i == 1 ? 1.12f : 0.62f, honk[i], i > 1);
		}
	}
}

/* ---- Clicks and time ---- */

void duck_call(void)
{
	quack = 1;
}

void swan_call(int i)
{
	honk[i] = 1;
}

void waterfowl_wake(float seconds)
{
	int i;

	river_touch(duck_x(seconds), DUCK_Y, 0.23f);
	/* The young ones are too light. */
	for (i = 0; i < 2; i++) {
		river_touch(swan_x(i, seconds) + 7, swan_y(i, seconds) + 1, 0.28f);
	}
}

void waterfowl_step(float step)
{
	int i;

	for (i = 0; i < SWANS; i++) {
		honk[i] = clampf(honk[i] - step, 0, 1);
	}
	quack = clampf(quack - step, 0, 1);
}
