#include "gfx.h"

#include <emmintrin.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ---- Memory and images ---- */

/* The launcher cannot draw without memory, so running out ends it. */
void* gfx_alloc(unsigned int bytes)
{
	void* p = calloc(bytes ? bytes : 1, 1);

	if (p == 0) {
		exit(3);
	}
	return p;
}

int image_new(Image* im, int w, int h)
{
	image_free(im);
	im->w = w < 1 ? 1 : w;
	im->h = h < 1 ? 1 : h;
	im->px = (u32*) gfx_alloc((unsigned int) im->w * (unsigned int) im->h * 4u);
	return 1;
}

void image_free(Image* im)
{
	free(im->px);
	im->px = 0;
	im->w = 0;
	im->h = 0;
}

void image_clear(Image* im, u32 color)
{
	int i;
	int n = im->w * im->h;

	for (i = 0; i < n; i++) {
		im->px[i] = color;
	}
}

void image_copy(Image* to, const Image* from, const Box* area)
{
	Box b = box_make(0, 0, to->w < from->w ? to->w : from->w, to->h < from->h ? to->h : from->h);
	int y;

	if (area) {
		b = box_cut(*area, b);
	}
	if (box_empty(&b)) {
		return;
	}
	for (y = b.y0; y < b.y1; y++) {
		memcpy(to->px + y * to->w + b.x0, from->px + y * from->w + b.x0, (size_t) (b.x1 - b.x0) * 4);
	}
}

/* Source over destination, both premultiplied. `a` is 0..256. */
static u32 over(u32 d, u32 s, u32 a)
{
	u32 rb;
	u32 ag;
	u32 inv;

	if (a != 256) {
		rb = ((s & 0x00ff00ffu) * a >> 8) & 0x00ff00ffu;
		ag = ((s >> 8) & 0x00ff00ffu) * a & 0xff00ff00u;
		s = rb | ag;
	}
	inv = 256 - (s >> 24) - (s >> 31);
	rb = ((d & 0x00ff00ffu) * inv >> 8) & 0x00ff00ffu;
	ag = ((d >> 8) & 0x00ff00ffu) * inv & 0xff00ff00u;
	return s + (rb | ag);
}

/* Keep the x87 coverage and gradient calculations in registers. Passing
 * their intermediate values as floats rounds some beam edges differently. */
#ifdef _MSC_VER
#define PIXEL_INLINE __forceinline
#else
#define PIXEL_INLINE
#endif

/* Move red and blue to the upper bytes before multiplying, then take
 * the high half of each product. Green and alpha use bits 8..15. */
static PIXEL_INLINE __m128i scale_four(__m128i pixels, __m128i factor)
{
	__m128i rb = _mm_mulhi_epu16(_mm_slli_epi16(pixels, 8), factor);
	__m128i ag = _mm_mullo_epi16(_mm_srli_epi16(pixels, 8), factor);

	return _mm_or_si128(rb, _mm_slli_epi16(_mm_srli_epi16(ag, 8), 8));
}

static PIXEL_INLINE __m128i over_four(const u32* d, __m128i c)
{
	const __m128i zero = _mm_setzero_si128();
	__m128i inverse = _mm_xor_si128(c, _mm_cmpeq_epi8(zero, zero));
	__m128i keep = _mm_add_epi32(_mm_srli_epi32(inverse, 24), _mm_srli_epi32(inverse, 31));
	__m128i to = _mm_loadu_si128((const __m128i*) d);

	/* Expand inverse alpha from 0..255 to 0..256 for both channel pairs. */
	keep = _mm_or_si128(keep, _mm_slli_epi32(keep, 16));
	return _mm_add_epi32(c, scale_four(to, keep));
}

/* over() for a row, four pixels at a time. */
static void blend_row(u32* d, const u32* s, int n, u32 a)
{
	const __m128i zero = _mm_setzero_si128();
	const __m128i ones = _mm_cmpeq_epi8(zero, zero);
	const __m128i share = _mm_set1_epi16((short) a);
	int i;

	for (i = 0; i + 4 <= n; i += 4) {
		__m128i c = _mm_loadu_si128((const __m128i*) (s + i));

		if (a == 256 && (_mm_movemask_epi8(_mm_cmpeq_epi8(c, ones)) & 0x8888) == 0x8888) {
			_mm_storeu_si128((__m128i*) (d + i), c);
			continue;
		}
		if (_mm_movemask_epi8(_mm_cmpeq_epi32(c, zero)) == 0xffff) {
			continue;
		}
		if (a != 256) {
			c = scale_four(c, share);
		}
		_mm_storeu_si128((__m128i*) (d + i), over_four(d + i, c));
	}
	for (; i < n; i++) {
		if (s[i]) {
			d[i] = over(d[i], s[i], a);
		}
	}
}

void image_blend(Image* to, const Image* from, int x, int y, const Box* clip, float alpha)
{
	Box b = box_cut(box_make(x, y, x + from->w, y + from->h), box_make(0, 0, to->w, to->h));
	u32 a = (u32) (clampf(alpha, 0, 1) * 256 + 0.5f);
	int j;

	if (clip) {
		b = box_cut(b, *clip);
	}
	if (box_empty(&b) || a == 0) {
		return;
	}
	for (j = b.y0; j < b.y1; j++) {
		blend_row(to->px + j * to->w + b.x0, from->px + (j - y) * from->w - x + b.x0, b.x1 - b.x0, a);
	}
}

/* The inverse weight at alpha 254 is one. Even white contributes
 * less than one channel unit after the shift in over(). */
