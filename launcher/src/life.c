#include "life.h"

#include "light.h"
#include "river.h"
#include "sound.h"
#include "sparks.h"
#include "town_map.h"

#include <math.h>
#include <string.h>

static Image ship_picture;
static Gfx ship_gfx;
static ArmsPaint sail;
static Image rigged;
static Gfx rig;

#define RINGS 8
static struct {
	int raised;
	float hoist;
	float leap;
	float coins;
	float clock;
	float knock;
	Point door;
	float gold;
	float flock;
	Point nest;
	float heart[SMOKES];
	float quack;
	float honk[5];
	float strike;
	float gust;
	float angle;
	float winch;
	float load;
	float hurry;
	float lead;
	struct {
		float x, y, left;
	} ring[RINGS];
	int next;
} play;

static void ripple(float x, float y)
{
	int i = play.next;

	play.next = (i + 1) % RINGS;
	play.ring[i].x = x;
	play.ring[i].y = y;
	play.ring[i].left = 1.4f;
}

/* Bright crests above the displaced reflection, behind the boats and birds. */
static void ripples(Gfx* g)
{
	Box clip = g->clip;
	int i, j;

	gfx_clip(g, 0, WATER_Y + 2, SCENE_W, SCENE_H - WATER_Y - 2);
	for (i = 0; i < RINGS; i++) {
		float x = play.ring[i].x;
		float y = play.ring[i].y;
		float age = 1.4f - play.ring[i].left;

		if (play.ring[i].left <= 0 || !seen(g, x - 74, y - 21, 148, 42)) {
			continue;
		}
		for (j = 0; j < 3; j++) {
			float t = age - 0.16f * (float) j;
			float r = 5 + 48 * t;
			float a = 0.8f * (1 - age / 1.4f);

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

/* The light on painted cloth. Night leaves it a little more than the walls get. */
static u32 cloth_light(void)
{
	return color_mix(town.now.light, HEX(0xffffff), 0.14f);
}

/* A moving thing stands on a layer of the town and shifts with it. */
static void on_layer(Gfx* g, int layer)
{
	gfx_translate(g, town.off[layer], 0);
}

static float wrap(float v, float low, float high)
{
	float t = (float) fmod(v - low, high - low);

	return low + (t < 0 ? t + high - low : t);
}

static int chimney_at(float x, float y)
{
	int i;
	for (i = 0; i < town.smokes; i++) {
		if (fabs(x - town.smoke[i].x - town.off[town.smoke_layer[i]]) < 13 && fabs(y - town.smoke[i].y + 4) < 17) {
			return i;
		}
	}
	return -1;
}

static void smoke_heart(Gfx* g, int i)
{
	float t = 1 - play.heart[i] / 2.5f;
	float x = town.smoke[i].x + 22 * t * t;
	float y = town.smoke[i].y - 6 - t * 40;
	float r = 3 + t * 13;
	u32 c = color_alpha(HEX(0xffdfce), 0.9f * (1 - t * t));

	gfx_move(g, x, y + r);
	gfx_cubic(g, x - 2 * r, y - r * 0.35f, x - r * 0.55f, y - r * 1.55f, x, y - r * 0.5f);
	gfx_cubic(g, x + r * 0.55f, y - r * 1.55f, x + 2 * r, y - r * 0.35f, x, y + r);
	gfx_stroke(g, 1 + 4 * t, c);
	light_glow(g, x, y, 2 * r, HEX(0xff6222), 0.4f * (1 - t));
}

static float cat_x(void)
{
	return 769 + 28 * (float) sin(PI * play.leap);
}

static float cat_y(void)
{
	return 346 - 34 * (float) fabs(sin(2 * PI * play.leap));
}

static void roof_cat(Gfx* g)
{
	Matrix keep = g->m;
	float flick = 3 * (float) sin(town.seconds * 2.6f);
	float stretch = (346 - cat_y()) / 34;
	u32 fur = lit(HEX(0x241c22), 0, 0);
	int i;
	gfx_translate(g, cat_x(), cat_y());
	if (play.leap > 0 && play.leap < 0.5f) {
		gfx_scale(g, -1, 1);
	}
	gfx_scale(g, 1 + stretch * 0.4f, 1 - stretch * 0.3f);
	gfx_move(g, -3, -2);
	gfx_cubic(g, -16, 1, -9, -12, -16, -10 + flick);
	gfx_pen(g, 3.5f, 2.6f, 1, fur);
	gfx_ellipse(g, -1, -5, 5.5f, 5.7f);
	gfx_fill(g, fur);
	gfx_ellipse(g, 1, -9, 4, 5.5f);
	gfx_fill(g, fur);
	beam(g, 0, -6, 5 + 5 * stretch, -1, 2.6f, fur);
	beam(g, -2, -11, 5, -11, 1.5f, HEX(0xdf4420));
	gfx_move(g, -3, -14);
	gfx_line(g, -3.6f, -22);
	gfx_line(g, 1, -18);
	gfx_line(g, 3, -18);
	gfx_line(g, 7, -22);
	gfx_line(g, 6, -14);
	gfx_fill(g, fur);
	gfx_ellipse(g, 1.6f, -15, 5.1f, 4.5f);
	gfx_fill(g, fur);
	for (i = 0; i < 2; i++) {
		gfx_ellipse(g, 0.2f + 3.9f * (float) i, -15, 1.0f, sin(town.seconds * 1.6f) > 0.99f ? 0.15f : 1.1f);
		gfx_fill(g, HEX(0xffde66));
	}
	g->m = keep;
}

static void smoke(Gfx* g, int layer, float seconds)
{
	u32 c = color_mix(color_mix(HEX(0xd9d4cf), town.now.haze, 0.35f), HEX(0x2a3354), town.now.night * 0.4f);
	int i;
	int k;

	for (i = 0; i < town.smokes; i++) {
		if (town.smoke_layer[i] == layer && play.heart[i] > 0 &&
			seen(g, town.smoke[i].x + town.off[layer] - 34, town.smoke[i].y - 80, 90, 94)) {
			smoke_heart(g, i);
		}
		/* The puffs rise 52 units and grow to just under 12 units in radius. */
		if (town.smoke_layer[i] != layer || (town.smoke[i].y - 64) * town.zoom >= g->clip.y1 ||
			(town.smoke[i].y + 12) * town.zoom <= g->clip.y0) {
			continue;
		}
		for (k = 0; k < 6; k++) {
			float t = (float) fmod(seconds * 0.11f + (float) k / 6 + (float) i * 0.37f, 1);
			float x = town.smoke[i].x + t * t * 26 + 3 * (float) sin(t * 9 + (float) i);
			float y = town.smoke[i].y - t * 52;
			float r = 2.5f + t * 9;

			if (!seen(g, x + town.off[layer] - r - 1, y - r - 1, 2 * r + 2, 2 * r + 2)) {
				continue;
			}
			gfx_ellipse(g, x, y, r, r);
			gfx_fill_radial(g, x, y, r, color_alpha(c, 0.42f * (1 - t) * (t < 0.1f ? t * 10 : 1)), color_alpha(c, 0));
		}
	}
}

static void clock_hands(Gfx* g)
{
	float m = (float) town.clock_minute * PI / 30 - PI / 2;
	float h = ((float) town.clock_hour + (float) town.clock_minute / 60) * PI / 6 - PI / 2;

	if (play.clock > 0) {
		float t = 1 - play.clock / 2.5f;
		float turn = smooth(t) * 2 * PI;
		h += turn;
		m += 12 * turn;
		light_glow(g, town.clock.x, town.clock.y, 20, HEX(0xffb642), 0.66f * (float) sin(t * PI));
	}
	beam(g, town.clock.x, town.clock.y, town.clock.x + 7 * (float) cos(m), town.clock.y + 7 * (float) sin(m), 1, INK);
	beam(
		g,
		town.clock.x,
		town.clock.y,
		town.clock.x + 4.6f * (float) cos(h),
		town.clock.y + 4.6f * (float) sin(h),
		1.5f,
		INK
	);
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

static void person(Gfx* g, float x, float y, float dir, float step, const Look* look, ArmsPaint* paint)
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
	u32 shaded = color_mix(coat, ink(0), 0.42f);
	u32 top = color_mix(coat, lit(HEX(0xfff0d2), 0, 0), 0.24f);

	/* The shadow is darkest under the feet. */
	gfx_ellipse(g, x + 1.4f, y + 0.4f, 6 * s, 1.3f);
	gfx_fill(g, color_alpha(ink(0), 0.2f));
	gfx_ellipse(g, x + 0.3f, y + 0.3f, 2.9f * s, 0.8f);
	gfx_fill(g, color_alpha(ink(0), 0.42f));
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
		gfx_quad(g, -2.6f, -9, -wide - swing * 0.3f, hem - 0.5f);
		/* Cloth hangs in folds, so no hem is a straight line. */
		gfx_quad(g, -wide * 0.7f, hem + 0.9f, -wide * 0.34f, hem - 0.1f);
		gfx_quad(g, 0, hem + 1.1f + swing * 0.3f, wide * 0.4f, hem + 0.1f);
		gfx_quad(g, wide * 0.8f, hem + 0.8f, wide - swing * 0.3f, hem - 0.2f);
		gfx_quad(g, 2.4f, -9, 2.1f, -13.2f);
		gfx_quad(g, 0, -14.8f, -1.9f, -13.4f);
		gfx_fill_linear(g, -2.6f, 0, dark, 2.4f, 0, coat);
		gfx_move(g, -wide * 0.34f, hem - 0.4f);
		gfx_quad(g, -0.9f, hem * 0.5f - 5, -0.7f, -8.6f);
		gfx_pen(g, 0.9f, 0.6f, 0.2f, color_alpha(shaded, 0.7f));
		gfx_move(g, wide * 0.4f, hem - 0.2f);
		gfx_quad(g, 0.9f, hem * 0.5f - 5, 0.8f, -8.6f);
		gfx_pen(g, 0.8f, 0.5f, 0.2f, color_alpha(shaded, 0.55f));
		/* Light falls on the shoulders. */
		gfx_move(g, -1.7f, -13.2f);
		gfx_quad(g, 0, -14.7f, 2, -13.2f);
		gfx_quad(g, 1.4f, -11.6f, 0.2f, -11.7f);
		gfx_quad(g, -1.2f, -11.8f, -1.7f, -13.2f);
		gfx_fill(g, top);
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
		gfx_pen(g, 1.9f, 1.6f, 1.1f, shaded);
		gfx_ellipse(g, look->item == ITEM_NONE ? -swing * 2.8f : 2.9f, -7.8f, 0.75f, 0.75f);
		gfx_fill(g, skin);
	}
	if (look->item == ITEM_HALBERD) {
		arms_draw(g, paint, -5.4f, -13, 5.2f, cloth_light(), 0);
	}
	/* Head and hat. */
	gfx_rect(g, -0.5f, -14.4f, 1.6f, 1.3f);
	gfx_fill(g, color_mix(skin, ink(0), 0.3f));
	gfx_ellipse(g, 0.4f, -15.9f, 1.9f, 2.2f);
	gfx_ellipse(g, 2.2f, -15.7f, 0.5f, 0.5f);
	gfx_fill_linear(g, -1.4f, 0, color_mix(skin, ink(0), 0.28f), 1.4f, 0, skin);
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
	beam(g, 33, -12 + bob, -12, -11, 1.4f, wood);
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

static void people(Gfx* g, ArmsPaint* paint, float seconds)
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
		float way = walkers[i].from + (float) fabs(walkers[i].speed) * seconds;
		float x = wrap(walkers[i].speed > 0 ? way : -way, 0, 640) + 590;

		if (!(walkers[i].when & now) || (town.rain > 0.5f && i % 2 == 0 && now == DAY)) {
			continue;
		}
		if (!seen(g, x - 16, 526, 32, 44)) {
			continue;
		}
		if (walkers[i].look.item == ITEM_LANTERN) {
			light_glow(g, x - 5.4f, walkers[i].y - 8, 30, HEX(0xffb04a), 0.5f + 0.06f * (float) sin(seconds * 9));
		}
		/* Only the lantern glow and the tip of the halberd reach above the horse. */
		if (above_cart && walkers[i].look.item != ITEM_HALBERD) {
			continue;
		}
		person(g, x, walkers[i].y, walkers[i].speed > 0 ? 1.0f : -1.0f, way * 0.42f, &walkers[i].look, paint);
	}
	if (now == DAY && !above_cart) {
		float way = 13 * seconds + 190;
		float x = wrap(-way, 0, 1040) + 560;

		if (seen(g, x - 50, 526, 100, 44)) {
			cart(g, x, 560.4f, -1, way);
		}
	}
}

/* ---- The town ---- */

static void mill_sails(Gfx* g, float seconds)
{
	const ArtFrame* f = art_frame(ART_SAILS);
	Matrix keep = g->m;

	if (!seen(g, town.mill.x - 34, town.mill.y - 34, 68, 68)) {
		return;
	}
	gfx_translate(g, town.mill.x, town.mill.y);
	gfx_rotate(g, seconds * 0.42f + play.angle);
	gfx_scale(g, 0.8f, 0.8f);
	gfx_picture(g, town.picture + ART_SAILS, f->x, f->y);
	g->m = keep;
}

static void bells(Gfx* g, float seconds)
{
	int i;

	for (i = 0; i < 4; i++) {
		float swing;
		float x = town.bell[i].x;
		float y = town.bell[i].y;
		Matrix keep = g->m;
		Box clip = g->clip;
		u32 bronze;
		u32 dark;
		u32 shine;

		if (!seen(g, x - 14, y - 10, 28, 40)) {
			continue;
		}
		swing = town.ring > 0 ? 0.7f * (float) sin(seconds * 5.2f + (float) i * 1.3f) * clampf(town.ring, 0, 1) : 0;
		bronze = lit(HEX(0xb98a3c), 0.1f, 0);
		dark = lit(HEX(0x3d2a12), 0.1f, 0);
		shine = lit(HEX(0xffe3a0), 0.1f, 0);

		/* It hangs behind the stone of the window. */
		gfx_clip(g, x - 4.5f, y - 2, 9, 24);
		gfx_translate(g, x, y);
		gfx_rect(g, -5, 2.4f, 10, 1.3f);
		gfx_fill(g, lit(HEX(0x4a3524), 0.1f, 0));
		gfx_translate(g, 0, 3);
		gfx_rotate(g, swing);
		gfx_scale(g, 0.78f, 0.78f);
		gfx_ellipse(g, swing * -4, 13.6f, 1.2f, 1.4f);
		gfx_fill(g, dark);
		gfx_move(g, -5.2f, 12.6f);
		gfx_quad(g, -3.6f, 10.4f, -3.3f, 5.6f);
		gfx_quad(g, -3, 1, 0, 0.8f);
		gfx_quad(g, 3, 1, 3.3f, 5.6f);
		gfx_quad(g, 3.6f, 10.4f, 5.2f, 12.6f);
		gfx_quad(g, 0, 14, -5.2f, 12.6f);
		gfx_fill_linear(g, -4.4f, 0, bronze, 4.6f, 3, dark);
		/* Light runs down one side, two rings are cast around it. */
		gfx_move(g, -1.5f, 2);
		gfx_quad(g, -2, 7, -3, 11.6f);
		gfx_pen(g, 0.3f, 1.1f, 0.6f, color_alpha(shine, 0.8f));
		gfx_move(g, -3.5f, 7.6f);
		gfx_quad(g, 0, 8.7f, 3.5f, 7.6f);
		gfx_stroke(g, 0.5f, color_alpha(dark, 0.7f));
		gfx_move(g, -4.5f, 11.2f);
		gfx_quad(g, 0, 12.6f, 4.5f, 11.2f);
		gfx_stroke(g, 0.6f, color_alpha(dark, 0.8f));
		g->m = keep;
		g->clip = clip;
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
	if (town.now.night > 0.7f || town.rain > 0.3f) {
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
static void gate_banner(Gfx* g, ArmsPaint* paint, float seconds)
{
	float x = 1063;
	float y = 468;
	float sway;
	u32 cloth;
	u32 field;
	u32 trim;
	int i;

	if (!seen(g, x - 16, y - 6, 32, 60)) {
		return;
	}
	sway = 1.4f * (float) sin(seconds * 1.1f);
	cloth = color_mul(cloth_light(), HEX(0xd8d2ca)); /* the wall is in the shade of its own stones */
	field = color_mul(tincture_color(paint->design->tincture[0]), cloth);
	trim = color_mul(tincture_color(paint->design->charge_tincture), cloth);
	/* Its shadow on the wall. */
	gfx_move(g, x - 7.6f, y + 1);
	gfx_line(g, x + 10.6f, y + 1);
	gfx_line(g, x + 10.4f + sway, y + 38);
	gfx_line(g, x + 1.6f + sway, y + 44);
	gfx_line(g, x - 7.6f + sway, y + 38);
	gfx_fill(g, color_alpha(ink(0), 0.3f));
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
	arms_draw(g, paint, x - 6 + sway * 0.3f, y + 10, 12, cloth, 0.3f + sway * 0.3f);
	/* Folds hang from the beam, whose shadow lies across the top. Each is a soft valley, dark in the middle. */
	for (i = 0; i < 8; i++) {
		static const float fold[4][3] =
			{{-4.9f, 2.6f, 0.30f}, {-0.8f, 1.6f, 0.13f}, {3.3f, 2.8f, 0.27f}, {7.0f, 1.8f, 0.30f}};
		const float* f = fold[i / 2];
		float wide = i & 1 ? f[1] * 0.6f : -f[1];
		float at = x + f[0];
		float end = at + sway * 0.85f;
		float low = y + 42.6f - 0.62f * (float) fabs(f[0]);

		gfx_move(g, at, y);
		gfx_quad(g, at + sway * 0.3f, y + 21, end, low);
		gfx_line(g, end + wide, low - 0.62f * (float) fabs(wide));
		gfx_quad(g, at + wide + sway * 0.3f, y + 21, at + wide * 0.7f, y);
		gfx_fill_linear(g, at, 0, color_alpha(ink(0), f[2]), at + wide, 0, color_alpha(ink(0), 0));
	}
	gfx_rect(g, x - 9, y, 18, 5);
	gfx_fill_linear(g, 0, y, color_alpha(ink(0), 0.5f), 0, y + 5, color_alpha(ink(0), 0));
	beam(g, x - 11, y, x + 11, y, 1.6f, lit(TIMBER, 0, 0));
}

/* ---- Doves ---- */

/* Birds fly around the face of the sun or the moon. Returns where `y` moves to at `x`. */
static float around_lamp(float x, float y)
{
	float dx = (x - town.lamp_x) / 92;
	float dy = y - town.lamp_y;
	float room = dx * dx < 1 ? 50 * (1 - dx * dx) * (1 - dx * dx) : 0;

	return dy < 0 ? (dy > -room ? town.lamp_y - room : y) : dy < room ? town.lamp_y + room : y;
}

static float doves_out = -1;

void life_doves(void)
{
	doves_out = 0;
	town.ring = 5;
	sound_play(SOUND_DOVES, 0.5f, sound_pan(935));
	sound_play(SOUND_BELL, 0.55f, sound_pan(935));
}

/* `flap` runs from -1, wings down, to 1. */
static void dove(Gfx* g, float x, float y, float dir, float s, float flap)
{
	Matrix keep = g->m;
	u32 white = lit(HEX(0xfdfbf4), 0, 0);
	u32 grey = lit(HEX(0xb9c0cc), 0, 0);
	float up = -1.2f - 5.4f * flap;

	gfx_translate(g, x, y);
	gfx_scale(g, dir, s);
	gfx_rotate(g, -0.16f);
	/* The far wing, the fan of the tail, body and head in one line, then the near wing. */
	gfx_move(g, 1.8f, -0.4f);
	gfx_quad(g, 2.8f, up * 0.62f, 1.4f, up * 0.95f);
	gfx_quad(g, -0.6f, up * 0.5f, -0.8f, -0.2f);
	gfx_fill(g, grey);
	gfx_move(g, -2.2f, 0);
	gfx_line(g, -5.8f, -0.9f);
	gfx_quad(g, -6.2f, 0.4f, -5.4f, 1.3f);
	gfx_fill(g, color_mix(white, grey, 0.4f));
	gfx_move(g, -3, 0.2f);
	gfx_cubic(g, -1.4f, -1.5f, 1.6f, -1.3f, 2.7f, -1.3f);
	gfx_cubic(g, 3.2f, -2.1f, 4.5f, -1.8f, 4.4f, -0.8f);
	gfx_cubic(g, 4.1f, 0.6f, 1.4f, 2, -3, 0.2f);
	gfx_fill_linear(g, 0, -1.6f, white, 0, 1.6f, color_mix(white, grey, 0.75f));
	gfx_move(g, 4.3f, -1.1f);
	gfx_line(g, 5.2f, -0.6f);
	gfx_line(g, 4.3f, -0.5f);
	gfx_fill(g, lit(HEX(0xd98a5a), 0, 0));
	gfx_move(g, 1.9f, -0.3f);
	gfx_quad(g, 1.4f, up * 0.7f, -1.6f, up);
	gfx_quad(g, -2.8f, up * 0.62f, -2.1f, up * 0.3f + 0.3f);
	gfx_quad(g, -0.8f, 0.7f, 1.9f, -0.3f);
	gfx_fill_linear(g, 0, 0, white, -1.6f, up, color_mix(white, grey, 0.5f));
	g->m = keep;
}

static void doves(Gfx* g)
{
	u32 state = 5;
	int i;

	if (doves_out < 0 || doves_out > 9 || town.now.night > 0.6f) {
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
		y = around_lamp(x, 300 - t * 25 + r * 0.45f * clampf(t, 0, 2) * (float) sin(a + turn * t));
		/* They turn off below the title. */
		if (y < 206) {
			y = 206 - (206 - y) * 0.12f;
		}
		face = (float) sin(a + turn * t) * turn < 0 ? 1.0f : -1.0f;
		flap = (float) sin(t * 21 + a) * 4.6f * s;
		if (!seen(g, x - 8, y - 8, 16, 16)) {
			continue;
		}
		dove(g, x, y, face * s, s, flap / (4.6f * s));
	}
}

static void birds(Gfx* g, float seconds)
{
	/* Each has its place in the flock, its size and the pace of its wings. */
	static const float bird[4][4] =
		{{0, 0, 1.32f, 5.2f}, {-19, 7, 1.1f, 6.1f}, {-31, -4, 0.96f, 6.7f}, {-57, 12, 1.18f, 5.6f}};
	int i;

	if (town.now.night > 0.6f || town.rain > 0.4f || town.dim > 0.6f) {
		return;
	}
	for (i = 0; i < 4; i++) {
		float t = (float) fmod(seconds * 0.017f + 0.55f, 1);
		float x = 610 + t * 680 + bird[i][0] + 3 * (float) sin(seconds * 0.31f + (float) i * 2);
		float y = 268 - t * 34 + bird[i][1] + 4 * (float) sin(seconds * 0.7f + (float) i * 1.3f);
		float beat = seconds * bird[i][3] + (float) i * 1.7f;
		/* They glide between two bouts of wing beats. */
		float work = clampf(1.4f + 2 * (float) sin(seconds * 0.6f + (float) i * 1.9f), 0.12f, 1);
		float flap = (float) sin(beat) * 3 * work - 0.9f;
		float s = bird[i][2];
		u32 c = color_alpha(ink(0.25f), 0.88f * (1 - clampf(town.dim * 1.7f, 0, 1)));

		y = around_lamp(x, y);
		if (!seen(g, x - 12, y - 8, 24, 16)) {
			continue;
		}
		gfx_move(g, x - 2.9f * s, y + 0.5f * s);
		gfx_quad(g, x, y - 0.7f * s, x + 3.1f * s, y - 0.1f * s);
		gfx_pen(g, 0.6f, 1.7f * s, 0.5f, c);
		gfx_move(g, x - 7 * s, y - flap * s);
		gfx_quad(g, x - 3.4f * s, y - (2.2f + flap * 0.9f) * s, x, y);
		gfx_quad(g, x + 2.8f * s, y - (2.5f + flap * 0.9f) * s, x + 6 * s, y - (flap + 0.5f) * s);
		gfx_pen(g, 0.4f, 1.6f, 0.4f, c);
	}
}

/* People light a candle, and put it out when they go to bed. 0 to 1. */
int life_window_at(float x, float y)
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

static float window_light(const Lamp* l, int i, float seconds)
{
	float late = clampf((town.hour > 12 ? town.hour - 21 : town.hour + 3) / 5, 0, 1); /* 9 to 2 o'clock */
	float share = town.now.night > 0.3f ? 0.30f - 0.24f * late : 0;
	float span = 40 + (float) (i * 53 % 37);
	float at = (seconds + l->phase * 7) / span;
	int turn = (int) at;
	float t = at - (float) turn;
	u32 state = (u32) (i * 7919 + turn * 104729 + 17);

	rnd(&state);
	if (rnd_float(&state, 0, 1) > share) {
		return 0;
	}
	return clampf(t * span * 0.8f, 0, 1) * clampf((1 - t) * span * 0.8f, 0, 1) * clampf(town.now.night * 2, 0, 1);
}

static void lamps(Gfx* g, int layer, float seconds)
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
		power = window_light(l, i, seconds);
		/* A wave of candles travels down the street, then fades back to the usual lights. */
		if (play.knock > 0) {
			float dx = l->x + l->w / 2 + town.off[l->layer] - play.door.x;
			float dy = l->y + l->h / 2 - play.door.y;
			float distance = (float) sqrt(dx * dx + dy * dy);
			float age = 4 - play.knock - distance / 110;
			float glow = smooth(clampf(age * 5, 0, 1)) * smooth(clampf(2.2f - age, 0, 1));

			glow *= clampf((198 - distance) / 60, 0, 1);
			power += (1 - power) * glow;
		}
		if (power <= 0) {
			continue;
		}
		power *= 0.86f + 0.14f * noise1(seconds * 2.2f + l->phase, i);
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

/* Gilded crosses and vanes catch the sun by turns. */
static void gold_glints(Gfx* g, float seconds)
{
	int i;
	float power = (1 - clampf(town.now.night * 1.4f, 0, 1)) * (1 - town.rain) * (1 - town.dim);

	if (power < 0.05f) {
		return;
	}
	for (i = 0; i < GOLD_AT_COUNT; i++) {
		float a = (float) sin(seconds * 0.7f + (float) i * 1.9f);
		float x = gold_at[i].x;
		float y = gold_at[i].y;
		float s;

		a = clampf((a - 0.72f) * 3.6f, 0, 1) * power;
		if (a <= 0 || !seen(g, x - 16, y - 16, 32, 32)) {
			continue;
		}
		s = 3 + 8 * a;
		light_glow(g, x, y, s * 0.55f, HEX(0xffd98a), 0.55f * a);
		gfx_move(g, x - s, y);
		gfx_quad(g, x, y - 0.3f, x + s, y);
		gfx_quad(g, x, y + 0.3f, x - s, y);
		gfx_move(g, x, y - s * 1.3f);
		gfx_quad(g, x + 0.3f, y, x, y + s * 1.3f);
		gfx_quad(g, x - 0.3f, y, x, y - s * 1.3f);
		gfx_fill(g, color_alpha(HEX(0xfffbe8), 0.9f * a));
	}
}

/* At vespers the brothers climb to the church with candles. */
static void procession(Gfx* g, int layer, float seconds)
{
	int n = STEPS_AT_COUNT;
	float power = clampf((town.now.night - 0.3f) * 3, 0, 1) * (1 - town.rain);
	int i;

	if (power < 0.05f || !seen(g, 900, 420, 80, 120)) {
		return;
	}
	for (i = 0; i < 9; i++) {
		/* They keep no exact step: each has its distance, its side and its height. */
		static const signed char late[9] = {0, 6, -5, 7, 2, -7, 4, -3, 7};
		static const signed char aside[9] = {-38, 30, -20, 42, -44, 18, -30, 40, -24};
		static const u32 cloak[4] = {HEX(0x4a2f24), HEX(0x3d3a4c), HEX(0x5a4630), HEX(0x4c2230)};
		float t = (float) fmod(seconds * 0.021f + (float) i * 0.042f + (float) late[i] * 0.001f, 1.25f);
		float at = t * (float) (n - 1);
		int k = (int) at;
		float f = at - (float) k;
		float side = i & 1 ? 1.0f : -1.0f;
		float x;
		float y;
		float s;
		float a;
		float nod;
		u32 dark;
		u32 warm;
		int back = t > 0.60f;

		if (k >= n - 1 || back != (layer == LAYER_BACK)) {
			continue;
		}
		s = (1 - 0.26f * t) * (0.92f + 0.03f * (float) (i * 5 % 6));
		nod = (float) sin(seconds * 3 + (float) i * 1.9f);
		x = steps_at[k].x + (steps_at[k + 1].x - steps_at[k].x) * f + (float) aside[i] * 0.1f * s;
		y = steps_at[k].y + (steps_at[k + 1].y - steps_at[k].y) * f - 0.5f * (float) fabs(nod);
		a = power * clampf(t * 12, 0, 1) * clampf((1 - t) * 14, 0, 1);
		dark = color_alpha(color_mix(cloak[i % 4], HEX(0x0c0a14), 0.62f), a);
		warm = color_alpha(color_mix(cloak[i % 4], HEX(0xffa04a), 0.34f), a);
		light_glow(
			g,
			x + 3.6f * side * s,
			y - 10.6f * s,
			8 * s,
			HEX(0xffa840),
			a * (0.5f + 0.1f * noise1(seconds * 5, i))
		);
		/* A cloak from the shoulders to the ground, seen from behind. The torch lights one side of it. */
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
}

static void lanterns(Gfx* g, float seconds)
{
	int i;
	float power = town.now.night > town.dim ? town.now.night : town.dim;

	if (power < 0.1f) {
		return;
	}
	for (i = 0; i < LANTERNS; i++) {
		float a = 0.8f + 0.2f * noise1(seconds * 3 + (float) i * 9, 50 + i);

		light_glow(g, town.lantern[i].x, town.lantern[i].y, 34, HEX(0xffa040), 0.46f * a * power);
		light_glow(g, town.lantern[i].x, town.lantern[i].y, 7, HEX(0xffe0a0), 0.6f * a * power);
	}
	for (i = 0; i < 2; i++) {
		float a = 0.7f + 0.3f * noise1(seconds * 5 + (float) i * 5, 90 + i);

		light_glow(g, torch_at[i].x, torch_at[i].y, 20, HEX(0xff9430), 0.5f * a * power);
	}
}

void life_hills(Gfx* g)
{
	Matrix keep = g->m;

	on_layer(g, LAYER_HILLS);
	mill_sails(g, town.seconds);
	lamps(g, LAYER_HILLS, town.seconds);
	g->m = keep;
}

void life_back(Gfx* g)
{
	Matrix keep = g->m;

	on_layer(g, LAYER_BACK);
	bells(g, town.seconds);
	if (seen(g, town.clock.x + town.off[LAYER_BACK] - 21, town.clock.y - 21, 42, 42)) {
		clock_hands(g);
	}
	lamps(g, LAYER_BACK, town.seconds);
	procession(g, LAYER_BACK, town.seconds);
	gold_glints(g, town.seconds);
	smoke(g, LAYER_BACK, town.seconds);
	birds(g, town.seconds);
	if (seen(g, 745 + town.off[LAYER_BACK], 288, 80, 62)) {
		roof_cat(g);
	}
	g->m = keep;
}

/* Coins tumble from the gate, bounce once on the quay and roll away. */
static void gate_coins(Gfx* g)
{
	int i;
	for (i = 0; i < 13; i++) {
		float t = 2 - play.coins - 0.045f * (float) i;
		float angle = (float) i * 2.4f;
		float x, y, w, bounce, fade;
		if (t < 0 || t > 1.4f) {
			continue;
		}
		x = 1062 + t * 51 * (float) sin(angle);
		bounce = t < 0.8f ? (0.8f - t) * t * 315 : (t - 0.8f) * (1.4f - t) * 130;
		y = 552 - bounce * (1 + 0.28f * (float) cos(angle));
		w = 0.8f + 3.3f * (float) fabs(cos(t * 13 + angle));
		fade = clampf((1.4f - t) * 4, 0, 1);
		gfx_ellipse(g, x, y + 0.8f, w + 0.6f, 4.6f);
		gfx_fill(g, color_alpha(HEX(0x793800), fade));
		gfx_ellipse(g, x, y, w, 4);
		gfx_fill_linear(g, x, y - 3, color_alpha(HEX(0xfff7ac), fade), x, y + 4, color_alpha(HEX(0xf29608), fade));
		if (w > 2) {
			gfx_ellipse(g, x, y, w * 0.65f, 2.7f);
			gfx_stroke(g, 0.7f, color_alpha(HEX(0xb86108), fade));
		}
	}
}

void life_front(Gfx* g, ArmsPaint* paint)
{
	Matrix keep = g->m;

	on_layer(g, LAYER_FRONT);
	smoke(g, LAYER_FRONT, town.seconds);
	laundry(g, town.seconds);
	lamps(g, LAYER_FRONT, town.seconds);
	gate_banner(g, paint, town.seconds);
	arms_banner(g, paint, town.flag.x, town.flag.y, 33, 21, town.seconds * 3.1f, cloth_light());
	lanterns(g, town.seconds);
	procession(g, LAYER_FRONT, town.seconds);
	people(g, paint, town.seconds);
	if (play.coins > 0 && seen(g, 975, 480, 175, 82)) {
		gate_coins(g);
	}
	doves(g);
	g->m = keep;
}

/* ---- The ship and the bank ---- */

/* The painted sail shares a picture with the hull. Expose the mast and shrouds
 * behind it, then gather each stripe toward the sloping yard. */
static const Image* furl(const Image* cog, const ArtFrame* f, float lift)
{
	u32 rope = color_alpha(ink(0), 0.82f);
	int i, j;
	int left = below((-25 - f->x) * town.zoom);
	int right = above((27 - f->x) * town.zoom);
	int bottom = below((-36 - f->y) * town.zoom);
	if (left < 0 || right > cog->w || bottom > cog->h || f->y > -96 || !image_fit(&rigged, cog->w, cog->h)) {
		return cog;
	}
	image_copy(&rigged, cog, 0);
	for (i = left; i < right; i++) {
		float x = ((float) i + 0.5f) / town.zoom + f->x;
		int top = below((-90.6f + 0.09f * x - f->y) * town.zoom);
		for (j = top; j < bottom; j++) {
			rigged.px[j * cog->w + i] = 0;
		}
	}
	gfx_reuse(&rig, &rigged, town.zoom);
	gfx_translate(&rig, -f->x, -f->y);
	beam(&rig, 3, -91, 3, -35, 4.2f, lit(HEX(0x422412), 0, 0));
	beam(&rig, 2, -91, 2, -35, 1.2f, lit(HEX(0x885531), 0, 0));
	for (i = -1; i <= 1; i += 2) {
		float side = (float) i;
		for (j = 0; j < 3; j++) {
			float reach = side * (5 + 3.2f * (float) j);
			beam(&rig, 3 + reach * 0.24f, -91, 3 + reach, -36, 0.72f, rope);
		}
		beam(&rig, 3, -100, 3 + side * 26, -74, 0.72f, rope);
	}
	for (j = 0; j < 10; j++) {
		float y = -40 - 5 * (float) j;
		float r = 11.4f + (y + 36) * 0.155f;
		beam(&rig, 3 - r, y, 3 + r, y, 0.48f, rope);
	}
	for (i = left; i < right; i++) {
		float x = ((float) i + 0.5f) / town.zoom + f->x;
		int top = below((-90.6f + 0.09f * x - f->y) * town.zoom);
		float gather = 1 - lift * (0.84f + 0.048f * (float) cos((x - 2) * 0.49f));
		for (j = top; j < bottom; j++) {
			int from = top + (int) ((float) (j - top) / gather);
			u32 pixel;
			if (from >= bottom) {
				break;
			}
			pixel = cog->px[from * cog->w + i];
			if (pixel >> 24) {
				rigged.px[j * cog->w + i] = pixel;
			}
		}
	}
	return &rigged;
}

/* The arms hang on the sail and take the light of the hour. */
static void ship_colors(Gfx* g, const Arms* arms, float seconds)
{
	u32 shine = cloth_light();
	u32 field = color_mul(tincture_color(arms->tincture[0]), shine);
	u32 other = color_mul(tincture_color(arms->charge_tincture), shine);
	float t;
	float lift = smooth(play.hoist);
	Matrix keep = g->m;

	if (lift > 0) {
		gfx_translate(g, 0, -91);
		gfx_scale(g, 1, 1 - 0.84f * lift);
		gfx_translate(g, 0, 91);
	}
	g->alpha = 0.9f * (1 - lift * lift);
	sail.design = arms;
	arms_draw(g, &sail, -10, -86, 24, shine, 3.6f + 0.5f * (float) sin(seconds * 0.6f));
	g->m = keep;
	g->alpha = 1;
	/* A pennant streams from the masthead. */
	gfx_move(g, 3, -124);
	for (t = 0; t <= 1; t += 0.125f) {
		gfx_line(g, 3 + t * 36, -124 + 2.6f * t * (float) sin(t * 7 - seconds * 5) + t * 1.5f);
	}
	for (t = 1; t >= 0; t -= 0.125f) {
		gfx_line(g, 3 + t * 36, -119 + 2.6f * t * (float) sin(t * 7 - seconds * 5) - t * 2);
	}
	gfx_fill_linear(g, 3, 0, field, 39, 0, other);
}

/* Mirrors a picture below a line of the window. The waves bend it like the rest of the river. */
static void mirror(Gfx* g, const Image* im, int left, int up, int line, float power, float seconds)
{
	int row;

	for (row = line > g->clip.y0 ? line : g->clip.y0; row < g->clip.y1; row++) {
		float d = (float) (row - line) / town.zoom;
		int from = line - up - 1 - (int) ((float) (row - line) * 1.08f);
		int shift = below(river_wave((float) row / town.zoom - WATER_Y, seconds) * town.zoom + 0.5f);
		float fade = power - d * 0.0042f;
		Box strip = box_cut(box_make(0, row, g->im->w, row + 1), g->clip);

		if (from < 0 || fade <= 0) {
			break;
		}
		if (from < im->h) {
			image_blend(g->im, im, left - shift, row - from, &strip, fade);
		}
	}
}

/* The cog of a merchant of the Hanse lies at anchor. */
/* Paints the ship as it lies now, for the drawing and its reflection. */
void life_ready(const Arms* arms)
{
	const Image* cog = town.picture + ART_SHIP;
	const ArtFrame* f = art_frame(ART_SHIP);
	float pad = (float) (int) (6 * town.zoom);

	if (!cog->px || !image_fit(&ship_picture, cog->w + 2 * (int) pad, cog->h + 2 * (int) pad)) {
		return;
	}
	image_clear(&ship_picture, 0);
	gfx_reuse(&ship_gfx, &ship_picture, town.zoom);
	gfx_translate(&ship_gfx, pad / town.zoom - f->x, pad / town.zoom - f->y + (float) sin(town.seconds * 0.9f));
	gfx_rotate(&ship_gfx, (float) sin(town.seconds * 0.7f + 1) * 0.013f);
	if (play.hoist > 0) {
		cog = furl(cog, f, smooth(play.hoist));
	}
	gfx_picture(&ship_gfx, cog, f->x, f->y);
	ship_colors(&ship_gfx, arms, town.seconds);
}

static void ship(Gfx* g, float x, float y, float seconds)
{
	const ArtFrame* f = art_frame(ART_SHIP);
	int pad = (int) (6 * town.zoom);
	int left = (int) ((x + f->x) * town.zoom) - pad;
	int up = (int) ((y + f->y) * town.zoom) - pad;
	int line = (int) ((y + 3) * town.zoom);
	Box above = box_cut(box_make(left - 20, up, left + ship_picture.w + 20, g->im->h), g->clip);

	if (!ship_picture.px || box_empty(&above)) {
		return;
	}
	mirror(g, &ship_picture, left, up, line, 0.62f, seconds);
	/* The hull presses a dark line into the water. */
	gfx_ellipse(g, x + 1, y + 3.4f, 52, 2.2f);
	gfx_fill(g, color_alpha(ink(0), 0.45f));
	above = g->clip;
	above.y1 = above.y1 < line + 1 ? above.y1 : line + 1;
	image_blend(g->im, &ship_picture, left, up, &above, 1);
	if (town.now.night > 0.3f) {
		light_glow(
			g,
			x + 57,
			y - 42,
			22,
			HEX(0xffa844),
			0.5f * town.now.night * (0.85f + 0.15f * noise1(seconds * 4, 7))
		);
		light_glow(g, x + 57 - river_wave(60, seconds), y + 44, 16, HEX(0xffa844), 0.2f * town.now.night);
	}
}

static float load_height(float seconds)
{
	float t = (float) fmod(seconds, 46);
	return smooth(clampf(t / 11, 0, 1)) - smooth(clampf((t - 17) / 12, 0, 1));
}

/* A landing below the crane, and the hoist that lowers barrels onto it. */
void life_pier(Gfx* g, float seconds)
{
	const Image* im = town.picture + ART_PIER;
	const ArtFrame* f = art_frame(ART_PIER);
	const Image* net = town.picture + ART_LOAD;
	const ArtFrame* n = art_frame(ART_LOAD);
	float x = PIER_X;
	int left = (int) ((x + f->x) * town.zoom);
	int up = (int) ((WATER_Y + f->y) * town.zoom);
	int line = (int) ((WATER_Y + 6) * town.zoom);
	/* Down, wait, up, and a long rest. */
	float low = load_height(seconds);
	float lift = smooth(clampf(1.5f - (float) fabs(play.winch - 1.5f), 0, 1));
	float hx = hook_at.x + town.off[LAYER_FRONT] + 0.8f * (float) sin(seconds * 1.1f) * (0.4f + low);
	float hy;
	Box above;
	int i;

	if (!im->px || !seen(g, x + f->x - 10, hook_at.y - 4, 130, SCENE_H - hook_at.y)) {
		return;
	}
	low += (play.load - low) * lift;
	hy = hook_at.y + 12 + low * (WATER_Y - 36 - hook_at.y - 12);
	mirror(g, im, left, up, line, 0.62f, seconds);
	above = g->clip;
	above.y1 = above.y1 < line + 1 ? above.y1 : line + 1;
	image_blend(g->im, im, left, up, &above, 1);
	/* Each pile parts the water. */
	if (seen(g, x - 46, WATER_Y + 3, 92, 7)) {
		for (i = 0; i < 6; i++) {
			float px = x - 40 + 16 * (float) i;
			float r = 3.4f + 0.7f * (float) sin(seconds * 1.7f + (float) i);

			gfx_ellipse(g, px, WATER_Y + 6.4f, r, 0.9f);
			gfx_stroke(g, 0.5f, color_alpha(color_mix(town.now.sky[3], HEX(0xffffff), 0.3f), 0.4f));
		}
	}
	beam(g, hook_at.x + town.off[LAYER_FRONT], hook_at.y, hx, hy + 5, 0.7f, lit(HEX(0x8a7550), 0, 0.2f));
	gfx_picture(g, net, hx + n->x, hy + n->y + 3.4f);
	if (town.now.night > 0.3f) {
		float a = 0.8f + 0.2f * noise1(seconds * 3, 63);

		light_glow(g, x + 36, WATER_Y - 28, 32, HEX(0xffa040), 0.5f * a * town.now.night);
		light_glow(g, x + 36, WATER_Y - 28, 7, HEX(0xffe0a0), 0.6f * a * town.now.night);
		light_glow(g, x + 36 - river_wave(40, seconds), WATER_Y + 42, 18, HEX(0xffa040), 0.24f * a * town.now.night);
	}
}

/* A heron fishes at the bank. It looks around now and then. */
static void heron(Gfx* g, float x, float y, float seconds)
{
	u32 grey = lit(HEX(0xa9b4bf), 0, 0);
	u32 dark = lit(HEX(0x46505e), 0, 0.1f);
	u32 white = lit(HEX(0xf2efe6), 0, 0);
	float look = smooth(clampf(3 * (float) sin(seconds * 0.23f) - 1.6f, 0, 1));
	float strike = smooth(clampf(1 - (float) fabs(play.strike - 0.73f) * 4, 0, 1));
	float hx = x - 15 - 5 * look - (16 - 5 * look) * strike;
	float hy = y - 57 + 9 * look + (9 - 9 * look) * strike;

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

/* Butterflies in the sun, fireflies after dark. */
static void meadow(Gfx* g)
{
	int i;
	for (i = 0; i < 16; i++) {
		float age = 3 - play.flock - 0.035f * (float) i;
		float a = (float) i * 2.4f;
		float x, y, w, fade;
		if (age <= 0 || age >= 2.45f) {
			continue;
		}
		x = play.nest.x + age * 42 * (float) sin(a) + 7 * (float) sin(7 * age + a);
		y = play.nest.y - age * (37 + 13 * (float) cos(a)) + 5 * (float) cos(6 * age + a);
		if (!seen(g, x - 12, y - 12, 24, 24)) {
			continue;
		}
		fade = clampf((2.45f - age) * 2, 0, 1);
		if (town.now.night > 0.5f) {
			light_glow(g, x, y, 11, HEX(0xebff50), fade * (0.65f + 0.35f * (float) sin(a + 10 * age)));
			gfx_ellipse(g, x, y, 1.4f, 1.4f);
			gfx_fill(g, color_alpha(HEX(0xffffc8), fade));
		}
		else {
			Matrix keep = g->m;
			u32 wing = color_alpha(i % 3 == 0 ? HEX(0x75d6ff) : i % 3 == 1 ? HEX(0xffb025) : HEX(0xfffadc), fade);
			int j;
			gfx_translate(g, x, y);
			gfx_rotate(g, 0.7f * (float) sin(a + 6 * age));
			w = 0.3f + 2 * (float) fabs(sin(age * 18 + a));
			for (j = -1; j <= 1; j += 2) {
				gfx_ellipse(g, (float) j * w, -1, w, 2.6f);
				gfx_fill(g, wing);
				gfx_ellipse(g, (float) j * w * 0.72f, 1.5f, w * 0.72f, 1.6f);
				gfx_fill(g, wing);
			}
			beam(g, 0, -2, 0, 2, 1, color_alpha(INK, fade));
			g->m = keep;
		}
	}
}

/* The near bank closes the picture in the corner. The wind bends its reeds, not its ground. */
static void reeds(Gfx* g, float seconds)
{
	const Image* im = town.picture + ART_BANK;
	const ArtFrame* f = art_frame(ART_BANK);
	float left = 1062 + f->x;
	float up = 704 + f->y;
	Box b = g->clip;
	int x;
	int y;
	int x0 = (int) (left * town.zoom);
	int y0 = (int) (up * town.zoom);
	int ground = im->h * 2 / 3;

	if (!im->px || !seen(g, left - 6, up, 320, 140)) {
		return;
	}
	if (seen(g, 952, 620, 80, 74)) {
		heron(g, 1003, 686, seconds);
	}
	b.y0 = b.y0 > y0 ? b.y0 : y0;
	for (y = b.y0; y < b.y1 && y - y0 < im->h; y++) {
		float tall = clampf((float) (0.66f * (float) im->h - (float) (y - y0)) / town.zoom, 0, 90);
		float sway = tall * tall * 0.0011f *
					 ((float) sin(seconds * 0.9f + tall * 0.02f) + 0.6f * noise1(seconds * 0.5f, 33) - 0.3f);
		float at = left * town.zoom + sway * town.zoom;
		int whole = below(at);
		float part = at - (float) whole;
		Box row = b;

		row.y0 = y;
		/* The ground below the reeds stands still. Draw it in one pass. */
		row.y1 = tall > 0 ? y + 1 : b.y1;
		/* Two shares of the row stand for a shift by a part of a pixel. */
		image_blend(g->im, im, whole, y0, &row, 1);
		if (part > 0.06f) {
			image_blend(g->im, im, whole + 1, y0, &row, part);
		}
		if (tall <= 0) {
			break;
		}
	}
	/* Only the bottom third can extend the grass to the window edge. */
	if (b.y1 <= y0 + ground + 1) {
		return;
	}
	for (x = g->clip.x0 > x0 ? g->clip.x0 : x0; x < g->clip.x1 && x < x0 + im->w; x++) {
		const u32* column = im->px + x - x0;
		int foot = im->h - 1;

		while (foot > ground && column[foot * im->w] >> 24 < 250) {
			foot--;
		}
		if (foot <= ground) {
			continue;
		}
		for (y = b.y0 > y0 + foot ? b.y0 : y0 + foot; y < b.y1; y++) {
			int from = 2 * foot - (y - y0) - 2;

			if (from > 0) {
				g->im->px[y * g->im->w + x] =
					0xff000000u | (color_mul(column[from * im->w], HEX(0xc4c4c4)) & 0xffffffu);
			}
		}
	}
}

void life_bank(Gfx* g, float seconds)
{
	reeds(g, seconds);
	if (play.flock > 0) {
		meadow(g);
	}
}

/* ---- On the river ---- */

/* The body and its reflection overlap near the waterline. Outside
 * that strip only one of them can reach the current drawing band. */
static int water_side(const Gfx* g, float y, float overlap, int reflection)
{
	return reflection ? (y - overlap) * town.zoom < g->clip.y1 : (y + overlap) * town.zoom > g->clip.y0;
}

/* The mallard keeps to the open water in front of the swans. */
#define DUCK_Y 698.0f
static float duck_x(float seconds)
{
	return 810 + 85 * (float) sin(seconds * 0.12f);
}

static void mallard(Gfx* g)
{
	float x = duck_x(town.seconds);
	float dir = cos(town.seconds * 0.12f) < 0 ? -1.0f : 1.0f;
	float bob = (float) sin(town.seconds * 2.7f);
	float t = 1 - play.quack;
	float call = clampf(1 - (float) fabs((t < 0.4f ? t : t - 0.5f) - 0.14f) * 7, 0, 1);
	float h = -15 + bob - 4 * call;
	Matrix keep = g->m;
	u32 cream = lit(HEX(0xfff3ce), 0, 0);
	u32 bill = lit(HEX(0xffbe27), 0, 0);
	u32 dark = lit(HEX(0x172a30), 0, 0);
	int flip;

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

static void swan(Gfx* g, float x, float y, float s, float call, float seconds, int young)
{
	Matrix keep = g->m;
	u32 white = lit(young ? HEX(0xb9ab98) : HEX(0xf4f1e8), 0, 0);
	u32 shade = lit(young ? HEX(0x8b7d6c) : HEX(0xaab6c4), 0, 0.04f);
	float bob = 0.4f * (float) sin(seconds * 1.7f + x * 0.1f);
	/* The large one keeps watch and dips its head at times, the other one rests. */
	const Neck* one = young ? &neck_young : s > 1.2f ? &neck_up : &neck_rest;
	const Neck* two = young ? &neck_young : s > 1.2f ? &neck_down : &neck_up;
	float dip = smooth(clampf(4 * (float) sin(seconds * 0.21f + s * 9) - 2.2f, 0, 1));
	Point h = point_mix(one->head, two->head, dip);
	Point b0 = point_mix(one->bend[0], two->bend[0], dip);
	Point b1 = point_mix(one->bend[1], two->bend[1], dip);
	float drop = !young && s > 1.2f ? 2.2f * dip : 0;
	int flip;

	if (call > 0) {
		float lift = (float) sin(call * PI);
		h = point_mix(h, neck_up.head, lift);
		h.y -= 4 * lift;
		b0 = point_mix(b0, neck_up.bend[0], lift);
		b1 = point_mix(b1, neck_up.bend[1], lift);
		drop *= 1 - lift;
	}

	for (flip = 1; flip >= 0; flip--) {
		/* The mirrored bird sways with the waves. */
		float sway = flip ? 0.7f * (float) sin(seconds * 2.3f + x * 0.2f) : 0;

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
			/* The folded wing, its shadow and three rows of feathers. */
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
		gfx_move(g, 5, -2.8f);
		gfx_cubic(g, b0.x + sway, b0.y, b1.x - sway, b1.y, h.x - 0.4f, h.y);
		gfx_pen(g, 3, 1.9f, 1.9f, white);
		gfx_ellipse(g, h.x + 0.2f, h.y - 0.1f, 1.8f, 1.35f);
		gfx_fill(g, white);
		gfx_move(g, h.x + 1.2f, h.y - 0.7f);
		gfx_line(g, h.x + 4.4f - drop * 0.5f, h.y + 0.9f + drop);
		gfx_line(g, h.x + 1.1f, h.y + 0.9f);
		gfx_fill(g, lit(young ? HEX(0x4a4440) : HEX(0xe0802a), 0, 0));
		if (!young) {
			/* The black patch between the bill and the eye. */
			gfx_move(g, h.x + 0.5f, h.y - 0.6f);
			gfx_quad(g, h.x + 1.5f, h.y - 1.2f, h.x + 2, h.y - 0.2f);
			gfx_quad(g, h.x + 1.4f, h.y + 0.1f, h.x + 0.5f, h.y - 0.6f);
			gfx_fill(g, ink(0));
		}
		g->m = keep;
	}
	g->alpha = 1;
	/* A ring of light where the bird meets the water. */
	gfx_move(g, x - 9 * s, y + 0.5f);
	gfx_quad(g, x, y + 2.2f * s, x + 8 * s, y + 0.4f);
	gfx_pen(g, 0.2f, 0.7f, 0.2f, color_alpha(white, 0.5f));
}

static float swan_x(int i, float seconds)
{
	return wrap(690 + seconds * 3.1f + (float) (i == 0 ? 0 : i == 1 ? -28 : -44 - i * 9), 590, 1240);
}

static float swan_y(int i, float seconds)
{
	return 664 + (float) (i * 5 % 9) + 2 * (float) sin(seconds * 0.2f + (float) i);
}

static int swan_at(float x, float y)
{
	int best = -1;
	float distance = 1000;
	int i;

	for (i = 0; i < 5; i++) {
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

static float boat_x(float seconds)
{
	return wrap(1130 - (seconds + play.lead) * 8.5f, 570, 1290);
}

#define BOAT_Y (WATER_Y + 62.0f)

/* A ferryman stands at the oar and brings a traveler across. */
static void rowing_boat(Gfx* g, float seconds)
{
	Matrix keep = g->m;
	float x = boat_x(seconds);
	float y = BOAT_Y + 0.6f * (float) sin(seconds * 1.3f);
	float stroke = (seconds + play.lead) * 2.2f;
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

static float fish_at = 5; /* seconds until the next leap */
static float fish_x = 960;
static float fish_dir = 1;

static Point fish_position(float t)
{
	Point p;

	p.x = fish_x + fish_dir * (t - 0.45f) * 34;
	p.y = 640 - 72 * t * (0.9f - t) * 1.4f;
	/* The extra arc starts at the catch and lands at the original splash. */
	if (play.gold > 0) {
		p.y -= 220 * fish_at * (play.gold - fish_at);
	}
	return p;
}

static void fish(Gfx* g)
{
	float t = 0.9f - fish_at;
	Point p;
	float a;
	Matrix keep = g->m;

	if (t < 0 || t > 0.9f) {
		return;
	}
	p = fish_position(t);
	if (play.gold > 0) {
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
	if (play.gold > 0) {
		gfx_fill_linear(g, 0, -2, HEX(0xf58616), 0, 2, HEX(0xfff5ac));
	}
	else {
		gfx_fill_linear(g, 0, -2, lit(HEX(0x6c8a96), 0, 0), 0, 2, lit(HEX(0xe9eef0), 0, 0));
	}
	g->m = keep;
}

/* Whether the hoist passes `at` of its 46 seconds in this step. */
static int hoist_at(float at, float step)
{
	float t = (float) fmod(town.seconds, 46);

	return t >= at && t - step < at;
}

/* Work goes on: the crane, a smith by day, a goose now and then. */
static void noises(float step)
{
	static float smith_in = 9;
	static float goose_in = 21;
	static int blows;

	if (hoist_at(0.2f, step) || hoist_at(17.2f, step)) {
		sound_play(SOUND_CRANE, 0.2f, sound_pan(1124));
	}
	smith_in -= step;
	if (smith_in < 0) {
		blows = blows > 0 ? blows - 1 : 5;
		smith_in = blows ? 0.62f : 11 + (float) fmod(town.seconds * 7.3f, 14);
		if (town.now.night < 0.3f && town.rain < 0.3f) {
			sound_play(SOUND_SMITH, blows % 3 ? 0.07f : 0.1f, 0.35f);
		}
	}
	goose_in -= step;
	if (goose_in < 0) {
		goose_in = 26 + (float) fmod(town.seconds * 5.1f, 30);
		if (town.now.night < 0.5f) {
			sound_play(SOUND_GOOSE, 0.13f, 0.1f);
		}
	}
}

int life_at(float x, float y)
{
	const Image* bank = town.picture + ART_BANK;
	const ArtFrame* f = art_frame(ART_BANK);
	int bx = (int) ((x - 1062 - f->x) * town.zoom);
	int by = (int) ((y - 704 - f->y) * town.zoom);

	if ((fabs(x - SHIP_X) < 58 && y > 546 && y < 591) || (fabs(x - SHIP_X) < 30 && y > 488 && y <= 546) ||
		(x > SHIP_X - 6 && x < SHIP_X + 40 && y > 456 && y < 489)) {
		return ON_SHIP;
	}
	if (y <= WATER_Y + 3) {
		if (fabs(x - town.off[LAYER_BACK] - cat_x()) < 15 && fabs(y - cat_y() + 10) < 15) {
			return ON_CAT;
		}
		return chimney_at(x, y) >= 0 ? ON_CHIMNEY : ON_NOTHING;
	}
	if ((x > 967 && x < 1000 && y > 621 && y < 647) || (x > 990 && x < 1027 && y > 645 && y < 665)) {
		return ON_HERON;
	}
	if (bank->px && bx >= 0 && bx < bank->w && by >= 0 && (by >= bank->h || bank->px[by * bank->w + bx] >> 24 > 128)) {
		return ON_REEDS;
	}
	if (y > BOAT_Y - 23 && y < BOAT_Y + 8 && fabs(x - boat_x(town.seconds)) < 28) {
		return ON_BOAT;
	}
	if (y > DUCK_Y - 25 && y < DUCK_Y + 7 && fabs(x - duck_x(town.seconds)) < 24) {
		return ON_DUCK;
	}
	if (y > 635 && y < 683 && swan_at(x, y) >= 0) {
		return ON_SWAN;
	}
	if (fish_at > 0 && fish_at <= 0.9f && play.gold == 0) {
		Point p = fish_position(0.9f - fish_at);

		if (fabs(x - p.x) < 13 && fabs(y - p.y) < 11) {
			return ON_FISH;
		}
	}
	if (y < 578 && fabs(x - PIER_X) < 49) {
		return ON_NOTHING;
	}
	return ON_WATER;
}

void life_click(int what, float x, float y)
{
	int i;

	switch (what) {
	case ON_FISH:
		play.gold = fish_at;
		sparks_gold(x, y, 18, 52);
		sound_play(SOUND_STAR, 0.48f, sound_pan(x));
		break;
	case ON_WINDOW:
		play.knock = 4;
		play.door.x = x;
		play.door.y = y;
		sound_play(SOUND_CHIME, 0.42f, sound_pan(x));
		break;
	case ON_SHIP:
		play.raised = !play.raised;
		sound_play(play.raised ? SOUND_CRANE : SOUND_UNROLL, 0.52f, sound_pan(x));
		ripple(SHIP_X + 48, 591);
		break;
	case ON_CAT:
		if (play.leap <= 0) {
			play.leap = 1;
		}
		sound_play(SOUND_CAT, 0.7f, sound_pan(x));
		break;
	case ON_GATE:
		play.coins = 2;
		sparks_gold(x, y, 24, 72);
		sound_play(SOUND_CHEST, 0.7f, sound_pan(x));
		break;
	case ON_CLOCK:
		play.clock = 2.5f;
		sound_play(SOUND_CHIME, 0.62f, sound_pan(x));
		break;
	case ON_REEDS:
		play.flock = 3;
		play.nest.x = x;
		play.nest.y = y;
		sound_play(SOUND_LEAF, 0.54f, sound_pan(x));
		break;
	case ON_CHIMNEY:
		i = chimney_at(x, y);
		if (i >= 0) {
			play.heart[i] = 2.5f;
			sound_play(SOUND_SMITH, 0.42f, sound_pan(x));
		}
		break;
	case ON_WATER:
		river_splash(x, y);
		ripple(x, y);
		break;
	case ON_DUCK:
		play.quack = 1;
		sound_play(SOUND_QUACK, 0.72f, sound_pan(x));
		river_touch(duck_x(town.seconds), DUCK_Y, 2);
		ripple(duck_x(town.seconds), DUCK_Y);
		break;
	case ON_SWAN:
		i = swan_at(x, y);
		if (i >= 0) {
			play.honk[i] = 1;
			sound_play(SOUND_GOOSE, 0.5f, sound_pan(x));
			river_touch(swan_x(i, town.seconds), swan_y(i, town.seconds), 2);
			ripple(swan_x(i, town.seconds), swan_y(i, town.seconds));
		}
		break;
	case ON_HERON:
		play.strike = 1;
		break;
	case ON_BOAT:
		play.hurry = 2;
		river_splash(boat_x(town.seconds) + 18, BOAT_Y + 4);
		ripple(boat_x(town.seconds) + 18, BOAT_Y + 4);
		break;
	case ON_CRANE:
		if (play.winch <= 0) {
			play.load = load_height(town.seconds) > 0.5f ? 0.0f : 1.0f;
			play.winch = 3;
			sound_play(SOUND_CRANE, 0.42f, sound_pan(x));
		}
		break;
	case ON_MILL:
		play.gust = 3;
		sound_play(SOUND_SLIDE, 0.38f, sound_pan(x));
		break;
	default:
		break;
	}
}

static void reactions(float step)
{
	int i;

	for (i = 0; i < RINGS; i++) {
		if (play.ring[i].left > 0) {
			play.ring[i].left -= step;
		}
	}
	for (i = 0; i < 5; i++) {
		play.honk[i] = clampf(play.honk[i] - step, 0, 1);
	}
	play.hoist = clampf(play.hoist + (play.raised ? step : -step), 0, 1);
	play.leap = clampf(play.leap - step, 0, 1);
	play.coins = clampf(play.coins - step, 0, 2);
	play.clock = clampf(play.clock - step, 0, 2.5f);
	play.knock = clampf(play.knock - step, 0, 4);
	play.flock = clampf(play.flock - step, 0, 3);
	for (i = 0; i < town.smokes; i++) {
		play.heart[i] = clampf(play.heart[i] - step, 0, 2.5f);
	}
	play.quack = clampf(play.quack - step, 0, 1);
	play.winch = clampf(play.winch - step, 0, 3);
	if (play.gust > 0) {
		play.angle = wrap(play.angle + step * play.gust * 1.7f, 0, 2 * PI);
		play.gust -= step;
	}
	if (play.hurry > 0) {
		play.lead += step * play.hurry * 1.6f;
		play.hurry -= step;
	}
	if (play.strike > 0) {
		play.strike -= step;
		if (play.strike <= 0.73f && play.strike + step > 0.73f) {
			play.gold = 0;
			fish_x = 942;
			fish_at = 0.9f;
			fish_dir = -1;
			river_splash(957, 640);
			ripple(957, 640);
		}
	}
}

void life_wake(float seconds)
{
	int i;

	river_touch(duck_x(seconds), DUCK_Y, 0.23f);
	river_touch(boat_x(seconds) - 24, BOAT_Y + 3, 0.5f);
	river_touch(
		boat_x(seconds) + 17 + 5 * (float) cos((seconds + play.lead) * 2.2f),
		BOAT_Y + 4,
		0.7f * clampf((float) sin((seconds + play.lead) * 2.2f), 0, 1)
	);
	for (i = 0; i < 2; i++) {
		river_touch(swan_x(i, seconds) + 7, swan_y(i, seconds) + 1, 0.28f);
	}
}

void life_stir(float step)
{
	noises(step);
	reactions(step);

	if (doves_out >= 0) {
		doves_out += step;
	}
	if (town.ring > 0) {
		town.ring -= step;
	}
	fish_at -= step;
	if (fish_at < 0.9f && fish_at + step >= 0.9f && fish_dir > 0) {
		fish_x = 700 + (float) fmod(town.seconds * 137, 420);
		river_splash(fish_x - 15, 640);
	}
	if (fish_at < 0) {
		float landing = fish_x + fish_dir * 15;

		river_splash(landing, 640);
		if (play.gold > 0) {
			play.gold = 0;
			ripple(landing, 640);
			sparks_gold(landing, 640, 30, 86);
		}
		fish_dir = 1;
		fish_at = 7 + (float) fmod(town.seconds * 3.7f, 9);
	}
}

void life_river(Gfx* g)
{
	int i;

	if (seen(g, 0, WATER_Y, SCENE_W, SCENE_H - WATER_Y)) {
		ripples(g);
	}
	ship(g, SHIP_X, WATER_Y + 20, town.seconds);
	life_pier(g, town.seconds);
	fish(g);
	/* The ferry lantern is the highest point of the remaining draws. */
	if (g->clip.y1 <= (BOAT_Y - 41) * town.zoom) {
		return;
	}
	for (i = 0; i < 5; i++) {
		float x = swan_x(i, town.seconds);
		float y = swan_y(i, town.seconds);
		float reach = i < 2 ? 28.0f : play.honk[i] > 0 ? 15.0f : 9.0f;

		if (seen(g, x - 17, y - reach, 40, 2 * reach)) {
			swan(g, x, y, i == 0 ? 1.28f : i == 1 ? 1.12f : 0.62f, play.honk[i], town.seconds, i > 1);
		}
	}
	rowing_boat(g, town.seconds);
	if (seen(g, 699, DUCK_Y - 26, 222, 48)) {
		mallard(g);
	}
}

void life_free(void)
{
	memset(&play, 0, sizeof(play));
	gfx_end(&rig);
	image_free(&rigged);
	gfx_end(&ship_gfx);
	arms_end(&sail);
	image_free(&ship_picture);
}
