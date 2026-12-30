/* The great things of the sky: the fall from the stars, a comet, a dragon and a black hole. */
#include "heavens.h"

#include "light.h"
#include "scene.h"
#include "sound.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define HOLE_REACH 176 /* units from the center that the lens bends */
#define HOLE_R 31.0f
#define TURNS 512
#define RINGS 48

typedef struct {
	short sx; /* where the light of this pixel comes from, relative to it, in 16ths of a pixel */
	short sy;
	u16 turn; /* in 16ths of a step around the disc */
	u16 ring; /* in 256ths of a ring */
	u8 glow;  /* of the disc, before its texture */
	u8 dark;  /* 255 inside the shadow */
	u8 heat;
	u8 deep; /* how far the sky here sinks */
} Bend;

#define FALL_CLOUDS 7 /* the five fair ones and the two of the storm */

static struct {
	Image space;
	Image cloud[FALL_CLOUDS];
	Image comet;
	float comet_zoom;
	Bend* bend;
	u32* under;
	int side;
	float zoom;
	u8 disc[RINGS][TURNS];
	float hole;      /* 0 to 1 */
	float hole_left; /* seconds */
	float spin;      /* seconds since it opened */
	int summoned;
	float dragon; /* seconds until it comes, below 0 while it flies */
	float frost;
	float crown;
} hv;

/* ---- The fall ---- */

/* The mean color of the uppermost row of the sky, where the stars join it. */
static u32 sky_top(void)
{
	u32 sum[3] = {0, 0, 0};
	int x;
	int i;

	for (x = 0; x < town.sky.w; x++) {
		for (i = 0; i < 3; i++) {
			sum[i] += town.sky.px[x] >> (i * 8) & 255;
		}
	}
	for (i = 0; i < 3; i++) {
		sum[i] /= (u32) (town.sky.w ? town.sky.w : 1);
	}
	return PACK_RGB(sum[2], sum[1], sum[0]);
}

/* Each cloud of the fall has its own shape, size and side, and a soft foot. */
static void fall_clouds(void)
{
	static const float size[FALL_CLOUDS] = {1.24f, 0.82f, 1.08f, 0.94f, 1.3f, 0.76f, 1.14f};
	int i;

	for (i = 0; i < FALL_CLOUDS; i++) {
		const Image* from = town.picture + (i < 5 ? ART_CLOUD + i : ART_STORM + i - 5);
		Image* to = hv.cloud + i;
		float s = size[i];
		float w = (float) from->w / town.zoom;
		Gfx g;
		int y;

		if (!from->px || !image_new(to, (int) ((float) from->w * s), (int) ((float) from->h * s))) {
			continue;
		}
		image_clear(to, 0);
		gfx_begin(&g, to, town.zoom);
		gfx_scale(&g, i % 2 ? -s : s, s);
		gfx_picture(&g, from, i % 2 ? -w : 0, 0);
		gfx_end(&g);
		for (y = to->h * 3 / 4; y < to->h; y++) {
			u32* o = to->px + y * to->w;
			float a = smooth((float) (to->h - 1 - y) * 4 / (float) to->h);
			int x;

			for (x = 0; x < to->w; x++) {
				o[x] = color_mix(0, o[x], a);
			}
		}
	}
}