int image_hides_back(const Image* im, Box b)
{
	int y;

	for (y = b.y0; y < b.y1; y++) {
		const u32* row = im->px + y * im->w;
		int x;

		for (x = b.x0; x + 16 <= b.x1; x += 16) {
			const u32* v = row + x;
			__m128i first =
				_mm_and_si128(_mm_loadu_si128((const __m128i*) v), _mm_loadu_si128((const __m128i*) (v + 4)));
			__m128i last =
				_mm_and_si128(_mm_loadu_si128((const __m128i*) (v + 8)), _mm_loadu_si128((const __m128i*) (v + 12)));
			__m128i alpha = _mm_srli_epi32(_mm_and_si128(first, last), 24);

			if (_mm_movemask_epi8(_mm_cmpgt_epi32(_mm_set1_epi32(254), alpha))) {
				return 0;
			}
		}
		for (; x < b.x1; x++) {
			if ((row[x] >> 24) < 254) {
				return 0;
			}
		}
	}
	return 1;
}

void image_compose(Image* to, const Image* back, const Image* front, int x, int y, Box rows)
{
	const __m128i zero = _mm_setzero_si128();
	const __m128i ones = _mm_cmpeq_epi8(zero, zero);
	Box b = box_cut(rows, box_make(x, y, x + front->w, y + front->h));
	int j;

	if (box_empty(&b)) {
		image_copy(to, back, &rows);
		return;
	}
	for (j = rows.y0; j < rows.y1; j++) {
		u32* d = to->px + j * to->w;
		const u32* under = back->px + j * back->w;
		const u32* s;
		int i;

		if (j < b.y0 || j >= b.y1) {
			memcpy(d + rows.x0, under + rows.x0, (size_t) (rows.x1 - rows.x0) * sizeof(u32));
			continue;
		}
		if (rows.x0 < b.x0) {
			memcpy(d + rows.x0, under + rows.x0, (size_t) (b.x0 - rows.x0) * sizeof(u32));
		}
		s = front->px + (j - y) * front->w + (b.x0 - x);
		/* At alpha 254 even the brightest background contributes less than
		 * one unit. Test the top seven bits of all eight alphas together. */
		for (i = b.x0; i + 8 <= b.x1; i += 8, s += 8) {
			__m128i left = _mm_loadu_si128((const __m128i*) s);
			__m128i right = _mm_loadu_si128((const __m128i*) (s + 4));
			__m128i mask = _mm_or_si128(_mm_and_si128(left, right), _mm_set1_epi8(1));

			if ((_mm_movemask_epi8(_mm_cmpeq_epi8(mask, ones)) & 0x8888) != 0x8888) {
				left = over_four(under + i, left);
				right = over_four(under + i + 4, right);
			}
			_mm_storeu_si128((__m128i*) (d + i), left);
			_mm_storeu_si128((__m128i*) (d + i + 4), right);
		}
		if (i + 4 <= b.x1) {
			__m128i c = _mm_loadu_si128((const __m128i*) s);

			_mm_storeu_si128((__m128i*) (d + i), over_four(under + i, c));
			i += 4;
			s += 4;
		}
		for (; i < b.x1; i++, s++) {
			d[i] = over(under[i], *s, 256);
		}
		if (rows.x1 > b.x1) {
			memcpy(d + b.x1, under + b.x1, (size_t) (rows.x1 - b.x1) * sizeof(u32));
		}
	}
}

void image_over_span(u32* to, const u32* from, int width)
{
	blend_row(to, from, width, 256);
}

/* ---- Colors ---- */

float clampf(float v, float low, float high)
{
	return v < low ? low : v > high ? high : v;
}

float toward(float v, float to, float step)
{
	return v < to ? (v + step > to ? to : v + step) : (v - step < to ? to : v - step);
}

float smooth(float t)
{
	t = clampf(t, 0, 1);
	return t * t * (3 - 2 * t);
}

float wrap(float v, float low, float high)
{
	float t = (float) fmod(v - low, high - low);

	return low + (t < 0 ? t + high - low : t);
}

void (*gfx_pool)(Job job, void* data, int count);

void gfx_each(Job job, void* data, int count)
{
	int i;

	if (gfx_pool) {
		gfx_pool(job, data, count);
		return;
	}
	for (i = 0; i < count; i++) {
		job(data, i);
	}
}

static u32 blend4(const u32* a, const u32* b, u32 fx, u32 fy)
{
	u32 rb0 = ((a[0] & 0x00ff00ffu) * (256 - fx) + (a[1] & 0x00ff00ffu) * fx) >> 8 & 0x00ff00ffu;
	u32 ag0 = ((a[0] >> 8 & 0x00ff00ffu) * (256 - fx) + (a[1] >> 8 & 0x00ff00ffu) * fx) >> 8 & 0x00ff00ffu;
	u32 rb1 = ((b[0] & 0x00ff00ffu) * (256 - fx) + (b[1] & 0x00ff00ffu) * fx) >> 8 & 0x00ff00ffu;
	u32 ag1 = ((b[0] >> 8 & 0x00ff00ffu) * (256 - fx) + (b[1] >> 8 & 0x00ff00ffu) * fx) >> 8 & 0x00ff00ffu;

	return ((rb0 * (256 - fy) + rb1 * fy) >> 8 & 0x00ff00ffu) | ((ag0 * (256 - fy) + ag1 * fy) & 0xff00ff00u);
}

static u32 picture_over(u32 to, u32 color, u32 fade)
{
	u32 a;

	if (fade < 256) {
		color = ((color & 0x00ff00ffu) * fade >> 8 & 0x00ff00ffu) | ((color >> 8 & 0x00ff00ffu) * fade & 0xff00ff00u);
	}
	a = color >> 24;
	if (a >= 254) {
		return color | 0xff000000u;
	}
	if (a) {
		u32 keep = 256 - a;

		return color +
			   (((to & 0x00ff00ffu) * keep >> 8 & 0x00ff00ffu) | ((to >> 8 & 0x00ff00ffu) * keep & 0xff00ff00u));
	}
	return to;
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
			u32 other = p[offset];
			u32 keep = 256 - mix;
			u32 rb = ((color & 0x00ff00ffu) * keep + (other & 0x00ff00ffu) * mix) >> 8 & 0x00ff00ffu;
			u32 ag = ((color >> 8 & 0x00ff00ffu) * keep + (other >> 8 & 0x00ff00ffu) * mix) & 0xff00ff00u;

			color = rb | ag;
		}
		out[i] = picture_over(out[i], color, fade);
	}
}

