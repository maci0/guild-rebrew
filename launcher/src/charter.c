#include "charter.h"

#include "arms.h"
#include "text.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265f

/* ---- Parchment ---- */

static void outline(Gfx* g, float grow)
{
	float x;
	float y;

	/* Cut in waves along the top: the other half of the sheet proved that a charter was genuine. */
	gfx_move(g, 38 - grow, 32 - grow);
	for (x = 38; x <= 600; x += 4) {
		float wave = 3.6f * (float) sin(x * 0.098f) + 1.6f * (float) sin(x * 0.23f + 1);

		gfx_line(g, x, 30 + wave + 1.4f * noise1(x * 0.31f, 2) - grow);
	}
	/* The corner is turned down. */
	gfx_line(g, 634 + grow, 62 - grow);
	for (y = 66; y <= 690; y += 5) {
		gfx_line(g, 634 + grow + 3 * noise1(y * 0.035f, 5) - 1.5f + 1.3f * noise1(y * 0.3f, 6), y);
	}
	for (x = 632; x >= 38; x -= 5) {
		gfx_line(g, x, 694 + grow + 3.4f * noise1(x * 0.02f, 8) - 1.7f + 1.2f * noise1(x * 0.28f, 9));
	}
	for (y = 690; y >= 34; y -= 5) {
		gfx_line(g, 38 - grow + 3 * noise1(y * 0.03f, 11) - 1.5f + 1.3f * noise1(y * 0.33f, 12), y);
	}
}

static u32 clamp8(float v)
{
	return v <= 0 ? 0 : v >= 255 ? 255 : (u32) (int) v;
}

int charter_paint(Image* sheet, float zoom)
{
	Gfx g;
	u8* shape;
	u8* inside;
	u8* shadow;
	unsigned int area;
	int x;
	int y;

	image_new(sheet, (int) (SHEET_W * zoom), (int) (SHEET_H * zoom));
	if (!sheet->px) {
		return 0;
	}
	area = (unsigned int) (sheet->w * sheet->h);
	shape = (u8*) gfx_alloc(area);
	inside = (u8*) gfx_alloc(area);
	shadow = (u8*) gfx_alloc(area);
	if (!shape || !inside || !shadow) {
		free(shape);
		free(inside);
		free(shadow);
		return 0;
	}
	memset(shape, 0, area);
	gfx_begin(&g, sheet, zoom);
	gfx_translate(&g, -SHEET_X, -SHEET_Y);
	outline(&g, 0);
	gfx_mask(&g, shape, sheet->w, sheet->h);
	memcpy(inside, shape, area);
	memset(shadow, 0, area);
	outline(&g, 2);
	gfx_mask(&g, shadow, sheet->w, sheet->h);
	mask_blur(inside, sheet->w, sheet->h, (int) (7 * zoom));
	mask_blur(shadow, sheet->w, sheet->h, (int) (5 * zoom));
	for (y = 0; y < sheet->h; y++) {
		u32* o = sheet->px + y * sheet->w;
		const u8* s = shape + y * sheet->w;
		const u8* in = inside + y * sheet->w;
		float uy = (float) y / zoom + SHEET_Y;
		int above = (int) ((float) y - 7 * zoom);

		for (x = 0; x < sheet->w; x++) {
			float ux = (float) x / zoom + SHEET_X;
			int left = (int) ((float) x - 3 * zoom);
			float dark = above < 0 || left < 0 ? 0 : (float) shadow[above * sheet->w + left] * 0.62f;
			float cover = (float) s[x] / 255;
			float r = 0;
			float gg = 0;
			float b = 0;

			if (s[x]) {
				/* Broad stains, a grain of pores and fibers, and browned edges. */
				float stain = noise2(ux / 120, uy / 100, 31) * 0.6f + noise2(ux / 37, uy / 41, 32) * 0.4f;
				float grain = noise2(ux * 1.3f, uy * 1.3f, 33) - 0.5f;
				float fiber = noise2(ux / 16, uy * 1.1f, 34);
				float rim = 1 - clampf(((float) in[x] / 255 - 0.42f) / 0.56f, 0, 1);
				float fold_a = uy - 268 - 1.5f * noise1(ux / 60, 41);
				float fold_b = uy - 482 - 1.5f * noise1(ux / 50, 42);
				float light = 1 + (stain - 0.5f) * 0.075f + grain * 0.028f;

				fiber = fiber > 0.78f ? (fiber - 0.78f) * 0.16f : 0;
				light -= fiber;
				light +=
					0.028f * (float) exp(-fold_a * fold_a / 5) - 0.04f * (float) exp(-(fold_a - 3) * (fold_a - 3) / 7);
				light +=
					0.028f * (float) exp(-fold_b * fold_b / 5) - 0.04f * (float) exp(-(fold_b - 3) * (fold_b - 3) / 7);
				rim = rim * rim * (0.75f + 0.5f * noise2(ux / 14, uy / 14, 35));
				r = 243 * light;
				gg = (229 - (stain - 0.4f) * 8) * light;
				b = (197 - (stain - 0.4f) * 22) * light;
				r += (176 - r) * rim * 0.66f;
				gg += (130 - gg) * rim * 0.66f;
				b += (74 - b) * rim * 0.66f;
			}
			dark *= 1 - cover;
			o[x] = clamp8(255 * cover + dark) << 24 | clamp8(r * cover + 0.09f * dark) << 16 |
				   clamp8(gg * cover + 0.05f * dark) << 8 | clamp8(b * cover + 0.06f * dark);
		}
	}
	free(shape);
	free(inside);
	free(shadow);
	/* The scribe's ruled margins. */
	gfx_rect(&g, 111.5f, 44, 0.7f, 640);
	gfx_rect(&g, 114.3f, 44, 0.7f, 640);
	gfx_rect(&g, 607.6f, 72, 0.7f, 612);
	gfx_fill(&g, color_alpha(HEX(0x8a4b3a), 0.2f));
	/* The turned corner with its shadow. */
	gfx_move(&g, 598, 30);
	gfx_quad(&g, 596, 58, 590, 68);
	gfx_quad(&g, 610, 65, 636, 66);
	gfx_line(&g, 634, 62);
	gfx_fill_linear(&g, 594, 72, color_alpha(HEX(0x4a2c14), 0.02f), 612, 50, color_alpha(HEX(0x4a2c14), 0.42f));
	gfx_move(&g, 600, 30);
	gfx_quad(&g, 601, 50, 595, 61);
	gfx_quad(&g, 612, 59, 634.6f, 62);
	gfx_fill_linear(&g, 596, 62, HEX(0xfbf2da), 616, 45, HEX(0xc9ab72));
	gfx_move(&g, 600, 30);
	gfx_quad(&g, 601, 50, 595, 61);
	gfx_quad(&g, 612, 59, 634.6f, 62);
	gfx_stroke(&g, 0.6f, color_alpha(HEX(0x7a5528), 0.6f));
	gfx_end(&g);
	return 1;
}