int heavens_open(void)
{
	Gfx g;
	u32 state = 1402;
	float stops[4] = {0, 170, 330, FALL_H};
	u32 colors[4];
	Box all;
	int i;
	int x;
	int y;

	if (!image_new(&hv.space, (int) (SCENE_W * town.zoom + 0.5f), (int) (FALL_H * town.zoom + 0.5f)) || !hv.space.px) {
		return 0;
	}
	colors[3] = sky_top();
	colors[2] = color_mix(HEX(0x0c1634), colors[3], 0.55f);
	colors[1] = color_mix(HEX(0x070b1e), colors[3], 0.14f);
	colors[0] = HEX(0x020309);
	all = box_make(0, 0, hv.space.w, hv.space.h);
	gfx_begin(&g, &hv.space, town.zoom);
	gfx_sky(&g, stops, colors, 4, &all);
	/* Nebulae in violet and teal, with dust in front. */
	for (y = 0; y < hv.space.h; y++) {
		u32* o = hv.space.px + y * hv.space.w;
		float uy = (float) y / town.zoom;
		float fade = clampf(1.25f - uy / 300, 0, 1);

		if (fade <= 0) {
			break;
		}
		for (x = 0; x < hv.space.w; x++) {
			float ux = (float) x / town.zoom;
			float n = noise2(ux / 190, uy / 120, 11) * 0.6f + noise2(ux / 60, uy / 44, 12) * 0.28f +
					  noise2(ux / 19, uy / 15, 13) * 0.12f;
			float d = (uy - 120 - (ux - 600) * 0.16f) / 110;
			float a = (float) exp(-d * d) * clampf((n - 0.34f) * 2.6f, 0, 1) * fade;

			o[x] = color_mix(o[x], color_mix(HEX(0x5a3c9e), HEX(0x2f8fae), noise2(ux / 140, uy / 90, 14)), a * 0.62f);
			o[x] = color_mix(o[x], HEX(0xffd9c0), a * a * 0.3f) | 0xff000000u;
		}
	}
	/* Near the town the space takes the look of the sky, turned over, so that both meet without a seam. */
	for (y = 0; y < hv.space.h && y < town.sky.h; y++) {
		u32* o = hv.space.px + (hv.space.h - 1 - y) * hv.space.w;
		const u32* from = town.sky.px + y * town.sky.w + (int) (MARGIN * town.zoom);
		float share = 1 - smooth(clampf((float) y / town.zoom / 130, 0, 1));

		if (share <= 0) {
			break;
		}
		for (x = 0; x < hv.space.w; x++) {
			o[x] = color_mix(o[x], from[x], share);
		}
	}
	for (i = 0; i < 620; i++) {
		float ux = rnd_float(&state, 0, SCENE_W);
		float uy = rnd_float(&state, 0, 1) * rnd_float(&state, 0.4f, 1) * FALL_H;
		float r = rnd_float(&state, 0, 1);
		float bright = clampf(1.1f - uy / (300 + 160 * town.now.night), 0, 1);

		r = r * r * r * 3.4f + 0.7f;
		light_glow(
			&g,
			ux,
			uy,
			r * 2,
			color_mix(HEX(0xbfd2ff), HEX(0xffe2b8), rnd_float(&state, 0, 1)),
			bright * rnd_float(&state, 0.4f, 1)
		);
	}
	gfx_end(&g);
	fall_clouds();
	return 1;
}

typedef struct {
	Image* frame;
	const Image* stage;
	int dy;
	int x[FALL_CLOUDS];
	int y[FALL_CLOUDS];
	float opacity[FALL_CLOUDS];
} Fall;

#define FALL_ROWS 32

static void fall_band(void* data, int band)
{
	const Fall* f = (const Fall*) data;
	int top = band * FALL_ROWS;
	Box clip = box_make(0, top, f->frame->w, top + FALL_ROWS);
	int i;

	if (clip.y1 > f->dy) {
		image_blend(f->frame, f->stage, 0, f->dy, &clip, 1);
	}
	if (top < f->dy && hv.space.px) {
		image_blend(f->frame, &hv.space, 0, f->dy - hv.space.h, &clip, 1);
	}
	for (i = 0; i < FALL_CLOUDS; i++) {
		const Image* im = hv.cloud + i;

		if (im->px && f->y[i] < clip.y1 && f->y[i] + im->h > top) {
			image_blend(f->frame, im, f->x[i], f->y[i], &clip, f->opacity[i]);
		}
	}
}

void heavens_fall(Image* frame, const Image* stage, float down, int dy)
{
	Fall f;
	int i;

	f.frame = frame;
	f.stage = stage;
	f.dy = dy;
	/* Clouds rush past the eye. The near ones are larger and faster. */
	for (i = 0; i < FALL_CLOUDS; i++) {
		static const Point at[FALL_CLOUDS] =
			{{-90, 150}, {250, 20}, {560, 196}, {905, 78}, {700, -52}, {60, -30}, {1010, 214}};
		float y = (down - 330 + at[i].y) * (1.9f + 0.09f * (float) (i * 3 % 7)) + 300;
		float a = clampf((down - 14) / 90, 0, 1);

		f.x[i] = (int) (at[i].x * town.zoom);
		f.y[i] = (int) (y * town.zoom);
		f.opacity[i] = a * (i < 5 ? 0.92f : 0.55f);
	}
	gfx_each(fall_band, &f, (frame->h + FALL_ROWS - 1) / FALL_ROWS);
}

