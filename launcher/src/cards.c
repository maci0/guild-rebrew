#include "cards.h"

#include "light.h"
#include "town.h"

#include <math.h>
#include <string.h>

#define VIEW_X 230
#define VIEW_Y 330
#define VIEW 1.204f /* units of the town for one unit of the card */

static struct {
	Image card[2];
	Image view;
	Image part;
	float hour[2];
	float zoom;
	int season;
} cards;

/* The colors of 2002: four bits for each, with a pattern of dots in between. */
static void dither(Image* im)
{
	static const u8 dots[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
	int dot = (int) (town.zoom + 0.5f);
	int x;
	int y;
	int k;

	dot = dot < 1 ? 1 : dot;
	for (y = 0; y < im->h; y++) {
		for (x = 0; x < im->w; x++) {
			u32* o = im->px + y * im->w + x;
			u32 c = im->px[y / dot * dot * im->w + x / dot * dot];
			u32 out = 0xff000000u;

			if (y % dot || x % dot) {
				*o = c;
				continue;
			}
			for (k = 0; k < 24; k += 8) {
				u32 v = (c >> k & 255) * 15 + dots[(y / dot & 3) * 4 + (x / dot & 3)] * 16;

				v = v / 255;
				out |= (v > 15 ? 15 : v) * 17 << k;
			}
			*o = out;
		}
	}
}

static void draw_sky(Gfx* g, const Hour* now, float hour)
{
	static const float stop[4] = {0, 34, 68, 101};
	float t = clampf((hour - 5.4f) / 13.8f, 0, 1);
	float x = 20 + 220 * t;
	float y = 78 - 64 * (float) sin(t * PI);
	Box all = box_make(0, 0, g->im->w, g->im->h);

	gfx_sky(g, stop, now->sky, 4, &all);
	if (now->night < 0.9f) {
		u32 c = color_mix(HEX(0xffb060), HEX(0xfff4d0), (float) sin(t * PI));

		light_glow(g, x, y, 90, c, 0.8f * (1 - now->night));
		light_glow(g, x, y, 16, HEX(0xffffff), 1 - now->night);
	}
}

static void light_card(int flat, float hour)
{
	ArtLight light;
	int i;

	light_at(&light, hour);
	light.flat = flat;
	light.mist *= 0.8f;
	light.grey = 0;
	if (flat) {
		/* One white light from the left, and enough of it everywhere that nothing is dark. */
		memset(light.light, 0, sizeof(light.light));
		for (i = 0; i < 3; i++) {
			light.light[ART_SKY][i] = 0.62f;
			light.light[ART_MORNING][i] = 0.42f;
		}
	}
	art_light(SET_CARD + flat, &light);
}

const Image* town_card(int flat, float hour)
{
	Image* card = cards.card + flat;
	int w = (int) (CARD_W * town.zoom + 0.5f);
	int h = (int) (CARD_H * town.zoom + 0.5f);
	int vw = (int) (CARD_W * VIEW * town.zoom);
	int vh = (int) (CARD_H * VIEW * town.zoom);
	Gfx g;
	int i;

	if (cards.zoom != town.zoom || cards.season != town.season) {
		cards.zoom = town.zoom;
		cards.season = town.season;
		cards.hour[0] = -1;
		cards.hour[1] = -1;
	}
	if ((float) fabs(cards.hour[flat] - hour) < 0.02f) {
		return card;
	}
	if (!image_fit(card, w, h) || !image_fit(&cards.view, vw, vh) || !image_fit(&cards.part, vw, vh)) {
		return card;
	}
	cards.hour[flat] = hour;
	light_card(flat, hour);
	gfx_begin(&g, &cards.view, town.zoom);
	if (flat) {
		image_clear(&cards.view, HEX(0x8fbcd0));
	}
	else {
		Hour now;

		colors_at(&now, hour);
		draw_sky(&g, &now, hour);
	}
	for (i = ART_HILLS; i <= ART_FRONT; i++) {
		const ArtFrame* f = art_frame(i);

		art_part(
			&cards.part,
			i,
			SET_CARD + flat,
			(int) ((VIEW_X - f->x) * town.zoom),
			(int) ((VIEW_Y - f->y) * town.zoom)
		);
		image_blend(&cards.view, &cards.part, 0, 0, 0, 1);
	}
	gfx_end(&g);
	gfx_begin(&g, card, town.zoom);
	gfx_scale(&g, 1 / VIEW, 1 / VIEW);
	gfx_picture(&g, &cards.view, 0, 0);
	gfx_end(&g);
	if (flat) {
		dither(card);
	}
	return card;
}

void cards_free(void)
{
	image_free(cards.card);
	image_free(cards.card + 1);
	image_free(&cards.view);
	image_free(&cards.part);
	cards.zoom = 0;
}
