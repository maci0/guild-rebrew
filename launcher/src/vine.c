/* The vine in the margin of the charter. */
#include "charter.h"

#include <math.h>

#define PI 3.14159265f

#define VINE_TOP 96.0f
#define VINE_LOW 668.0f

static float stem_x(float y)
{
	return 76 + 9 * (float) sin(y * 0.0231f) + 3 * (float) sin(y * 0.061f + 1);
}

/* The height that one leaf has for itself. */
static float leaf_gap(int leaves)
{
	return (VINE_LOW - VINE_TOP - 26) / (float) (leaves > 0 ? leaves : 1);
}

/* Where its stalk leaves the stem. */
static float leaf_base(int leaf, int leaves)
{
	return VINE_LOW - 40 - leaf_gap(leaves) * ((float) leaf + 0.35f);
}

Point charter_leaf(int leaf, int leaves)
{
	float base = leaf_base(leaf, leaves);
	Point p;

	p.x = stem_x(base) + (leaf & 1 ? 1.0f : -1.0f) * (17 + (float) (leaf * 5 % 4));
	p.y = base - 13 - (float) (leaf * 7 % 5);
	return p;
}

/* ---- Painting ---- */

/* The stem grows from a root scroll at the foot of the sheet. */
static void draw_stem(Gfx* g)
{
	float top = VINE_TOP;
	float low = VINE_LOW;
	float y;

	gfx_move(g, 60, low + 4);
	gfx_cubic(g, 52, low - 12, 74, low - 16, 74, low - 2);
	gfx_cubic(g, 74, low + 12, 50, low + 12, 50, low - 6);
	gfx_cubic(g, 50, low - 24, 74, low - 26, stem_x(low - 34), low - 34);
	gfx_pen(g, 1.2f, 2.8f, 2.6f, CHARTER_INK);
	gfx_move(g, stem_x(low - 34), low - 34);
	for (y = low - 38; y >= top; y -= 4) {
		gfx_line(g, stem_x(y), y);
	}
	gfx_pen(g, 2.6f, 2.2f, 1, CHARTER_INK);
	gfx_move(g, stem_x(top), top);
	gfx_cubic(g, stem_x(top) + 2, top - 18, stem_x(top) + 20, top - 20, stem_x(top) + 20, top - 8);
	gfx_cubic(g, stem_x(top) + 20, top, stem_x(top) + 9, top, stem_x(top) + 10, top - 7);
	gfx_pen(g, 1, 1.4f, 0.5f, CHARTER_INK);
}

static void draw_tendril(Gfx* g, float x, float y, float side)
{
	gfx_move(g, x, y);
	gfx_cubic(g, x - side * 8, y - 3, x - side * 13, y - 9, x - side * 9, y - 11);
	gfx_quad(g, x - side * 5, y - 11, x - side * 7, y - 7);
	gfx_pen(g, 1.1f, 0.9f, 0.5f, color_alpha(CHARTER_INK, 0.85f));
}

static void draw_flower(Gfx* g, float x, float y, float r, u32 color)
{
	int i;

	for (i = 0; i < 5; i++) {
		float a = (float) i * 2 * PI / 5 - PI / 2;

		gfx_ellipse(g, x + r * 0.58f * (float) cos(a), y + r * 0.58f * (float) sin(a), r * 0.46f, r * 0.46f);
	}
	gfx_fill(g, CHARTER_INK);
	for (i = 0; i < 5; i++) {
		float a = (float) i * 2 * PI / 5 - PI / 2;

		gfx_ellipse(g, x + r * 0.58f * (float) cos(a), y + r * 0.58f * (float) sin(a), r * 0.36f, r * 0.36f);
		gfx_fill(g, color);
		gfx_ellipse(g, x + r * 0.76f * (float) cos(a), y + r * 0.76f * (float) sin(a), r * 0.12f, r * 0.12f);
		gfx_fill(g, color_mix(color, HEX(0xffffff), 0.6f));
	}
	gfx_ellipse(g, x, y, r * 0.3f, r * 0.3f);
	gfx_fill(g, CHARTER_INK);
	gfx_ellipse(g, x, y, r * 0.2f, r * 0.2f);
	gfx_fill(g, HEX(0xe9b93c));
}