void heavens_close(void)
{
	int i;

	for (i = 0; i < FALL_CLOUDS; i++) {
		image_free(hv.cloud + i);
	}
	image_free(&hv.space);
}

/* ---- Comet and dragon ---- */

#define COMET_X 737.0f
#define COMET_Y 236.0f
#define COMET_LEFT 628.0f
#define COMET_TOP 44.0f
#define COMET_LENGTH 186.0f

/* Paints the comet once for each size: a straight blue tail of gas and a wide bent one of dust. */
static void paint_comet(void)
{
	static const float gas[3] = {0.36f, 0.66f, 1};
	static const float dust[3] = {1, 0.84f, 0.62f};
	float ax = -0.42f;
	float ay = -0.9075f;
	int x;
	int y;
	int i;

	hv.comet_zoom = town.zoom;
	if (!image_new(&hv.comet, (int) (136 * town.zoom), (int) (216 * town.zoom))) {
		return;
	}
	for (y = 0; y < hv.comet.h; y++) {
		for (x = 0; x < hv.comet.w; x++) {
			float dx = COMET_LEFT + ((float) x + 0.5f) / town.zoom - COMET_X;
			float dy = COMET_TOP + ((float) y + 0.5f) / town.zoom - COMET_Y;
			float s = (dx * ax + dy * ay) / COMET_LENGTH;
			float c = dx * -ay + dy * ax; /* to the right of the axis */
			float r = (float) sqrt(dx * dx + dy * dy);
			float blue = 0;
			float gold = 0;
			float white = (float) exp(-r * r / 9) + 0.5f * (float) exp(-r / 7);
			float most = 0;
			float v[3];

			if (s > -0.02f && s < 1) {
				float at = s < 0 ? 0 : s;
				float w = 2 + at * 10;
				float d = c / w;
				float fade = (1 - at) * smooth(clampf((s + 0.02f) * 30, 0, 1));

				blue = (float) exp(-d * d) * fade * (0.5f + 0.7f * noise2(d * 3.2f + 40, at * 2.2f, 61));
				w = 3 + at * 27;
				d = (c - at * at * 34) / w;
				/* The dust has a sharp edge toward the gas and a soft one behind. */
				d *= d < 0 ? 1.7f : 0.92f;
				gold = (float) exp(-d * d) * fade * fade * (0.62f + 0.6f * noise2(d * 5.5f + 80, at * 3.4f - d, 62));
			}
			for (i = 0; i < 3; i++) {
				v[i] = clampf(0.5f * blue * gas[i] + 0.6f * gold * dust[i] + white * (0.7f + 0.3f * gas[i]), 0, 1);
				most = v[i] > most ? v[i] : most;
			}
			most *= 255;
			hv.comet.px[y * hv.comet.w + x] = (u32) (int) most << 24 | (u32) (int) (v[0] * 255) << 16 |
											  (u32) (int) (v[1] * 255) << 8 | (u32) (int) (v[2] * 255);
		}
	}
}

void heavens_ready(void)
{
	if (hv.comet_zoom != town.zoom) {
		paint_comet();
	}
}

static float comet_light(void)
{
	if (town.season == WINTER || !hv.comet.px) {
		return 0;
	}
	return clampf((town.now.night - 0.7f) * 3.4f, 0, 1) * (1 - town.rain) * (1 - hv.hole);
}

static void comet(Gfx* g)
{
	float power = comet_light();

	if (power < 0.02f || !seen(g, COMET_LEFT, COMET_TOP, 136, 216)) {
		return;
	}
	power *= 0.93f + 0.07f * (float) sin(town.seconds * 0.9f);
	image_blend(g->im, &hv.comet, (int) (COMET_LEFT * town.zoom), (int) (COMET_TOP * town.zoom), &g->clip, power);
}