/* ---- The vine ---- */

static float stem_x(float y)
{
	return 76 + 9 * (float) sin(y * 0.0231f) + 3 * (float) sin(y * 0.061f + 1);
}

/* An ivy leaf with its tip up, about 2 r tall. */
/* Three leaves of one plant: lobed like ivy, cut in five and plain. */
static void leaf_path(Gfx* g, float r, int kind)
{
	gfx_move(g, 0, r * 0.72f);
	switch (kind) {
	case 0:
		gfx_cubic(g, -r * 0.3f, r * 0.98f, -r * 0.98f, r * 0.9f, -r * 0.98f, r * 0.3f);
		gfx_quad(g, -r * 0.94f, r * 0.02f, -r * 0.6f, 0);
		gfx_cubic(g, -r * 0.86f, -r * 0.34f, -r * 0.52f, -r * 0.66f, 0, -r * 1.2f);
		gfx_cubic(g, r * 0.52f, -r * 0.66f, r * 0.86f, -r * 0.34f, r * 0.6f, 0);
		gfx_quad(g, r * 0.94f, r * 0.02f, r * 0.98f, r * 0.3f);
		gfx_cubic(g, r * 0.98f, r * 0.9f, r * 0.3f, r * 0.98f, 0, r * 0.72f);
		break;
	case 1:
		gfx_quad(g, -r * 0.46f, r * 1.04f, -r * 0.86f, r * 0.66f);
		gfx_quad(g, -r * 0.6f, r * 0.42f, -r * 0.5f, r * 0.34f);
		gfx_quad(g, -r * 0.9f, r * 0.3f, -r * 1.12f, -r * 0.16f);
		gfx_quad(g, -r * 0.7f, -r * 0.2f, -r * 0.42f, -r * 0.16f);
		gfx_quad(g, -r * 0.44f, -r * 0.74f, 0, -r * 1.24f);
		gfx_quad(g, r * 0.44f, -r * 0.74f, r * 0.42f, -r * 0.16f);
		gfx_quad(g, r * 0.7f, -r * 0.2f, r * 1.12f, -r * 0.16f);
		gfx_quad(g, r * 0.9f, r * 0.3f, r * 0.5f, r * 0.34f);
		gfx_quad(g, r * 0.6f, r * 0.42f, r * 0.86f, r * 0.66f);
		gfx_quad(g, r * 0.46f, r * 1.04f, 0, r * 0.72f);
		break;
	default:
		gfx_cubic(g, -r * 0.72f, r * 0.78f, -r * 1.02f, r * 0.06f, -r * 0.6f, -r * 0.4f);
		gfx_quad(g, -r * 0.24f, -r * 0.74f, r * 0.1f, -r * 1.26f);
		gfx_quad(g, r * 0.34f, -r * 0.7f, r * 0.68f, -r * 0.32f);
		gfx_cubic(g, r * 1.02f, r * 0.12f, r * 0.72f, r * 0.8f, 0, r * 0.72f);
		break;
	}
}

