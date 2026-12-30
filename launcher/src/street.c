#include "street.h"

#include "light.h"
#include "town_map.h"

#include <math.h>

/* How long each surprise lasts, in seconds. */
#define HEART_TIME 2.5f
#define SPIN_TIME 2.5f
#define COIN_TIME 2
#define GUST_TIME 3

/* What is left of them. */
static float heart[SMOKES];
static float spin;
static float coins;
static float gust;
static float leap; /* of the cat, 1 to 0 */

static float sail_angle; /* what the gusts have added */

/* ---- The mill, the bells and the clock ---- */

void mill_draw(Gfx* g)
{
	const ArtFrame* f = art_frame(ART_SAILS);
	Matrix keep = g->m;

	if (!seen(g, town.mill.x - 34, town.mill.y - 34, 68, 68)) {
		return;
	}
	gfx_translate(g, town.mill.x, town.mill.y);
	gfx_rotate(g, town.seconds * 0.42f + sail_angle);
	gfx_scale(g, 0.8f, 0.8f);
	gfx_picture(g, town.picture + ART_SAILS, f->x, f->y);
	g->m = keep;
}

static void bell(Gfx* g, float x, float y, float swing)
{
	Matrix keep = g->m;
	Box clip = g->clip;
	u32 bronze = lit(HEX(0xb98a3c), 0.1f, 0);
	u32 dark = lit(HEX(0x3d2a12), 0.1f, 0);
	u32 shine = lit(HEX(0xffe3a0), 0.1f, 0);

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

void bells_draw(Gfx* g)
{
	int i;

	for (i = 0; i < 4; i++) {
		float x = town.bell[i].x;
		float y = town.bell[i].y;

		if (seen(g, x - 14, y - 10, 28, 40)) {
			float swing = 0.7f * (float) sin(town.seconds * 5.2f + (float) i * 1.3f) * clampf(town.ring, 0, 1);

			bell(g, x, y, town.ring > 0 ? swing : 0);
		}
	}
}

void clock_draw(Gfx* g)
{
	float x = town.clock.x;
	float y = town.clock.y;
	float m = (float) town.clock_minute * PI / 30 - PI / 2;
	float h = ((float) town.clock_hour + (float) town.clock_minute / 60) * PI / 6 - PI / 2;

	if (!seen(g, x + town.off[LAYER_BACK] - 21, y - 21, 42, 42)) {
		return;
	}
	if (spin > 0) {
		float t = 1 - spin / SPIN_TIME;
		float turn = smooth(t) * 2 * PI;

		h += turn;
		m += 12 * turn;
		light_glow(g, x, y, 20, HEX(0xffb642), 0.66f * (float) sin(t * PI));
	}
	beam(g, x, y, x + 7 * (float) cos(m), y + 7 * (float) sin(m), 1, INK);
	beam(g, x, y, x + 4.6f * (float) cos(h), y + 4.6f * (float) sin(h), 1.5f, INK);
}

/* ---- Chimneys ---- */

int chimney_at(float x, float y)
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
	float t = 1 - heart[i] / HEART_TIME;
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

void smoke_draw(Gfx* g, int layer)
{
	u32 c = color_mix(color_mix(HEX(0xd9d4cf), town.now.haze, 0.35f), HEX(0x2a3354), town.now.night * 0.4f);
	int i;
	int k;

	for (i = 0; i < town.smokes; i++) {
		if (town.smoke_layer[i] == layer && heart[i] > 0 &&
			seen(g, town.smoke[i].x + town.off[layer] - 34, town.smoke[i].y - 80, 90, 94)) {
			smoke_heart(g, i);
		}
		/* The puffs rise 52 units and grow to just under 12 units in radius. */
		if (town.smoke_layer[i] != layer || (town.smoke[i].y - 64) * town.zoom >= g->clip.y1 ||
			(town.smoke[i].y + 12) * town.zoom <= g->clip.y0) {
			continue;
		}
		for (k = 0; k < 6; k++) {
			float t = (float) fmod(town.seconds * 0.11f + (float) k / 6 + (float) i * 0.37f, 1);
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

/* ---- The cat ---- */

static float cat_x(void)
{
	return 769 + 28 * (float) sin(PI * leap);
}

static float cat_y(void)
{
	return 346 - 34 * (float) fabs(sin(2 * PI * leap));
}

int cat_at(float x, float y)
{
	return fabs(x - town.off[LAYER_BACK] - cat_x()) < 15 && fabs(y - cat_y() + 10) < 15;
}

void cat_draw(Gfx* g)
{
	Matrix keep = g->m;
	float flick = 3 * (float) sin(town.seconds * 2.6f);
	float stretch = (346 - cat_y()) / 34;
	u32 fur = lit(HEX(0x241c22), 0, 0);
	int i;

	if (!seen(g, 745 + town.off[LAYER_BACK], 288, 80, 62)) {
		return;
	}
	gfx_translate(g, cat_x(), cat_y());
	if (leap > 0 && leap < 0.5f) {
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

/* ---- In the street ---- */

void laundry_draw(Gfx* g)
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
		float blow = 1.6f * (float) sin(town.seconds * 2.1f + (float) i * 0.8f) + 1.2f;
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

void banner_draw(Gfx* g, ArmsPaint* paint)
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
	sway = 1.4f * (float) sin(town.seconds * 1.1f);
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

void glints_draw(Gfx* g)
{
	int i;
	float power = (1 - clampf(town.now.night * 1.4f, 0, 1)) * (1 - town.rain) * (1 - town.dim);

	if (power < 0.05f) {
		return;
	}
	for (i = 0; i < GOLD_AT_COUNT; i++) {
		float a = (float) sin(town.seconds * 0.7f + (float) i * 1.9f);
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

void lanterns_draw(Gfx* g)
{
	int i;
	float power = town.now.night > town.dim ? town.now.night : town.dim;

	if (power < 0.1f) {
		return;
	}
	for (i = 0; i < LANTERNS; i++) {
		float a = 0.8f + 0.2f * noise1(town.seconds * 3 + (float) i * 9, 50 + i);

		light_glow(g, town.lantern[i].x, town.lantern[i].y, 34, HEX(0xffa040), 0.46f * a * power);
		light_glow(g, town.lantern[i].x, town.lantern[i].y, 7, HEX(0xffe0a0), 0.6f * a * power);
	}
	for (i = 0; i < 2; i++) {
		float a = 0.7f + 0.3f * noise1(town.seconds * 5 + (float) i * 5, 90 + i);

		light_glow(g, torch_at[i].x, torch_at[i].y, 20, HEX(0xff9430), 0.5f * a * power);
	}
}

/* Coins tumble from the gate, bounce once on the quay and roll away. */
void coins_draw(Gfx* g)
{
	int i;

	if (coins <= 0 || !seen(g, 975, 480, 175, 82)) {
		return;
	}
	for (i = 0; i < 13; i++) {
		float t = COIN_TIME - coins - 0.045f * (float) i;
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

/* ---- Clicks and time ---- */

void cat_leap(void)
{
	if (leap <= 0) {
		leap = 1;
	}
}

void chimney_heart(int chimney)
{
	heart[chimney] = HEART_TIME;
}

void clock_spin(void)
{
	spin = SPIN_TIME;
}

void gate_spill(void)
{
	coins = COIN_TIME;
}

void mill_gust(void)
{
	gust = GUST_TIME;
}

void street_step(float step)
{
	int i;

	leap = clampf(leap - step, 0, 1);
	coins = clampf(coins - step, 0, COIN_TIME);
	spin = clampf(spin - step, 0, SPIN_TIME);
	for (i = 0; i < town.smokes; i++) {
		heart[i] = clampf(heart[i] - step, 0, HEART_TIME);
	}
	if (gust > 0) {
		sail_angle = wrap(sail_angle + step * gust * 1.7f, 0, 2 * PI);
		gust -= step;
	}
	if (town.ring > 0) {
		town.ring -= step;
	}
}
