#include "raster.h"

#include <math.h>

PIXEL_INLINE u32 premultiply(u32 color)
{
	u32 a = color >> 24;

	return a << 24 | (scaled(color, a + (a >> 7)) & 0xffffff);
}

/* ---- One color ---- */

static int axis_rect(const Gfx* g)
{
	const Point* p = g->path.pt;

	return g->path.contours == 1 && g->path.points == 4 && p[0].y == p[1].y && p[1].x == p[2].x && p[2].y == p[3].y &&
		   p[3].x == p[0].x && p[0].x >= -1e6f && p[0].y >= -1e6f && p[2].x <= 1e6f && p[2].y <= 1e6f &&
		   p[0].x < p[2].x && p[0].y < p[2].y;
}

static void solid_span(u32* row, int start, int end, u32 color)
{
	__m128i pixels = _mm_set1_epi32((int) color);
	int x;

	for (x = start; x + 4 <= end; x += 4) {
		_mm_storeu_si128((__m128i*) (row + x), pixels);
	}
	for (; x < end; x++) {
		row[x] = color;
	}
}

/* An integer-aligned rectangle has whole coverage on every pixel inside it. */
static int fill_pixel_rect(Gfx* g, u32 color)
{
	const Point* p = g->path.pt;
	Box b;
	int x;
	int y;
	int solid = color >> 24 == 255;

	b = box_make((int) p[0].x, (int) p[0].y, (int) p[2].x, (int) p[2].y);
	if (b.x0 != p[0].x || b.y0 != p[0].y || b.x1 != p[2].x || b.y1 != p[2].y) {
		return 0;
	}
	b = box_cut(b, g->clip);
	for (y = b.y0; y < b.y1; y++) {
		u32* row = g->im->px + y * g->im->w;
		int end = b.x1;

		if (solid) {
			solid_span(row, b.x0, end, color);
		}
		else {
			for (x = b.x0; x < end; x++) {
				row[x] = over(row[x], color, 256);
			}
		}
	}
	return 1;
}

static void fill_rect_edge(u32* d, u32 color, float sum)
{
	float v = covered(sum);

	if (v > UNTOUCHED) {
		*d = v >= WHOLE ? color : over(*d, color, (u32) (v * 256 + 0.5f));
	}
}

void gfx_fill(Gfx* g, u32 color)
{
	Box b = g->clip;
	u32 s = premultiply(color_alpha(color, g->alpha));
	int solid = (s >> 24) == 255;
	int rect = axis_rect(g);
	int x;
	int y;

	if (s == 0 || (rect && fill_pixel_rect(g, s))) {
		path_drop(g);
		return;
	}
	if (cover(g, &b)) {
		int w = b.x1 - b.x0;

		for (y = b.y0; y < b.y1; y++) {
			const float* row = g->cells + (y - b.y0) * w;
			u32* d = g->im->px + y * g->im->w + b.x0;
			float sum = 0;

			/* Between the horizontal edges only the end pixels can have partial coverage.
			 * The left edge contributes to the first two cells, the right to the last. */
			if (rect && solid && b.x0 >= g->clip.x0 && w >= 8 && y > b.y0 && y + 1 < b.y1) {
				fill_rect_edge(d, s, row[0]);
				solid_span(d, 1, w - 1, s);
				fill_rect_edge(d + w - 1, s, row[0] + row[1] + row[w - 1]);
				continue;
			}
			for (x = 0; x < g->clip.x0 - b.x0; x++) {
				sum += row[x];
			}
			for (; x < w; x++) {
				float v;
				int a;

				sum += row[x];
				v = covered(sum);
				if (v > UNTOUCHED) {
					a = v >= WHOLE ? 256 : (int) (v * 256 + 0.5f);
					d[x] = a == 256 && solid ? s : over(d[x], s, (u32) a);
				}
			}
		}
	}
	path_drop(g);
}

/* ---- Gradients ---- */

