#include "bank.h"

#include "fish.h"
#include "light.h"

#include <math.h>

#define BANK_FOOT_X 1062
#define BANK_FOOT_Y 704
#define SWARM_TIME 3 /* seconds */
#define CATCH_AT 0.73f

static float swarm; /* seconds that are left of it */
static Point nest;
static float strike; /* of the heron, 1 to 0. It hits the water at CATCH_AT. */

/* A heron fishes at the bank. It looks around now and then. */
static void heron(Gfx* g, float x, float y)
{
	u32 grey = lit(HEX(0xa9b4bf), 0, 0);
	u32 dark = lit(HEX(0x46505e), 0, 0.1f);
	u32 white = lit(HEX(0xf2efe6), 0, 0);
	float look = smooth(clampf(3 * (float) sin(town.seconds * 0.23f) - 1.6f, 0, 1));
	float reach = smooth(clampf(1 - (float) fabs(strike - CATCH_AT) * 4, 0, 1));
	float hx = x - 15 - 5 * look - (16 - 5 * look) * reach;
	float hy = y - 57 + 9 * look + (9 - 9 * look) * reach;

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
		float age = SWARM_TIME - swarm - 0.035f * (float) i;
		float a = (float) i * 2.4f;
		float x, y, w, fade;

		if (age <= 0 || age >= 2.45f) {
			continue;
		}
		x = nest.x + age * 42 * (float) sin(a) + 7 * (float) sin(7 * age + a);
		y = nest.y - age * (37 + 13 * (float) cos(a)) + 5 * (float) cos(6 * age + a);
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

/* The ground reaches the edge of the window as a dark mirror of itself. */
static void ground_draw(Gfx* g, const Image* im, int x0, int y0, int top)
{
	/* Only the bottom third of the picture is ground. */
	int ground = im->h * 2 / 3;
	int x;
	int y;

	if (g->clip.y1 <= y0 + ground + 1) {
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
		for (y = top > y0 + foot ? top : y0 + foot; y < g->clip.y1; y++) {
			int from = 2 * foot - (y - y0) - 2;

			if (from > 0) {
				g->im->px[y * g->im->w + x] =
					0xff000000u | (color_mul(column[from * im->w], HEX(0xc4c4c4)) & 0xffffffu);
			}
		}
	}
}

/* The near bank closes the picture in the corner. The wind bends its reeds, not its ground. */
static void reeds(Gfx* g)
{
	const Image* im = town.picture + ART_BANK;
	const ArtFrame* f = art_frame(ART_BANK);
	float left = BANK_FOOT_X + f->x;
	float up = BANK_FOOT_Y + f->y;
	Box b = g->clip;
	int y;
	int x0 = (int) (left * town.zoom);
	int y0 = (int) (up * town.zoom);

	if (!im->px || !seen(g, left - 6, up, 320, 140)) {
		return;
	}
	if (seen(g, 952, 620, 80, 74)) {
		heron(g, 1003, 686);
	}
	b.y0 = b.y0 > y0 ? b.y0 : y0;
	for (y = b.y0; y < b.y1 && y - y0 < im->h; y++) {
		float tall = clampf((float) (0.66f * (float) im->h - (float) (y - y0)) / town.zoom, 0, 90);
		float sway = tall * tall * 0.0011f *
					 ((float) sin(town.seconds * 0.9f + tall * 0.02f) + 0.6f * noise1(town.seconds * 0.5f, 33) - 0.3f);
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
	ground_draw(g, im, x0, y0, b.y0);
}

void bank_draw(Gfx* g)
{
	reeds(g);
	if (swarm > 0) {
		meadow(g);
	}
}

int reeds_at(float x, float y)
{
	const Image* im = town.picture + ART_BANK;
	const ArtFrame* f = art_frame(ART_BANK);
	int bx = (int) ((x - BANK_FOOT_X - f->x) * town.zoom);
	int by = (int) ((y - BANK_FOOT_Y - f->y) * town.zoom);

	return im->px && bx >= 0 && bx < im->w && by >= 0 && (by >= im->h || im->px[by * im->w + bx] >> 24 > 128);
}

int heron_at(float x, float y)
{
	return (x > 967 && x < 1000 && y > 621 && y < 647) || (x > 990 && x < 1027 && y > 645 && y < 665);
}

void meadow_stir(float x, float y)
{
	swarm = SWARM_TIME;
	nest.x = x;
	nest.y = y;
}

void heron_strike(void)
{
	strike = 1;
}

void bank_step(float step)
{
	swarm = clampf(swarm - step, 0, SWARM_TIME);
	if (strike > 0) {
		strike -= step;
		if (strike <= CATCH_AT && strike + step > CATCH_AT) {
			fish_flee();
		}
	}
}
