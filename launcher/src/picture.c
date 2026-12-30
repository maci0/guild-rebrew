#include "raster.h"

/* Places in a picture are 16.16 fixed point. */
#define ONE 65536

/* Nearly opaque counts as opaque. */
PIXEL_INLINE u32 picture_over(u32 to, u32 color, u32 fade)
{
	u32 a;

	if (fade < 256) {
		color = scaled(color, fade);
	}
	a = color >> 24;
	if (a >= 254) {
		return color | 0xff000000u;
	}
	return a ? color + scaled(to, 256 - a) : to;
}

/* A translated row with one axis already aligned needs at most two samples per pixel. */
static void translated_row(u32* out, const Image* from, int n, int u, int v, u32 fade)
{
	int x = u >> 16;
	int y = v >> 16;
	int first = x < 0 ? -x : 0;
	int end = from->w - 1 - x;
	u32 fx = (u32) (u >> 8 & 255);
	u32 fy = (u32) (v >> 8 & 255);
	u32 mix = fx | fy;
	int offset = fx ? 1 : from->w;
	int i;

	if (y < 0 || y >= from->h - 1) {
		return;
	}
	if (end > n) {
		end = n;
	}
	for (i = first; i < end; i++) {
		const u32* p = from->px + y * from->w + (x + i);
		u32 color = p[0];

		if (mix) {
			color = between(color, p[offset], mix);
		}
		out[i] = picture_over(out[i], color, fade);
	}
}

/* Interpolate eight channels. The result fits in 16 bits before the shift,
 * including when the difference wraps during multiplication. */
PIXEL_INLINE __m128i between_eight(__m128i a, __m128i b, __m128i weight)
{
	__m128i change = _mm_mullo_epi16(_mm_sub_epi16(b, a), weight);

	return _mm_srli_epi16(_mm_add_epi16(_mm_slli_epi16(a, 8), change), 8);
}

PIXEL_INLINE __m128i fractions(int start, int step)
{
	__m128i offsets = _mm_set_epi32(3 * step, 2 * step, step, 0);
	__m128i coords = _mm_add_epi32(_mm_set1_epi32(start), offsets);
	__m128i part = _mm_and_si128(_mm_srli_epi32(coords, 8), _mm_set1_epi32(255));

	return _mm_or_si128(part, _mm_slli_epi32(part, 16));
}

/* Four adjacent samples share two source rows. Round after each axis
 * just as in picture_one, including the alpha channel. */
PIXEL_INLINE void picture_four(u32* out, const u32* p, int stride, int u, int v, int dx, int dy)
{
	const __m128i zero = _mm_setzero_si128();
	__m128i a = _mm_loadu_si128((const __m128i*) p);
	__m128i b = _mm_loadu_si128((const __m128i*) (p + 1));
	__m128i c = _mm_loadu_si128((const __m128i*) (p + stride));
	__m128i d = _mm_loadu_si128((const __m128i*) (p + stride + 1));
	__m128i any = _mm_or_si128(_mm_or_si128(a, b), _mm_or_si128(c, d));
	__m128i fx, fy, left, right, low, high, colors;
	__m128i alpha, opaque, keep, to;

	if (_mm_movemask_epi8(_mm_cmpeq_epi32(any, zero)) == 0xffff) {
		return;
	}
	fx = fractions(u, dx);
	fy = fractions(v, dy);
	left = _mm_unpacklo_epi32(fx, fx);
	right = _mm_unpackhi_epi32(fx, fx);
	low = between_eight(
		between_eight(_mm_unpacklo_epi8(a, zero), _mm_unpacklo_epi8(b, zero), left),
		between_eight(_mm_unpacklo_epi8(c, zero), _mm_unpacklo_epi8(d, zero), left),
		_mm_unpacklo_epi32(fy, fy)
	);
	high = between_eight(
		between_eight(_mm_unpackhi_epi8(a, zero), _mm_unpackhi_epi8(b, zero), right),
		between_eight(_mm_unpackhi_epi8(c, zero), _mm_unpackhi_epi8(d, zero), right),
		_mm_unpackhi_epi32(fy, fy)
	);
	colors = _mm_packus_epi16(low, high);
	/* picture_over treats both 254 and 255 as opaque. */
	alpha = _mm_srli_epi32(colors, 24);
	opaque = _mm_cmpgt_epi32(alpha, _mm_set1_epi32(253));
	colors = _mm_or_si128(_mm_andnot_si128(_mm_cmpeq_epi32(alpha, zero), colors), _mm_slli_epi32(opaque, 24));
	if (_mm_movemask_epi8(opaque) != 0xffff) {
		keep = _mm_andnot_si128(opaque, _mm_sub_epi32(_mm_set1_epi32(256), alpha));
		keep = _mm_or_si128(keep, _mm_slli_epi32(keep, 16));
		to = _mm_loadu_si128((const __m128i*) out);
		low = _mm_mullo_epi16(_mm_unpacklo_epi8(to, zero), _mm_unpacklo_epi32(keep, keep));
		high = _mm_mullo_epi16(_mm_unpackhi_epi8(to, zero), _mm_unpackhi_epi32(keep, keep));
		colors = _mm_add_epi32(colors, _mm_packus_epi16(_mm_srli_epi16(low, 8), _mm_srli_epi16(high, 8)));
	}
	_mm_storeu_si128((__m128i*) out, colors);
}

