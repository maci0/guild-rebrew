#include "charter.h"

#include "arms_shapes.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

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

/* Broad stains, a grain of pores and fibers, and browned edges. `inside` is 0 to 1 from the edge to the middle. */
static void parchment_at(float ux, float uy, float inside, float* color)
{
	float stain = noise2(ux / 120, uy / 100, 31) * 0.6f + noise2(ux / 37, uy / 41, 32) * 0.4f;
	float grain = noise2(ux * 1.3f, uy * 1.3f, 33) - 0.5f;
	float fiber = noise2(ux / 16, uy * 1.1f, 34);
	float rim = 1 - clampf((inside - 0.42f) / 0.56f, 0, 1);
	float fold_a = uy - 268 - 1.5f * noise1(ux / 60, 41);
	float fold_b = uy - 482 - 1.5f * noise1(ux / 50, 42);
	float light = 1 + (stain - 0.5f) * 0.075f + grain * 0.028f;

	fiber = fiber > 0.78f ? (fiber - 0.78f) * 0.16f : 0;
	light -= fiber;
	light += 0.028f * (float) exp(-fold_a * fold_a / 5) - 0.04f * (float) exp(-(fold_a - 3) * (fold_a - 3) / 7);
	light += 0.028f * (float) exp(-fold_b * fold_b / 5) - 0.04f * (float) exp(-(fold_b - 3) * (fold_b - 3) / 7);
	rim = rim * rim * (0.75f + 0.5f * noise2(ux / 14, uy / 14, 35));
	color[0] = 243 * light;
	color[1] = (229 - (stain - 0.4f) * 8) * light;
	color[2] = (197 - (stain - 0.4f) * 22) * light;
	color[0] += (176 - color[0]) * rim * 0.66f;
	color[1] += (130 - color[1]) * rim * 0.66f;
	color[2] += (74 - color[2]) * rim * 0.66f;
}

/* The scribe's ruled margins. */
static void rule_margins(Gfx* g)
{
	gfx_rect(g, 111.5f, 44, 0.7f, 640);
	gfx_rect(g, 114.3f, 44, 0.7f, 640);
	gfx_rect(g, 607.6f, 72, 0.7f, 612);
	gfx_fill(g, color_alpha(HEX(0x8a4b3a), 0.2f));
}

/* The turned corner with its shadow. */
static void turn_corner(Gfx* g)
{
	gfx_move(g, 598, 30);
	gfx_quad(g, 596, 58, 590, 68);
	gfx_quad(g, 610, 65, 636, 66);
	gfx_line(g, 634, 62);
	gfx_fill_linear(g, 594, 72, color_alpha(HEX(0x4a2c14), 0.02f), 612, 50, color_alpha(HEX(0x4a2c14), 0.42f));
	gfx_move(g, 600, 30);
	gfx_quad(g, 601, 50, 595, 61);
	gfx_quad(g, 612, 59, 634.6f, 62);
	gfx_fill_linear(g, 596, 62, HEX(0xfbf2da), 616, 45, HEX(0xc9ab72));
	gfx_move(g, 600, 30);
	gfx_quad(g, 601, 50, 595, 61);
	gfx_quad(g, 612, 59, 634.6f, 62);
	gfx_stroke(g, 0.6f, color_alpha(HEX(0x7a5528), 0.6f));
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
	gfx_begin(&g, sheet, zoom);
	gfx_translate(&g, -SHEET_X, -SHEET_Y);
	outline(&g, 0);
	gfx_mask(&g, shape, sheet->w, sheet->h);
	memcpy(inside, shape, area);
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
			float c[3] = {0, 0, 0};

			if (s[x]) {
				parchment_at(ux, uy, (float) in[x] / 255, c);
			}
			dark *= 1 - cover;
			o[x] = clamp8(255 * cover + dark) << 24 | clamp8(c[0] * cover + 0.09f * dark) << 16 |
				   clamp8(c[1] * cover + 0.05f * dark) << 8 | clamp8(c[2] * cover + 0.06f * dark);
		}
	}
	free(shape);
	free(inside);
	free(shadow);
	rule_margins(&g);
	turn_corner(&g);
	gfx_end(&g);
	return 1;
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

/* ---- Signs ---- */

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
