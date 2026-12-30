/* What is gilded on the charter: the illuminated initial and the frames of the miniatures. */
#include "charter.h"
#include "text.h"

#include <math.h>
#include <string.h>

#define PI 3.14159265f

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

/* ---- The initial ---- */

/* Three leaves around a direction. */
static void bud_path(Gfx* g, float bx, float by, float s, float direction)
{
	int leaf;

	for (leaf = -1; leaf < 2; leaf++) {
		float a = direction + (float) leaf * 1.05f;
		float tx = bx + s * 0.062f * (float) cos(a);
		float ty = by + s * 0.062f * (float) sin(a);
		float wx = -s * 0.026f * (float) sin(a);
		float wy = s * 0.026f * (float) cos(a);

		gfx_move(g, bx, by);
		gfx_quad(g, (bx + tx) / 2 + wx, (by + ty) / 2 + wy, tx, ty);
		gfx_quad(g, (bx + tx) / 2 - wx, (by + ty) / 2 - wy, bx, by);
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

			bud_path(g, bx, by, s, bud[i][2] + (k ? PI : 0));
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

static void gold_letter(Gfx* g, float x, float y, float s, const char* letter, float sheen)
{
	float size = s * 0.98f;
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

void charter_initial(Gfx* g, float x, float y, float s, const char* letter, float sheen, Image* cache)
{
	float in = s * 0.085f;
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
	gold_letter(g, x, y, s, letter, sheen);
}