/* Interpolate eight channels. The result fits in 16 bits before the shift,
 * including when the difference wraps during multiplication. */
static PIXEL_INLINE __m128i between(__m128i a, __m128i b, __m128i weight)
{
	__m128i change = _mm_mullo_epi16(_mm_sub_epi16(b, a), weight);

	return _mm_srli_epi16(_mm_add_epi16(_mm_slli_epi16(a, 8), change), 8);
}

static PIXEL_INLINE __m128i fractions(int start, int step)
{
	__m128i offsets = _mm_set_epi32(3 * step, 2 * step, step, 0);
	__m128i coords = _mm_add_epi32(_mm_set1_epi32(start), offsets);
	__m128i part = _mm_and_si128(_mm_srli_epi32(coords, 8), _mm_set1_epi32(255));

	return _mm_or_si128(part, _mm_slli_epi32(part, 16));
}

/* Four adjacent samples share two source rows. Round after each axis
 * just as in blend4, including the alpha channel. */
static PIXEL_INLINE void picture_four(u32* out, const u32* p, int stride, int u, int v, int dx, int dy)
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
	low = between(
		between(_mm_unpacklo_epi8(a, zero), _mm_unpacklo_epi8(b, zero), left),
		between(_mm_unpacklo_epi8(c, zero), _mm_unpacklo_epi8(d, zero), left),
		_mm_unpacklo_epi32(fy, fy)
	);
	high = between(
		between(_mm_unpackhi_epi8(a, zero), _mm_unpackhi_epi8(b, zero), right),
		between(_mm_unpackhi_epi8(c, zero), _mm_unpackhi_epi8(d, zero), right),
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

static PIXEL_INLINE void picture_one(u32* out, const u32* p, int stride, int u, int v, u32 fade)
{
	u32 c;

	if (!(p[0] | p[1] | p[stride] | p[stride + 1])) {
		return;
	}
	c = blend4(p, p + stride, (u32) (u >> 8 & 255), (u32) (v >> 8 & 255));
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
		if (px + 4 <= width && ix + 4 < from->w && (unsigned int) ((u & 65535) + 3 * (step_x - 65536)) < 65536 &&
			(unsigned int) ((v & 65535) + 3 * step_y) < 65536) {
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

void gfx_picture(Gfx* g, const Image* from, float x, float y)
{
	Matrix m = g->m;
	float zoom = g->zoom; /* of the picture, whatever the transform does */
	float det;
	float low_x = 1e9f;
	float low_y = 1e9f;
	float high_x = -1e9f;
	float high_y = -1e9f;
	float ox;
	float oy;
	int step_x;
	int step_y;
	int adjacent;
	u32 fade;
	Box b;
	int i;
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
	for (i = 0; i < 4; i++) {
		float u = i & 1 ? (float) from->w : 0;
		float v = i & 2 ? (float) from->h : 0;
		float qx = m.a * u + m.c * v + m.e;
		float qy = m.b * u + m.d * v + m.f;

		low_x = qx < low_x ? qx : low_x;
		high_x = qx > high_x ? qx : high_x;
		low_y = qy < low_y ? qy : low_y;
		high_y = qy > high_y ? qy : high_y;
	}
	b = box_cut(box_make(below(low_x), below(low_y), above(high_x) + 1, above(high_y) + 1), g->clip);
	fade = (u32) (256 * clampf(g->alpha, 0, 1));
	step_x = (int) (m.d / det * 65536);
	step_y = (int) (-m.b / det * 65536);
	/* Four samples can stay adjacent only if three steps drift less
	 * than one pixel on both axes. Coordinates are 16.16 fixed point. */
	adjacent = fade == 256 && from->px != g->im->px && step_x >= 65536 - 65536 / 3 && step_x <= 65536 + 65536 / 3 &&
			   step_y >= -65536 / 3 && step_y <= 65536 / 3;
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
		u = (int) (ox * 65536);
		v = (int) (oy * 65536);
		if (step_x == 65536 && !step_y && (!(u & 0xff00) || !(v & 0xff00))) {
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

u32 color_mix(u32 a, u32 b, float t)
{
	const __m128i zero = _mm_setzero_si128();
	int k = (int) (clampf(t, 0, 1) * 256 + 0.5f);
	__m128i p = _mm_unpacklo_epi8(_mm_cvtsi32_si128((int) a), zero);
	__m128i q = _mm_unpacklo_epi8(_mm_cvtsi32_si128((int) b), zero);
	__m128i delta = _mm_unpacklo_epi16(_mm_sub_epi16(q, p), zero);
	__m128i n = _mm_add_epi32(_mm_madd_epi16(delta, _mm_set1_epi32(k)), _mm_set1_epi32(128));
	__m128i bias = _mm_and_si128(_mm_srai_epi32(n, 31), _mm_set1_epi32(255));
	__m128i mixed = _mm_add_epi32(_mm_unpacklo_epi16(p, zero), _mm_srai_epi32(_mm_add_epi32(n, bias), 8));

	/* Signed division rounds toward zero; an arithmetic shift rounds down. */
	mixed = _mm_packs_epi32(mixed, mixed);
	return (u32) _mm_cvtsi128_si32(_mm_packus_epi16(mixed, mixed));
}

u32 color_mul(u32 a, u32 b)
{
	int i;
	u32 out = a & 0xff000000u;

	for (i = 0; i < 24; i += 8) {
		out |= ((a >> i & 255) * (b >> i & 255) + 127) / 255 << i;
	}
	return out;
}

u32 color_alpha(u32 color, float alpha)
{
	return (color & 0xffffffu) | (u32) (clampf(alpha, 0, 1) * (float) (color >> 24) + 0.5f) << 24;
}

/* ---- Boxes ---- */

Box box_make(int x0, int y0, int x1, int y1)
{
	Box b;

	b.x0 = x0;
	b.y0 = y0;
	b.x1 = x1;
	b.y1 = y1;
	return b;
}

Box box_cut(Box a, Box b)
{
	if (b.x0 > a.x0) {
		a.x0 = b.x0;
	}
	if (b.y0 > a.y0) {
		a.y0 = b.y0;
	}
	if (b.x1 < a.x1) {
		a.x1 = b.x1;
	}
	if (b.y1 < a.y1) {
		a.y1 = b.y1;
	}
	return a;
}

int box_empty(const Box* b)
{
	return b->x1 <= b->x0 || b->y1 <= b->y0;
}

Box box_join(Box a, Box b)
{
	if (box_empty(&a)) {
		return b;
	}
	if (box_empty(&b)) {
		return a;
	}
	if (b.x0 < a.x0) {
		a.x0 = b.x0;
	}
	if (b.y0 < a.y0) {
		a.y0 = b.y0;
	}
	if (b.x1 > a.x1) {
		a.x1 = b.x1;
	}
	if (b.y1 > a.y1) {
		a.y1 = b.y1;
	}
	return a;
}

/* ---- State ---- */

void gfx_begin(Gfx* g, Image* im, float zoom)
{
	memset(g, 0, sizeof(*g));
	gfx_reuse(g, im, zoom);
}

void gfx_reuse(Gfx* g, Image* im, float zoom)
{
	Matrix m = {0, 0, 0, 0, 0, 0};

	g->im = im;
	g->clip = box_make(0, 0, im->w, im->h);
	m.a = zoom;
	m.d = zoom;
	g->m = m;
	g->points = 0;
	g->contours = 0;
	g->at.x = 0;
	g->at.y = 0;
	g->zoom = zoom;
	g->prefix = 0;
	g->rows_above = 0;
	g->covered = 0;
	g->alpha = 1;
}

void gfx_end(Gfx* g)
{
	free(g->pt);
	free(g->first);
	free(g->spare_pt);
	free(g->spare_first);
	free(g->cells);
	image_free(&g->radial.pixels);
	memset(g, 0, sizeof(*g));
}

float gfx_zoom(const Gfx* g)
{
	return (float) sqrt(fabs((double) (g->m.a * g->m.d - g->m.b * g->m.c)));
}

void gfx_clip(Gfx* g, float x, float y, float w, float h)
{
	Box b;

	b.x0 = below(x * g->m.a + g->m.e + 0.5);
	b.y0 = below(y * g->m.d + g->m.f + 0.5);
	b.x1 = below((x + w) * g->m.a + g->m.e + 0.5);
	b.y1 = below((y + h) * g->m.d + g->m.f + 0.5);
	g->clip = box_cut(g->clip, b);
}

void gfx_translate(Gfx* g, float x, float y)
{
	g->m.e += x * g->m.a + y * g->m.c;
	g->m.f += x * g->m.b + y * g->m.d;
}

void gfx_scale(Gfx* g, float x, float y)
{
	g->m.a *= x;
	g->m.b *= x;
	g->m.c *= y;
	g->m.d *= y;
}

void gfx_rotate(Gfx* g, float radians)
{
	float s = (float) sin(radians);
	float c = (float) cos(radians);
	Matrix m = g->m;

	g->m.a = m.a * c + m.c * s;
	g->m.b = m.b * c + m.d * s;
	g->m.c = m.c * c - m.a * s;
	g->m.d = m.d * c - m.b * s;
}

/* ---- Paths ---- */

static void add_point(Gfx* g, float x, float y)
{
	Point p;

	p.x = x * g->m.a + y * g->m.c + g->m.e;
	p.y = x * g->m.b + y * g->m.d + g->m.f;
	if (g->points == g->point_cap) {
		int cap = g->point_cap ? g->point_cap * 2 : 256;
		Point* grown = (Point*) realloc(g->pt, (size_t) cap * sizeof(Point));

		if (grown == 0) {
			exit(3);
		}
		g->pt = grown;
		g->point_cap = cap;
	}
	g->pt[g->points++] = p;
}

void gfx_move(Gfx* g, float x, float y)
{
	if (g->contours == g->contour_cap) {
		int cap = g->contour_cap ? g->contour_cap * 2 : 64;
		int* grown = (int*) realloc(g->first, (size_t) cap * sizeof(int));

		if (grown == 0) {
			exit(3);
		}
		g->first = grown;
		g->contour_cap = cap;
	}
	g->first[g->contours++] = g->points;
	add_point(g, x, y);
	g->at.x = x;
	g->at.y = y;
}

void gfx_line(Gfx* g, float x, float y)
{
	add_point(g, x, y);
	g->at.x = x;
	g->at.y = y;
}

#define CURVE_PIECES 64

/* Enough straight pieces that the error stays below a tenth of a pixel. */
static int pieces(const Gfx* g, float deviation)
{
	int n = (int) (sqrt((double) (deviation * gfx_zoom(g))) * 1.6) + 1;

	return n > CURVE_PIECES ? CURVE_PIECES : n;
}

void gfx_quad(Gfx* g, float cx, float cy, float x, float y)
{
	Point p = g->at;
	int n = pieces(g, (float) (fabs(p.x - 2 * cx + x) + fabs(p.y - 2 * cy + y)));
	int i;

	for (i = 1; i <= n; i++) {
		float t = (float) i / (float) n;
		float s = 1 - t;

		add_point(g, s * s * p.x + 2 * s * t * cx + t * t * x, s * s * p.y + 2 * s * t * cy + t * t * y);
	}
	g->at.x = x;
	g->at.y = y;
}

void gfx_cubic(Gfx* g, float ax, float ay, float bx, float by, float x, float y)
{
	Point p = g->at;
	int n = pieces(
		g,
		(float) (fabs(p.x - 2 * ax + bx) + fabs(p.y - 2 * ay + by) + fabs(ax - 2 * bx + x) + fabs(ay - 2 * by + y))
	);
	int i;

	n += 1;
	for (i = 1; i <= n; i++) {
		float t = (float) i / (float) n;
		float s = 1 - t;
		float k0 = s * s * s;
		float k1 = 3 * s * s * t;
		float k2 = 3 * s * t * t;
		float k3 = t * t * t;

		add_point(g, k0 * p.x + k1 * ax + k2 * bx + k3 * x, k0 * p.y + k1 * ay + k2 * by + k3 * y);
	}
	g->at.x = x;
	g->at.y = y;
}

void gfx_rect(Gfx* g, float x, float y, float w, float h)
{
	gfx_move(g, x, y);
	gfx_line(g, x + w, y);
	gfx_line(g, x + w, y + h);
	gfx_line(g, x, y + h);
}

void gfx_arc(Gfx* g, float cx, float cy, float r, float from, float to)
{
	int n = pieces(g, r * 2) * 2 + 2;
	int i;

	for (i = 0; i <= n; i++) {
		float t = from + (to - from) * (float) i / (float) n;
		float x = cx + r * (float) cos(t);
		float y = cy + r * (float) sin(t);

		gfx_line(g, x, y);
	}
}

#define PI 3.14159265f

void gfx_round(Gfx* g, float x, float y, float w, float h, float r)
{
	if (r > w / 2) {
		r = w / 2;
	}
	if (r > h / 2) {
		r = h / 2;
	}
	gfx_move(g, x + r, y);
	gfx_arc(g, x + w - r, y + r, r, -PI / 2, 0);
	gfx_arc(g, x + w - r, y + h - r, r, 0, PI / 2);
	gfx_arc(g, x + r, y + h - r, r, PI / 2, PI);
	gfx_arc(g, x + r, y + r, r, PI, PI * 3 / 2);
}

static Point circle[CURVE_PIECES][(CURVE_PIECES + 1) * 4];
static int circle_ready;

void gfx_prepare(void)
{
	int divisions;

	if (circle_ready) {
		return;
	}
	for (divisions = 1; divisions <= CURVE_PIECES; divisions++) {
		int n = (divisions + 1) * 4;
		int i;

		for (i = 1; i < n; i++) {
			float t = 2 * PI * (float) i / (float) n;

			circle[divisions - 1][i].x = (float) cos(t);
			circle[divisions - 1][i].y = (float) sin(t);
		}
	}
	circle_ready = 1;
}

static void ellipse(Gfx* g, float cx, float cy, float rx, float ry, int reverse)
{
	int divisions = pieces(g, rx > ry ? rx * 2 : ry * 2);
	int n = (divisions + 1) * 4;
	int i;

	gfx_move(g, cx + rx, cy);
	if (circle_ready) {
		const Point* unit = circle[divisions - 1];
		float height = reverse ? -ry : ry;

		/* Stroke joins are already in pixels. Append their vertices
		 * directly when the point buffer has room for the entire arc. */
		if (g->m.a == 1 && g->m.d == 1 && !g->m.b && !g->m.c && !g->m.e && !g->m.f &&
			g->points + n - 1 <= g->point_cap) {
			Point* p = g->pt + g->points - 1;

			for (i = 1; i < n; i++) {
				p[i].x = cx + rx * unit[i].x;
				p[i].y = cy + height * unit[i].y;
			}
			g->at = p[n - 1];
			g->points += n - 1;
		}
		else {
			for (i = 1; i < n; i++) {
				gfx_line(g, cx + rx * unit[i].x, cy + height * unit[i].y);
			}
		}
	}
	else {
		float turn = reverse ? -2 * PI : 2 * PI;

		for (i = 1; i < n; i++) {
			float t = turn * (float) i / (float) n;

			gfx_line(g, cx + rx * (float) cos(t), cy + ry * (float) sin(t));
		}
	}
}

void gfx_ellipse(Gfx* g, float cx, float cy, float rx, float ry)
{
	ellipse(g, cx, cy, rx, ry, 0);
}

/* Runs the other way round, so it cuts a hole into the shape it lies in. */
void gfx_hole(Gfx* g, float cx, float cy, float rx, float ry)
{
	ellipse(g, cx, cy, rx, ry, 1);
}

void gfx_poly(Gfx* g, const float* xy, int count)
{
	int i;

	gfx_move(g, xy[0], xy[1]);
	for (i = 1; i < count; i++) {
		gfx_line(g, xy[i * 2], xy[i * 2 + 1]);
	}
}

/* ---- Coverage ----
 * Every edge adds its signed area to the cells it crosses. The running sum of a row is the coverage: exact areas, no
 * samples. Shapes of the same direction unite, shapes of the other direction cut holes. */

static void cell_add(float* row, int w, int x, float v)
{
	if (x < w) {
		row[x < 0 ? 0 : x] += v;
	}
}

/* Raster coordinates fit in an int. Avoid the compiler's 64-bit conversion
 * call per endpoint but preserve its double precision near pixel borders. */
static int pixel_index(double v)
{
	return _mm_cvttsd_si32(_mm_load_sd(&v));
}

static void vertical_edge(float* acc, int w, int h, float x, float py, float qy, float dir)
{
	int column;
	int last;
	int y;
	float share;

	if (x >= (float) w) {
		return;
	}
	column = x > 0 ? pixel_index(x) : 0;
	share = x > 0 ? x - (float) column : 0;
	py = py < 0 ? 0 : py;
	last = qy >= (float) h ? h - 1 : pixel_index(qy);
	for (y = pixel_index(py); y <= last; y++) {
		float bottom = (float) (y + 1) < qy ? (float) (y + 1) : qy;
		float d = (bottom - py) * dir;
		float* at = acc + y * w + column;

		if (bottom > py) {
			*at += d - d * share;
			if (column + 1 < w) {
				at[1] += d * share;
			}
		}
		py = bottom;
	}
}

static void edge(float* acc, int w, int h, float px, float py, float qx, float qy)
{
	float dir = 1;
	float slope;
	float x;
	int y;
	int last;

	if (py == qy) {
		return;
	}
	if (py > qy) {
		float t = px;

		px = qx;
		qx = t;
		t = py;
		py = qy;
		qy = t;
		dir = -1;
	}
	if (qy <= 0 || py >= (float) h) {
		return;
	}
	/* A vertical edge uses the same columns and weights on every row. */
	if (px == qx) {
		vertical_edge(acc, w, h, px, py, qy, dir);
		return;
	}
	slope = (qx - px) / (qy - py);
	x = px;
	if (py < 0) {
		x -= py * slope;
		py = 0;
	}
	last = qy >= (float) h ? h - 1 : pixel_index(qy);
	for (y = pixel_index(py); y <= last; y++) {
		float* row = acc + y * w;
		float bottom = (float) (y + 1) < qy ? (float) (y + 1) : qy;
		float dy = bottom - py;
		float next = x + slope * dy;
		float d = dy * dir;
		float a = x < next ? x : next;
		float b = x < next ? next : x;

		if (dy > 0) {
			if (a >= (float) w) {
				/* Right of the clip: no effect inside. */
			}
			else if (b <= 0) {
				row[0] += d;
			}
			else {
				int i0 = pixel_index(a);

				i0 -= i0 > a;
				if (b <= (float) (i0 + 1)) {
					float mid = 0.5f * (a + b) - (float) i0;

					/* The segment meets the clip in this one column.
					 * Only its trailing weight can fall outside. */
					row[i0] += d - d * mid;
					if (i0 + 1 < w) {
						row[i0 + 1] += d * mid;
					}
				}
				else {
					int end = pixel_index(b);
					int i1 = end + (end < b);
					float s = 1 / (b - a);
					float f0 = a - (float) i0;
					float a0 = 0.5f * s * (1 - f0) * (1 - f0);
					float f1 = b - (float) i1 + 1;
					float am = 0.5f * s * f1 * f1;

					cell_add(row, w, i0, d * a0);
					if (i1 == i0 + 2) {
						cell_add(row, w, i0 + 1, d * (1 - a0 - am));
					}
					else {
						float a1 = s * (1.5f - f0);
						float a2 = a1 + (float) (i1 - i0 - 3) * s;
						int i;

						cell_add(row, w, i0 + 1, d * (a1 - a0));
						for (i = i0 + 2; i < i1 - 1 && i < w; i++) {
							cell_add(row, w, i, d * s);
						}
						cell_add(row, w, i1 - 1, d * (1 - a2 - am));
					}
					cell_add(row, w, i1, d * am);
				}
			}
		}
		x = next;
		py = bottom;
	}
}

/* Fills `cells` for the part of the path inside `b`, which is reduced to the path's own extent. */
static int cover(Gfx* g, Box* b)
{
	__m128 lo = _mm_set1_ps(1e9f);
	__m128 hi = _mm_set1_ps(-1e9f);
	float low[4];
	float high[4];
	float x0;
	float y0;
	float x1;
	float y1;
	int i;
	int c;
	int w;
	int h;
	int top = b->y0;

	if (g->points < 3) {
		return 0;
	}
	for (i = 0; i + 1 < g->points; i += 2) {
		__m128 pair = _mm_loadu_ps(&g->pt[i].x);

		lo = _mm_min_ps(pair, lo);
		hi = _mm_max_ps(pair, hi);
	}
	_mm_storeu_ps(low, _mm_min_ps(lo, _mm_movehl_ps(lo, lo)));
	_mm_storeu_ps(high, _mm_max_ps(hi, _mm_movehl_ps(hi, hi)));
	x0 = low[0];
	y0 = low[1];
	x1 = high[0];
	y1 = high[1];
	if (i < g->points) {
		Point last = g->pt[i];

		x0 = last.x < x0 ? last.x : x0;
		y0 = last.y < y0 ? last.y : y0;
		x1 = last.x > x1 ? last.x : x1;
		y1 = last.y > y1 ? last.y : y1;
	}
	if (x1 < (float) b->x0 || y1 < (float) b->y0 || x0 > (float) b->x1 || y0 > (float) b->y1) {
		return 0;
	}
	x0 = clampf(x0, -1e6f, 1e6f);
	y0 = clampf(y0, -1e6f, 1e6f);
	x1 = clampf(x1, -1e6f, 1e6f);
	y1 = clampf(y1, -1e6f, 1e6f);
	/* Preserve the running coverage sum across adjacent tiles. The right
	 * tile starts with the same path coordinates and skips only the writes. */
	if (g->prefix && b->x0 == g->clip.x0) {
		b->x0 -= g->prefix;
	}
	/* Restart a sloped edge at the original row to preserve rounding. */
	if (g->rows_above && top == g->clip.y0) {
		b->y0 -= g->rows_above;
	}
	*b = box_cut(*b, box_make(below(x0), below(y0), below(x1) + 1, below(y1) + 1));
	if (box_empty(b)) {
		return 0;
	}
	w = b->x1 - b->x0;
	h = b->y1 - b->y0;
	if (w * h > g->cell_cap) {
		free(g->cells);
		g->cell_cap = w * h + 4096;
		g->cells = (float*) gfx_alloc((unsigned int) g->cell_cap * sizeof(float));
	}
	memset(g->cells, 0, (size_t) (w * h) * sizeof(float));
	for (c = 0; c < g->contours; c++) {
		int from = g->first[c];
		int to = c + 1 < g->contours ? g->first[c + 1] : g->points;

		for (i = from; i < to; i++) {
			const Point* p = g->pt + i;
			const Point* q = g->pt + (i + 1 < to ? i + 1 : from);

			edge(
				g->cells,
				w,
				h,
				p->x - (float) b->x0,
				p->y - (float) b->y0,
				q->x - (float) b->x0,
				q->y - (float) b->y0
			);
		}
	}
	if (b->y0 < top) {
		if (b->y1 <= top) {
			return 0;
		}
		memmove(g->cells, g->cells + (top - b->y0) * w, (size_t) (b->y1 - top) * w * sizeof(float));
		b->y0 = top;
	}
	return 1;
}

static void path_drop(Gfx* g)
{
	g->points = 0;
	g->contours = 0;
}

static PIXEL_INLINE u32 premultiply(u32 color)
{
	u32 a = color >> 24;
	u32 rb = (color & 0x00ff00ffu) * (a + (a >> 7)) >> 8 & 0x00ff00ffu;
	u32 gg = (color >> 8 & 0xffu) * (a + (a >> 7)) & 0x0000ff00u;

	return a << 24 | rb | gg;
}

static int axis_rect(const Gfx* g)
{
	const Point* p = g->pt;

	return g->contours == 1 && g->points == 4 && p[0].y == p[1].y && p[1].x == p[2].x && p[2].y == p[3].y &&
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
	const Point* p = g->pt;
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
	float v = sum < 0 ? -sum : sum;

	if (v > 0.002f) {
		*d = v >= 0.998f ? color : over(*d, color, (u32) (v * 256 + 0.5f));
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
				v = sum < 0 ? -sum : sum;
				if (v > 0.002f) {
					a = v >= 0.998f ? 256 : (int) (v * 256 + 0.5f);
					d[x] = a == 256 && solid ? s : over(d[x], s, (u32) a);
				}
			}
		}
	}
	path_drop(g);
}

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

static PIXEL_INLINE u32 mix_dither(__m128i colors, float t, int x, int y)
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

			/* Between edges, four zero deltas preserve the running coverage. */
			if (x + 4 <= w && _mm_movemask_ps(_mm_cmpeq_ps(_mm_loadu_ps(row + x), _mm_setzero_ps())) == 15) {
				v = sum < 0 ? -sum : sum;
				if (v >= 0.998f) {
					_mm_storeu_si128((__m128i*) (d + x), _mm_loadu_si128((const __m128i*) (source + x)));
				}
				if (v <= 0.002f || v >= 0.998f) {
					x += 4;
					continue;
				}
			}
			sum += row[x];
			v = sum < 0 ? -sum : sum;
			if (v > 0.002f) {
				d[x] = v >= 0.998f ? source[x] : over(d[x], source[x], (u32) (v * 256 + 0.5f));
			}
			x++;
		}
	}
}

