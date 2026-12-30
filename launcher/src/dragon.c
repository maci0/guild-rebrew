#include "dragon.h"

#include "light.h"
#include "sound.h"

#include <math.h>

static float coming; /* seconds until it comes, below 0 while it flies */
static int summoned;
static float frost; /* seconds that it still breathes frost */

typedef struct {
	float seconds; /* since it came */
	float x;
	float y;
	float scale;
	float flap; /* of the wings, -1 to 1 */
	float wag;
	u32 skin;
	u32 rim;
} Dragon;

/* Where it flies now. The cursor and the painter follow the same flight. Returns 0 if it does not. */
static int flight(Dragon* d)
{
	float t = -coming;

	if (t <= 0 || (!summoned && (town.now.night < 0.7f || town.rain > 0.3f))) {
		return 0;
	}
	if (summoned) {
		float rise = smooth(clampf(t / 1.8f, 0, 1));

		d->x = 1156 - t * 66;
		d->y = 276 - 75 * rise + 10 * (float) sin(t * 1.8f);
		d->scale = 0.28f + 0.64f * rise;
	}
	else {
		d->x = town.lamp_x + 330 - t * 66;
		d->y = town.lamp_y - 4 + 13 * (float) sin(t * 0.9f);
		d->scale = 0.92f;
	}
	d->seconds = t;
	return 1;
}

/* ---- The body ---- */

/* One wing: an arm, three fingers and the skin between them, which hangs in three scallops. */
static void draw_wing(Gfx* g, float flap, u32 skin, u32 bone)
{
	float up = -34 * flap;
	Point elbow;
	Point tip[4];
	int i;

	elbow.x = -11;
	elbow.y = up * 0.42f - 5;
	tip[0].x = 4;
	tip[0].y = up * 1.08f - 9;
	tip[1].x = 25;
	tip[1].y = up * 0.86f + 1;
	tip[2].x = 27;
	tip[2].y = up * 0.36f + 7;
	tip[3].x = 14;
	tip[3].y = 4;
	gfx_move(g, -9, -1);
	gfx_quad(g, -13, up * 0.2f - 3, elbow.x, elbow.y);
	gfx_quad(g, -7, up * 0.9f - 8, tip[0].x, tip[0].y);
	for (i = 1; i < 4; i++) {
		/* The skin is pulled toward the elbow between two fingers. */
		float mx = (tip[i - 1].x + tip[i].x) / 2;
		float my = (tip[i - 1].y + tip[i].y) / 2;

		gfx_quad(g, mx + (elbow.x - mx) * 0.36f, my + (elbow.y - my) * 0.36f, tip[i].x, tip[i].y);
	}
	gfx_quad(g, 2, 5, -9, -1);
	gfx_fill(g, skin);
	for (i = 0; i < 3; i++) {
		gfx_move(g, elbow.x, elbow.y);
		gfx_quad(g, (elbow.x + tip[i].x) / 2, (elbow.y + tip[i].y) / 2 - 2.4f, tip[i].x, tip[i].y);
		gfx_pen(g, 1.8f, 1.1f, 0.4f, bone);
	}
	gfx_move(g, -8, 0);
	gfx_quad(g, -13, up * 0.2f - 2, elbow.x, elbow.y);
	gfx_pen(g, 3.2f, 2.2f, 1.8f, bone);
	/* The claw of the thumb. */
	gfx_move(g, elbow.x + 0.6f, elbow.y);
	gfx_quad(g, elbow.x - 2.4f, elbow.y - 1, elbow.x - 3.4f, elbow.y - 4);
	gfx_pen(g, 1.3f, 0.9f, 0.3f, bone);
}

/* The tail runs out into a thin whip with a barb. */
static void draw_tail(Gfx* g, const Dragon* d)
{
	gfx_move(g, 8, 1.4f);
	gfx_cubic(g, 22, -4, 34, 9 + 3 * (float) sin(d->seconds * 3 + 1), 58, 1 + 6 * d->wag);
	gfx_pen(g, 6.6f, 2.9f, 0.7f, d->skin);
	gfx_move(g, 65, -0.4f + 6.6f * d->wag);
	gfx_line(g, 57, -2.8f + 6 * d->wag);
	gfx_quad(g, 59, 1 + 6 * d->wag, 56.4f, 4.4f + 6 * d->wag);
	gfx_fill(g, d->skin);
}

