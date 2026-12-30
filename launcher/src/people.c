#include "people.h"

#include "light.h"
#include "town_map.h"

#include <math.h>

/* Someone in the middle of a step, in the present light. */
typedef struct {
	const Look* look;
	float step;
	float swing; /* of the legs, -1 to 1 */
	float bob;
	u32 coat, dark, shaded;
	u32 skin;
	u32 wood;
} Figure;

static void halberd(Gfx* g, const Figure* f)
{
	beam(g, 3.4f, 1, 3.4f, -25, 0.9f, f->wood);
	gfx_move(g, 3.4f, -29);
	gfx_line(g, 4.3f, -25);
	gfx_line(g, 7.4f, -25.4f);
	gfx_quad(g, 6, -23, 7, -20.6f);
	gfx_line(g, 3.4f, -21.4f);
	gfx_line(g, 0.8f, -22.6f);
	gfx_line(g, 2.6f, -25);
	gfx_fill(g, lit(HEX(0xc3cbd1), 0, 0));
}

static void legs(Gfx* g, const Figure* f)
{
	u32 hose = lit(f->look->hose, 0, 0.05f);

	if (!f->look->robe) {
		gfx_move(g, 0.3f, -7.6f);
		gfx_quad(g, -f->swing * 2 + 0.9f, -4, -f->swing * 3.4f, f->bob);
		gfx_pen(g, 2.1f, 1.7f, 1.4f, color_mix(hose, ink(0), 0.3f));
		gfx_move(g, 0, -7.6f);
		gfx_quad(g, f->swing * 2 + 0.9f, -4, f->swing * 3.4f, f->bob);
		gfx_pen(g, 2.1f, 1.7f, 1.4f, hose);
	}
	else {
		gfx_ellipse(g, f->swing * 2, f->bob - 0.4f, 1.5f, 0.8f);
		gfx_ellipse(g, -f->swing * 2, f->bob - 0.4f, 1.5f, 0.8f);
		gfx_fill(g, lit(HEX(0x4a3326), 0, 0));
	}
}

static void coat(Gfx* g, const Figure* f)
{
	float hem = f->look->robe ? -0.8f : -5.6f;
	float wide = f->look->robe ? 3.7f : 2.9f;

	gfx_move(g, -1.9f, -13.4f);
	gfx_quad(g, -2.6f, -9, -wide - f->swing * 0.3f, hem - 0.5f);
	/* Cloth hangs in folds, so no hem is a straight line. */
	gfx_quad(g, -wide * 0.7f, hem + 0.9f, -wide * 0.34f, hem - 0.1f);
	gfx_quad(g, 0, hem + 1.1f + f->swing * 0.3f, wide * 0.4f, hem + 0.1f);
	gfx_quad(g, wide * 0.8f, hem + 0.8f, wide - f->swing * 0.3f, hem - 0.2f);
	gfx_quad(g, 2.4f, -9, 2.1f, -13.2f);
	gfx_quad(g, 0, -14.8f, -1.9f, -13.4f);
	gfx_fill_linear(g, -2.6f, 0, f->dark, 2.4f, 0, f->coat);
	gfx_move(g, -wide * 0.34f, hem - 0.4f);
	gfx_quad(g, -0.9f, hem * 0.5f - 5, -0.7f, -8.6f);
	gfx_pen(g, 0.9f, 0.6f, 0.2f, color_alpha(f->shaded, 0.7f));
	gfx_move(g, wide * 0.4f, hem - 0.2f);
	gfx_quad(g, 0.9f, hem * 0.5f - 5, 0.8f, -8.6f);
	gfx_pen(g, 0.8f, 0.5f, 0.2f, color_alpha(f->shaded, 0.55f));
	/* Light falls on the shoulders. */
	gfx_move(g, -1.7f, -13.2f);
	gfx_quad(g, 0, -14.7f, 2, -13.2f);
	gfx_quad(g, 1.4f, -11.6f, 0.2f, -11.7f);
	gfx_quad(g, -1.2f, -11.8f, -1.7f, -13.2f);
	gfx_fill(g, color_mix(f->coat, lit(HEX(0xfff0d2), 0, 0), 0.24f));
	gfx_rect(g, -2.3f, -9.4f, 4.6f, 0.9f);
	gfx_fill(g, lit(HEX(0x4a3020), 0, 0));
}

