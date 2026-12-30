#include "arms_shapes.h"
#include "raster.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

void arms_end(ArmsPaint* paint)
{
	gfx_end(&paint->brush);
	image_free(&paint->face);
	image_free(&paint->cloth);
	image_free(&paint->flag);
	free(paint->mask);
	free(paint->tone);
	memset(paint, 0, sizeof(*paint));
}

/* ---- The shield ---- */

/* Cloth shading is fixed in the fabric, before the rows shift with the wind.
 * The extra column catches the last pixel of the interpolated mask. */
static u32 cloth_tone(ArmsPaint* paint, int from, int j, float t)
{
	int w = paint->face.w;
	u8* value = paint->tone + j * (w + 1) + from;

	if (!*value) {
		float x = (float) from / (float) w;
		float shade = 0.5f + 0.32f * (float) sin(x * 9.5f + t * 1.7f + 0.5f) + 0.36f * noise2(x * 30, t * 38, 71);

		*value = (u8) (255 - 88 * clampf(shade - 0.1f, 0, 1));
	}
	return 0xff000000u | (u32) *value * 0x10101u;
}

/* Draws into a layer first, because the pieces of the shield are cut to its outline. Paint on cloth follows
 * its bulge, which moves the lower end `bulge` pixels to the right, and takes its folds. */
static void cut_to_mask(Gfx* g, ArmsPaint* paint, int x0, int y0, float bulge)
{
	const Image* layer = &paint->face;
	const u8* mask = paint->mask;
	int room = bulge != 0 ? (int) fabs(bulge) + 2 : 0;
	int i;
	int j;
	int width = layer->w + 2 * room;
	Image out;
	Box clip = g->clip;

	/* The sail widens and narrows by a few pixels as it bends. Keep the
	 * widest buffer and pack the current rows at their actual stride. */
	if (paint->cloth.w < width || paint->cloth.h != layer->h) {
		image_new(&paint->cloth, width, layer->h);
	}
	out = paint->cloth;
	out.w = width;
	for (j = clip.y0 > y0 ? clip.y0 - y0 : 0; j < layer->h && y0 + j < clip.y1; j++) {
		float t = (float) j / (float) layer->h;
		float shift = bulge * (t * t - 0.3f) + (float) room;
		int whole = below(shift);
		u32 part = (u32) ((shift - (float) whole) * 256);

		for (i = 0; i < width; i++) {
			int from = i - whole;
			u32 right = from >= 0 && from < layer->w ? mask[j * layer->w + from] : 0;
			u32 left = from >= 1 && from <= layer->w ? mask[j * layer->w + from - 1] : 0;
			u32 m = (right * (256 - part) + left * part) >> 8;
			u32 p;

			if (!m) {
				out.px[j * width + i] = 0;
				continue;
			}
			p = layer->px[j * layer->w + (from < 0 ? 0 : from >= layer->w ? layer->w - 1 : from)];
			if (room) {
				u32 before = from >= 1 && from <= layer->w ? layer->px[j * layer->w + from - 1] : p;

				p = color_mul(color_mix(p, before, (float) part / 256), cloth_tone(paint, from, j, t));
			}
			m += m >> 7;
			out.px[j * width + i] = scaled(p, m);
		}
	}
	image_blend(g->im, &out, x0 - room, y0, &clip, g->alpha);
}

static u32 darker(u32 color, float t)
{
	return color_mix(color, HEX(0x1d100b), t);
}