/* Breaks up the steps of slow gradients. */
static const u8 bayer[8][8] = {
	{0, 32, 8, 40, 2, 34, 10, 42},
	{48, 16, 56, 24, 50, 18, 58, 26},
	{12, 44, 4, 36, 14, 46, 6, 38},
	{60, 28, 52, 20, 62, 30, 54, 22},
	{3, 35, 11, 43, 1, 33, 9, 41},
	{51, 19, 59, 27, 49, 17, 57, 25},
	{15, 47, 7, 39, 13, 45, 5, 37},
	{63, 31, 55, 23, 61, 29, 53, 21}
};

static __m128i dither_colors(u32 a, u32 b)
{
	const __m128i zero = _mm_setzero_si128();
	__m128i first = _mm_unpacklo_epi8(_mm_cvtsi32_si128((int) a), zero);
	__m128i last = _mm_unpacklo_epi8(_mm_cvtsi32_si128((int) b), zero);

	return _mm_unpacklo_epi16(first, last);
}

PIXEL_INLINE u32 mix_dither(__m128i colors, float t, int x, int y)
{
	int k = (int) (t * 4096);
	int noise = bayer[y & 7][x & 7] * 64;
	__m128i weights = _mm_set1_epi32((k << 16) | (4096 - k));
	__m128i channels = _mm_madd_epi16(colors, weights);

	channels = _mm_srli_epi32(_mm_add_epi32(channels, _mm_set1_epi32(noise)), 12);
	channels = _mm_packs_epi32(channels, channels);
	return (u32) _mm_cvtsi128_si32(_mm_packus_epi16(channels, channels));
}

#define STRIPE_WIDTH 128

/* The coverage stays the same along the next four pixels. */
PIXEL_INLINE int no_edges(const float* row)
{
	return _mm_movemask_ps(_mm_cmpeq_ps(_mm_loadu_ps(row), _mm_setzero_ps())) == 15;
}

/* The ribbons have a horizontal gradient. Only the dither changes down
 * a column and it repeats every eight rows. Both colors are opaque. */
static void fill_stripe(Gfx* g, Box b, float ox, float ux, __m128i colors)
{
	u32 tile[8][STRIPE_WIDTH];
	int w = b.x1 - b.x0;
	int x;
	int y;

	for (x = 0; x < w; x++) {
		float dx = (float) (b.x0 + x) + 0.5f - ox;
		float t = clampf(dx * ux, 0, 1);

		for (y = 0; y < 8; y++) {
			tile[y][x] = mix_dither(colors, t, b.x0 + x, y);
		}
	}
	for (y = b.y0; y < b.y1; y++) {
		const float* row = g->cells + (y - b.y0) * w;
		const u32* source = tile[y & 7];
		u32* d = g->im->px + y * g->im->w + b.x0;
		float sum = 0;

		for (x = 0; x < g->clip.x0 - b.x0; x++) {
			sum += row[x];
		}
		while (x < w) {
			float v;

			if (x + 4 <= w && no_edges(row + x)) {
				v = covered(sum);
				if (v >= WHOLE) {
					_mm_storeu_si128((__m128i*) (d + x), _mm_loadu_si128((const __m128i*) (source + x)));
				}
				if (v <= UNTOUCHED || v >= WHOLE) {
					x += 4;
					continue;
				}
			}
			sum += row[x];
			v = covered(sum);
			if (v > UNTOUCHED) {
				d[x] = v >= WHOLE ? source[x] : over(d[x], source[x], (u32) (v * 256 + 0.5f));
			}
			x++;
		}
	}
}

/* The sunbeams rotate through a stationary gradient. Keep the premultiplied
 * colors in each worker's band, independent of the path bounds and coverage. */