static void item(Gfx* g, const Figure* f)
{
	switch (f->look->item) {
	case ITEM_SACK:
		gfx_ellipse(g, -2.6f, -14.6f, 4.2f, 3.1f);
		gfx_fill_linear(g, 0, -18, lit(HEX(0xd8bd8a), 0, 0), 0, -11, lit(HEX(0xd8bd8a), 0, 0.3f));
		break;
	case ITEM_BASKET:
		gfx_move(g, 2.2f, -7.6f);
		gfx_quad(g, 4.4f, -12.4f, 6.4f, -7.6f);
		gfx_stroke(g, 0.7f, f->wood);
		gfx_move(g, 1.8f, -7.8f);
		gfx_line(g, 2.6f, -4.6f);
		gfx_line(g, 6.2f, -4.6f);
		gfx_line(g, 7, -7.8f);
		gfx_fill(g, lit(HEX(0xb98a4e), 0, 0));
		gfx_ellipse(g, 3.6f, -8, 1.2f, 1);
		gfx_ellipse(g, 5.4f, -8.1f, 1.2f, 1);
		gfx_fill(g, lit(HEX(0xc8402e), 0, 0));
		break;
	case ITEM_LANTERN:
		beam(g, 1, -11, 5, -10.4f, 1.3f, f->dark);
		gfx_rect(g, 4, -10, 2.6f, 3.8f);
		gfx_fill(g, HEX(0xffd98a));
		gfx_rect(g, 3.7f, -10.6f, 3.2f, 0.9f);
		gfx_rect(g, 3.7f, -6.4f, 3.2f, 0.9f);
		gfx_fill(g, ink(0));
		break;
	case ITEM_STAFF:
		beam(g, 3.6f + f->swing, 0.6f, 3 + f->swing * 0.4f, -15.6f, 0.9f, f->wood);
		break;
	case ITEM_HOOP:
		gfx_ellipse(g, 7.6f, -3.6f + f->bob, 3.8f, 3.8f);
		gfx_hole(g, 7.6f, -3.6f + f->bob, 3, 3);
		gfx_fill(g, f->wood);
		beam(g, 1.6f, -10, 5.4f, -6.4f, 0.7f, f->wood);
		break;
	case ITEM_BARREL: {
		float a;
		int i;

		gfx_ellipse(g, 9.4f, -4.4f + f->bob, 5, 5);
		gfx_fill(g, lit(HEX(0x8f6236), 0, 0));
		for (i = 0; i < 3; i++) {
			a = f->step * 0.7f + (float) i * PI / 3;
			beam(
				g,
				9.4f + 4.2f * (float) cos(a),
				-4.4f + f->bob + 4.2f * (float) sin(a),
				9.4f - 4.2f * (float) cos(a),
				-4.4f + f->bob - 4.2f * (float) sin(a),
				0.6f,
				lit(HEX(0x5a3b22), 0, 0)
			);
		}
		beam(g, 0.8f, -11.6f, 5, -7.6f, 1.4f, f->dark);
		break;
	}
	case ITEM_PURSE:
		gfx_ellipse(g, 1.8f, -7.4f, 1.3f, 1.6f);
		gfx_fill(g, lit(HEX(0xd9a83a), 0, 0));
		break;
	default:
		break;
	}
}

static void arm(Gfx* g, const Figure* f)
{
	gfx_move(g, 0.2f, -12.8f);
	gfx_quad(g, -f->swing * 1.2f + 0.8f, -10, f->look->item == ITEM_NONE ? -f->swing * 2.8f : 2.8f, -8);
	gfx_pen(g, 1.9f, 1.6f, 1.1f, f->shaded);
	gfx_ellipse(g, f->look->item == ITEM_NONE ? -f->swing * 2.8f : 2.9f, -7.8f, 0.75f, 0.75f);
	gfx_fill(g, f->skin);
}

static void head(Gfx* g, const Figure* f)
{
	gfx_rect(g, -0.5f, -14.4f, 1.6f, 1.3f);
	gfx_fill(g, color_mix(f->skin, ink(0), 0.3f));
	gfx_ellipse(g, 0.4f, -15.9f, 1.9f, 2.2f);
	gfx_ellipse(g, 2.2f, -15.7f, 0.5f, 0.5f);
	gfx_fill_linear(g, -1.4f, 0, color_mix(f->skin, ink(0), 0.28f), 1.4f, 0, f->skin);
}