static void flower(Gfx* g, float x, float y, float r, u32 color)
{
	int i;

	for (i = 0; i < 5; i++) {
		float a = (float) i * 2 * PI / 5 - PI / 2;

		gfx_ellipse(g, x + r * 0.58f * (float) cos(a), y + r * 0.58f * (float) sin(a), r * 0.46f, r * 0.46f);
	}
	gfx_fill(g, CHARTER_INK);
	for (i = 0; i < 5; i++) {
		float a = (float) i * 2 * PI / 5 - PI / 2;

		gfx_ellipse(g, x + r * 0.58f * (float) cos(a), y + r * 0.58f * (float) sin(a), r * 0.36f, r * 0.36f);
		gfx_fill(g, color);
		gfx_ellipse(g, x + r * 0.76f * (float) cos(a), y + r * 0.76f * (float) sin(a), r * 0.12f, r * 0.12f);
		gfx_fill(g, color_mix(color, HEX(0xffffff), 0.6f));
	}
	gfx_ellipse(g, x, y, r * 0.3f, r * 0.3f);
	gfx_fill(g, CHARTER_INK);
	gfx_ellipse(g, x, y, r * 0.2f, r * 0.2f);
	gfx_fill(g, HEX(0xe9b93c));
}

#define VINE_TOP 96.0f
#define VINE_LOW 668.0f

Point charter_leaf(int leaf, int leaves)
{
	float gap = (VINE_LOW - VINE_TOP - 26) / (float) (leaves > 0 ? leaves : 1);
	float base = VINE_LOW - 40 - gap * ((float) leaf + 0.35f);
	Point p;

	p.x = stem_x(base) + (leaf & 1 ? 1.0f : -1.0f) * (17 + (float) (leaf * 5 % 4));
	p.y = base - 13 - (float) (leaf * 7 % 5);
	return p;
}

void charter_roll(Gfx* g, float y, float r)
{
	static const float stop[5] = {0, 0.18f, 0.45f, 0.8f, 1};
	static const u32 tone[5] = {HEX(0x8a6a3c), HEX(0xf7ebcc), HEX(0xe6d2a2), HEX(0xa98650), HEX(0x5a4020)};
	int i;

	/* Its shadow on what lies below, then the cylinder in four bands of light. */
	gfx_rect(g, 34, y + r, 604, r * 1.6f + 6);
	gfx_fill_linear(g, 0, y + r, color_alpha(HEX(0x1a0d05), 0.42f), 0, y + r * 2.6f + 6, color_alpha(HEX(0x1a0d05), 0));
	for (i = 0; i < 4; i++) {
		float a = y - r + 2 * r * stop[i];
		float b = y - r + 2 * r * stop[i + 1];

		gfx_rect(g, 30, a, 612, b - a + 0.4f);
		gfx_fill_linear(g, 0, a, tone[i], 0, b, tone[i + 1]);
	}
	for (i = 0; i < 2; i++) {
		float x = i ? 642.0f : 30.0f;

		gfx_ellipse(g, x, y, r * 0.42f, r);
		gfx_fill_linear(g, 0, y - r, HEX(0xead7a8), 0, y + r, HEX(0x8a683a));
		gfx_ellipse(g, x, y, r * 0.27f, r * 0.66f);
		gfx_hole(g, x, y, r * 0.2f, r * 0.52f);
		gfx_ellipse(g, x, y, r * 0.11f, r * 0.27f);
		gfx_fill(g, color_alpha(HEX(0x5a3d1c), 0.75f));
	}
}