static void band_ready(RadialBand* r, const Box* clip, float ox, float oy, float scale, u32 inner, u32 outer)
{
	Image* im = &r->pixels;
	int width = clip->x1 - clip->x0;
	int height = clip->y1 - clip->y0;

	if (im->w != width || im->h != height) {
		image_new(im, width, height);
	}
	else if (
		r->x != clip->x0 || r->y != clip->y0 || r->ox != ox || r->oy != oy || r->scale != scale || r->inner != inner ||
		r->outer != outer
	) {
		image_clear(im, 0);
	}
	r->x = clip->x0;
	r->y = clip->y0;
	r->ox = ox;
	r->oy = oy;
	r->scale = scale;
	r->inner = inner;
	r->outer = outer;
}

/* Skips empty cells, sixteen at a time. */
PIXEL_INLINE int skip_gap(const float* row, int x, int w)
{
	while (x + 16 <= w) {
		__m128 first = _mm_or_ps(_mm_loadu_ps(row + x), _mm_loadu_ps(row + x + 4));
		__m128 last = _mm_or_ps(_mm_loadu_ps(row + x + 8), _mm_loadu_ps(row + x + 12));

		if (_mm_movemask_ps(_mm_cmpeq_ps(_mm_or_ps(first, last), _mm_setzero_ps())) != 15) {
			break;
		}
		x += 16;
	}
	return x;
}

static void fill_radial_band(Gfx* g, Box b, float ox, float oy, float scale, u32 inner, u32 outer)
{
	RadialBand* r = &g->radial;
	Image* im = &r->pixels;
	int width = g->clip.x1 - g->clip.x0;
	int w = b.x1 - b.x0;
	__m128i colors = dither_colors(inner, outer);
	int x, y;

	band_ready(r, &g->clip, ox, oy, scale, inner, outer);
	for (y = b.y0; y < b.y1; y++) {
		const float* row = g->cells + (y - b.y0) * w;
		u32* source = im->px + (y - r->y) * width + (b.x0 - r->x);
		u32* d = g->im->px + y * g->im->w + b.x0;
		float sum = 0;
		float dy = (float) y + 0.5f - oy;

		x = 0;
		while (x < w) {
			float v;

			/* Between edges the running coverage stays constant. Skip the gaps
			 * in long runs and blend the fully covered, cached colors in fours. */
			if (x + 4 <= w && no_edges(row + x)) {
				v = covered(sum);
				if (v <= UNTOUCHED) {
					x = skip_gap(row, x + 4, w);
					continue;
				}
				if (v >= WHOLE) {
					do {
						__m128i c = _mm_loadu_si128((const __m128i*) (source + x));

						if (_mm_movemask_epi8(_mm_cmpeq_epi32(c, _mm_setzero_si128()))) {
							break;
						}
						_mm_storeu_si128((__m128i*) (d + x), over_four(d + x, c));
						x += 4;
					} while (x + 4 <= w && no_edges(row + x));
					if (x == w) {
						break;
					}
				}
			}
			sum += row[x];
			v = covered(sum);
			if (v > UNTOUCHED) {
				/* Transparent samples can safely be computed again. */
				if (!source[x]) {
					float dx = (float) (b.x0 + x) + 0.5f - ox;
					float t = (float) sqrt(dx * dx + dy * dy) * scale;

					source[x] = premultiply(mix_dither(colors, clampf(t, 0, 1), b.x0 + x, y));
				}
				d[x] = over(d[x], source[x], v >= WHOLE ? 256 : (u32) (v * 256 + 0.5f));
			}
			x++;
		}
	}
}