static PIXEL_INLINE int no_edges(const float* row)
{
	return _mm_movemask_ps(_mm_cmpeq_ps(_mm_loadu_ps(row), _mm_setzero_ps())) == 15;
}

/* The sunbeams rotate through a stationary gradient. Keep the premultiplied
 * colors in each worker's band, independent of the path bounds and coverage. */
static void fill_radial_band(Gfx* g, Box b, float ox, float oy, float scale, u32 inner, u32 outer)
{
	RadialBand* r = &g->radial;
	Image* im = &r->pixels;
	int width = g->clip.x1 - g->clip.x0;
	int height = g->clip.y1 - g->clip.y0;
	int w = b.x1 - b.x0;
	__m128i colors = dither_colors(inner, outer);
	int x, y;

	if (im->w != width || im->h != height) {
		image_new(im, width, height);
	}
	else if (
		r->x != g->clip.x0 || r->y != g->clip.y0 || r->ox != ox || r->oy != oy || r->scale != scale ||
		r->inner != inner || r->outer != outer
	) {
		image_clear(im, 0);
	}
	r->x = g->clip.x0;
	r->y = g->clip.y0;
	r->ox = ox;
	r->oy = oy;
	r->scale = scale;
	r->inner = inner;
	r->outer = outer;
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
				v = sum < 0 ? -sum : sum;
				if (v <= 0.002f) {
					x += 4;
					while (x + 16 <= w) {
						__m128 first = _mm_or_ps(_mm_loadu_ps(row + x), _mm_loadu_ps(row + x + 4));
						__m128 last = _mm_or_ps(_mm_loadu_ps(row + x + 8), _mm_loadu_ps(row + x + 12));

						if (_mm_movemask_ps(_mm_cmpeq_ps(_mm_or_ps(first, last), _mm_setzero_ps())) != 15) {
							break;
						}
						x += 16;
					}
					continue;
				}
				if (v >= 0.998f) {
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
			v = sum < 0 ? -sum : sum;
			if (v > 0.002f) {
				/* Transparent samples can safely be computed again. */
				if (!source[x]) {
					float dx = (float) (b.x0 + x) + 0.5f - ox;
					float t = (float) sqrt(dx * dx + dy * dy) * scale;

					source[x] = premultiply(mix_dither(colors, clampf(t, 0, 1), b.x0 + x, y));
				}
				d[x] = over(d[x], source[x], v >= 0.998f ? 256 : (u32) (v * 256 + 0.5f));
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
				v = sum < 0 ? -sum : sum;
				if (v > 0.002f) {
					float dx = (float) (b.x0 + x) + 0.5f - ox;
					float t = radial ? (float) sqrt(dx * dx + dy * dy) * ux : dx * ux + dy * uy;
					u32 s = mix_dither(colors, clampf(t, 0, 1), b.x0 + x, y);

					if (g->alpha < 1) {
						s = color_alpha(s, g->alpha);
					}
					d[x] = v >= 0.998f && s >> 24 == 255
							   ? s
							   : over(d[x], premultiply(s), v >= 0.998f ? 256 : (u32) (v * 256 + 0.5f));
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
				v = sum < 0 ? -sum : sum;
				a = v >= 1 ? 255 : (int) (v * 255 + 0.5f);
				if (a > d[x]) {
					d[x] = (u8) a;
				}
			}
		}
	}
	path_drop(g);
}