void charter_vine(Gfx* g, const float* grown, int leaves)
{
	float top = VINE_TOP;
	float low = VINE_LOW;
	float y;
	float gap = leaves > 0 ? (low - top - 26) / (float) leaves : 1;
	int i;

	/* It grows from a root scroll at the foot of the sheet. */
	gfx_move(g, 60, low + 4);
	gfx_cubic(g, 52, low - 12, 74, low - 16, 74, low - 2);
	gfx_cubic(g, 74, low + 12, 50, low + 12, 50, low - 6);
	gfx_cubic(g, 50, low - 24, 74, low - 26, stem_x(low - 34), low - 34);
	gfx_pen(g, 1.2f, 2.8f, 2.6f, CHARTER_INK);
	gfx_move(g, stem_x(low - 34), low - 34);
	for (y = low - 38; y >= top; y -= 4) {
		gfx_line(g, stem_x(y), y);
	}
	gfx_pen(g, 2.6f, 2.2f, 1, CHARTER_INK);
	gfx_move(g, stem_x(top), top);
	gfx_cubic(g, stem_x(top) + 2, top - 18, stem_x(top) + 20, top - 20, stem_x(top) + 20, top - 8);
	gfx_cubic(g, stem_x(top) + 20, top, stem_x(top) + 9, top, stem_x(top) + 10, top - 7);
	gfx_pen(g, 1, 1.4f, 0.5f, CHARTER_INK);
	for (i = 0; i < leaves; i++) {
		Matrix keep = g->m;
		float side = i & 1 ? 1.0f : -1.0f;
		float base = low - 40 - gap * ((float) i + 0.35f);
		float sx = stem_x(base);
		float tipx = charter_leaf(i, leaves).x;
		float tipy = charter_leaf(i, leaves).y;
		float t = clampf(grown[i], 0, 1);
		int kind = i * 7 % 5 % 3;
		float r = (7.6f + 0.9f * smooth(t) + 1.6f * (float) sin(clampf(t, 0, 1) * PI)) *
				  (0.84f + 0.045f * (float) (i * 5 % 8));
		u32 fill = color_mix(color_alpha(HEX(0xd9c79c), 0.35f), GOLD, smooth(t));

		gfx_move(g, sx, base);
		gfx_quad(g, sx + side * 3, base - 9, tipx - side * 2, tipy + 5);
		gfx_pen(g, 1.8f, 1.2f, 0.9f, CHARTER_INK);
		/* A tendril on the other side. */
		gfx_move(g, sx, base - gap * 0.4f);
		gfx_cubic(
			g,
			sx - side * 8,
			base - gap * 0.4f - 3,
			sx - side * 13,
			base - gap * 0.4f - 9,
			sx - side * 9,
			base - gap * 0.4f - 11
		);
		gfx_quad(g, sx - side * 5, base - gap * 0.4f - 11, sx - side * 7, base - gap * 0.4f - 7);
		gfx_pen(g, 1.1f, 0.9f, 0.5f, color_alpha(CHARTER_INK, 0.85f));
		if (i % 5 == 2) {
			flower(g, sx - side * 14, base - gap * 0.4f - 15, 6, i % 2 ? RUBRIC : LAPIS);
		}
		gfx_translate(g, tipx, tipy);
		gfx_rotate(g, side * (0.72f + 0.12f * (float) (i % 3)));
		leaf_path(g, r, kind);
		gfx_line(g, 0, r * 0.72f);
		if (t > 0.01f) {
			gfx_fill_linear(
				g,
				-r,
				-r,
				color_mix(fill, HEX(0xfff2b0), 0.55f * t),
				r,
				r,
				color_mix(fill, HEX(0x8a5a10), 0.3f * t)
			);
		}
		else {
			gfx_fill(g, fill);
		}
		leaf_path(g, r, kind);
		gfx_line(g, 0, r * 0.72f);
		gfx_stroke(g, 1, CHARTER_INK);
		gfx_move(g, 0, r * 0.72f);
		gfx_line(g, 0, -r * 0.7f);
		gfx_pen(g, 0.9f, 0.6f, 0.3f, color_alpha(CHARTER_INK, 0.75f));
		gfx_move(g, 0, r * 0.35f);
		gfx_line(g, -r * 0.55f, r * 0.24f);
		gfx_pen(g, 0.7f, 0.5f, 0.3f, color_alpha(CHARTER_INK, 0.6f));
		gfx_move(g, 0, r * 0.35f);
		gfx_line(g, r * 0.55f, r * 0.24f);
		gfx_pen(g, 0.7f, 0.5f, 0.3f, color_alpha(CHARTER_INK, 0.6f));
		g->m = keep;
	}
}

