#include "life.h"

#include "effects.h"

#include <math.h>
#include <string.h>

static Image ship_picture;

/* A moving thing stands on a layer of the town and shifts with it. */
static void on_layer(Gfx* g, int layer)
{
	gfx_translate(g, sc.off[layer], 0);
}

static float wrap(float v, float low, float high)
{
	float t = (float) fmod(v - low, high - low);

	return low + (t < 0 ? t + high - low : t);
}

static void smoke(Gfx* g, int layer, float seconds)
{
	u32 c = color_mix(color_mix(HEX(0xd9d4cf), sc.now.haze, 0.35f), HEX(0x2a3354), sc.now.night * 0.4f);
	int i;
	int k;

	for (i = 0; i < sc.smokes; i++) {
		if (sc.smoke_layer[i] != layer || sc.smoke[i].x < 600) {
			continue;
		}
		for (k = 0; k < 6; k++) {
			float t = (float) fmod(seconds * 0.11f + (float) k / 6 + (float) i * 0.37f, 1);
			float x = sc.smoke[i].x + t * t * 26 + 3 * (float) sin(t * 9 + (float) i);
			float y = sc.smoke[i].y - t * 52;
			float r = 2.5f + t * 9;

			gfx_ellipse(g, x, y, r, r);
			gfx_fill_radial(g, x, y, r, color_alpha(c, 0.42f * (1 - t) * (t < 0.1f ? t * 10 : 1)), color_alpha(c, 0));
		}
	}
}

static void clock_hands(Gfx* g)
{
	float m = (float) sc.clock_minute * PI / 30 - PI / 2;
	float h = ((float) sc.clock_hour + (float) sc.clock_minute / 60) * PI / 6 - PI / 2;

	beam(g, sc.clock.x, sc.clock.y, sc.clock.x + 7 * (float) cos(m), sc.clock.y + 7 * (float) sin(m), 1, INK);
	beam(g, sc.clock.x, sc.clock.y, sc.clock.x + 4.6f * (float) cos(h), sc.clock.y + 4.6f * (float) sin(h), 1.5f, INK);
}

/* ---- People ---- */

enum {
	HAT_NONE,
	HAT_CAP,
	HAT_BRIM,
	HAT_HELMET,
	HAT_HOOD,
	HAT_COIF,
	HAT_TONSURE,
	HAT_FUR
};
enum {
	ITEM_NONE,
	ITEM_SACK,
	ITEM_BASKET,
	ITEM_HALBERD,
	ITEM_LANTERN,
	ITEM_STAFF,
	ITEM_HOOP,
	ITEM_BARREL,
	ITEM_PURSE
};

typedef struct {
	u32 coat;
	u32 hose;
	unsigned char hat;
	unsigned char robe;
	unsigned char item;
	unsigned char size; /* percent */
} Look;

