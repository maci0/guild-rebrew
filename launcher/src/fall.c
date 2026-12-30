#include "fall.h"

#include "light.h"

#include <math.h>

#define FALL_CLOUDS 7 /* the five fair ones and the two of the storm */

static Image space;
static Image cloud[FALL_CLOUDS];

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
		Image* to = cloud + i;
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

/* Nebulae in violet and teal, with dust in front. */
static void nebulae(void)
{
	int x;
	int y;

	for (y = 0; y < space.h; y++) {
		u32* o = space.px + y * space.w;
		float uy = (float) y / town.zoom;
		float fade = clampf(1.25f - uy / 300, 0, 1);

		if (fade <= 0) {
			break;
		}
		for (x = 0; x < space.w; x++) {
			float ux = (float) x / town.zoom;
			float n = noise2(ux / 190, uy / 120, 11) * 0.6f + noise2(ux / 60, uy / 44, 12) * 0.28f +
					  noise2(ux / 19, uy / 15, 13) * 0.12f;
			float d = (uy - 120 - (ux - 600) * 0.16f) / 110;
			float a = (float) exp(-d * d) * clampf((n - 0.34f) * 2.6f, 0, 1) * fade;

			o[x] = color_mix(o[x], color_mix(HEX(0x5a3c9e), HEX(0x2f8fae), noise2(ux / 140, uy / 90, 14)), a * 0.62f);
			o[x] = color_mix(o[x], HEX(0xffd9c0), a * a * 0.3f) | 0xff000000u;
		}
	}
}

/* Near the town the space takes the look of the sky, turned over, so that both meet without a seam. */
static void join_sky(void)
{
	int x;
	int y;

	for (y = 0; y < space.h && y < town.sky.h; y++) {
		u32* o = space.px + (space.h - 1 - y) * space.w;
		const u32* from = town.sky.px + y * town.sky.w + (int) (MARGIN * town.zoom);
		float share = 1 - smooth(clampf((float) y / town.zoom / 130, 0, 1));

		if (share <= 0) {
			break;
		}
		for (x = 0; x < space.w; x++) {
			o[x] = color_mix(o[x], from[x], share);
		}
	}
}

static void stars(Gfx* g)
{
	u32 state = 1402;
	int i;

	for (i = 0; i < 620; i++) {
		float ux = rnd_float(&state, 0, SCENE_W);
		float uy = rnd_float(&state, 0, 1) * rnd_float(&state, 0.4f, 1) * FALL_H;
		float r = rnd_float(&state, 0, 1);
		float bright = clampf(1.1f - uy / (300 + 160 * town.now.night), 0, 1);

		r = r * r * r * 3.4f + 0.7f;
		light_glow(
			g,
			ux,
			uy,
			r * 2,
			color_mix(HEX(0xbfd2ff), HEX(0xffe2b8), rnd_float(&state, 0, 1)),
			bright * rnd_float(&state, 0.4f, 1)
		);
	}
}

int fall_open(void)
{
	static const float stops[4] = {0, 170, 330, FALL_H};
	u32 colors[4];
	Box all;
	Gfx g;

	if (!image_new(&space, (int) (SCENE_W * town.zoom + 0.5f), (int) (FALL_H * town.zoom + 0.5f)) || !space.px) {
		return 0;
	}
	colors[3] = sky_top();
	colors[2] = color_mix(HEX(0x0c1634), colors[3], 0.55f);
	colors[1] = color_mix(HEX(0x070b1e), colors[3], 0.14f);
	colors[0] = HEX(0x020309);
	all = box_make(0, 0, space.w, space.h);
	gfx_begin(&g, &space, town.zoom);
	gfx_sky(&g, stops, colors, 4, &all);
	nebulae();
	join_sky();
	stars(&g);
	gfx_end(&g);
	fall_clouds();
	return 1;
}

/* ---- Painting ---- */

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
	if (top < f->dy && space.px) {
		image_blend(f->frame, &space, 0, f->dy - space.h, &clip, 1);
	}
	for (i = 0; i < FALL_CLOUDS; i++) {
		const Image* im = cloud + i;

		if (im->px && f->y[i] < clip.y1 && f->y[i] + im->h > top) {
			image_blend(f->frame, im, f->x[i], f->y[i], &clip, f->opacity[i]);
		}
	}
}

void fall_paint(Image* frame, const Image* stage, float down, int dy)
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

void fall_close(void)
{
	int i;

	for (i = 0; i < FALL_CLOUDS; i++) {
		image_free(cloud + i);
	}
	image_free(&space);
}