/* ---- Letters and signs ---- */

static u32 gold_at(float t)
{
	/* Burnished gold: dull, bright, dull. */
	float k = clampf(1 - (float) fabs(t) * 2.2f, 0, 1);

	return color_mix(HEX(0xc58d1c), HEX(0xfff3b8), k * k);
}

static void gold_plate(Gfx* g, float x, float y, float s, float h, float r, float sheen, float inset)
{
	int i;

	gfx_round(g, x, y, s, h, r);
	gfx_fill(g, CHARTER_INK);
	gfx_round(g, x + 1.1f, y + 1.1f, s - 2.2f, h - 2.2f, r);
	/* Cut out the gradient under the opaque ink, leaving its antialiased edges intact. */
	if (g->alpha == 1 && s > 2 * inset && h > 2 * inset) {
		gfx_rect(g, x + s - inset, y + inset, 2 * inset - s, h - 2 * inset);
	}
	gfx_fill_linear(g, x, y, HEX(0xe8bb46), x + s, y + h, HEX(0xb87c14));
	/* The shine crosses as a slanted band. */
	for (i = 0; i < 2; i++) {
		float c = x - s * 0.5f + (sheen * 1.6f + (float) i * 0.22f) * s;
		float w = s * (i ? 0.05f : 0.16f);
		Box keep = g->clip;

		gfx_clip(g, x + 1.4f, y + 1.4f, s - 2.8f, h - 2.8f);
		gfx_move(g, c + s * 0.3f, y);
		gfx_line(g, c + s * 0.3f + w, y);
		gfx_line(g, c - s * 0.3f + w, y + h);
		gfx_line(g, c - s * 0.3f, y + h);
		gfx_fill(g, color_alpha(gold_at(0), 0.55f));
		g->clip = keep;
	}
}

static void initial_vines(Gfx* g, float x, float y, float s)
{
	/* Curves with the width at both ends, buds with a direction, all in parts of the side. */
	static const float vine[][10] = {
		{0.1f, 0.94f, 0.02f, 0.76f, 0.3f, 0.7f, 0.2f, 0.5f, 0.036f, 0.032f},
		{0.2f, 0.5f, 0.12f, 0.34f, 0.06f, 0.3f, 0.13f, 0.12f, 0.032f, 0.02f},
		{0.16f, 0.66f, 0.3f, 0.6f, 0.36f, 0.78f, 0.24f, 0.82f, 0.026f, 0.014f},
		{0.18f, 0.44f, 0.34f, 0.44f, 0.36f, 0.24f, 0.23f, 0.23f, 0.026f, 0.014f},
		{0.11f, 0.24f, 0.16f, 0.08f, 0.38f, 0.22f, 0.5f, 0.12f, 0.024f, 0.012f},
		{0.36f, 0.15f, 0.42f, 0.24f, 0.52f, 0.2f, 0.56f, 0.24f, 0.016f, 0.01f},
		{0.1f, 0.86f, 0.24f, 0.94f, 0.36f, 0.84f, 0.44f, 0.9f, 0.022f, 0.012f}
	};
	static const float bud[][3] =
		{{0.23f, 0.82f, 3.3f}, {0.22f, 0.23f, 2.9f}, {0.5f, 0.12f, -0.3f}, {0.44f, 0.9f, 0.3f}};
	static const float dot[][2] = {{0.31f, 0.7f}, {0.3f, 0.34f}, {0.12f, 0.56f}};
	int i;
	int k;

	for (k = 0; k < 2; k++) {
		float d = k ? -s : s;
		float ox = k ? x + s : x;
		float oy = k ? y + s : y;

		for (i = 0; i < (int) (sizeof(vine) / sizeof(vine[0])); i++) {
			const float* v = vine[i];
			int pass;

			for (pass = 0; pass < 2; pass++) {
				float grow = pass ? 0 : s * 0.022f;

				gfx_move(g, ox + v[0] * d, oy + v[1] * d);
				gfx_cubic(g, ox + v[2] * d, oy + v[3] * d, ox + v[4] * d, oy + v[5] * d, ox + v[6] * d, oy + v[7] * d);
				gfx_pen(
					g,
					v[8] * s + grow,
					(v[8] + v[9]) * 0.5f * s + grow,
					v[9] * s + grow,
					pass ? HEX(0xf6eed8) : HEX(0x10294a)
				);
			}
		}
		for (i = 0; i < (int) (sizeof(bud) / sizeof(bud[0])); i++) {
			float bx = ox + bud[i][0] * d;
			float by = oy + bud[i][1] * d;
			int leaf;

			for (leaf = -1; leaf < 2; leaf++) {
				float a = bud[i][2] + (float) leaf * 1.05f + (k ? PI : 0);
				float tx = bx + s * 0.062f * (float) cos(a);
				float ty = by + s * 0.062f * (float) sin(a);
				float wx = -s * 0.026f * (float) sin(a);
				float wy = s * 0.026f * (float) cos(a);

				gfx_move(g, bx, by);
				gfx_quad(g, (bx + tx) / 2 + wx, (by + ty) / 2 + wy, tx, ty);
				gfx_quad(g, (bx + tx) / 2 - wx, (by + ty) / 2 - wy, bx, by);
			}
			gfx_fill(g, HEX(0xf6eed8));
		}
		for (i = 0; i < (int) (sizeof(dot) / sizeof(dot[0])); i++) {
			gfx_ellipse(g, ox + dot[i][0] * d, oy + dot[i][1] * d, s * 0.019f, s * 0.019f);
			gfx_fill(g, i == 0 ? HEX(0xd9584a) : i == 1 ? HEX(0xe7b53c) : HEX(0x7fb069));
		}
	}
}