static void person(Gfx* g, float x, float y, float dir, float step, const Look* look, const Arms* arms)
{
	Matrix keep = g->m;
	float s = (float) look->size / 100;
	float swing = (float) sin(step);
	float bob = (float) fabs(cos(step)) * 0.7f;
	u32 coat = lit(look->coat, 0, 0);
	u32 dark = lit(look->coat, 0, 0.26f);
	u32 hose = lit(look->hose, 0, 0.05f);
	u32 skin = lit(HEX(0xe5b890), 0, 0);
	u32 wood = lit(HEX(0x7d5836), 0, 0);

	gfx_ellipse(g, x + 0.6f, y + 0.3f, 4.6f * s, 0.9f);
	gfx_fill(g, color_alpha(ink(0), 0.28f));
	gfx_translate(g, x, y - bob * s);
	gfx_scale(g, dir * s, s);
	if (look->item == ITEM_HALBERD) {
		beam(g, 3.4f, 1, 3.4f, -25, 0.9f, wood);
		gfx_move(g, 3.4f, -29);
		gfx_line(g, 4.3f, -25);
		gfx_line(g, 7.4f, -25.4f);
		gfx_quad(g, 6, -23, 7, -20.6f);
		gfx_line(g, 3.4f, -21.4f);
		gfx_line(g, 0.8f, -22.6f);
		gfx_line(g, 2.6f, -25);
		gfx_fill(g, lit(HEX(0xc3cbd1), 0, 0));
	}
	/* Legs, then the coat over them. */
	if (!look->robe) {
		gfx_move(g, 0.3f, -7.6f);
		gfx_quad(g, -swing * 2 + 0.9f, -4, -swing * 3.4f, bob);
		gfx_pen(g, 2.1f, 1.7f, 1.4f, color_mix(hose, ink(0), 0.3f));
		gfx_move(g, 0, -7.6f);
		gfx_quad(g, swing * 2 + 0.9f, -4, swing * 3.4f, bob);
		gfx_pen(g, 2.1f, 1.7f, 1.4f, hose);
	}
	else {
		gfx_ellipse(g, swing * 2, bob - 0.4f, 1.5f, 0.8f);
		gfx_ellipse(g, -swing * 2, bob - 0.4f, 1.5f, 0.8f);
		gfx_fill(g, lit(HEX(0x4a3326), 0, 0));
	}
	{
		float hem = look->robe ? -0.8f : -5.6f;
		float wide = look->robe ? 3.7f : 2.9f;

		gfx_move(g, -1.9f, -13.4f);
		gfx_quad(g, -2.6f, -9, -wide - swing * 0.3f, hem);
		gfx_quad(g, 0, hem + 0.8f, wide - swing * 0.3f, hem);
		gfx_quad(g, 2.4f, -9, 1.9f, -13.4f);
		gfx_quad(g, 0, -14.6f, -1.9f, -13.4f);
		gfx_fill_linear(g, -2.4f, 0, dark, 2.4f, 0, coat);
		gfx_rect(g, -2.3f, -9.4f, 4.6f, 0.9f);
		gfx_fill(g, lit(HEX(0x4a3020), 0, 0));
	}
	/* What they carry. */
	switch (look->item) {
	case ITEM_SACK:
		gfx_ellipse(g, -2.6f, -14.6f, 4.2f, 3.1f);
		gfx_fill_linear(g, 0, -18, lit(HEX(0xd8bd8a), 0, 0), 0, -11, lit(HEX(0xd8bd8a), 0, 0.3f));
		break;
	case ITEM_BASKET:
		gfx_move(g, 2.2f, -7.6f);
		gfx_quad(g, 4.4f, -12.4f, 6.4f, -7.6f);
		gfx_stroke(g, 0.7f, wood);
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
		beam(g, 1, -11, 5, -10.4f, 1.3f, dark);
		gfx_rect(g, 4, -10, 2.6f, 3.8f);
		gfx_fill(g, HEX(0xffd98a));
		gfx_rect(g, 3.7f, -10.6f, 3.2f, 0.9f);
		gfx_rect(g, 3.7f, -6.4f, 3.2f, 0.9f);
		gfx_fill(g, ink(0));
		break;
	case ITEM_STAFF:
		beam(g, 3.6f + swing, 0.6f, 3 + swing * 0.4f, -15.6f, 0.9f, wood);
		break;
	case ITEM_HOOP:
		gfx_ellipse(g, 7.6f, -3.6f + bob, 3.8f, 3.8f);
		gfx_hole(g, 7.6f, -3.6f + bob, 3, 3);
		gfx_fill(g, wood);
		beam(g, 1.6f, -10, 5.4f, -6.4f, 0.7f, wood);
		break;
	case ITEM_BARREL: {
		float a;
		int i;

		gfx_ellipse(g, 9.4f, -4.4f + bob, 5, 5);
		gfx_fill(g, lit(HEX(0x8f6236), 0, 0));
		for (i = 0; i < 3; i++) {
			a = step * 0.7f + (float) i * PI / 3;
			beam(
				g,
				9.4f + 4.2f * (float) cos(a),
				-4.4f + bob + 4.2f * (float) sin(a),
				9.4f - 4.2f * (float) cos(a),
				-4.4f + bob - 4.2f * (float) sin(a),
				0.6f,
				lit(HEX(0x5a3b22), 0, 0)
			);
		}
		beam(g, 0.8f, -11.6f, 5, -7.6f, 1.4f, dark);
		break;
	}
	case ITEM_PURSE:
		gfx_ellipse(g, 1.8f, -7.4f, 1.3f, 1.6f);
		gfx_fill(g, lit(HEX(0xd9a83a), 0, 0));
		break;
	default:
		break;
	}
	if (look->item != ITEM_LANTERN && look->item != ITEM_BARREL) {
		gfx_move(g, 0.2f, -12.8f);
		gfx_quad(g, -swing * 1.2f + 0.8f, -10, look->item == ITEM_NONE ? -swing * 2.8f : 2.8f, -8);
		gfx_pen(g, 1.6f, 1.4f, 1.1f, color_mix(coat, ink(0), 0.18f));
	}
	if (look->item == ITEM_HALBERD) {
		arms_draw(g, arms, -5.4f, -13, 5.2f);
	}
	/* Head and hat. */
	gfx_ellipse(g, 0.4f, -15.9f, 2, 2.3f);
	gfx_fill(g, skin);
	switch (look->hat) {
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
		gfx_fill(g, dark);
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
	g->m = keep;
}

/* A horse steps in front of a two-wheeled cart. The hooves stand at y, the nose points along dir. */
static void cart(Gfx* g, float x, float y, float dir, float way)
{
	Matrix keep = g->m;
	float step = way * 0.3f;
	float bob = (float) sin(step * 2) * 0.5f;
	u32 coat = lit(HEX(0x8a5631), 0, 0);
	u32 dark = lit(HEX(0x5a3620), 0, 0);
	u32 mane = lit(HEX(0x33221a), 0, 0);
	u32 wood = lit(HEX(0x9a7146), 0, 0);
	int i;

	gfx_ellipse(g, x, y + 0.4f, 40, 1.3f);
	gfx_fill(g, color_alpha(ink(0), 0.28f));
	gfx_translate(g, x, y);
	gfx_scale(g, dir, 1);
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
	/* Harness and shafts. */
	beam(g, 31, -17.4f + bob, 32.6f, -9.4f + bob, 1.4f, lit(HEX(0xa3352b), 0, 0));
	beam(g, 33, -12 + bob, -2, -11, 1.2f, wood);
	/* The load. */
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
	/* The driver. */
	{
		static const Look driver = {HEX(0x4d6e46), HEX(0x6a4a34), HAT_BRIM, 0, ITEM_NONE, 88};

		person(g, -8, -10, 1, 1.3f, &driver, 0);
	}
	beam(g, -5, -19, 12, -17 + bob, 0.5f, ink(0));
	/* The near wheel turns as far as the cart goes. */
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
	g->m = keep;
}

enum {
	DAY = 1,
	NIGHT = 2
};

static void people(Gfx* g, const Arms* arms, float seconds)
{
	static const struct {
		Look look;
		float speed;
		float from;
		float y;
		int when;
	} walkers[] = {
		{{HEX(0x7a2742), HEX(0x3c2a30), HAT_FUR, 1, ITEM_PURSE, 104}, 7, 80, 561, DAY},
		{{HEX(0x9b7a4c), HEX(0x5d4632), HAT_CAP, 0, ITEM_SACK, 100}, -13, 420, 563, DAY},
		{{HEX(0x3f6a8f), HEX(0x3f6a8f), HAT_COIF, 1, ITEM_BASKET, 96}, 9, 300, 564.5f, DAY},
		{{HEX(0x5f4632), HEX(0x5f4632), HAT_TONSURE, 1, ITEM_STAFF, 98}, -6, 180, 561.5f, DAY},
		{{HEX(0xc7862e), HEX(0x4b5b3c), HAT_NONE, 0, ITEM_HOOP, 70}, 22, 500, 565, DAY},
		{{HEX(0x587a45), HEX(0x7d5a3a), HAT_BRIM, 0, ITEM_BARREL, 100}, 11, 40, 565, DAY},
		{{HEX(0xa8443a), HEX(0xa8443a), HAT_COIF, 1, ITEM_NONE, 92}, -8, 560, 562.5f, DAY},
		{{HEX(0x47505c), HEX(0x36302c), HAT_HELMET, 0, ITEM_HALBERD, 104}, 8, 250, 561, DAY | NIGHT},
		{{HEX(0x2f3a4a), HEX(0x2f3a4a), HAT_BRIM, 1, ITEM_LANTERN, 104}, -7, 470, 564, NIGHT}
	};
	int now = sc.now.night > 0.55f ? NIGHT : DAY;
	int i;

	for (i = 0; i < (int) (sizeof(walkers) / sizeof(walkers[0])); i++) {
		float way = walkers[i].from + (float) fabs(walkers[i].speed) * seconds;
		float x = wrap(walkers[i].speed > 0 ? way : -way, 0, 640) + 590;

		if (!(walkers[i].when & now) || (sc.rain > 0.5f && i % 2 == 0 && now == DAY)) {
			continue;
		}
		if (!seen(g, x - 16, 526, 32, 44)) {
			continue;
		}
		if (walkers[i].look.item == ITEM_LANTERN) {
			fx_glow(g, x - 5.4f, walkers[i].y - 8, 30, HEX(0xffb04a), 0.5f + 0.06f * (float) sin(seconds * 9));
		}
		person(g, x, walkers[i].y, walkers[i].speed > 0 ? 1.0f : -1.0f, way * 0.42f, &walkers[i].look, arms);
	}
	if (now == DAY) {
		float way = 13 * seconds + 190;
		float x = wrap(-way, 0, 1040) + 560;

		if (seen(g, x - 50, 526, 100, 44)) {
			cart(g, x, 566, -1, way);
		}
	}
}

/* ---- The town ---- */

static void mill_sails(Gfx* g, float seconds)
{
	u32 wood = lit(HEX(0x4d3829), 0.34f, 0);
	u32 cloth = lit(HEX(0xf3ead6), 0.34f, 0);
	int i;
	int k;

	if (!seen(g, sc.mill.x - 32, sc.mill.y - 32, 64, 64)) {
		return;
	}
	for (i = 0; i < 4; i++) {
		Matrix keep = g->m;

		gfx_translate(g, sc.mill.x, sc.mill.y);
		gfx_rotate(g, seconds * 0.42f + (float) i * PI / 2);
		gfx_rect(g, 0.6f, -29, 5, 22);
		gfx_fill(g, color_alpha(cloth, 0.92f));
		gfx_rect(g, -0.6f, -30, 1.2f, 30);
		for (k = 0; k < 6; k++) {
			gfx_rect(g, 0, -29 + (float) k * 4.3f, 5.8f, 0.5f);
		}
		gfx_rect(g, 5.4f, -29, 0.6f, 22);
		gfx_fill(g, wood);
		g->m = keep;
	}
	gfx_ellipse(g, sc.mill.x, sc.mill.y, 2, 2);
	gfx_fill(g, wood);
}

static void bells(Gfx* g, float seconds)
{
	int i;

	for (i = 0; i < 2; i++) {
		float swing = sc.ring > 0 ? 0.62f * (float) sin(seconds * 5.2f + (float) i * 1.3f) * clampf(sc.ring, 0, 1) : 0;
		Matrix keep = g->m;

		if (!seen(g, sc.bell[i].x - 14, sc.bell[i].y - 10, 28, 40)) {
			continue;
		}
		gfx_translate(g, sc.bell[i].x, sc.bell[i].y);
		gfx_rotate(g, swing);
		gfx_move(g, -5.4f, 15);
		gfx_quad(g, -3.8f, 13, -3.4f, 8);
		gfx_quad(g, -3, 3.6f, 0, 3.6f);
		gfx_quad(g, 3, 3.6f, 3.4f, 8);
		gfx_quad(g, 3.8f, 13, 5.4f, 15);
		gfx_fill_linear(g, -5, 0, lit(HEX(0xe0b04c), 0.15f, 0), 5, 0, lit(HEX(0x7a5518), 0.15f, 0));
		gfx_ellipse(g, swing * -3, 16, 1.5f, 1.5f);
		gfx_fill(g, lit(HEX(0x4a3a26), 0.15f, 0));
		g->m = keep;
	}
}

static void laundry(Gfx* g, float seconds)
{
	static const u32 cloth[6] =
		{HEX(0xf4efe2), HEX(0xb8483a), HEX(0xf4efe2), HEX(0x5a84a6), HEX(0xe2c27a), HEX(0xf4efe2)};
	float x0 = 954;
	float x1 = 1000;
	float y = 502;
	int i;

	if (!seen(g, x0 - 4, y - 6, x1 - x0 + 8, 32)) {
		return;
	}
	beam(g, x0, y - 2, x0, y + 26, 1.4f, lit(TIMBER, 0.05f, 0));
	beam(g, x1, y - 2, x1, y + 26, 1.4f, lit(TIMBER, 0.05f, 0));
	gfx_move(g, x0, y);
	gfx_quad(g, (x0 + x1) / 2, y + 5, x1, y);
	gfx_stroke(g, 0.6f, ink(0.1f));
	if (sc.now.night > 0.7f || sc.rain > 0.3f) {
		return;
	}
	for (i = 0; i < 6; i++) {
		float x = x0 + 3 + (float) i * 7.2f;
		float t = (x - x0) / (x1 - x0);
		float top = y + 10 * t * (1 - t);
		float blow = 1.6f * (float) sin(seconds * 2.1f + (float) i * 0.8f) + 1.2f;
		float w = 5.6f;
		float h = i % 3 == 1 ? 11.0f : 8.0f;

		gfx_move(g, x, top);
		gfx_line(g, x + w, top);
		gfx_quad(g, x + w + blow * 0.4f, top + h * 0.5f, x + w + blow, top + h);
		gfx_quad(g, x + w / 2 + blow, top + h + 1.2f, x + blow, top + h - 0.4f);
		gfx_quad(g, x + blow * 0.4f, top + h * 0.5f, x, top);
		gfx_fill_linear(g, x, 0, lit(cloth[i], 0.05f, 0), x + w + blow, 0, lit(cloth[i], 0.05f, 0.18f));
	}
}

/* The long banner on the gate tower bears the arms. */
static void gate_banner(Gfx* g, const Arms* arms, float seconds)
{
	float x = 1063;
	float y = 468;
	float sway = 1.4f * (float) sin(seconds * 1.1f);
	u32 field = color_mul(tincture_color(arms->tincture[0]), color_mix(sc.now.light, HEX(0xffffff), 0.12f));
	u32 trim = color_mul(tincture_color(arms->charge_tincture), color_mix(sc.now.light, HEX(0xffffff), 0.12f));
	int i;

	if (!seen(g, x - 16, y - 6, 32, 60)) {
		return;
	}
	for (i = 0; i < 2; i++) {
		float w = i ? 7.4f : 9;
		float h = i ? 40.4f : 42;

		gfx_move(g, x - w, y);
		gfx_line(g, x + w, y);
		gfx_quad(g, x + w + sway * 0.3f, y + h / 2, x + w + sway, y + h - 6);
		gfx_line(g, x + sway, y + h);
		gfx_line(g, x - w + sway, y + h - 6);
		gfx_quad(g, x - w + sway * 0.3f, y + h / 2, x - w, y);
		gfx_fill_linear(g, x - 9, 0, i ? field : trim, x + 10, 0, color_mix(i ? field : trim, ink(0), 0.34f));
	}
	arms_draw(g, arms, x - 6 + sway * 0.4f, y + 10, 12);
	beam(g, x - 11, y, x + 11, y, 1.6f, lit(TIMBER, 0, 0));
}

/* ---- Doves ---- */

static float doves_out = -1;

void life_doves(void)
{
	doves_out = 0;
	sc.ring = 5;
}

static void doves(Gfx* g)
{
	u32 state = 5;
	int i;

	if (doves_out < 0 || doves_out > 9) {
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
		y = 300 - t * 25 + r * 0.45f * clampf(t, 0, 2) * (float) sin(a + turn * t);
		face = (float) sin(a + turn * t) * turn < 0 ? 1.0f : -1.0f;
		flap = (float) sin(t * 21 + a) * 4.6f * s;
		if (!seen(g, x - 8, y - 8, 16, 16)) {
			continue;
		}
		gfx_ellipse(g, x, y, 3.2f * s, 1.5f * s);
		gfx_ellipse(g, x + 3 * s * face, y - 1 * s, 1.3f * s, 1.2f * s);
		gfx_fill(g, lit(HEX(0xfbf8ee), 0, 0));
		gfx_move(g, x - 1.5f * s, y);
		gfx_line(g, x + 1.6f * s, y);
		gfx_quad(g, x - 1 * s * face, y - flap * 0.7f, x - 3.6f * s * face, y - flap);
		gfx_fill(g, lit(HEX(0xe3e4ea), 0, 0));
		gfx_move(g, x - 2.6f * s * face, y);
		gfx_line(g, x - 5.6f * s * face, y - 1);
		gfx_line(g, x - 5.4f * s * face, y + 1.2f);
		gfx_fill(g, lit(HEX(0xfbf8ee), 0, 0));
	}
}

static void birds(Gfx* g, float seconds)
{
	int i;

	if (sc.now.night > 0.6f || sc.rain > 0.4f) {
		return;
	}
	for (i = 0; i < 7; i++) {
		float t = (float) fmod(seconds * 0.017f + 0.55f, 1);
		float x = 600 + t * 680 + (float) (i % 4) * 17 - (float) i * 9;
		float y = 250 - t * 50 + (float) (i * 13 % 29) + 4 * (float) sin(seconds * 0.8f + (float) i);
		float flap = (float) sin(seconds * 6 + (float) i * 1.7f) * 2.4f;
		float s = 1 + (float) (i % 3) * 0.22f;

		gfx_move(g, x - 6 * s, y - flap);
		gfx_quad(g, x - 2.4f * s, y - 2.6f - flap * 0.3f, x, y);
		gfx_quad(g, x + 2.4f * s, y - 2.6f - flap * 0.3f, x + 6 * s, y - flap);
		gfx_pen(g, 0.5f, 1.5f, 0.5f, color_alpha(ink(0.25f), 0.85f));
	}
}

static void lamps(Gfx* g, int layer, float seconds)
{
	float power = sc.now.night > 0.3f ? sc.now.night : 0;
	int i;

	if (sc.dim > power) {
		power = sc.dim;
	}
	if (power < 0.05f) {
		return;
	}
	for (i = 0; i < sc.lamps; i++) {
		const Lamp* l = sc.lamp + i;
		float a = 0.5f + 0.5f * noise1(seconds * 1.6f + l->phase, i);
		float r = l->w * 2.3f;
		float cx = l->x + l->w / 2;
		float cy = l->y + l->h / 2;

		if (l->layer != layer || !seen(g, cx - r, cy - r, 2 * r, 2 * r)) {
			continue;
		}
		if (sc.now.night <= 0.3f) {
			gfx_rect(g, l->x, l->y, l->w, l->h);
			gfx_fill(g, color_alpha(HEX(0xffc060), power));
		}
		fx_glow(g, cx, cy, r, HEX(0xff9c30), 0.26f * a * power);
	}
}

static void lanterns(Gfx* g, float seconds)
{
	int i;
	float power = sc.now.night > sc.dim ? sc.now.night : sc.dim;

	if (power < 0.1f) {
		return;
	}
	for (i = 0; i < LANTERNS; i++) {
		float a = 0.8f + 0.2f * noise1(seconds * 3 + (float) i * 9, 50 + i);

		fx_glow(g, sc.lantern[i].x, sc.lantern[i].y, 34, HEX(0xffa040), 0.46f * a * power);
		fx_glow(g, sc.lantern[i].x, sc.lantern[i].y, 7, HEX(0xffe0a0), 0.6f * a * power);
	}
}

void life_hills(Gfx* g)
{
	Matrix keep = g->m;

	on_layer(g, LAYER_HILLS);
	mill_sails(g, sc.seconds);
	lamps(g, LAYER_HILLS, sc.seconds);
	g->m = keep;
}

void life_back(Gfx* g)
{
	Matrix keep = g->m;

	on_layer(g, LAYER_BACK);
	bells(g, sc.seconds);
	clock_hands(g);
	lamps(g, LAYER_BACK, sc.seconds);
	smoke(g, LAYER_BACK, sc.seconds);
	birds(g, sc.seconds);
	g->m = keep;
}

void life_front(Gfx* g, const Arms* arms)
{
	Matrix keep = g->m;

	on_layer(g, LAYER_FRONT);
	smoke(g, LAYER_FRONT, sc.seconds);
	laundry(g, sc.seconds);
	lamps(g, LAYER_FRONT, sc.seconds);
	gate_banner(g, arms, sc.seconds);
	arms_banner(g, arms, sc.flag.x, sc.flag.y, 33, 21, sc.seconds * 3.1f);
	lanterns(g, sc.seconds);
	people(g, arms, sc.seconds);
	doves(g);
	g->m = keep;
}

/* ---- The ship and the bank ---- */

/* A cog, the ship of the Hanse, at anchor. */
static void cog(Gfx* g, const Arms* arms, float x, float y, float seconds)
{
	Matrix keep = g->m;
	u32 hull = lit(HEX(0x8a5a36), 0, 0.05f);
	u32 dark = lit(HEX(0x4e3222), 0, 0.15f);
	u32 field = color_mul(tincture_color(arms->tincture[0]), color_mix(sc.now.light, HEX(0xffffff), 0.12f));
	int i;

	gfx_translate(g, x, y + (float) sin(seconds * 0.9f) * 1.1f);
	gfx_rotate(g, (float) sin(seconds * 0.7f + 1) * 0.013f);
	/* Mast, stays and the furled yard. */
	gfx_rect(g, -1.6f, -122, 3.2f, 104);
	gfx_fill_linear(g, -1.6f, 0, lit(HEX(0x8a6440), 0, 0), 1.6f, 0, lit(HEX(0x8a6440), 0, 0.45f));
	beam(g, 0, -116, -58, -24, 0.7f, color_alpha(ink(0), 0.8f));
	beam(g, 0, -116, 56, -30, 0.7f, color_alpha(ink(0), 0.8f));
	beam(g, 0, -108, -24, -14, 0.6f, color_alpha(ink(0), 0.6f));
	beam(g, 0, -108, 24, -14, 0.6f, color_alpha(ink(0), 0.6f));
	/* A pennant streams from the masthead. */
	{
		float t;

		gfx_move(g, 0, -126);
		for (t = 0; t <= 1; t += 0.125f) {
			gfx_line(g, t * 34, -126 + 2.6f * t * (float) sin(t * 7 - seconds * 5) + t * 1.5f);
		}
		for (t = 1; t >= 0; t -= 0.125f) {
			gfx_line(g, t * 34, -121 + 2.6f * t * (float) sin(t * 7 - seconds * 5) - t * 2);
		}
		gfx_fill_linear(
			g,
			0,
			0,
			field,
			34,
			0,
			color_mul(tincture_color(arms->charge_tincture), color_mix(sc.now.light, HEX(0xffffff), 0.12f))
		);
	}
	/* The sail with a stripe of the arms. */
	{
		float puff = 3 + 2 * (float) sin(seconds * 0.6f);
		u32 cloth = lit(HEX(0xf0e6cc), 0, 0);

		gfx_move(g, -33, -101);
		gfx_line(g, 33, -101);
		gfx_cubic(g, 36 + puff, -80, 36 + puff, -62, 30, -44);
		gfx_quad(g, 0, -36 + puff, -30, -44);
		gfx_cubic(g, -36 + puff, -62, -36 + puff, -80, -33, -101);
		gfx_fill_linear(g, -34, 0, cloth, 36, 0, color_mix(cloth, ink(0), 0.24f));
		for (i = 0; i < 3; i++) {
			float a = -24 + (float) i * 18.5f;

			gfx_move(g, a, -101);
			gfx_line(g, a + 10, -101);
			gfx_cubic(g, a + 10 + puff, -80, a + 10 + puff, -62, a + 9.4f, -40.5f + puff * 0.2f);
			gfx_line(g, a + 0.8f, -41 + puff * 0.2f);
			gfx_cubic(g, a + puff, -62, a + puff, -80, a, -101);
			gfx_fill(g, color_alpha(field, 0.9f));
		}
	}
	beam(g, -37, -102, 37, -102, 2.6f, dark);
	/* The arms on the sail, and a sailor on watch. */
	arms_draw(g, arms, -12 + 1.5f * (float) sin(seconds * 0.6f), -84, 24);
	gfx_ellipse(g, 50, -46, 2.3f, 2.5f);
	gfx_fill(g, lit(HEX(0xe2b48c), 0, 0));
	gfx_move(g, 46.6f, -36);
	gfx_quad(g, 47, -44, 50, -44);
	gfx_quad(g, 53, -44, 53.6f, -36);
	gfx_fill(g, lit(HEX(0x3f5f8a), 0, 0));
	gfx_ellipse(g, 50, -48, 2.8f, 1.2f);
	gfx_fill(g, lit(HEX(0x8c2f28), 0, 0));
	/* Castle at the stern, then the hull. */
	gfx_rect(g, 34, -36, 30, 17);
	gfx_fill_linear(g, 34, 0, hull, 64, 0, color_mix(hull, ink(0), 0.4f));
	merlons(g, 33, -36, 32, 4.4f, 0, hull);
	gfx_rect(g, -66, -30, 16, 12);
	gfx_fill(g, hull);
	merlons(g, -67, -30, 18, 3.6f, 0, hull);
	gfx_move(g, -72, -22);
	gfx_quad(g, -30, -12, 0, -12);
	gfx_quad(g, 40, -12, 68, -22);
	gfx_line(g, 60, 3);
	gfx_quad(g, 0, 9, -50, 3);
	gfx_fill_linear(g, 0, -20, color_mix(hull, lit(HEX(0xd8a468), 0, 0), 0.35f), 0, 6, dark);
	for (i = 1; i < 4; i++) {
		float k = (float) i * 5.4f;

		gfx_move(g, -70 + (float) i * 4.4f, -21 + k * 1.12f);
		gfx_quad(g, 0, -11 + k * 0.95f, 66 - (float) i * 1.8f, -20 + k * 1.1f);
		gfx_stroke(g, 0.9f, color_alpha(ink(0), 0.5f));
	}
	arms_draw(g, arms, 42, -33, 11);
	g->m = keep;
}

#define SHIP_LEFT 82
#define SHIP_UP 134
#define SHIP_WIDE 164
#define SHIP_TALL 148

/* The ship and its reflection, which bends with the same waves as the rest. */
void life_ship(Gfx* g, const Arms* arms, float x, float y, float seconds)
{
	Gfx h;
	Box all;
	int left = (int) ((x - SHIP_LEFT) * sc.zoom);
	int up = (int) ((y - SHIP_UP) * sc.zoom);
	int line = (int) ((y + 5) * sc.zoom);
	int row;

	if (!image_fit(&ship_picture, (int) (SHIP_WIDE * sc.zoom) + 1, (int) (SHIP_TALL * sc.zoom) + 1)) {
		return;
	}
	all = box_cut(box_make(left - 20, up, left + ship_picture.w + 20, g->im->h), g->clip);
	if (box_empty(&all)) {
		return;
	}
	image_clear(&ship_picture, 0);
	gfx_begin(&h, &ship_picture, sc.zoom);
	cog(&h, arms, SHIP_LEFT, SHIP_UP, seconds);
	gfx_end(&h);
	for (row = line > g->clip.y0 ? line : g->clip.y0; row < g->clip.y1; row++) {
		float d = (float) (row - line) / sc.zoom;
		int from = line - up - 1 - (int) ((float) (row - line) * 1.08f);
		int shift = (int) floor(water_wave((float) row / sc.zoom - WATER_Y, seconds) * sc.zoom + 0.5f);
		float fade = 0.62f - d * 0.0042f;
		Box strip = box_cut(box_make(0, row, g->im->w, row + 1), g->clip);

		if (from < 0 || fade <= 0) {
			break;
		}
		if (from < ship_picture.h) {
			image_blend(g->im, &ship_picture, left - shift, row - from, &strip, fade);
		}
	}
	/* The hull presses a dark line into the water. */
	gfx_ellipse(g, x + 2, y + 6, 60, 2.6f);
	gfx_fill(g, color_alpha(ink(0), 0.4f));
	image_blend(g->im, &ship_picture, left, up, &g->clip, 1);
}

/* A heron fishes at the bank. It looks around now and then. */
static void heron(Gfx* g, float x, float y, float seconds)
{
	u32 grey = lit(HEX(0xa9b4bf), 0, 0);
	u32 dark = lit(HEX(0x46505e), 0, 0.1f);
	u32 white = lit(HEX(0xf2efe6), 0, 0);
	float look = smooth(clampf(3 * (float) sin(seconds * 0.23f) - 1.6f, 0, 1));
	float hx = x - 15 - 5 * look;
	float hy = y - 57 + 9 * look;

	gfx_move(g, x + 1, y - 20);
	gfx_line(g, x, y - 9);
	gfx_line(g, x + 1.4f, y + 2);
	gfx_pen(g, 1.3f, 1, 1, dark);
	gfx_move(g, x + 5, y - 20);
	gfx_line(g, x + 6.4f, y - 9);
	gfx_line(g, x + 5, y + 1);
	gfx_pen(g, 1.3f, 1, 1, dark);
	/* Body with the folded wing. */
	gfx_move(g, x - 9, y - 32);
	gfx_cubic(g, x - 4, y - 40, x + 9, y - 36, x + 21, y - 15);
	gfx_cubic(g, x + 10, y - 16, x - 6, y - 15, x - 9, y - 32);
	gfx_fill_linear(g, x, y - 38, grey, x + 4, y - 14, color_mix(grey, dark, 0.45f));
	gfx_move(g, x - 1, y - 33);
	gfx_quad(g, x + 12, y - 28, x + 23, y - 12);
	gfx_quad(g, x + 8, y - 17, x - 1, y - 33);
	gfx_fill(g, dark);
	/* The neck bends like an S. */
	gfx_move(g, x - 6, y - 30);
	gfx_cubic(g, x - 17, y - 36 + 4 * look, x - 2, y - 46 + 6 * look, hx + 3, hy);
	gfx_pen(g, 6, 3.6f, 3, white);
	gfx_ellipse(g, hx + 0.6f, hy - 0.4f, 3.4f, 2.4f);
	gfx_fill(g, white);
	gfx_move(g, hx - 1, hy - 1.6f);
	gfx_line(g, hx - 15, hy + 1.8f + 3 * look);
	gfx_line(g, hx - 1, hy + 1.3f);
	gfx_fill(g, lit(HEX(0xe0a33a), 0, 0));
	gfx_move(g, hx - 1, hy - 1.8f);
	gfx_quad(g, hx + 6, hy - 3.4f, hx + 12, hy + 0.6f);
	gfx_pen(g, 1.4f, 1.6f, 0.4f, dark);
	gfx_ellipse(g, hx - 0.6f, hy - 0.7f, 0.6f, 0.6f);
	gfx_fill(g, INK);
}

static void reed(Gfx* g, float x, float base, float tall, float lean, u32 color, int head)
{
	gfx_move(g, x, base);
	gfx_quad(g, x + lean * 0.2f, base - tall * 0.6f, x + lean, base - tall);
	gfx_pen(g, 2, 1.5f, 0.4f, color);
	/* A leaf hangs from the stalk. */
	gfx_move(g, x + lean * 0.16f, base - tall * 0.45f);
	gfx_quad(g, x + lean * 0.5f + 5, base - tall * 0.86f, x + lean + 12, base - tall * 0.6f);
	gfx_pen(g, 1.6f, 2, 0.3f, color);
	if (head) {
		gfx_move(g, x + lean * 0.86f, base - tall * 0.9f);
		gfx_line(g, x + lean * 1.08f, base - tall * 1.14f);
		gfx_stroke(g, 3.6f, lit(HEX(0x7a4c2a), 0, 0.1f));
		if (sc.season == WINTER) {
			gfx_ellipse(g, x + lean * 1.08f, base - tall * 1.15f, 2.4f, 1.6f);
			gfx_fill(g, lit(SNOW, 0, 0));
		}
	}
}

/* The near bank closes the picture in the corner. */
void life_bank(Gfx* g, float seconds)
{
	static const u32 grass[4] = {HEX(0x6f9444), HEX(0x5c8238), HEX(0xa37d3a), HEX(0xf0f4f8)};
	static const u32 stalk[4] = {HEX(0x55793a), HEX(0x4c6f33), HEX(0xa98341), HEX(0x9c8f6c)};
	u32 state = 17;
	int pass;
	int i;

	for (i = 0; i < 15; i++) {
		float x = rnd_float(&state, 1096, SCENE_W + 6);
		float tall = rnd_float(&state, 40, 74) * (0.6f + (x - 1096) / 260);

		reed(
			g,
			x,
			704 - (x - 1090) * 0.16f,
			tall,
			rnd_float(&state, -8, 8) + 2.4f * (float) sin(seconds * 0.9f + x * 0.03f),
			lit(stalk[sc.season], 0.12f, 0.2f),
			i % 3 == 0
		);
	}
	for (pass = 0; pass < 2; pass++) {
		float low = pass ? 10.0f : 0.0f;

		gfx_move(g, 930 + low * 5, SCENE_H + 2);
		gfx_cubic(g, 990 + low * 4, 700 + low, 1090, 704 + low, SCENE_W + 4, 676 + low);
		gfx_line(g, SCENE_W + 4, SCENE_H + 2);
		gfx_fill_linear(
			g,
			0,
			680 + low,
			lit(grass[sc.season], 0, pass ? 0.14f : -0.06f),
			0,
			SCENE_H,
			lit(grass[sc.season], 0, pass ? 0.5f : 0.3f)
		);
	}
	for (i = 0; i < 44; i++) {
		float x = rnd_float(&state, 990, SCENE_W);
		float y = 717 - (x - 990) * 0.15f + rnd_float(&state, 0, 12);
		float lean = rnd_float(&state, -3, 3) + (float) sin(seconds * 1.1f + x * 0.05f);

		gfx_move(g, x, y);
		gfx_quad(g, x, y - 5, x + lean, y - rnd_float(&state, 6, 12));
		gfx_pen(g, 1.5f, 1.1f, 0.3f, lit(sc.season == WINTER ? stalk[WINTER] : grass[sc.season], 0, i & 1 ? 0.3f : 0));
	}
	heron(g, 1072, 702, seconds);
	for (i = 0; i < 7; i++) {
		float x = rnd_float(&state, 1140, SCENE_W + 4);

		reed(
			g,
			x,
			SCENE_H + 4,
			rnd_float(&state, 50, 84),
			rnd_float(&state, -9, 9) + 3 * (float) sin(seconds * 0.9f + x * 0.03f),
			lit(stalk[sc.season], 0, 0.36f),
			i % 2 == 0
		);
	}
}

/* ---- On the river ---- */

static void swan(Gfx* g, float x, float y, float s, float dir, float seconds, int young)
{
	Matrix keep = g->m;
	u32 white = lit(young ? HEX(0xb9ab98) : HEX(0xfbf9f2), 0, 0);
	u32 shade = lit(young ? HEX(0x8b7d6c) : HEX(0xc9d2dc), 0, 0);
	float bob = 0.4f * (float) sin(seconds * 1.7f + x * 0.1f);
	int flip;

	for (flip = 1; flip >= 0; flip--) {
		gfx_translate(g, x, y + (flip ? 0.6f : bob));
		gfx_scale(g, s * dir, flip ? -s : s);
		g->alpha = flip ? 0.36f : 1;
		gfx_move(g, -8.6f, -3.4f);
		gfx_quad(g, -6, -8.4f, 0, -7.4f);
		gfx_quad(g, 6.4f, -6.6f, 6.6f, -2);
		gfx_quad(g, 5, 0.4f, 0, 0.4f);
		gfx_quad(g, -6.4f, 0.4f, -8.6f, -3.4f);
		gfx_fill_linear(g, 0, -8, white, 0, 1, shade);
		if (!young) {
			gfx_move(g, -7.6f, -4);
			gfx_quad(g, -3, -9, 2.6f, -6);
			gfx_quad(g, 0, -2.4f, -7.6f, -4);
			gfx_fill(g, color_mix(white, shade, 0.4f));
		}
		gfx_move(g, 5, -3);
		gfx_cubic(g, 10.4f, -7, 3.4f, -11, 7.4f, young ? -9.0f : -15.0f);
		gfx_pen(g, 2.6f, 1.9f, 1.8f, white);
		gfx_ellipse(g, 7.8f, young ? -9.2f : -15.4f, 1.7f, 1.4f);
		gfx_fill(g, white);
		gfx_move(g, 9, young ? -9.8f : -16.0f);
		gfx_line(g, 12.2f, young ? -8.2f : -14.4f);
		gfx_line(g, 9, young ? -8.4f : -14.6f);
		gfx_fill(g, lit(young ? HEX(0x4a4440) : HEX(0xe08a30), 0, 0));
		g->m = keep;
	}
	g->alpha = 1;
}

static float swan_x(int i)
{
	return wrap(690 + sc.seconds * 3.1f + (float) (i == 0 ? 0 : i == 1 ? -28 : -44 - i * 9), 590, 1240);
}

static float swan_y(int i)
{
	return 664 + (float) (i * 5 % 9) + 2 * (float) sin(sc.seconds * 0.2f + (float) i);
}

static float boat_x(void)
{
	return wrap(1130 - sc.seconds * 8.5f, 570, 1290);
}

#define BOAT_Y (WATER_Y + 62.0f)

/* A ferryman stands at the oar and brings a traveler across. */
static void rowing_boat(Gfx* g, float seconds)
{
	Matrix keep = g->m;
	float x = boat_x();
	float y = BOAT_Y + 0.6f * (float) sin(seconds * 1.3f);
	float stroke = seconds * 2.2f;
	int flip;
	static const Look ferryman = {HEX(0x4c5f7c), HEX(0x5a4636), HAT_BRIM, 0, ITEM_NONE, 104};
	static const Look traveler = {HEX(0x8c3a34), HEX(0x5a4636), HAT_HOOD, 1, ITEM_NONE, 88};

	if (!seen(g, x - 40, y - 40, 80, 80)) {
		return;
	}
	for (flip = 1; flip >= 0; flip--) {
		float ox = 17 + 5 * (float) cos(stroke);
		float oy = 2 - 3 * (float) sin(stroke);

		gfx_translate(g, x, y + (flip ? 3.0f : 0));
		if (flip) {
			gfx_scale(g, 1, -1);
		}
		g->alpha = flip ? 0.3f : 1;
		person(g, 9, -1, -1, 0.5f + 0.4f * (float) sin(stroke), &ferryman, 0);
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
		if (sc.now.night > 0.4f) {
			beam(g, -22, -4, -22, -14, 0.9f, lit(TIMBER, 0, 0));
			gfx_rect(g, -23.6f, -14, 3.2f, 4);
			gfx_fill(g, HEX(0xffd98a));
		}
		g->m = keep;
	}
	g->alpha = 1;
	if (sc.now.night > 0.4f) {
		fx_glow(g, x - 22, y - 12, 26, HEX(0xffa844), 0.5f * sc.now.night);
		fx_glow(g, x - 22, y + 16, 18, HEX(0xffa844), 0.2f * sc.now.night);
	}
}

static float fish_at = 5; /* seconds until the next leap */
static float fish_x = 960;

static void fish(Gfx* g)
{
	float t = 0.9f - fish_at;
	float x;
	float y;
	float a;
	Matrix keep = g->m;

	if (t < 0 || t > 0.9f) {
		return;
	}
	x = fish_x + (t - 0.45f) * 34;
	y = 640 - 72 * t * (0.9f - t) * 1.4f;
	a = (t - 0.45f) * 2.6f;
	gfx_translate(g, x, y);
	gfx_rotate(g, a);
	gfx_move(g, 6, 0);
	gfx_quad(g, 0, -3.4f, -5, -0.4f);
	gfx_line(g, -8, -2.6f);
	gfx_line(g, -7.4f, 2.6f);
	gfx_line(g, -5, 0.6f);
	gfx_quad(g, 0, 3, 6, 0);
	gfx_fill_linear(g, 0, -2, lit(HEX(0x6c8a96), 0, 0), 0, 2, lit(HEX(0xe9eef0), 0, 0));
	g->m = keep;
}

void life_stir(float step)
{
	int i;

	if (doves_out >= 0) {
		doves_out += step;
	}
	if (sc.ring > 0) {
		sc.ring -= step;
	}
	fx_touch(boat_x() - 24, BOAT_Y + 3, 0.5f);
	fx_touch(
		boat_x() + 17 + 5 * (float) cos(sc.seconds * 2.2f),
		BOAT_Y + 4,
		0.7f * clampf((float) sin(sc.seconds * 2.2f), 0, 1)
	);
	for (i = 0; i < 2; i++) {
		fx_touch(swan_x(i) + 7, swan_y(i) + 1, 0.28f);
	}
	fish_at -= step;
	if (fish_at < 0.9f && fish_at + step >= 0.9f) {
		fish_x = 700 + (float) fmod(sc.seconds * 137, 420);
		fx_splash(fish_x - 15, 640);
	}
	if (fish_at < 0) {
		fx_splash(fish_x + 15, 640);
		fish_at = 7 + (float) fmod(sc.seconds * 3.7f, 9);
	}
}

void life_river(Gfx* g, const Arms* arms)
{
	int i;

	life_ship(g, arms, 812, WATER_Y + 20, sc.seconds);
	fish(g);
	for (i = 0; i < 5; i++) {
		float x = swan_x(i);

		if (seen(g, x - 16, swan_y(i) - 20, 32, 40)) {
			swan(g, x, swan_y(i), i < 2 ? 1.15f : 0.62f, 1, sc.seconds, i > 1);
		}
	}
	rowing_boat(g, sc.seconds);
}

void life_free(void)
{
	image_free(&ship_picture);
}