static void hat(Gfx* g, const Figure* f)
{
	switch (f->look->hat) {
	case HAT_CAP:
		gfx_move(g, -2, -16.4f);
		gfx_quad(g, -1.6f, -20, 1.6f, -19.2f);
		gfx_quad(g, 3.4f, -18, 3.2f, -16.8f);
		gfx_fill(g, lit(HEX(0x8c2f28), 0, 0));
		break;
	case HAT_BRIM:
		gfx_ellipse(g, 0.4f, -17.4f, 4, 0.9f);
		gfx_move(g, -1.6f, -17.4f);
		gfx_quad(g, 0.4f, -22, 2.4f, -17.4f);
		gfx_fill(g, lit(HEX(0x6b5135), 0, 0));
		break;
	case HAT_HELMET:
		gfx_ellipse(g, 0.4f, -17.2f, 3.2f, 0.9f);
		gfx_move(g, -1.9f, -17.2f);
		gfx_quad(g, 0.4f, -21.6f, 2.7f, -17.2f);
		gfx_fill(g, lit(HEX(0xb9c2c9), 0, 0));
		break;
	case HAT_HOOD:
		gfx_move(g, -2.4f, -13);
		gfx_quad(g, -3, -19.6f, 0.6f, -19.4f);
		gfx_quad(g, 1.6f, -18.6f, 0.4f, -17.4f);
		gfx_quad(g, -0.6f, -15, 0.2f, -13);
		gfx_fill(g, f->dark);
		break;
	case HAT_COIF:
		gfx_move(g, -2.2f, -13.6f);
		gfx_quad(g, -2.8f, -19.4f, 0.8f, -19);
		gfx_quad(g, 2.4f, -18.6f, 2.2f, -17);
		gfx_quad(g, 0, -17, -0.2f, -13.8f);
		gfx_fill(g, lit(HEX(0xf6f0e2), 0, 0));
		break;
	case HAT_TONSURE:
		gfx_move(g, -1.8f, -15.4f);
		gfx_quad(g, -2.2f, -17.8f, -0.8f, -17.8f);
		gfx_line(g, 1.6f, -17.8f);
		gfx_quad(g, 0, -16.6f, -0.6f, -15);
		gfx_fill(g, lit(HEX(0x5c3b22), 0, 0));
		break;
	case HAT_FUR:
		gfx_ellipse(g, 0.3f, -18, 2.9f, 1.5f);
		gfx_fill(g, lit(HEX(0x4a2f24), 0, 0));
		gfx_ellipse(g, 0.3f, -19, 1.9f, 1.3f);
		gfx_fill(g, lit(HEX(0x7a2742), 0, 0));
		break;
	default:
		gfx_ellipse(g, 0, -17, 2.1f, 1.5f);
		gfx_fill(g, lit(HEX(0x6d4526), 0, 0));
		break;
	}
}

void person(Gfx* g, float x, float y, float dir, float step, const Look* look, ArmsPaint* paint)
{
	Matrix keep = g->m;
	float s = (float) look->size / 100;
	Figure f;

	f.look = look;
	f.step = step;
	f.swing = (float) sin(step);
	f.bob = (float) fabs(cos(step)) * 0.7f;
	f.coat = lit(look->coat, 0, 0);
	f.dark = lit(look->coat, 0, 0.26f);
	f.shaded = color_mix(f.coat, ink(0), 0.42f);
	f.skin = lit(HEX(0xe5b890), 0, 0);
	f.wood = lit(HEX(0x7d5836), 0, 0);
	/* The shadow is darkest under the feet. */
	gfx_ellipse(g, x + 1.4f, y + 0.4f, 6 * s, 1.3f);
	gfx_fill(g, color_alpha(ink(0), 0.2f));
	gfx_ellipse(g, x + 0.3f, y + 0.3f, 2.9f * s, 0.8f);
	gfx_fill(g, color_alpha(ink(0), 0.42f));
	gfx_translate(g, x, y - f.bob * s);
	gfx_scale(g, dir * s, s);
	if (look->item == ITEM_HALBERD) {
		halberd(g, &f);
	}
	legs(g, &f);
	coat(g, &f);
	item(g, &f);
	if (look->item != ITEM_LANTERN && look->item != ITEM_BARREL) {
		arm(g, &f);
	}
	if (look->item == ITEM_HALBERD) {
		arms_draw(g, paint, -5.4f, -13, 5.2f, cloth_light(), 0);
	}
	head(g, &f);
	hat(g, &f);
	g->m = keep;
}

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

