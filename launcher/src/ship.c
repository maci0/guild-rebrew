#include "ship.h"

#include "light.h"
#include "river.h"
#include "sound.h"
#include "town_map.h"

#include <math.h>

static Image ship_picture;
static Gfx ship_gfx;
static ArmsPaint sail;
static Image rigged; /* the ship with its sail gathered */
static Gfx rig;

static int furled;
static float hoist; /* how far the sail is up, 0 to 1 */

static int sail_top(const ArtFrame* f, float x)
{
	return below((-90.6f + 0.09f * x - f->y) * town.zoom);
}

/* The mast and the shrouds, which the painted sail hides. */
static void rigging(Gfx* g)
{
	u32 rope = color_alpha(ink(0), 0.82f);
	int i, j;

	beam(g, 3, -91, 3, -35, 4.2f, lit(HEX(0x422412), 0, 0));
	beam(g, 2, -91, 2, -35, 1.2f, lit(HEX(0x885531), 0, 0));
	for (i = -1; i <= 1; i += 2) {
		float side = (float) i;
		for (j = 0; j < 3; j++) {
			float reach = side * (5 + 3.2f * (float) j);
			beam(g, 3 + reach * 0.24f, -91, 3 + reach, -36, 0.72f, rope);
		}
		beam(g, 3, -100, 3 + side * 26, -74, 0.72f, rope);
	}
	for (j = 0; j < 10; j++) {
		float y = -40 - 5 * (float) j;
		float r = 11.4f + (y + 36) * 0.155f;
		beam(g, 3 - r, y, 3 + r, y, 0.48f, rope);
	}
}

/* The painted sail shares a picture with the hull. Expose the mast and shrouds
 * behind it, then gather each stripe toward the sloping yard. */
static const Image* furl(const Image* cog, const ArtFrame* f, float lift)
{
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
		int top = sail_top(f, x);

		for (j = top; j < bottom; j++) {
			rigged.px[j * cog->w + i] = 0;
		}
	}
	gfx_reuse(&rig, &rigged, town.zoom);
	gfx_translate(&rig, -f->x, -f->y);
	rigging(&rig);
	for (i = left; i < right; i++) {
		float x = ((float) i + 0.5f) / town.zoom + f->x;
		int top = sail_top(f, x);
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
static void ship_colors(Gfx* g, const Arms* arms)
{
	u32 shine = cloth_light();
	u32 field = color_mul(tincture_color(arms->tincture[0]), shine);
	u32 other = color_mul(tincture_color(arms->charge_tincture), shine);
	float t;
	float lift = smooth(hoist);
	Matrix keep = g->m;

	if (lift > 0) {
		gfx_translate(g, 0, -91);
		gfx_scale(g, 1, 1 - 0.84f * lift);
		gfx_translate(g, 0, 91);
	}
	g->alpha = 0.9f * (1 - lift * lift);
	sail.design = arms;
	arms_draw(g, &sail, -10, -86, 24, shine, 3.6f + 0.5f * (float) sin(town.seconds * 0.6f));
	g->m = keep;
	g->alpha = 1;
	/* A pennant streams from the masthead. */
	gfx_move(g, 3, -124);
	for (t = 0; t <= 1; t += 0.125f) {
		gfx_line(g, 3 + t * 36, -124 + 2.6f * t * (float) sin(t * 7 - town.seconds * 5) + t * 1.5f);
	}
	for (t = 1; t >= 0; t -= 0.125f) {
		gfx_line(g, 3 + t * 36, -119 + 2.6f * t * (float) sin(t * 7 - town.seconds * 5) - t * 2);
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

void ship_ready(const Arms* arms)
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
	if (hoist > 0) {
		cog = furl(cog, f, smooth(hoist));
	}
	gfx_picture(&ship_gfx, cog, f->x, f->y);
	ship_colors(&ship_gfx, arms);
}

void ship_draw(Gfx* g)
{
	const ArtFrame* f = art_frame(ART_SHIP);
	float x = SHIP_X;
	float y = WATER_Y + 20;
	int pad = (int) (6 * town.zoom);
	int left = (int) ((x + f->x) * town.zoom) - pad;
	int up = (int) ((y + f->y) * town.zoom) - pad;
	int line = (int) ((y + 3) * town.zoom);
	Box above = box_cut(box_make(left - 20, up, left + ship_picture.w + 20, g->im->h), g->clip);

	if (!ship_picture.px || box_empty(&above)) {
		return;
	}
	mirror(g, &ship_picture, left, up, line, 0.62f, town.seconds);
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
			0.5f * town.now.night * (0.85f + 0.15f * noise1(town.seconds * 4, 7))
		);
		light_glow(g, x + 57 - river_wave(60, town.seconds), y + 44, 16, HEX(0xffa844), 0.2f * town.now.night);
	}
}