/* Seven sparks fly out of the comet and stitch a crown in the sky. */
static void constellation(Gfx* g)
{
	static const Point crown[] = {{786, 225}, {774, 183}, {800, 202}, {819, 168}, {838, 202}, {864, 183}, {852, 225}};
	float age = 4 - hv.crown;
	float fade = clampf(hv.crown, 0, 1) * comet_light();
	int i;

	if (fade <= 0 || !seen(g, 716, 132, 170, 126)) {
		return;
	}
	for (i = 0; i < 7; i++) {
		float t = age - i * 0.11f;
		float f = smooth(clampf(t * 1.6f, 0, 1));
		float x = COMET_X + (crown[i].x - COMET_X) * f;
		float y = COMET_Y + (crown[i].y - COMET_Y) * f - 96 * f * (1 - f);
		float shine = fade * (0.8f + 0.2f * (float) sin(7 * t));

		if (t <= 0) {
			break;
		}
		if (i && f > 0.8f) {
			gfx_move(g, crown[i - 1].x, crown[i - 1].y);
			gfx_line(g, x, y);
			if (i == 6) {
				gfx_line(g, crown[0].x, crown[0].y);
			}
			gfx_stroke(g, 1, color_alpha(HEX(0xffce75), fade * (f - 0.8f) * 3));
		}
		light_glow(g, x, y, i == 3 ? 16.0f : 10.0f, HEX(0xffb441), shine);
		gfx_move(g, x - 3, y);
		gfx_line(g, x + 3, y);
		gfx_move(g, x, y - 5);
		gfx_line(g, x, y + 5);
		gfx_stroke(g, 1.3f, color_alpha(HEX(0xfff9db), shine));
	}
}

/* One wing: an arm, three fingers and the skin between them, which hangs in three scallops. */
static void dragon_wing(Gfx* g, float flap, u32 skin, u32 bone)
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

void heavens_dragon(void)
{
	hv.frost = 0;
	hv.summoned = 1;
	hv.dragon = -0.01f;
	sound_play(SOUND_DRAGON, 0.55f, 0.75f);
}

/* Both the cursor and the painter follow the same flight. */
static int flight(float* x, float* y, float* scale)
{
	float t = -hv.dragon;

	if (t <= 0 || (!hv.summoned && (town.now.night < 0.7f || town.rain > 0.3f))) {
		return 0;
	}
	if (hv.summoned) {
		float rise = smooth(clampf(t / 1.8f, 0, 1));
		*x = 1156 - t * 66;
		*y = 276 - 75 * rise + 10 * (float) sin(t * 1.8f);
		*scale = 0.28f + 0.64f * rise;
	}
	else {
		*x = town.lamp_x + 330 - t * 66;
		*y = town.lamp_y - 4 + 13 * (float) sin(t * 0.9f);
		*scale = 0.92f;
	}
	return 1;
}

int heavens_at(float x, float y)
{
	float cx = 0, cy = 0, s = 0;

	if (hv.hole > 0) {
		return ON_NOTHING;
	}
	if (flight(&cx, &cy, &s) && x > cx - 45 * s - 4 && x < cx + 63 * s + 4 &&
		(fabs(y - cy) < 11 * s + 5 || (fabs(x - cx) < 27 * s && fabs(y - cy) < 34 * s))) {
		return ON_DRAGON;
	}
	if (fabs(x - COMET_X) < 17 && fabs(y - COMET_Y) < 17 && comet_light() >= 0.02f) {
		return ON_COMET;
	}
	return ON_NOTHING;
}

void heavens_click(int what, float x)
{
	if (what == ON_DRAGON) {
		hv.frost = 1.6f;
		sound_play(SOUND_DRAGON, 0.5f, sound_pan(x));
	}
	else if (what == ON_COMET) {
		hv.crown = 4;
		sound_play(SOUND_STAR, 0.6f, sound_pan(x));
	}
}

