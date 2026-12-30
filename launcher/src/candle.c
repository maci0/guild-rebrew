#include "candle.h"

#include "view.h"

#include <emmintrin.h>

#define PAPER_ALPHA 200 /* thinner paper stays dark, as the town shines through it */

#ifdef _MSC_VER
#define LIGHT_INLINE __forceinline
#else
#define LIGHT_INLINE
#endif

static LIGHT_INLINE __m128i light_four(__m128i source, __m128i light, __m128i warm)
{
	const __m128i zero = _mm_setzero_si128();
	const __m128i opaque = _mm_set1_epi32((int) 0xff000000u);
	__m128i low, high;

	/* Light fits in nine bits. Shift it by seven and warmth by
	 * one so the high product gives (light * warmth) >> 8.
	 * Unpack each source byte into the high byte for the same scale. */
	light = _mm_or_si128(_mm_slli_epi32(light, 7), _mm_slli_epi32(light, 23));
	low = _mm_mulhi_epu16(_mm_unpacklo_epi32(light, light), warm);
	high = _mm_mulhi_epu16(_mm_unpackhi_epi32(light, light), warm);
	low = _mm_mulhi_epu16(_mm_unpacklo_epi8(zero, source), low);
	high = _mm_mulhi_epu16(_mm_unpackhi_epi8(zero, source), high);
	return _mm_or_si128(_mm_packus_epi16(low, high), opaque);
}

typedef struct {
	float x, y;  /* in units */
	float least; /* the light far away from it */
	float flicker;
	/* Candlelight is amber: little green is missing, much blue. In 256ths. */
	u32 red, green, blue;
} Candle;

static Candle candle_now(float gloom)
{
	int near_mouse = view.inside && view.mouse.x < 760;
	Candle c;

	c.x = near_mouse ? view.mouse.x : 420;
	c.y = near_mouse ? view.mouse.y : 330;
	c.least = 1 - 0.4f * gloom + 0.3f * (scene_flash() * gloom);
	c.flicker = 1 + (noise1(view.seconds * 5, 91) - 0.5f) * 0.07f * gloom;
	c.red = (u32) (256 + 10 * gloom);
	c.green = (u32) (256 - 17 * gloom);
	c.blue = (u32) (256 - 52 * gloom);
	return c;
}

/* The tint of two pixels, twice as large for light_four. */
static __m128i warmth(const Candle* c)
{
	short red = (short) (2 * c->red);
	short green = (short) (2 * c->green);
	short blue = (short) (2 * c->blue);

	return _mm_set_epi16(0, red, green, blue, 0, red, green, blue);
}

/* The light at a column of a row, in 65536ths. `dy` is the distance of the row from the flame. */
static LIGHT_INLINE int light_at(const Candle* c, int x, float dy)
{
	float dx = ((float) x / view.zoom - c->x) / 230;

	return (int) ((c->least + (1.05f - c->least) * c->flicker / (1 + (dx * dx + dy * dy) * 0.95f)) * 65536);
}

static LIGHT_INLINE u32 light_one(const Candle* c, u32 color, u32 light)
{
	u32 red = (color >> 16 & 255) * (light * c->red >> 8) >> 8;
	u32 green = (color >> 8 & 255) * (light * c->green >> 8) >> 8;
	u32 blue = (color & 255) * (light * c->blue >> 8) >> 8;

	return 0xff000000u | (red > 255 ? 255 : red) << 16 | (green > 255 ? 255 : green) << 8 | (blue > 255 ? 255 : blue);
}

/* The light is exact at every sixteenth pixel and even steps lead from one to the next. */
void candle_light(Image* frame, const Box* clip, int ox, int oy, float gloom, const Box* direct)
{
	const Candle c = candle_now(gloom);
	const __m128i warm = warmth(&c);
	const __m128i threshold = _mm_set1_epi32(PAPER_ALPHA - 1);
	Box b = box_cut(*clip, box_make(ox, oy, ox + view.sheet.w, oy + view.sheet.h));
	int x;
	int y;

	for (y = b.y0; y < b.y1; y++) {
		const u32* s = view.sheet.px + (y - oy) * view.sheet.w;
		u32* o = frame->px + y * frame->w;
		float dy = ((float) y / view.zoom - c.y) / 230;
		int from = light_at(&c, b.x0, dy);
		int to;

		for (x = b.x0; x < b.x1; x += 16, from = to) {
			int end = x + 16 < b.x1 ? x + 16 : b.x1;
			int delta;
			int base;
			__m128i levels;
			__m128i step;
			int i;

			to = light_at(&c, x + 16, dy);
			/* Keep four extra bits until the final shift. Bias falling spans
			 * so division by 16 still truncates toward zero. */
			delta = to - from;
			base = 16 * from + (delta < 0 ? 15 : 0);
			levels = _mm_set_epi32(base + 3 * delta, base + 2 * delta, base + delta, base);
			step = _mm_set1_epi32(4 * delta);
			if (direct && x >= direct->x0 && x < direct->x1) {
				for (i = x; i < x + 16; i += 4) {
					__m128i source = _mm_loadu_si128((const __m128i*) (s + (i - ox)));

					_mm_storeu_si128((__m128i*) (o + i), light_four(source, _mm_srli_epi32(levels, 12), warm));
					levels = _mm_add_epi32(levels, step);
				}
				continue;
			}
			for (i = x; i + 4 <= end; i += 4) {
				__m128i cover = _mm_loadu_si128((const __m128i*) (s + (i - ox)));
				__m128i mask = _mm_cmpgt_epi32(_mm_srli_epi32(cover, 24), threshold);
				__m128i light = _mm_srli_epi32(levels, 12);
				__m128i source, lit;

				levels = _mm_add_epi32(levels, step);
				if (!_mm_movemask_epi8(mask)) {
					continue;
				}
				source = _mm_loadu_si128((const __m128i*) (o + i));
				lit = light_four(source, light, warm);
				_mm_storeu_si128(
					(__m128i*) (o + i),
					_mm_or_si128(_mm_and_si128(mask, lit), _mm_andnot_si128(mask, source))
				);
			}
			for (; i < end; i++) {
				if (s[i - ox] >> 24 >= PAPER_ALPHA) {
					o[i] = light_one(&c, o[i], (u32) (from + (to - from) * (i - x) / 16) >> 8);
				}
			}
		}
	}
}
