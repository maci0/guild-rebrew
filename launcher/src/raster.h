/* What the drawing files share: arithmetic on pixels, and the coverage of a path. */
#ifndef LAUNCHER_RASTER_H
#define LAUNCHER_RASTER_H

#include "gfx.h"

#include <emmintrin.h>

/* Keep the x87 coverage and gradient calculations in registers. Passing
 * their intermediate values as floats rounds some beam edges differently. */
#ifdef _MSC_VER
#define PIXEL_INLINE static __forceinline
#else
#define PIXEL_INLINE static __inline
#endif

/* Red and blue, or green and alpha after a shift by 8, with room for a product in the byte above each. */
#define PAIR 0x00ff00ffu

/* All channels times `by`, 0..256. */
PIXEL_INLINE u32 scaled(u32 color, u32 by)
{
	return ((color & PAIR) * by >> 8 & PAIR) | ((color >> 8 & PAIR) * by & ~PAIR);
}

/* From a at 0 to b at 256. */
PIXEL_INLINE u32 between(u32 a, u32 b, u32 t)
{
	u32 keep = 256 - t;

	return (((a & PAIR) * keep + (b & PAIR) * t) >> 8 & PAIR) |
		   (((a >> 8 & PAIR) * keep + (b >> 8 & PAIR) * t) & ~PAIR);
}

/* Source over destination, both premultiplied. `a` is 0..256. */
PIXEL_INLINE u32 over(u32 d, u32 s, u32 a)
{
	if (a != 256) {
		s = scaled(s, a);
	}
	return s + scaled(d, 256 - (s >> 24) - (s >> 31));
}

/* Move red and blue to the upper bytes before multiplying, then take
 * the high half of each product. Green and alpha use bits 8..15. */
PIXEL_INLINE __m128i scale_four(__m128i pixels, __m128i factor)
{
	__m128i rb = _mm_mulhi_epu16(_mm_slli_epi16(pixels, 8), factor);
	__m128i ag = _mm_mullo_epi16(_mm_srli_epi16(pixels, 8), factor);

	return _mm_or_si128(rb, _mm_slli_epi16(_mm_srli_epi16(ag, 8), 8));
}

/* over() at full strength for four pixels. */
PIXEL_INLINE __m128i over_four(const u32* d, __m128i c)
{
	const __m128i zero = _mm_setzero_si128();
	__m128i inverse = _mm_xor_si128(c, _mm_cmpeq_epi8(zero, zero));
	__m128i keep = _mm_add_epi32(_mm_srli_epi32(inverse, 24), _mm_srli_epi32(inverse, 31));
	__m128i to = _mm_loadu_si128((const __m128i*) d);

	/* Expand inverse alpha from 0..255 to 0..256 for both channel pairs. */
	keep = _mm_or_si128(keep, _mm_slli_epi32(keep, 16));
	return _mm_add_epi32(c, scale_four(to, keep));
}

/* ---- Coverage ---- */

/* Rounding keeps a pixel from being exactly empty or full. */
#define UNTOUCHED 0.002f
#define WHOLE 0.998f

/* Fills the cells of `g` for the part of the path inside `b`, which is reduced to the path's own extent. Returns 0 if
 * nothing is left. The coverage of a pixel is the size of the sum of the cells of its row up to it. */
int cover(Gfx* g, Box* b);

PIXEL_INLINE float covered(float sum)
{
	return sum < 0 ? -sum : sum;
}

/* Empties the path. */
void path_drop(Gfx* g);

#endif
