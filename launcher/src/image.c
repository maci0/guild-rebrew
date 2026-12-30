#include "raster.h"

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

int image_fit(Image* im, int w, int h)
{
	if (im->w == w && im->h == h && im->px) {
		return 1;
	}
	return image_new(im, w, h);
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

/* ---- Masks ---- */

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