/* The blue field can pick up the moving gold at its rounded corners.
 * Keep the original and decorated rows side by side so even a one-pixel
 * change repaints the vines. Always draw the translucent page turns. */
static void decorate_initial(Gfx* g, float x, float y, float s, Image* cache)
{
	int w = g->clip.x1 - g->clip.x0;
	int h = g->clip.y1 - g->clip.y0;
	u32* base;
	size_t bytes;
	int i;

	if (box_empty(&g->clip)) {
		return;
	}
	if (!cache || g->alpha != 1) {
		initial_vines(g, x, y, s);
		return;
	}
	base = g->im->px + g->clip.y0 * g->im->w + g->clip.x0;
	bytes = (size_t) w * sizeof(u32);
	if (cache->w != 2 * w || cache->h != h) {
		image_new(cache, 2 * w, h);
	}
	else {
		for (i = 0; i < h; i++) {
			if (memcmp(cache->px + i * cache->w, base + i * g->im->w, bytes) != 0) {
				break;
			}
		}
		if (i == h) {
			for (i = 0; i < h; i++) {
				memcpy(base + i * g->im->w, cache->px + i * cache->w + w, bytes);
			}
			return;
		}
	}
	for (i = 0; i < h; i++) {
		memcpy(cache->px + i * cache->w, base + i * g->im->w, bytes);
	}
	initial_vines(g, x, y, s);
	for (i = 0; i < h; i++) {
		memcpy(cache->px + i * cache->w + w, base + i * g->im->w, bytes);
	}
}

void charter_initial(Gfx* g, float x, float y, float s, const char* letter, float sheen, Image* cache)
{
	float in = s * 0.085f;
	float size = s * 0.98f;
	Box keep = g->clip;

	gold_plate(g, x, y, s, s, s * 0.03f, sheen, in + s * 0.02f + 2);
	gfx_round(g, x + in, y + in, s - 2 * in, s - 2 * in, s * 0.02f);
	gfx_fill(g, CHARTER_INK);
	gfx_round(g, x + in + 0.9f, y + in + 0.9f, s - 2 * in - 1.8f, s - 2 * in - 1.8f, s * 0.02f);
	gfx_fill_linear(g, x, y, HEX(0x2b659a), x + s, y + s, HEX(0x173a60));
	/* White vines run through the blue ground, the same again when the page is turned over. */
	gfx_clip(g, x + in + 1, y + in + 1, s - 2 * in - 2, s - 2 * in - 2);
	decorate_initial(g, x, y, s, cache);
	g->clip = keep;
	{
		float w = text_width(g, FACE_TITLE, size, letter);
		float lx = x + (s - w) / 2;
		float ly = y + s * 0.83f;

		text_path(g, FACE_TITLE, size, lx + s * 0.02f, ly + s * 0.025f, letter);
		gfx_fill(g, color_alpha(HEX(0x0b1626), 0.55f));
		text_path(g, FACE_TITLE, size, lx, ly, letter);
		gfx_stroke(g, s * 0.038f, CHARTER_INK);
		text_path(g, FACE_TITLE, size, lx, ly, letter);
		gfx_fill_linear(
			g,
			x + s * (sheen - 0.5f),
			y,
			HEX(0xf3cf62),
			x + s * (sheen + 0.35f),
			y + s,
			sheen > 0.5f ? HEX(0xfff0b4) : HEX(0xd29a22)
		);
	}
}