/* A horse steps in front of a two-wheeled cart. The hooves stand at y, the nose points along dir. */
static void cart(Gfx* g, float x, float y, float dir, float way)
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

enum {
	DAY = 1,
	NIGHT = 2
};

void people_draw(Gfx* g, ArmsPaint* paint)
{
	static const struct {
		Look look;
		float speed;
		float from;
		float y;
		int when;
	} walkers[] = {
		{{HEX(0x7a2742), HEX(0x3c2a30), HAT_FUR, 1, ITEM_PURSE, 104}, 7, 80, 556.6f, DAY},
		{{HEX(0x9b7a4c), HEX(0x5d4632), HAT_CAP, 0, ITEM_SACK, 100}, -13, 420, 558.2f, DAY},
		{{HEX(0x3f6a8f), HEX(0x3f6a8f), HAT_COIF, 1, ITEM_BASKET, 96}, 9, 300, 559.4f, DAY},
		{{HEX(0x5f4632), HEX(0x5f4632), HAT_TONSURE, 1, ITEM_STAFF, 98}, -6, 180, 557.0f, DAY},
		{{HEX(0xc7862e), HEX(0x4b5b3c), HAT_NONE, 0, ITEM_HOOP, 70}, 22, 500, 559.8f, DAY},
		{{HEX(0x587a45), HEX(0x7d5a3a), HAT_BRIM, 0, ITEM_BARREL, 100}, 11, 40, 559.8f, DAY},
		{{HEX(0xa8443a), HEX(0xa8443a), HAT_COIF, 1, ITEM_NONE, 92}, -8, 560, 557.8f, DAY},
		{{HEX(0x47505c), HEX(0x36302c), HAT_HELMET, 0, ITEM_HALBERD, 104}, 8, 250, 556.6f, DAY | NIGHT},
		{{HEX(0x2f3a4a), HEX(0x2f3a4a), HAT_BRIM, 1, ITEM_LANTERN, 104}, -7, 470, 559.0f, NIGHT}
	};
	int now = town.now.night > 0.55f ? NIGHT : DAY;
	int above_cart = g->clip.y1 <= 530 * town.zoom;
	int i;

	/* The walkers and cart share the same vertical range. */
	if (526 * town.zoom >= g->clip.y1 || 570 * town.zoom <= g->clip.y0) {
		return;
	}
	for (i = 0; i < (int) (sizeof(walkers) / sizeof(walkers[0])); i++) {
		float way = walkers[i].from + (float) fabs(walkers[i].speed) * town.seconds;
		float x = wrap(walkers[i].speed > 0 ? way : -way, 0, 640) + 590;

		if (!(walkers[i].when & now) || (town.rain > 0.5f && i % 2 == 0 && now == DAY)) {
			continue;
		}
		if (!seen(g, x - 16, 526, 32, 44)) {
			continue;
		}
		if (walkers[i].look.item == ITEM_LANTERN) {
			light_glow(g, x - 5.4f, walkers[i].y - 8, 30, HEX(0xffb04a), 0.5f + 0.06f * (float) sin(town.seconds * 9));
		}
		/* Only the lantern glow and the tip of the halberd reach above the horse. */
		if (above_cart && walkers[i].look.item != ITEM_HALBERD) {
			continue;
		}
		person(g, x, walkers[i].y, walkers[i].speed > 0 ? 1.0f : -1.0f, way * 0.42f, &walkers[i].look, paint);
	}
	if (now == DAY && !above_cart) {
		float way = 13 * town.seconds + 190;
		float x = wrap(-way, 0, 1040) + 560;

		if (seen(g, x - 50, 526, 100, 44)) {
			cart(g, x, 560.4f, -1, way);
		}
	}
}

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