/* Hind legs trail under the body. */
static void draw_legs(Gfx* g, const Dragon* d)
{
	int i;

	for (i = 0; i < 2; i++) {
		float o = i ? 0.0f : 4.6f;
		float kick = 1.2f * (float) sin(d->seconds * 5.4f + 1 + (float) i);
		u32 limb = i ? d->skin : color_mix(d->skin, town.now.sky[1], 0.16f);

		gfx_move(g, 5 + o, 2);
		gfx_quad(g, 6 + o, 8, 12 + o, 8.6f + kick);
		gfx_pen(g, 4.4f, 3, 1.7f, limb);
		gfx_move(g, 12 + o, 8.4f + kick);
		gfx_line(g, 18 + o, 10.6f + kick);
		gfx_pen(g, 1.7f, 1.3f, 1, limb);
		gfx_move(g, 17 + o, 10 + kick);
		gfx_line(g, 21.4f + o, 10.4f + kick);
		gfx_line(g, 18 + o, 11.2f + kick);
		gfx_line(g, 20.4f + o, 13.2f + kick);
		gfx_line(g, 16.6f + o, 11.6f + kick);
		gfx_fill(g, limb);
	}
}

static void draw_body(Gfx* g, const Dragon* d)
{
	int i;

	/* Body and neck in one line. */
	gfx_move(g, 12, 0.6f);
	gfx_cubic(g, 2, 4.6f, -9, 5, -16, -2);
	gfx_cubic(g, -20, -7, -25, -10, -31, -7);
	gfx_pen(g, 5.6f, 8.6f, 2.8f, d->skin);
	/* Spines, and the light of the moon along the back. */
	for (i = 0; i < 6; i++) {
		float px = -17 + (float) i * 5;
		float py = i == 0 ? -5.6f : i == 1 ? -3.8f : -2.9f - 0.3f * (float) (i % 2);

		gfx_move(g, px - 1.4f, py + 1);
		gfx_line(g, px + 1.8f, py - 2.6f);
		gfx_line(g, px + 1.8f, py + 1);
	}
	gfx_fill(g, d->skin);
	gfx_move(g, 10, -2.2f);
	gfx_cubic(g, 2, -0.4f, -8, 0, -15, -5.4f);
	gfx_pen(g, 0.2f, 0.7f, 0.2f, d->rim);
}

/* Head with horns and open jaws. */
static void draw_head(Gfx* g, const Dragon* d)
{
	gfx_move(g, -28, -10);
	gfx_quad(g, -24, -12, -20.6f, -15.4f);
	gfx_quad(g, -24, -13.6f, -28, -11.4f);
	gfx_quad(g, -34, -12, -42, -7.6f);
	gfx_line(g, -41, -6.4f);
	gfx_line(g, -35, -6.4f);
	gfx_line(g, -40, -3.2f);
	gfx_quad(g, -32, -2.4f, -27, -5);
	gfx_fill(g, d->skin);
	gfx_ellipse(g, -33.4f, -8.8f, 0.7f, 0.5f);
	gfx_fill(g, HEX(0xffb347));
}

/* ---- The breath ---- */

/* What comes out of its mouth. */
typedef struct {
	float seconds;
	float x;
	float y;
	float reach;
	float power; /* 0 to 1 */
	int cold;
} Breath;

static void draw_glow(Gfx* g, const Breath* b)
{
	int i;

	for (i = 0; i < 10; i++) {
		float k = (float) i / 9;

		light_glow(
			g,
			b->x - k * b->reach,
			b->y + k * k * 7 + 1.4f * k * (float) sin(b->seconds * 31 + (float) i * 2),
			5 + 12 * k * b->power,
			b->cold ? color_mix(HEX(0xd6ffff), HEX(0x3587ff), k) : color_mix(HEX(0xffb03c), HEX(0xf03c10), k),
			0.5f * b->power * (1 - k * 0.5f)
		);
	}
}

static void draw_crystals(Gfx* g, const Breath* b)
{
	int i;

	for (i = 0; i < 12; i++) {
		float drift = (float) fmod(1.8f * b->seconds + 0.37f * i, 1);
		float px = b->x - drift * b->reach * 1.13f;
		float py = b->y + drift * (10 + 14 * (float) sin(4 * i + 2 * b->seconds));
		float r = b->power * drift * 2.3f;

		gfx_move(g, px - r, py);
		gfx_line(g, px + r, py);
		gfx_move(g, px, py - r);
		gfx_line(g, px, py + r);
	}
	gfx_stroke(g, 1, color_alpha(HEX(0xd6ffff), b->power));
}