static void paint_field(Gfx* l, const Arms* arms, float x, float y, float w)
{
	float h = w * SHIELD_TALL;
	float line = w * 0.022f;

	if (arms->field != FIELD_PLAIN) {
		second_path(l, arms->field, x, y, w, h);
		gfx_fill(l, tincture_color(arms->tincture[1]));
	}
	if (arms->extra == EXTRA_CHIEF) {
		gfx_rect(l, x, y, w, h * 0.27f);
		gfx_fill(l, tincture_color(arms->extra_tincture));
		gfx_rect(l, x, y + h * 0.27f, w, line);
		gfx_fill(l, HEX(0x2a1a12));
	}
	else if (arms->extra == EXTRA_BORDURE) {
		shield_path(l, x, y, w);
		gfx_line(l, x, y);
		gfx_stroke(l, w * 0.17f, HEX(0x2a1a12));
		shield_path(l, x, y, w);
		gfx_line(l, x, y);
		gfx_stroke(l, w * 0.17f - line * 2, tincture_color(arms->extra_tincture));
	}
}

static void paint_charges(Gfx* l, const Arms* arms, float x, float y, float w)
{
	u32 c = tincture_color(arms->charge_tincture);
	float line = w * 0.022f;
	Places p;
	int i;

	place_charges(arms, x, y, w, w * SHIELD_TALL, &p);
	for (i = 0; i < arms->count; i++) {
		charge_path(l, arms->charge, p.x[i], p.y[i] + line, p.r);
		gfx_fill(l, color_alpha(HEX(0x1d100b), 0.45f));
		charge_path(l, arms->charge, p.x[i], p.y[i], p.r);
		gfx_fill_linear(
			l,
			p.x[i] - p.r,
			p.y[i] - p.r,
			color_mix(c, HEX(0xffffff), arms->charge_tincture <= ARGENT ? 0.3f : 0.12f),
			p.x[i] + p.r,
			p.y[i] + p.r,
			darker(c, 0.12f)
		);
	}
}

static void shield_face(Gfx* g, ArmsPaint* paint, float x, float y, float w, u32 light, float bulge)
{
	const Arms* arms = paint->design;
	float h = w * SHIELD_TALL;
	float zoom = gfx_zoom(g);
	int x0 = below(x * g->m.a + g->m.e) - 1;
	int y0 = below(y * g->m.d + g->m.f) - 1;
	int pw = (int) (w * zoom) + 4;
	int ph = (int) (h * zoom) + 4;
	Image* layer = &paint->face;
	Gfx* l = &paint->brush;
	int i;

	/* Cloth shifts pixels horizontally. The border can reach beyond the face. */
	if (y0 >= g->clip.y1 || y0 + ph <= g->clip.y0) {
		return;
	}
	if (layer->w != pw || layer->h != ph) {
		image_new(layer, pw, ph);
		free(paint->mask);
		free(paint->tone);
		paint->mask = (u8*) gfx_alloc((unsigned int) (pw * ph));
		paint->tone = (u8*) gfx_alloc((unsigned int) ((pw + 1) * ph));
	}
	else {
		memset(paint->mask, 0, (size_t) (pw * ph));
	}
	image_clear(layer, tincture_color(arms->tincture[0]));
	gfx_reuse(l, layer, zoom);
	l->m.e = x * g->m.a + g->m.e - (float) x0 - x * zoom;
	l->m.f = y * g->m.d + g->m.f - (float) y0 - y * zoom;
	shield_path(l, x, y, w);
	gfx_mask(l, paint->mask, pw, ph);
	paint_field(l, arms, x, y, w);
	paint_charges(l, arms, x, y, w);
	/* Light from the upper left, shade on the other side. */
	gfx_rect(l, x, y, w, h);
	gfx_fill_linear(l, x, y, 0x30fff4d8u, x + w, y + h, 0x00fff4d8u);
	gfx_rect(l, x + w / 2, y, w / 2, h);
	gfx_fill_linear(l, x + w / 2, y, 0x001d100bu, x + w, y, 0x381d100bu);
	for (i = 0; i < pw * ph; i++) {
		layer->px[i] = color_mul(layer->px[i], light);
	}
	cut_to_mask(g, paint, x0, y0, bulge * zoom);
}

void arms_draw(Gfx* g, ArmsPaint* paint, float x, float y, float w, u32 light, float bulge)
{
	shield_face(g, paint, x, y, w, light, bulge);
	shield_path(g, x, y, w);
	gfx_line(g, x, y);
	gfx_stroke(g, w * 0.035f, HEX(0x2a1a12));
}

