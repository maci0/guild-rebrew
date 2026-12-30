#include "light.h"
#include "people.h"

#include <math.h>

static void horse(Gfx* g, float step, float bob)
{
	u32 coat = lit(HEX(0x8a5631), 0, 0);
	u32 dark = lit(HEX(0x5a3620), 0, 0);
	u32 mane = lit(HEX(0x33221a), 0, 0);
	int i;

	/* Legs on the far side are darker. */
	for (i = 0; i < 4; i++) {
		float hip = i & 1 ? 32.0f : 17.0f;
		float a = (float) sin(step + (float) i * 1.7f) * 3.6f;
		float lift = (float) cos(step + (float) i * 1.7f);

		gfx_move(g, hip, -10 + bob);
		gfx_quad(g, hip + a * 0.3f + 0.8f, -5.4f, hip + a, lift > 0 ? -lift * 1.4f : 0);
		gfx_pen(g, 3, 1.9f, 1.6f, i < 2 ? dark : coat);
	}
	gfx_move(g, 13.6f, -13.6f + bob);
	gfx_cubic(g, 14, -18.6f + bob, 20, -17.4f + bob, 25, -17.2f + bob);
	gfx_cubic(g, 31, -17.8f + bob, 34, -19 + bob, 36.6f, -14.6f + bob);
	gfx_cubic(g, 37, -9.6f + bob, 30, -8.6f + bob, 25, -8.4f + bob);
	gfx_cubic(g, 18, -8.2f + bob, 14, -8.6f + bob, 13.6f, -13.6f + bob);
	gfx_fill_linear(g, 0, -18, coat, 0, -8, dark);
	/* Neck and head nod with the steps. */
	gfx_move(g, 30, -16.4f + bob);
	gfx_quad(g, 35, -21, 37.6f, -25.6f + bob * 1.6f);
	gfx_line(g, 39, -27.4f + bob * 1.6f);
	gfx_line(g, 40, -25.4f + bob * 1.6f);
	gfx_quad(g, 44, -23, 45.4f, -20.4f + bob * 1.6f);
	gfx_quad(g, 45, -18.6f, 43, -19 + bob * 1.6f);
	gfx_quad(g, 40, -20.6f, 39, -19.4f + bob);
	gfx_quad(g, 38, -14.6f, 36, -12 + bob);
	gfx_fill(g, coat);
	gfx_move(g, 29.4f, -17 + bob);
	gfx_quad(g, 33, -21.6f, 37.4f, -26 + bob * 1.6f);
	gfx_quad(g, 36.6f, -20, 32.6f, -15.6f + bob);
	gfx_fill(g, mane);
	gfx_move(g, 13.8f, -15 + bob);
	gfx_quad(g, 9.6f, -14, 10.4f + bob, -5.6f);
	gfx_pen(g, 1.6f, 2.8f, 0.8f, mane);
	gfx_ellipse(g, 41, -22.8f + bob * 1.6f, 0.6f, 0.6f);
	gfx_fill(g, INK);
	/* The harness. */
	beam(g, 31, -17.4f + bob, 32.6f, -9.4f + bob, 1.4f, lit(HEX(0xa3352b), 0, 0));
}

static void load(Gfx* g, u32 wood)
{
	gfx_ellipse(g, -26, -18.4f, 5.4f, 4.4f);
	gfx_ellipse(g, -17, -18.8f, 5.6f, 4.6f);
	gfx_fill_linear(g, 0, -23, lit(HEX(0xdcc190), 0, 0), 0, -14, lit(HEX(0xdcc190), 0, 0.34f));
	gfx_ellipse(g, -21, -22.6f, 5, 3.8f);
	gfx_fill_linear(g, 0, -26, lit(HEX(0xcdae78), 0, 0), 0, -19, lit(HEX(0xcdae78), 0, 0.3f));
	barrel(g, -34, -13, 9);
	gfx_move(g, -41, -15);
	gfx_line(g, -7, -15);
	gfx_line(g, -8, -8.6f);
	gfx_line(g, -39, -8.6f);
	gfx_fill_linear(g, 0, -15, wood, 0, -8, lit(HEX(0x9a7146), 0, 0.4f));
	beam(g, -40, -11.8f, -8, -11.8f, 0.7f, color_alpha(ink(0), 0.5f));
}

/* It turns as far as the cart goes. */
static void wheel(Gfx* g, float way)
{
	int i;

	gfx_ellipse(g, -23, -7.6f, 7.8f, 7.8f);
	gfx_hole(g, -23, -7.6f, 6.4f, 6.4f);
	gfx_fill(g, lit(HEX(0x5b3e28), 0, 0));
	for (i = 0; i < 4; i++) {
		float a = way / 7.8f + (float) i * PI / 4;

		beam(
			g,
			-23 + 6.6f * (float) cos(a),
			-7.6f + 6.6f * (float) sin(a),
			-23 - 6.6f * (float) cos(a),
			-7.6f - 6.6f * (float) sin(a),
			0.9f,
			lit(HEX(0x6d4b30), 0, 0)
		);
	}
	gfx_ellipse(g, -23, -7.6f, 1.6f, 1.6f);
	gfx_fill(g, lit(HEX(0x3a271a), 0, 0));
}

void cart(Gfx* g, float x, float y, float dir, float way)
{
	static const Look driver = {HEX(0x4d6e46), HEX(0x6a4a34), HAT_BRIM, 0, ITEM_NONE, 88};
	Matrix keep = g->m;
	float step = way * 0.3f;
	float bob = (float) sin(step * 2) * 0.5f;
	u32 wood = lit(HEX(0x9a7146), 0, 0);

	gfx_ellipse(g, x, y + 0.4f, 40, 1.3f);
	gfx_fill(g, color_alpha(ink(0), 0.28f));
	gfx_translate(g, x, y);
	gfx_scale(g, dir, 1);
	horse(g, step, bob);
	beam(g, 33, -12 + bob, -12, -11, 1.4f, wood); /* the shafts */
	load(g, wood);
	person(g, -8, -10, 1, 1.3f, &driver, 0);
	beam(g, -5, -19, 12, -17 + bob, 0.5f, ink(0)); /* the reins */
	wheel(g, way);
	g->m = keep;
}