/* The bright core narrows to a point. */
static void draw_core(Gfx* g, const Breath* b)
{
	static const float lengths[3] = {1, 0.78f, 0.5f};
	static const float widths[3] = {7.5f, 4.8f, 2.6f};
	static const u32 fire[3] = {HEX(0xff6a1e), HEX(0xffc04a), HEX(0xfff6d8)};
	static const u32 ice[3] = {HEX(0x4899ff), HEX(0x82faff), HEX(0xfff6d8)};
	int i;

	for (i = 0; i < 3; i++) {
		float len = b->reach * lengths[i];
		float lick = 2.2f * (float) sin(b->seconds * 37 + (float) i * 2);
		u32 color = b->cold ? ice[i] : fire[i];

		gfx_move(g, b->x, b->y);
		gfx_cubic(g, b->x - len * 0.3f, b->y - 1, b->x - len * 0.7f, b->y + 5 + lick, b->x - len, b->y + 7 - lick);
		gfx_pen(g, 1.6f, widths[i] * b->power, 0.3f, color_alpha(color, 0.55f + 0.15f * (float) i));
	}
}

/* Now and then it breathes fire. */
static void breathe(Gfx* g, const Dragon* d)
{
	Breath b;

	b.cold = frost > 0;
	b.seconds = b.cold ? 7.8f - frost : summoned ? d->seconds + 3.8f : d->seconds;
	if (b.seconds <= 6.2f || b.seconds >= 7.8f) {
		return;
	}
	b.power = (float) sin((b.seconds - 6.2f) / 1.6f * PI);
	b.x = d->x - 39 * d->scale;
	b.y = d->y + d->flap * 1.6f - 5 * d->scale;
	b.reach = 46 * clampf(b.power * 1.4f, 0, 1);
	draw_glow(g, &b);
	if (b.cold) {
		draw_crystals(g, &b);
	}
	draw_core(g, &b);
}

void dragon_draw(Gfx* g)
{
	Matrix keep = g->m;
	u32 sky = town.now.sky[1];
	Dragon d;

	if (!flight(&d) || !seen(g, d.x - 112, d.y - 60, 192, 120)) {
		return;
	}
	d.skin = color_mix(HEX(0x070a18), sky, 0.12f);
	if (summoned) {
		d.skin = color_mix(HEX(0x742318), d.skin, town.now.night);
	}
	d.rim = color_mix(d.skin, HEX(0xb9c6e6), 0.34f);
	d.flap = (float) sin(d.seconds * 5.4f);
	d.wag = (float) sin(d.seconds * 3);
	gfx_translate(g, d.x, d.y + d.flap * 1.6f);
	gfx_scale(g, d.scale, d.scale);
	/* The far wing. */
	gfx_translate(g, 5, 0);
	draw_wing(g, d.flap * 0.86f - 0.12f, color_mix(d.skin, sky, 0.3f), color_mix(d.skin, sky, 0.18f));
	gfx_translate(g, -5, 0);
	draw_tail(g, &d);
	draw_legs(g, &d);
	draw_body(g, &d);
	draw_head(g, &d);
	draw_wing(g, d.flap, color_mix(d.skin, sky, 0.08f), color_mix(d.skin, d.rim, 0.3f));
	g->m = keep;
	breathe(g, &d);
}

int dragon_at(float x, float y)
{
	Dragon d;
	float s;

	if (!flight(&d)) {
		return 0;
	}
	s = d.scale;
	return x > d.x - 45 * s - 4 && x < d.x + 63 * s + 4 &&
		   (fabs(y - d.y) < 11 * s + 5 || (fabs(x - d.x) < 27 * s && fabs(y - d.y) < 34 * s));
}

void dragon_summon(void)
{
	frost = 0;
	summoned = 1;
	coming = -0.01f;
	sound_play(SOUND_DRAGON, 0.55f, 0.75f);
}

void dragon_tease(float x)
{
	frost = 1.6f;
	sound_play(SOUND_DRAGON, 0.5f, sound_pan(x));
}

void dragon_step(float step)
{
	if (coming > 0 && coming <= step && town.now.night >= 0.7f && town.rain <= 0.3f) {
		sound_play(SOUND_DRAGON, 0.5f, 0.7f);
	}
	if (frost > 0) {
		frost -= step;
	}
	coming -= step;
	if (coming < -13) {
		coming = 34;
		summoned = 0;
	}
}

void dragon_free(void)
{
	summoned = 0;
	frost = 0;
	coming = 0;
}
