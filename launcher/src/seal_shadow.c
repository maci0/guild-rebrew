#include "seal_shadow.h"

#include "seal.h"

#include <stdlib.h>
#include <string.h>

#define CACHED 3

typedef struct {
	Box clip;
	float x;
	float y;
	Image layer[2];
	Span (*bounds)[2]; /* the part of each row of the layers that is not empty */
} Shadow;

static Shadow cache[CACHED];
static int next;

static void shadow_layer(Gfx* g, float x, float y, float radius)
{
	gfx_ellipse(g, x, y, radius, radius);
	gfx_fill_radial(g, x, y, radius, color_alpha(HEX(0x2b1206), 0.95f), color_alpha(HEX(0x2b1206), 0));
}

static Shadow* cached(const Box* clip, float x, float y)
{
	int i;

	for (i = 0; i < CACHED; i++) {
		Shadow* s = cache + i;

		if (s->layer[0].px && s->x == x && s->y == y && !memcmp(&s->clip, clip, sizeof(*clip))) {
			return s;
		}
	}
	return 0;
}

/* Paints both layers for this place, instead of the oldest ones. */
static Shadow* paint_shadow(const Box* clip, float x, float y, float outer, float inner, float zoom)
{
	Image canvas = {0, 0, 0};
	Gfx paint;
	Shadow* shadow;
	int i;

	shadow = cache + next;
	next = (next + 1) % CACHED;
	shadow->clip = *clip;
	shadow->x = x;
	shadow->y = y;
	/* Render at the original coordinates so sampling and dithering stay aligned. */
	image_new(&canvas, clip->x1, clip->y1);
	gfx_begin(&paint, &canvas, zoom);
	paint.clip = *clip;
	free(shadow->bounds);
	shadow->bounds = gfx_alloc((unsigned int) (clip->y1 - clip->y0) * sizeof(*shadow->bounds));
	for (i = 0; i < 2; i++) {
		Image* layer = shadow->layer + i;
		int row;

		image_new(layer, clip->x1 - clip->x0, clip->y1 - clip->y0);
		image_clear(&canvas, 0);
		shadow_layer(&paint, x, y, i ? inner : outer);
		for (row = 0; row < layer->h; row++) {
			Span* span = &shadow->bounds[row][i];
			u32* pixels = layer->px + row * layer->w;

			/* Cache the nonempty part of each shadow row. The two circles
			 * leave different margins, particularly near the top and bottom. */
			memcpy(pixels, canvas.px + (clip->y0 + row) * canvas.w + clip->x0, (size_t) layer->w * sizeof(u32));
			span->left = 0;
			span->right = layer->w;
			while (span->left < span->right && !pixels[span->left]) {
				span->left++;
			}
			while (span->right > span->left && !pixels[span->right - 1]) {
				span->right--;
			}
		}
	}
	gfx_end(&paint);
	image_free(&canvas);
	return shadow;
}

void seal_shadow(Gfx* g, float x, float y, float press, float zoom, const Wax* wax)
{
	float outer = SEAL_R * (1.16f - 0.06f * press);
	float inner = SEAL_R * 1.05f;
	Box clip;
	const Shadow* shadow;
	int i;

	if (press || g->m.a != zoom || g->m.d != zoom || g->m.b || g->m.c || g->m.e || g->m.f) {
		shadow_layer(g, x, y, outer);
		shadow_layer(g, x, y, inner);
		return;
	}
	clip = box_cut(
		g->clip,
		box_make(
			below((x - outer) * zoom) - 1,
			below((y - outer) * zoom) - 1,
			above((x + outer) * zoom) + 2,
			above((y + outer) * zoom) + 2
		)
	);
	clip = box_cut(clip, box_make(0, 0, g->im->w, g->im->h));
	if (box_empty(&clip)) {
		return;
	}
	shadow = cached(&clip, x, y);
	if (!shadow) {
		shadow = paint_shadow(&clip, x, y, outer, inner, zoom);
	}
	for (i = clip.y0; i < clip.y1; i++) {
		int row = i - wax->top;
		int w = clip.x1 - clip.x0;
		int at = (i - clip.y0) * w;
		u32* out = g->im->px + i * g->im->w + clip.x0;
		int end = w;
		int start = w;
		int k;

		if (row >= 0 && row < wax->rows) {
			const Span* solid = wax->solid + row;

			end = wax->left + solid->left - clip.x0;
			start = wax->left + solid->right - clip.x0;
		}
		for (k = 0; k < 2; k++) {
			const u32* in = shadow->layer[k].px + at;
			const Span* span = &shadow->bounds[i - clip.y0][k];
			int x0 = start > span->left ? start : span->left;
			int x1 = end < span->right ? end : span->right;

			if (x1 > span->left) {
				image_over_span(out + span->left, in + span->left, x1 - span->left);
			}
			if (x0 < span->right) {
				image_over_span(out + x0, in + x0, span->right - x0);
			}
		}
	}
}

void seal_shadow_free(void)
{
	int i;

	for (i = 0; i < CACHED; i++) {
		image_free(&cache[i].layer[0]);
		image_free(&cache[i].layer[1]);
		free(cache[i].bounds);
	}
	memset(cache, 0, sizeof(cache));
	next = 0;
}