/* ---- The pier ---- */

#define CRANE_CYCLE 46 /* seconds */
#define CALL_TIME 3

static float called;    /* seconds that the hoist still obeys a click */
static float called_to; /* the height it goes to, 0 at the top */

/* How far the hoist is down, 0 to 1: down, wait, up, and a long rest. */
static float load_height(float seconds)
{
	float t = (float) fmod(seconds, CRANE_CYCLE);

	return smooth(clampf(t / 11, 0, 1)) - smooth(clampf((t - 17) / 12, 0, 1));
}

void pier_draw(Gfx* g)
{
	const Image* im = town.picture + ART_PIER;
	const ArtFrame* f = art_frame(ART_PIER);
	const Image* net = town.picture + ART_LOAD;
	const ArtFrame* n = art_frame(ART_LOAD);
	float x = PIER_X;
	int left = (int) ((x + f->x) * town.zoom);
	int up = (int) ((WATER_Y + f->y) * town.zoom);
	int line = (int) ((WATER_Y + 6) * town.zoom);
	float low = load_height(town.seconds);
	float lift = smooth(clampf(1.5f - (float) fabs(called - 1.5f), 0, 1));
	float hx = hook_at.x + town.off[LAYER_FRONT] + 0.8f * (float) sin(town.seconds * 1.1f) * (0.4f + low);
	float hy;
	Box above;
	int i;

	if (!im->px || !seen(g, x + f->x - 10, hook_at.y - 4, 130, SCENE_H - hook_at.y)) {
		return;
	}
	low += (called_to - low) * lift;
	hy = hook_at.y + 12 + low * (WATER_Y - 36 - hook_at.y - 12);
	mirror(g, im, left, up, line, 0.62f, town.seconds);
	above = g->clip;
	above.y1 = above.y1 < line + 1 ? above.y1 : line + 1;
	image_blend(g->im, im, left, up, &above, 1);
	/* Each pile parts the water. */
	if (seen(g, x - 46, WATER_Y + 3, 92, 7)) {
		for (i = 0; i < 6; i++) {
			float px = x - 40 + 16 * (float) i;
			float r = 3.4f + 0.7f * (float) sin(town.seconds * 1.7f + (float) i);

			gfx_ellipse(g, px, WATER_Y + 6.4f, r, 0.9f);
			gfx_stroke(g, 0.5f, color_alpha(color_mix(town.now.sky[3], HEX(0xffffff), 0.3f), 0.4f));
		}
	}
	beam(g, hook_at.x + town.off[LAYER_FRONT], hook_at.y, hx, hy + 5, 0.7f, lit(HEX(0x8a7550), 0, 0.2f));
	gfx_picture(g, net, hx + n->x, hy + n->y + 3.4f);
	if (town.now.night > 0.3f) {
		float a = 0.8f + 0.2f * noise1(town.seconds * 3, 63);

		light_glow(g, x + 36, WATER_Y - 28, 32, HEX(0xffa040), 0.5f * a * town.now.night);
		light_glow(g, x + 36, WATER_Y - 28, 7, HEX(0xffe0a0), 0.6f * a * town.now.night);
		light_glow(
			g,
			x + 36 - river_wave(40, town.seconds),
			WATER_Y + 42,
			18,
			HEX(0xffa040),
			0.24f * a * town.now.night
		);
	}
}

/* ---- Clicks and time ---- */

int ship_furl(void)
{
	furled = !furled;
	return furled;
}

int crane_call(void)
{
	if (called > 0) {
		return 0;
	}
	called_to = load_height(town.seconds) > 0.5f ? 0.0f : 1.0f;
	called = CALL_TIME;
	return 1;
}

/* Whether the hoist passes this moment of its cycle in this step. */
static int hoist_at(float at, float step)
{
	float t = (float) fmod(town.seconds, CRANE_CYCLE);

	return t >= at && t - step < at;
}

void ship_step(float step)
{
	if (hoist_at(0.2f, step) || hoist_at(17.2f, step)) {
		sound_play(SOUND_CRANE, 0.2f, sound_pan(1124));
	}
	hoist = clampf(hoist + (furled ? step : -step), 0, 1);
	called = clampf(called - step, 0, CALL_TIME);
}

void ship_free(void)
{
	gfx_end(&rig);
	image_free(&rigged);
	gfx_end(&ship_gfx);
	arms_end(&sail);
	image_free(&ship_picture);
}