static void dragon(Gfx* g)
{
	float t = -hv.dragon;
	float x = 0;
	float y = 0;
	float flap;
	float wag;
	float s = 0;
	u32 c;
	u32 rim;
	Matrix keep = g->m;
	int i;

	if (!flight(&x, &y, &s)) {
		return;
	}
	if (!seen(g, x - 112, y - 60, 192, 120)) {
		return;
	}
	c = color_mix(HEX(0x070a18), town.now.sky[1], 0.12f);
	if (hv.summoned) {
		c = color_mix(HEX(0x742318), c, town.now.night);
	}
	rim = color_mix(c, HEX(0xb9c6e6), 0.34f);
	flap = (float) sin(t * 5.4f);
	wag = (float) sin(t * 3);
	gfx_translate(g, x, y + flap * 1.6f);
	gfx_scale(g, s, s);
	gfx_translate(g, 5, 0);
	dragon_wing(g, flap * 0.86f - 0.12f, color_mix(c, town.now.sky[1], 0.3f), color_mix(c, town.now.sky[1], 0.18f));
	gfx_translate(g, -5, 0);
	/* The tail runs out into a thin whip with a barb. */
	gfx_move(g, 8, 1.4f);
	gfx_cubic(g, 22, -4, 34, 9 + 3 * (float) sin(t * 3 + 1), 58, 1 + 6 * wag);
	gfx_pen(g, 6.6f, 2.9f, 0.7f, c);
	gfx_move(g, 65, -0.4f + 6.6f * wag);
	gfx_line(g, 57, -2.8f + 6 * wag);
	gfx_quad(g, 59, 1 + 6 * wag, 56.4f, 4.4f + 6 * wag);
	gfx_fill(g, c);
	/* Hind legs trail under the body. */
	for (i = 0; i < 2; i++) {
		float o = i ? 0.0f : 4.6f;
		float kick = 1.2f * (float) sin(t * 5.4f + 1 + (float) i);
		u32 limb = i ? c : color_mix(c, town.now.sky[1], 0.16f);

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
	/* Body and neck in one line. */
	gfx_move(g, 12, 0.6f);
	gfx_cubic(g, 2, 4.6f, -9, 5, -16, -2);
	gfx_cubic(g, -20, -7, -25, -10, -31, -7);
	gfx_pen(g, 5.6f, 8.6f, 2.8f, c);
	/* Spines, and the light of the moon along the back. */
	for (i = 0; i < 6; i++) {
		float px = -17 + (float) i * 5;
		float py = i == 0 ? -5.6f : i == 1 ? -3.8f : -2.9f - 0.3f * (float) (i % 2);

		gfx_move(g, px - 1.4f, py + 1);
		gfx_line(g, px + 1.8f, py - 2.6f);
		gfx_line(g, px + 1.8f, py + 1);
	}
	gfx_fill(g, c);
	gfx_move(g, 10, -2.2f);
	gfx_cubic(g, 2, -0.4f, -8, 0, -15, -5.4f);
	gfx_pen(g, 0.2f, 0.7f, 0.2f, rim);
	/* Head with horns and open jaws. */
	gfx_move(g, -28, -10);
	gfx_quad(g, -24, -12, -20.6f, -15.4f);
	gfx_quad(g, -24, -13.6f, -28, -11.4f);
	gfx_quad(g, -34, -12, -42, -7.6f);
	gfx_line(g, -41, -6.4f);
	gfx_line(g, -35, -6.4f);
	gfx_line(g, -40, -3.2f);
	gfx_quad(g, -32, -2.4f, -27, -5);
	gfx_fill(g, c);
	gfx_ellipse(g, -33.4f, -8.8f, 0.7f, 0.5f);
	gfx_fill(g, HEX(0xffb347));
	dragon_wing(g, flap, color_mix(c, town.now.sky[1], 0.08f), color_mix(c, rim, 0.3f));
	g->m = keep;
	/* Now and then it breathes fire. */
	if (hv.frost > 0) {
		t = 7.8f - hv.frost;
	}
	else if (hv.summoned) {
		t += 3.8f;
	}
	if (t > 6.2f && t < 7.8f) {
		float a = (float) sin((t - 6.2f) / 1.6f * PI);
		float mx = x - 39 * s;
		float my = y + flap * 1.6f - 5 * s;
		float reach = 46 * clampf(a * 1.4f, 0, 1);

		for (i = 0; i < 10; i++) {
			float k = (float) i / 9;

			light_glow(
				g,
				mx - k * reach,
				my + k * k * 7 + 1.4f * k * (float) sin(t * 31 + (float) i * 2),
				5 + 12 * k * a,
				hv.frost > 0 ? color_mix(HEX(0xd6ffff), HEX(0x3587ff), k) : color_mix(HEX(0xffb03c), HEX(0xf03c10), k),
				0.5f * a * (1 - k * 0.5f)
			);
		}
		if (hv.frost > 0) {
			for (i = 0; i < 12; i++) {
				float drift = (float) fmod(1.8f * t + 0.37f * i, 1);
				float px = mx - drift * reach * 1.13f;
				float py = my + drift * (10 + 14 * (float) sin(4 * i + 2 * t));
				float r = a * drift * 2.3f;

				gfx_move(g, px - r, py);
				gfx_line(g, px + r, py);
				gfx_move(g, px, py - r);
				gfx_line(g, px, py + r);
			}
			gfx_stroke(g, 1, color_alpha(HEX(0xd6ffff), a));
		}
		/* The bright core narrows to a point. */
		for (i = 0; i < 3; i++) {
			float len = reach * (i == 0 ? 1.0f : i == 1 ? 0.78f : 0.5f);
			float lick = 2.2f * (float) sin(t * 37 + (float) i * 2);

			gfx_move(g, mx, my);
			gfx_cubic(g, mx - len * 0.3f, my - 1, mx - len * 0.7f, my + 5 + lick, mx - len, my + 7 - lick);
			gfx_pen(
				g,
				1.6f,
				(i == 0   ? 7.5f
				 : i == 1 ? 4.8f
						  : 2.6f) *
					a,
				0.3f,
				color_alpha(
					i == 0   ? (hv.frost > 0 ? HEX(0x4899ff) : HEX(0xff6a1e))
					: i == 1 ? (hv.frost > 0 ? HEX(0x82faff) : HEX(0xffc04a))
							 : HEX(0xfff6d8),
					0.55f + 0.15f * (float) i
				)
			);
		}
	}
}

void heavens_sky(Gfx* g)
{
	comet(g);
	if (hv.crown > 0) {
		constellation(g);
	}
	dragon(g);
}

/* ---- The black hole ---- */

static int bend_light(void)
{
	/* The path of the light depends only on the place, so it is worked out once for each scale. */
	int side = (int) (2 * HOLE_REACH * town.zoom);
	int x;
	int y;

	if (hv.bend && hv.side == side) {
		return 1;
	}
	free(hv.bend);
	free(hv.under);
	hv.side = side;
	hv.bend = (Bend*) gfx_alloc((unsigned int) (side * side) * sizeof(Bend));
	hv.under = (u32*) gfx_alloc((unsigned int) (side * side) * sizeof(u32));
	if (!hv.bend || !hv.under) {
		free(hv.bend);
		free(hv.under);
		hv.bend = 0;
		hv.under = 0;
		return 0;
	}
	for (y = 0; y < RINGS; y++) {
		for (x = 0; x < TURNS; x++) {
			/* Streaks of gas, wound tighter near the hole. The noise closes after one turn. */
			float a = (float) x * 2 * PI / TURNS;
			float r = (float) y;
			float n =
				noise2(9 + 4 * (float) cos(a + r * 0.05f), r * 0.55f + 30 + 4 * (float) sin(a + r * 0.05f), 21) * 0.6f +
				noise2(30 + 9 * (float) cos(a), r * 1.3f + 60 + 9 * (float) sin(a), 22) * 0.4f;

			hv.disc[y][x] = (u8) (int) (255 * clampf(0.3f + (n - 0.3f) * 1.5f, 0.12f, 1));
		}
	}
	for (y = 0; y < side; y++) {
		for (x = 0; x < side; x++) {
			Bend* b = hv.bend + y * side + x;
			float dx = ((float) x + 0.5f) / town.zoom - HOLE_REACH;
			float dy = ((float) y + 0.5f) / town.zoom - HOLE_REACH;
			float d = (float) sqrt(dx * dx + dy * dy) + 0.001f;
			float edge = clampf((HOLE_REACH - d) / 60, 0, 1);
			/* A point lens: light at d started at d - E * E / d. */
			float from = d - 62 * 62 / d * smooth(edge);
			float lean = dy + dx * 0.16f; /* the disc is tilted a little */
			float v = lean / 0.13f;
			float flat = (float) sqrt(dx * dx + v * v);
			float glow = 0;
			float turn = 0;
			float ring = 0;
			float heat = 0;
			float dim;

			if (from < -d * 3) {
				from = -d * 3;
			}
			b->sx = (short) (int) (dx * (from / d - 1) * town.zoom * 16);
			b->sy = (short) (int) (dy * (from / d - 1) * town.zoom * 16);
			b->deep = (u8) (int) (255 * smooth(clampf((HOLE_REACH - 8 - d) / 120, 0, 1)));
			dim = clampf((HOLE_R - d) * town.zoom * 0.7f + 0.5f, 0, 1);
			b->dark = (u8) (int) (255 * dim);
			/* The far side of the disc appears as an arc over the shadow and a fainter one below. */
			if (d > HOLE_R * 1.02f && d < HOLE_R * 2.3f) {
				float k = (d / HOLE_R - 1.02f) / 1.28f;

				glow = (float) exp(-k * 3.6f) * (dy < 0 ? 1.0f : 0.6f) * clampf(k * 14, 0, 1);
				turn = (float) atan2(dy, dx);
				ring = k;
				heat = 1 - k;
			}
			/* The near side crosses in front. */
			if (flat > HOLE_R * 1.35f && flat < HOLE_R * 4.9f && (lean > 0 || d > HOLE_R)) {
				float k = (flat / HOLE_R - 1.35f) / 3.55f;
				float strong = (float) exp(-k * 2.3f) * clampf(k * 16, 0, 1) * clampf((1 - k) * 4, 0, 1);

				if (strong > glow * 0.8f) {
					glow = strong;
					turn = (float) atan2(v, dx);
					ring = k;
					heat = 1 - k;
					if (lean > 0) {
						b->dark = (u8) (int) (255 * dim * (1 - strong));
					}
				}
			}
			/* The side that turns toward us is brighter. */
			glow *= 1 - 0.55f * clampf(dx / (HOLE_R * 2.4f), -1, 1);
			b->glow = (u8) (int) (255 * clampf(glow * 1.15f, 0, 1));
			b->turn = (u16) ((int) ((turn + PI) / (2 * PI) * TURNS * 16) & (TURNS * 16 - 1));
			b->ring = (u16) (int) (clampf(ring, 0, 0.999f) * (RINGS - 1) * 256);
			b->heat = (u8) (int) (255 * clampf(heat, 0, 1));
		}
	}
	return 1;
}

/* The gas at a place on the disc, 0 to 255. Inner rings turn faster. */
static u32 disc_at(const Bend* p, int spin)
{
	int ring = p->ring >> 8;
	int part = p->ring & 255;
	int inner = p->turn + spin * (RINGS + 12 - ring) / RINGS;
	int outer = p->turn + spin * (RINGS + 11 - ring) / RINGS;
	const u8* a = hv.disc[ring];
	const u8* b = hv.disc[ring + 1];
	int i = inner >> 4;
	int k = inner & 15;
	int one = a[i & (TURNS - 1)] * (16 - k) + a[(i + 1) & (TURNS - 1)] * k;
	int two;

	i = outer >> 4;
	k = outer & 15;
	two = b[i & (TURNS - 1)] * (16 - k) + b[(i + 1) & (TURNS - 1)] * k;
	return (u32) (one * (256 - part) + two * part) >> 12;
}

/* The color between four pixels. The parts count in 16ths. */
static u32 between(const u32* p, int side, int px, int py)
{
	u32 a = (u32) ((16 - px) * (16 - py));
	u32 b = (u32) (px * (16 - py));
	u32 c = (u32) ((16 - px) * py);
	u32 d = (u32) (px * py);
	u32 rb = 0;
	u32 green;
	int shift;

	for (shift = 0; shift <= 16; shift += 16) {
		rb |= (((p[0] >> shift & 255) * a + (p[1] >> shift & 255) * b + (p[side] >> shift & 255) * c +
				(p[side + 1] >> shift & 255) * d) >>
			   8)
			  << shift;
	}
	green = (p[0] >> 8 & 255) * a + (p[1] >> 8 & 255) * b + (p[side] >> 8 & 255) * c + (p[side + 1] >> 8 & 255) * d;
	return 0xff000000u | rb | (green & 0xff00);
}

void heavens_lens(Gfx* g)
{
	float cx = town.lamp_x;
	float cy = town.lamp_y;
	int left;
	int top;
	int x;
	int y;
	int w = g->im->w;
	int h = (int) (WATER_Y * town.zoom);
	int pull;
	int spin;
	float power = smooth(clampf(hv.hole, 0, 1));
	Box b;

	if (hv.hole <= 0.001f || !bend_light()) {
		return;
	}
	left = (int) (cx * town.zoom) - hv.side / 2;
	top = (int) (cy * town.zoom) - hv.side / 2;
	b = box_cut(box_make(left, top, left + hv.side, top + hv.side), box_cut(g->clip, box_make(0, 0, w, h)));
	if (box_empty(&b)) {
		return;
	}
	light_glow(g, cx, cy, 170, HEX(0xff8a3a), 0.1f * power);
	for (y = b.y0; y < b.y1; y++) {
		memcpy(
			hv.under + (y - top) * hv.side + b.x0 - left,
			g->im->px + y * w + b.x0,
			(size_t) (b.x1 - b.x0) * sizeof(u32)
		);
	}
	pull = (int) (power * 256);
	/* The gas winds up from the moment the hole opens. */
	spin = (int) (hv.spin * 95 * 16);
	for (y = b.y0; y < b.y1; y++) {
		u32* o = g->im->px + y * w;
		const Bend* m = hv.bend + (y - top) * hv.side - left;

		for (x = b.x0; x < b.x1; x++) {
			const Bend* p = m + x;
			int sx = (x << 4) + p->sx * pull / 256;
			int sy = (y << 4) + p->sy * pull / 256;
			u32 c;

			sx = sx < b.x0 << 4 ? b.x0 << 4 : sx >= (b.x1 - 1) << 4 ? ((b.x1 - 1) << 4) - 1 : sx;
			sy = sy < b.y0 << 4 ? b.y0 << 4 : sy >= (b.y1 - 1) << 4 ? ((b.y1 - 1) << 4) - 1 : sy;
			c = between(hv.under + ((sy >> 4) - top) * hv.side + (sx >> 4) - left, hv.side, sx & 15, sy & 15);
			if (p->deep) {
				/* Dark and middle tones sink and highlights stay, so moon and disc shine against the sky. */
				u32 k = (u32) (p->deep * pull >> 8);
				u32 red = c >> 16 & 255;
				u32 green = c >> 8 & 255;
				u32 blue = c & 255;
				u32 top_tone = red > green ? red : green;
				u32 keep;

				top_tone = top_tone > blue ? top_tone : blue;
				keep = 256 - (k * (255 - top_tone) >> 8);
				keep = keep * keep >> 8;
				c = 0xff000000u | (red * keep >> 8) << 16 | (green * keep >> 8) << 8 | blue * keep >> 8;
			}
			if (p->dark) {
				c = color_mix(c, HEX(0x000000), (float) p->dark / 255 * power);
			}
			if (p->glow) {
				u32 a = (p->glow * disc_at(p, spin) >> 8) * (u32) pull >> 8;
				u32 heat = p->heat;
				u32 red = (c >> 16 & 255) + a * 400 / 256;
				u32 green = (c >> 8 & 255) + a * (122 + heat * 210 / 256) / 256;
				u32 blue = (c & 255) + a * (30 + heat * heat / 270) / 256;

				c = 0xff000000u | (red > 255 ? 255 : red) << 16 | (green > 255 ? 255 : green) << 8 |
					(blue > 255 ? 255 : blue);
			}
			o[x] = c;
		}
	}
}

void heavens_hole(void)
{
	if (hv.hole_left <= 0) {
		hv.hole_left = 13;
		hv.spin = 0;
	}
}

float heavens_pull(void)
{
	return hv.hole;
}

int heavens_step(float step)
{
	int was = hv.hole_left > 0;

	if (hv.dragon > 0 && hv.dragon <= step && town.now.night >= 0.7f && town.rain <= 0.3f) {
		sound_play(SOUND_DRAGON, 0.5f, 0.7f);
	}
	if (hv.frost > 0) {
		hv.frost -= step;
	}
	if (hv.crown > 0) {
		hv.crown -= step;
	}
	hv.dragon -= step;
	if (hv.dragon < -13) {
		hv.dragon = 34;
		hv.summoned = 0;
	}
	hv.spin += step;
	if (hv.hole_left > 0) {
		hv.hole_left -= step;
	}
	if (hv.hole_left > 0) {
		hv.hole = clampf(hv.hole + step * 0.55f, 0, 1);
	}
	else {
		hv.hole = clampf(hv.hole - step * 1.1f, 0, 1);
	}
	return was && hv.hole_left <= 0;
}

void heavens_free(void)
{
	image_free(&hv.space);
	image_free(&hv.comet);
	hv.comet_zoom = 0;
	hv.summoned = 0;
	hv.frost = 0;
	hv.crown = 0;
	hv.dragon = 0;
	free(hv.bend);
	free(hv.under);
	hv.bend = 0;
	hv.under = 0;
}