void charter_frame(Gfx* g, float x, float y, float w, float h, float t, float sheen)
{
	gfx_rect(g, x - 1.2f, y - 1.2f, w + 2.4f, h + 2.4f);
	gfx_fill(g, CHARTER_INK);
	if (t > 0.01f) {
		float k = 5.5f * smooth(t);

		gold_plate(g, x - k - 1, y - k - 1, w + 2 * k + 2, h + 2 * k + 2, 1.5f, sheen, k + 3);
		gfx_rect(g, x - 1.2f, y - 1.2f, w + 2.4f, h + 2.4f);
		gfx_fill(g, CHARTER_INK);
	}
}

void charter_circle(Gfx* g, float x, float y, float w, float h, float t, u32 color)
{
	int n = (int) (44 * clampf(t, 0, 1));
	int i;

	if (n < 2) {
		return;
	}
	for (i = 0; i <= n; i++) {
		float k = (float) i / 44;
		float a = -2.5f + k * 6.95f;
		float r = 1 + 0.045f * (float) sin(a * 2 + 0.8f) + (k - 0.5f) * 0.1f;
		float px = x + w / 2 + w / 2 * r * (float) cos(a);
		float py = y + h / 2 + h / 2 * r * (float) sin(a);

		if (i) {
			gfx_line(g, px, py);
		}
		else {
			gfx_move(g, px, py);
		}
	}
	gfx_pen(g, 0.9f, 2.3f, 0.7f, color);
}

void charter_tick(Gfx* g, float x, float y, float s, float t, float hover)
{
	/* A box ruled by hand: the lines overshoot a little. */
	gfx_rect(g, x, y, s, s);
	gfx_fill(g, color_alpha(HEX(0xfff8e4), 0.35f + 0.45f * hover));
	gfx_move(g, x - 1, y + 0.5f);
	gfx_quad(g, x + s * 0.5f, y - 0.5f, x + s + 1.4f, y + 0.3f);
	gfx_pen(g, 1.1f, 1.5f, 0.8f, CHARTER_INK);
	gfx_move(g, x + s, y - 1);
	gfx_quad(g, x + s + 0.6f, y + s * 0.5f, x + s - 0.2f, y + s + 1.2f);
	gfx_pen(g, 1, 1.4f, 0.8f, CHARTER_INK);
	gfx_move(g, x + s + 1, y + s);
	gfx_quad(g, x + s * 0.5f, y + s + 0.8f, x - 1.2f, y + s - 0.3f);
	gfx_pen(g, 1.1f, 1.5f, 0.8f, CHARTER_INK);
	gfx_move(g, x + 0.2f, y + s + 1);
	gfx_quad(g, x - 0.5f, y + s * 0.5f, x + 0.3f, y - 1.3f);
	gfx_pen(g, 1, 1.4f, 0.8f, CHARTER_INK);
	if (t > 0.01f) {
		float a = clampf(t / 0.35f, 0, 1);
		float b = clampf((t - 0.35f) / 0.65f, 0, 1);
		float mx = x + s * 0.42f;
		float my = y + s * 0.8f;

		gfx_move(g, x + s * 0.12f, y + s * 0.44f);
		gfx_quad(
			g,
			x + s * (0.12f + 0.16f * a),
			y + s * (0.44f + 0.1f * a),
			x + s * 0.12f + (mx - x - s * 0.12f) * a,
			y + s * 0.44f + (my - y - s * 0.44f) * a
		);
		if (b > 0) {
			gfx_quad(g, mx + s * 0.18f * b, my - s * 0.6f * b, mx + s * 0.86f * b, my - s * 1.18f * b);
		}
		gfx_pen(g, s * 0.1f, s * 0.2f, s * 0.05f, RUBRIC);
	}
}

void charter_flourish(Gfx* g, float x, float y, float w, float t, u32 color)
{
	if (t <= 0.01f) {
		return;
	}
	w *= smooth(t);
	gfx_move(g, x, y + 1);
	gfx_cubic(g, x + w * 0.3f, y - 3.4f, x + w * 0.6f, y + 3.6f, x + w, y - 1.4f);
	gfx_pen(g, 0.8f, 3, 0.6f, color);
}