/* t of a pixel is linear in x and y, or the distance from the center. */
static void fill_gradient(Gfx* g, int radial, float ox, float oy, float ux, float uy, u32 c0, u32 c1)
{
	Box b = g->clip;
	int x;
	int y;

	if (cover(g, &b)) {
		int w = b.x1 - b.x0;
		__m128i colors = dither_colors(c0, c1);

		if (!radial && uy == 0 && g->alpha == 1 && (c0 & c1) >> 24 == 255 && w <= STRIPE_WIDTH && b.y1 - b.y0 >= 24) {
			fill_stripe(g, b, ox, ux, colors);
			path_drop(g);
			return;
		}
		for (y = b.y0; y < b.y1; y++) {
			const float* row = g->cells + (y - b.y0) * w;
			u32* d = g->im->px + y * g->im->w + b.x0;
			float sum = 0;
			float dy = (float) y + 0.5f - oy;

			for (x = 0; x < g->clip.x0 - b.x0; x++) {
				sum += row[x];
			}
			for (; x < w; x++) {
				float v;

				sum += row[x];
				v = covered(sum);
				if (v > UNTOUCHED) {
					float dx = (float) (b.x0 + x) + 0.5f - ox;
					float t = radial ? (float) sqrt(dx * dx + dy * dy) * ux : dx * ux + dy * uy;
					u32 s = mix_dither(colors, clampf(t, 0, 1), b.x0 + x, y);

					if (g->alpha < 1) {
						s = color_alpha(s, g->alpha);
					}
					d[x] = v >= WHOLE && s >> 24 == 255
							   ? s
							   : over(d[x], premultiply(s), v >= WHOLE ? 256 : (u32) (v * 256 + 0.5f));
				}
			}
		}
	}
	path_drop(g);
}

void gfx_fill_linear(Gfx* g, float x0, float y0, u32 c0, float x1, float y1, u32 c1)
{
	const Matrix* m = &g->m;
	float px = x0 * m->a + y0 * m->c + m->e;
	float py = x0 * m->b + y0 * m->d + m->f;
	float dx = x1 * m->a + y1 * m->c + m->e - px;
	float dy = x1 * m->b + y1 * m->d + m->f - py;
	float n = dx * dx + dy * dy;

	if (n < 1e-6f) {
		n = 1;
	}
	fill_gradient(g, 0, px, py, dx / n, dy / n, c0, c1);
}

void gfx_fill_radial(Gfx* g, float cx, float cy, float r, u32 inner, u32 outer)
{
	const Matrix* m = &g->m;
	float ox = cx * m->a + cy * m->c + m->e;
	float oy = cx * m->b + cy * m->d + m->f;
	float scale = 1 / (r * gfx_zoom(g));
	Box b = g->clip;

	if (r >= 128 && g->alpha == 1 && !g->prefix && b.y1 - b.y0 <= 64) {
		if (cover(g, &b)) {
			fill_radial_band(g, b, ox, oy, scale, inner, outer);
		}
		path_drop(g);
		return;
	}
	fill_gradient(g, 1, ox, oy, scale, 0, inner, outer);
}

void gfx_sky(Gfx* g, const float* y, const u32* color, int count, const Box* area)
{
	Box b = box_cut(*area, g->clip);
	int i;
	int j;

	for (j = b.y0; j < b.y1; j++) {
		float at = ((float) j + 0.5f - g->m.f) / g->m.d;
		int k = 0;
		u32* d = g->im->px + j * g->im->w;
		__m128i colors;

		while (k + 2 < count && at > y[k + 1]) {
			k++;
		}
		colors = dither_colors(color[k], color[k + 1]);
		at = clampf((at - y[k]) / (y[k + 1] - y[k]), 0, 1);
		for (i = b.x0; i < b.x1; i++) {
			d[i] = mix_dither(colors, at, i, j);
		}
	}
}

/* ---- Masks ---- */

void gfx_mask(Gfx* g, u8* mask, int w, int h)
{
	Box b = box_make(0, 0, w, h);
	int x;
	int y;

	if (cover(g, &b)) {
		int cw = b.x1 - b.x0;

		for (y = b.y0; y < b.y1; y++) {
			const float* row = g->cells + (y - b.y0) * cw;
			u8* d = mask + y * w + b.x0;
			float sum = 0;

			for (x = 0; x < cw; x++) {
				float v;
				int a;

				sum += row[x];
				v = covered(sum);
				a = v >= 1 ? 255 : (int) (v * 255 + 0.5f);
				if (a > d[x]) {
					d[x] = (u8) a;
				}
			}
		}
	}
	path_drop(g);
}