/* ---- Strokes ----
 * A stroke is a row of quads and round joints that all turn the same way, so they unite. */

static void outline(Gfx* g, float w0, float w1, float w2)
{
	Point* pt = g->pt;
	int* first = g->first;
	int points = g->points;
	int contours = g->contours;
	int point_cap = g->point_cap;
	int contour_cap = g->contour_cap;
	Matrix keep = g->m;
	float zoom = gfx_zoom(g);
	int c;
	int i;

	g->pt = g->spare_pt;
	g->spare_pt = pt;
	g->points = 0;
	g->point_cap = g->spare_point_cap;
	g->spare_point_cap = point_cap;
	g->first = g->spare_first;
	g->spare_first = first;
	g->contours = 0;
	g->contour_cap = g->spare_contour_cap;
	g->spare_contour_cap = contour_cap;
	memset(&g->m, 0, sizeof(g->m));
	g->m.a = 1;
	g->m.d = 1;
	w0 *= zoom / 2;
	w1 *= zoom / 2;
	w2 *= zoom / 2;
	for (c = 0; c < contours; c++) {
		int from = first[c];
		int to = c + 1 < contours ? first[c + 1] : points;
		float total = 0;
		float done = 0;

		/* Only tapered strokes need the length of the contour. */
		if (w0 != w1 || w0 != w2) {
			for (i = from; i + 1 < to; i++) {
				total += (float) sqrt(
					(pt[i + 1].x - pt[i].x) * (pt[i + 1].x - pt[i].x) +
					(pt[i + 1].y - pt[i].y) * (pt[i + 1].y - pt[i].y)
				);
			}
		}
		if (total <= 0) {
			total = 1;
		}
		for (i = from; i < to; i++) {
			float t = done / total;
			float r = t < 0.5f ? w0 + (w1 - w0) * t * 2 : w1 + (w2 - w1) * (t * 2 - 1);

			if (r > 0.35f) {
				gfx_ellipse(g, pt[i].x, pt[i].y, r, r);
			}
			if (i + 1 < to) {
				float dx = pt[i + 1].x - pt[i].x;
				float dy = pt[i + 1].y - pt[i].y;
				float len = (float) sqrt(dx * dx + dy * dy);
				float s;
				float u = (done + len) / total;

				if (len > 0) {
					s = u < 0.5f ? w0 + (w1 - w0) * u * 2 : w1 + (w2 - w1) * (u * 2 - 1);
					dx /= len;
					dy /= len;
					gfx_move(g, pt[i].x + dy * r, pt[i].y - dx * r);
					gfx_line(g, pt[i + 1].x + dy * s, pt[i + 1].y - dx * s);
					gfx_line(g, pt[i + 1].x - dy * s, pt[i + 1].y + dx * s);
					gfx_line(g, pt[i].x - dy * r, pt[i].y + dx * r);
				}
				done += len;
			}
		}
	}
	g->m = keep;
}