void charter_rule(Gfx* g, float x, float y, float w)
{
	float m = x + w / 2;

	gfx_move(g, x, y);
	gfx_line(g, m - 9, y);
	gfx_pen(g, 0.3f, 1, 1.2f, color_alpha(CHARTER_INK, 0.5f));
	gfx_move(g, x + w, y);
	gfx_line(g, m + 9, y);
	gfx_pen(g, 0.3f, 1, 1.2f, color_alpha(CHARTER_INK, 0.5f));
	gfx_move(g, m - 4.6f, y);
	gfx_line(g, m, y - 4);
	gfx_line(g, m + 4.6f, y);
	gfx_line(g, m, y + 4);
	gfx_fill(g, RUBRIC);
}

void charter_hand(Gfx* g, float x, float y, float s, u32 color)
{
	/* Points right, its fingertip at x, y. */
	Matrix keep = g->m;

	gfx_translate(g, x, y);
	gfx_scale(g, s / 20, s / 20);
	gfx_move(g, 0, 0);
	gfx_quad(g, 0, -1.9f, -2, -1.9f);
	gfx_line(g, -9.6f, -2);
	gfx_quad(g, -8.6f, -4.6f, -10.4f, -5.6f);
	gfx_quad(g, -12, -4.4f, -13.6f, -2.8f);
	gfx_line(g, -17, -1.6f);
	gfx_line(g, -17, 6.6f);
	gfx_quad(g, -13, 7.8f, -9, 7.4f);
	gfx_quad(g, -6.6f, 7, -7, 5.2f);
	gfx_quad(g, -5.2f, 4.8f, -5.8f, 3.2f);
	gfx_quad(g, -4.6f, 2.6f, -5.4f, 1.6f);
	gfx_line(g, -2, 1.7f);
	gfx_quad(g, 0, 1.7f, 0, 0);
	gfx_line(g, 0, 0);
	gfx_stroke(g, 1.3f, color);
	gfx_move(g, -9, 1.6f);
	gfx_line(g, -5.4f, 1.6f);
	gfx_move(g, -9.4f, 3.5f);
	gfx_line(g, -5.8f, 3.3f);
	gfx_move(g, -9.4f, 5.3f);
	gfx_line(g, -7, 5.2f);
	gfx_stroke(g, 0.9f, color);
	gfx_rect(g, -21.4f, -2.6f, 3.6f, 10.4f);
	gfx_fill(g, color);
	g->m = keep;
}
/* A pair of curled leaves flanking a gold rim. Draw at a shield width of 48. */
void charter_mantling(Gfx* g, float x, float y, float width)
{
	Matrix keep = g->m;
	float scale = width / 48;
	int side;

	gfx_translate(g, x, y);
	gfx_scale(g, scale, scale);
	for (side = 0; side < 2; side++) {
		gfx_scale(g, -1, 1);
		gfx_move(g, 1, 62);
		gfx_cubic(g, 23, 56, 42, 43, 37, 19);
		gfx_cubic(g, 34, 3, 49, 1, 46, 12);
		gfx_cubic(g, 45, 16, 40, 15, 42, 10);
		gfx_pen(g, 0.4f, 1.4f, 0.7f, CHARTER_INK);
		gfx_move(g, 36, 35);
		gfx_cubic(g, 40, 26, 47, 28, 47, 18);
		gfx_quad(g, 50, 26, 44, 32);
		gfx_quad(g, 48, 32, 49, 30);
		gfx_cubic(g, 47, 39, 36, 35, 29, 48);
		gfx_quad(g, 34, 41, 36, 35);
		gfx_fill_linear(g, 36, 20, HEX(0x427fa9), 41, 40, LAPIS);
		gfx_move(g, 33, 42);
		gfx_quad(g, 37, 35, 43, 30);
		gfx_pen(g, 0.4f, 1, 0.2f, PARCHMENT);
		gfx_move(g, 22, 53);
		gfx_cubic(g, 33, 41, 42, 49, 46, 39);
		gfx_cubic(g, 44, 51, 30, 49, 22, 53);
		gfx_move(g, 33, 33);
		gfx_quad(g, 25, 25, 31, 14);
		gfx_quad(g, 36, 23, 33, 33);
		gfx_fill_linear(g, 30, 19, GOLD, 44, 48, HEX(0xb47616));
		gfx_ellipse(g, 31, 8, 2, 2);
		gfx_ellipse(g, 31, 55, 1.7f, 1.7f);
		gfx_fill(g, RUBRIC);
	}
	shield_path(g, -27, -3, 54);
	gfx_fill(g, CHARTER_INK);
	shield_path(g, -26, -2, 52);
	gfx_fill_linear(g, -20, 0, HEX(0xffdf7a), 23, 53, HEX(0xb47b14));
	g->m = keep;
}