/* ---- The banner ---- */

/* Paints the flag as it hangs without wind. */
static void flag_ready(ArmsPaint* paint, float w, float h, float zoom, u32 light)
{
	const Arms* arms = paint->design;
	Image* flag = &paint->flag;
	Gfx* f = &paint->brush;
	int pw = (int) (w * zoom) + 1;
	int ph = (int) (h * zoom) + 1;
	int i;

	if (flag->px && paint->flag_zoom == zoom && paint->flag_w == w && paint->flag_h == h &&
		paint->flag_light == light && !memcmp(arms, &paint->flag_design, sizeof(*arms))) {
		return;
	}
	if (flag->w != pw || flag->h != ph) {
		image_new(flag, pw, ph);
	}
	image_clear(flag, tincture_color(arms->tincture[0]));
	gfx_reuse(f, flag, zoom);
	if (arms->field != FIELD_PLAIN) {
		second_path(f, arms->field, 0, 0, w, h);
		gfx_fill(f, tincture_color(arms->tincture[1]));
	}
	charge_path(f, arms->charge, w * 0.46f, h * 0.5f, h * 0.36f);
	gfx_fill(f, tincture_color(arms->charge_tincture));
	for (i = 0; i < pw * ph; i++) {
		flag->px[i] = color_mul(flag->px[i], light);
	}
	paint->flag_design = *arms;
	paint->flag_zoom = zoom;
	paint->flag_w = w;
	paint->flag_h = h;
	paint->flag_light = light;
}

/* The wind moves the cloth column by column. */
void arms_banner(Gfx* g, ArmsPaint* paint, float x, float y, float w, float h, float wave, u32 light)
{
	float zoom = gfx_zoom(g);
	int pw = (int) (w * zoom) + 1;
	int ph = (int) (h * zoom) + 1;
	int x0 = below(x * g->m.a + g->m.e + 0.5f);
	int y0 = below(y * g->m.d + g->m.f + 0.5f);
	int reach = (int) (h * 0.16f * zoom) + 1;
	const Image* flag = &paint->flag;
	int i;
	int j;

	/* Include the full bend of the cloth and its interpolated bottom row. */
	if (x0 >= g->clip.x1 || x0 + pw <= g->clip.x0 || y0 - reach >= g->clip.y1 || y0 + ph + reach < g->clip.y0) {
		return;
	}
	flag_ready(paint, w, h, zoom, light);
	for (i = 0; i < pw; i++) {
		float t = (float) i / (float) pw;
		float bend = (float) sin(wave - t * 6) * t * h * 0.16f * zoom;
		float shade = (float) cos(wave - t * 6) * t * 0.35f;
		int whole = below(bend);
		u32 part = (u32) ((bend - (float) whole) * 256);
		int first = g->clip.y0 - y0 - 1 - whole;
		int end = g->clip.y1 - y0 - 1 - whole;

		for (j = first > -1 ? first : -1; j < ph && j < end; j++) {
			int px = x0 + i;
			int py = y0 + j + 1 + whole;
			u32 upper = j >= 0 ? flag->px[j * pw + i] : 0;
			u32 lower = j + 1 < ph ? flag->px[(j + 1) * pw + i] : 0;
			/* The row at py lies between two rows of the flag. */
			float cover = (upper ? (float) part : 0) + (lower ? (float) (256 - part) : 0);
			u32 c = upper && lower ? color_mix(lower, upper, (float) part / 256) : upper ? upper : lower;

			if (cover > 0 && px >= g->clip.x0 && px < g->clip.x1) {
				u32* d = g->im->px + py * g->im->w + px;

				c = shade > 0 ? color_mix(c, HEX(0xfff4d8), shade * 0.5f) : color_mix(c, HEX(0x1d100b), -shade);
				*d = color_mix(*d, c, cover / 256);
			}
		}
	}
}
