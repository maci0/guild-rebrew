#include "light.h"

#include <emmintrin.h>

void light_spot(Gfx* g, float x, float y, float r, u32 color, float power, int mode)
{
	const Matrix* m = &g->m;
	float px = x * m->a + y * m->c + m->e;
	float py = x * m->b + y * m->d + m->f;
	float pr = r * gfx_zoom(g);
	Box b = box_cut(box_make((int) (px - pr), (int) (py - pr), (int) (px + pr) + 2, (int) (py + pr) + 2), g->clip);
	float cr = (float) (color >> 16 & 255) * power;
	float cg = (float) (color >> 8 & 255) * power;
	float cb = (float) (color & 255) * power;
	float k;
	__m128 light;
	const __m128 zero = _mm_setzero_ps();
	const __m128 one = _mm_set1_ps(1);
	const __m128 half = _mm_set1_ps(0.5f);
	const __m128i empty = _mm_setzero_si128();
	int i;
	int j;

	if (pr < 0.5f || power <= 0.004f || box_empty(&b)) {
		return;
	}
	k = 1 / (pr * pr);
	light = _mm_set_ps(0, cr, cg, cb);
	for (j = b.y0; j < b.y1; j++) {
		u32* o = g->im->px + j * g->im->w;
		float dy = (float) j + 0.5f - py;
		__m128 yy = _mm_set1_ps(dy * dy);

		for (i = b.x0; i + 4 <= b.x1; i += 4) {
			__m128 xx = _mm_cvtepi32_ps(_mm_set_epi32(i + 3, i + 2, i + 1, i));
			__m128 f;
			__m128i blue;
			__m128i green;
			__m128i red;
			__m128i bg;
			__m128i ra;
			__m128i add;
			__m128i current;

			xx = _mm_sub_ps(_mm_add_ps(xx, half), _mm_set1_ps(px));
			f = _mm_sub_ps(one, _mm_mul_ps(_mm_add_ps(_mm_mul_ps(xx, xx), yy), _mm_set1_ps(k)));
			if (!_mm_movemask_ps(_mm_cmpgt_ps(f, zero))) {
				continue;
			}
			f = _mm_max_ps(f, zero);
			f = _mm_mul_ps(f, f);
			blue = _mm_cvttps_epi32(_mm_mul_ps(_mm_set1_ps(cb), f));
			green = _mm_cvttps_epi32(_mm_mul_ps(_mm_set1_ps(cg), f));
			red = _mm_cvttps_epi32(_mm_mul_ps(_mm_set1_ps(cr), f));
			bg = _mm_unpacklo_epi16(_mm_packs_epi32(blue, blue), _mm_packs_epi32(green, green));
			ra = _mm_unpacklo_epi16(_mm_packs_epi32(red, red), empty);
			add = _mm_packus_epi16(_mm_unpacklo_epi32(bg, ra), _mm_unpackhi_epi32(bg, ra));
			current = _mm_loadu_si128((const __m128i*) (o + i));
			_mm_storeu_si128(
				(__m128i*) (o + i),
				mode == LIGHT_LIFT ? _mm_max_epu8(add, current) : _mm_adds_epu8(add, current)
			);
		}
		for (; i < b.x1; i++) {
			float dx = (float) i + 0.5f - px;
			float f = 1 - (dx * dx + dy * dy) * k;

			if (f > 0) {
				__m128i add = _mm_cvttps_epi32(_mm_mul_ps(light, _mm_set1_ps(f * f)));

				add = _mm_packs_epi32(add, add);
				add = _mm_packus_epi16(add, add);
				add = mode == LIGHT_LIFT ? _mm_max_epu8(add, _mm_cvtsi32_si128((int) o[i]))
										 : _mm_adds_epu8(add, _mm_cvtsi32_si128((int) o[i]));
				o[i] = (u32) _mm_cvtsi128_si32(add);
			}
		}
	}
}

void light_glow(Gfx* g, float x, float y, float r, u32 color, float power)
{
	light_spot(g, x, y, r, color, power, LIGHT_ADD);
}