PIXEL_INLINE void picture_one(u32* out, const u32* p, int stride, int u, int v, u32 fade)
{
	u32 fx;
	u32 fy;
	u32 c;

	if (!(p[0] | p[1] | p[stride] | p[stride + 1])) {
		return;
	}
	fx = (u32) (u >> 8 & 255);
	fy = (u32) (v >> 8 & 255);
	c = between(between(p[0], p[1], fx), between(p[stride], p[stride + 1], fx), fy);
	*out = picture_over(*out, c, fade);
}

static void adjacent_row(u32* o, const Image* from, int width, int u, int v, int step_x, int step_y)
{
	int px;

	for (px = 0; px < width; px++, o++, u += step_x, v += step_y) {
		int ix = u >> 16;
		int iy = v >> 16;

		if (ix < 0 || iy < 0 || ix >= from->w - 1 || iy >= from->h - 1) {
			continue;
		}
		/* Relative to a one-pixel step the drift is linear. If both
		 * ends stay in their cells, so do the middle samples. */
		if (px + 4 <= width && ix + 4 < from->w && (unsigned int) ((u & (ONE - 1)) + 3 * (step_x - ONE)) < ONE &&
			(unsigned int) ((v & (ONE - 1)) + 3 * step_y) < ONE) {
			picture_four(o, from->px + iy * from->w + ix, from->w, u, v, step_x, step_y);
			px += 3;
			o += 3;
			u += 3 * step_x;
			v += 3 * step_y;
			continue;
		}

		picture_one(o, from->px + iy * from->w + ix, from->w, u, v, 256);
	}
}

/* The pixels that a picture reaches. */
static Box landing(const Matrix* m, const Image* from)
{
	float low_x = 1e9f;
	float low_y = 1e9f;
	float high_x = -1e9f;
	float high_y = -1e9f;
	int i;

	for (i = 0; i < 4; i++) {
		float u = i & 1 ? (float) from->w : 0;
		float v = i & 2 ? (float) from->h : 0;
		float qx = m->a * u + m->c * v + m->e;
		float qy = m->b * u + m->d * v + m->f;

		low_x = qx < low_x ? qx : low_x;
		high_x = qx > high_x ? qx : high_x;
		low_y = qy < low_y ? qy : low_y;
		high_y = qy > high_y ? qy : high_y;
	}
	return box_make(below(low_x), below(low_y), above(high_x) + 1, above(high_y) + 1);
}

void gfx_picture(Gfx* g, const Image* from, float x, float y)
{
	Matrix m = g->m;
	float zoom = g->zoom; /* of the picture, whatever the transform does */
	float det;
	float ox;
	float oy;
	int step_x;
	int step_y;
	int adjacent;
	u32 fade;
	Box b;
	int px;
	int py;

	m.a /= zoom;
	m.b /= zoom;
	m.c /= zoom;
	m.d /= zoom;
	m.e = g->m.a * x + g->m.c * y + g->m.e;
	m.f = g->m.b * x + g->m.d * y + g->m.f;
	det = m.a * m.d - m.b * m.c;
	if (!from->px || (det < 1e-6f && det > -1e-6f)) {
		return;
	}
	b = box_cut(landing(&m, from), g->clip);
	fade = (u32) (256 * clampf(g->alpha, 0, 1));
	step_x = (int) (m.d / det * ONE);
	step_y = (int) (-m.b / det * ONE);
	/* Four samples can stay adjacent only if three steps drift less
	 * than one pixel on both axes. */
	adjacent = fade == 256 && from->px != g->im->px && step_x >= ONE - ONE / 3 && step_x <= ONE + ONE / 3 &&
			   step_y >= -ONE / 3 && step_y <= ONE / 3;
	for (py = b.y0; py < b.y1; py++) {
		float dx = (float) b.x0 + 0.5f - m.e;
		float dy = (float) py + 0.5f - m.f;
#ifdef _MSC_VER
		/* Keep the original x87 precision of the vertical origin even
		 * when the sampler makes the compiler spill this product. */
		double tilt = (double) m.b * dx;
#else
		float tilt = m.b * dx;
#endif
		u32* o = g->im->px + py * g->im->w + b.x0;
		int u;
		int v;

		ox = (m.d * dx - m.c * dy) / det - 0.5f;
		oy = (float) (m.a * dy - tilt) / det - 0.5f;
		u = (int) (ox * ONE);
		v = (int) (oy * ONE);
		if (step_x == ONE && !step_y && (!(u & 0xff00) || !(v & 0xff00))) {
			translated_row(o, from, b.x1 - b.x0, u, v, fade);
			continue;
		}

		if (adjacent) {
			adjacent_row(o, from, b.x1 - b.x0, u, v, step_x, step_y);
			continue;
		}
		for (px = b.x0; px < b.x1; px++, o++, u += step_x, v += step_y) {
			int ix = u >> 16;
			int iy = v >> 16;
			if (ix >= 0 && iy >= 0 && ix < from->w - 1 && iy < from->h - 1) {
				picture_one(o, from->px + iy * from->w + ix, from->w, u, v, fade);
			}
		}
	}
}