/* Reject the centerline before building the discs and quadrilaterals
 * of a stroke. Leave a pixel beyond the widest radius for rounding. */
static int outside_band(const Gfx* g, float width)
{
	float margin = width * gfx_zoom(g) * 0.5f + 1;
	float top = (float) g->clip.y0 - margin;
	float bottom = (float) g->clip.y1 + margin;
	int i;

	for (i = 0; i < g->points && g->pt[i].y < top; i++) {
	}
	if (i == g->points) {
		return 1;
	}
	for (i = 0; i < g->points; i++) {
		if (g->pt[i].y <= bottom) {
			return 0;
		}
	}
	return 1;
}

void gfx_stroke(Gfx* g, float width, u32 color)
{
	gfx_pen(g, width, width, width, color);
}

void gfx_pen(Gfx* g, float width0, float width1, float width2, u32 color)
{
	float widest = width0 > width1 ? width0 : width1;

	widest = widest > width2 ? widest : width2;
	if (outside_band(g, widest)) {
		path_drop(g);
		return;
	}
	outline(g, width0, width1, width2);
	gfx_fill(g, color);
}

void gfx_stroke_mask(Gfx* g, float width, u8* mask, int w, int h)
{
	outline(g, width, width, width);
	gfx_mask(g, mask, w, h);
}