/* A leaf with its tip up, about 2 r tall. Three kinds on one plant: lobed like ivy, cut in five and plain. */
static void leaf_path(Gfx* g, float r, int kind)
{
	gfx_move(g, 0, r * 0.72f);
	switch (kind) {
	case 0:
		gfx_cubic(g, -r * 0.3f, r * 0.98f, -r * 0.98f, r * 0.9f, -r * 0.98f, r * 0.3f);
		gfx_quad(g, -r * 0.94f, r * 0.02f, -r * 0.6f, 0);
		gfx_cubic(g, -r * 0.86f, -r * 0.34f, -r * 0.52f, -r * 0.66f, 0, -r * 1.2f);
		gfx_cubic(g, r * 0.52f, -r * 0.66f, r * 0.86f, -r * 0.34f, r * 0.6f, 0);
		gfx_quad(g, r * 0.94f, r * 0.02f, r * 0.98f, r * 0.3f);
		gfx_cubic(g, r * 0.98f, r * 0.9f, r * 0.3f, r * 0.98f, 0, r * 0.72f);
		break;
	case 1:
		gfx_quad(g, -r * 0.46f, r * 1.04f, -r * 0.86f, r * 0.66f);
		gfx_quad(g, -r * 0.6f, r * 0.42f, -r * 0.5f, r * 0.34f);
		gfx_quad(g, -r * 0.9f, r * 0.3f, -r * 1.12f, -r * 0.16f);
		gfx_quad(g, -r * 0.7f, -r * 0.2f, -r * 0.42f, -r * 0.16f);
		gfx_quad(g, -r * 0.44f, -r * 0.74f, 0, -r * 1.24f);
		gfx_quad(g, r * 0.44f, -r * 0.74f, r * 0.42f, -r * 0.16f);
		gfx_quad(g, r * 0.7f, -r * 0.2f, r * 1.12f, -r * 0.16f);
		gfx_quad(g, r * 0.9f, r * 0.3f, r * 0.5f, r * 0.34f);
		gfx_quad(g, r * 0.6f, r * 0.42f, r * 0.86f, r * 0.66f);
		gfx_quad(g, r * 0.46f, r * 1.04f, 0, r * 0.72f);
		break;
	default:
		gfx_cubic(g, -r * 0.72f, r * 0.78f, -r * 1.02f, r * 0.06f, -r * 0.6f, -r * 0.4f);
		gfx_quad(g, -r * 0.24f, -r * 0.74f, r * 0.1f, -r * 1.26f);
		gfx_quad(g, r * 0.34f, -r * 0.7f, r * 0.68f, -r * 0.32f);
		gfx_cubic(g, r * 1.02f, r * 0.12f, r * 0.72f, r * 0.8f, 0, r * 0.72f);
		break;
	}
}

/* `t` turns the leaf to gold. */
static void draw_leaf(Gfx* g, float r, int kind, float t)
{
	u32 fill = color_mix(color_alpha(HEX(0xd9c79c), 0.35f), GOLD, smooth(t));

	leaf_path(g, r, kind);
	gfx_line(g, 0, r * 0.72f);
	if (t > 0.01f) {
		gfx_fill_linear(
			g,
			-r,
			-r,
			color_mix(fill, HEX(0xfff2b0), 0.55f * t),
			r,
			r,
			color_mix(fill, HEX(0x8a5a10), 0.3f * t)
		);
	}
	else {
		gfx_fill(g, fill);
	}
	leaf_path(g, r, kind);
	gfx_line(g, 0, r * 0.72f);
	gfx_stroke(g, 1, CHARTER_INK);
	gfx_move(g, 0, r * 0.72f);
	gfx_line(g, 0, -r * 0.7f);
	gfx_pen(g, 0.9f, 0.6f, 0.3f, color_alpha(CHARTER_INK, 0.75f));
	gfx_move(g, 0, r * 0.35f);
	gfx_line(g, -r * 0.55f, r * 0.24f);
	gfx_pen(g, 0.7f, 0.5f, 0.3f, color_alpha(CHARTER_INK, 0.6f));
	gfx_move(g, 0, r * 0.35f);
	gfx_line(g, r * 0.55f, r * 0.24f);
	gfx_pen(g, 0.7f, 0.5f, 0.3f, color_alpha(CHARTER_INK, 0.6f));
}

void charter_vine(Gfx* g, const float* grown, int leaves)
{
	int i;

	draw_stem(g);
	for (i = 0; i < leaves; i++) {
		Matrix keep = g->m;
		float side = i & 1 ? 1.0f : -1.0f;
		float gap = leaf_gap(leaves);
		float base = leaf_base(i, leaves);
		float x = stem_x(base);
		float tendril = base - gap * 0.4f;
		Point tip = charter_leaf(i, leaves);
		float t = clampf(grown[i], 0, 1);
		float r = (7.6f + 0.9f * smooth(t) + 1.6f * (float) sin(t * PI)) * (0.84f + 0.045f * (float) (i * 5 % 8));

		gfx_move(g, x, base);
		gfx_quad(g, x + side * 3, base - 9, tip.x - side * 2, tip.y + 5);
		gfx_pen(g, 1.8f, 1.2f, 0.9f, CHARTER_INK);
		draw_tendril(g, x, tendril, side);
		if (i % 5 == 2) {
			draw_flower(g, x - side * 14, tendril - 15, 6, i % 2 ? RUBRIC : LAPIS);
		}
		gfx_translate(g, tip.x, tip.y);
		gfx_rotate(g, side * (0.72f + 0.12f * (float) (i % 3)));
		draw_leaf(g, r, i * 7 % 5 % 3, t);
		g->m = keep;
	}
}