/* ---- Areas ---- */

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

static void blur_line(const u8* from, u8* to, int n, int step, int radius)
{
	int sum = 0;
	int span = radius * 2 + 1;
	int i;

	for (i = -radius; i <= radius; i++) {
		sum += from[(i < 0 ? 0 : i >= n ? n - 1 : i) * step];
	}
	for (i = 0; i < n; i++) {
		int out = i - radius;
		int in = i + radius + 1;

		to[i * step] = (u8) (sum / span);
		sum += from[(in >= n ? n - 1 : in) * step] - from[(out < 0 ? 0 : out) * step];
	}
}

void mask_blur(u8* mask, int w, int h, int radius)
{
	u8* other;
	int pass;
	int i;

	if (radius < 1) {
		return;
	}
	other = (u8*) gfx_alloc((unsigned int) (w * h));
	for (pass = 0; pass < 3; pass++) {
		for (i = 0; i < h; i++) {
			blur_line(mask + i * w, other + i * w, w, 1, radius);
		}
		for (i = 0; i < w; i++) {
			blur_line(other + i, mask + i, h, w, radius);
		}
	}
	free(other);
}

/* ---- Randomness: the same on every machine ---- */

u32 rnd(u32* state)
{
	u32 x = *state ? *state : 0x9e3779b9u;

	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	*state = x;
	return x;
}

float rnd_float(u32* state, float low, float high)
{
	return low + (high - low) * (float) (rnd(state) >> 8 & 0xffff) / 65535.0f;
}

static float lattice(int x, int y, int seed)
{
	u32 h = (u32) x * 374761393u + (u32) y * 668265263u + (u32) seed * 2147483647u;

	h = (h ^ h >> 13) * 1274126177u;
	return (float) ((h ^ h >> 16) & 0xffff) / 65535.0f;
}

float noise2(float x, float y, int seed)
{
	int ix = below(x);
	int iy = below(y);
	float fx = smooth(x - (float) ix);
	float fy = smooth(y - (float) iy);
	float a = lattice(ix, iy, seed);
	float b = lattice(ix + 1, iy, seed);
	float c = lattice(ix, iy + 1, seed);
	float d = lattice(ix + 1, iy + 1, seed);

	a += (b - a) * fx;
	c += (d - c) * fx;
	return a + (c - a) * fy;
}

float noise1(float x, int seed)
{
	return noise2(x, 0.5f, seed);
}

int below(double v)
{
	int i = (int) v;

	return i - (i > v);
}

int above(double v)
{
	int i = (int) v;

	return i + (i < v);
}
