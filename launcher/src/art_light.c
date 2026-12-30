/* Puts the light of the hour on the unpacked pictures. */
#include "art_planes.h"
#include "raster.h"

#include <math.h>
#include <string.h>

/* Light is linear. ONE is white paper in full light, MOST the brightest that is told apart. */
#define ONE 4096
#define MOST 32768
#define EXPOSURE 1.02

typedef struct {
	ArtLight light;
	int ready;
	int table[ART_LIGHTS][3][256];
	int active[ART_LIGHTS]; /* -1 for a light that is off */
	int lamp[256];
	int air[256];
	int haze[3];
	int grey;
	int flat;
} LightSet;

static LightSet sets[ART_SETS];
static const u8* shade;
static u16 linear[256];
static u8 screen[MOST];

/* ---- Tables ---- */

void art_curves(void)
{
	int i;

	for (i = 0; i < 256; i++) {
		double v = i / 255.0;

		linear[i] = (u16) ((v <= 0.04045 ? v / 12.92 : pow((v + 0.055) / 1.055, 2.4)) * ONE + 0.5);
	}
	for (i = 0; i < MOST; i++) {
		/* Shadows keep their depth, bright light rolls off instead of clipping. */
		double x = (double) i / ONE * EXPOSURE;
		double y = x * (x * 2.51 + 0.03) / (x * (x * 2.43 + 0.59) + 0.14);

		y = y > 1 ? 1 : y;
		y = y <= 0.0031308 ? y * 12.92 : 1.055 * pow(y, 1 / 2.4) - 0.055;
		screen[i] = (u8) (y * 255 + 0.5);
	}
}

int art_light(int set, const ArtLight* light)
{
	static const float full[2] = {1.2f, 1.7f}; /* what the packer stored as 255 */
	LightSet* s = sets + set;
	int i;
	int k;

	if (s->ready && memcmp(&s->light, light, sizeof(*light)) == 0) {
		return 0;
	}
	s->light = *light;
	s->ready = 1;
	for (i = 0; i < ART_LIGHTS; i++) {
		const float* c = light->light[i];

		s->active[i] = c[0] + c[1] + c[2] >= 0.002f;
		for (k = 0; k < 256 && s->active[i]; k++) {
			float v = (float) (k * k) / 65025 * full[i != ART_SKY] * ONE;

			s->table[i][0][k] = (int) (v * c[0]);
			s->table[i][1][k] = (int) (v * c[1]);
			s->table[i][2][k] = (int) (v * c[2]);
		}
	}
	for (k = 0; k < 256; k++) {
		float distance = 400 * ((float) pow(2, (float) k / 255 * 6) - 1);

		s->lamp[k] = (int) ((float) (k * k) / 65025 * 2.5f * light->lamps * ONE);
		s->air[k] = (int) (256 * (1 - (float) exp(-distance * light->mist / 13000)));
	}
	for (k = 0; k < 3; k++) {
		s->haze[k] = (int) (light->haze[k] * ONE);
	}
	s->grey = (int) (light->grey * 256);
	s->flat = light->flat;
	return 1;
}

void art_shade(const u8* cells)
{
	shade = cells;
}

/* ---- Lighting ---- */

/* The sun that arrives at a pixel, 0 to 256. */
static int shade_at(const Planes* p, const u8* row, float fy, int x)
{
	float cx = clampf(((float) x / p->zoom + p->frame.x + 16) / ART_CELL, 0, ART_CELLS_X - 1.01f);
	int ix = (int) cx;
	const u8* c = row + ix;
	float fx = cx - (float) ix;

	return (int) (((float) c[0] * (1 - fx) + (float) c[1] * fx) * (1 - fy) +
				  ((float) c[ART_CELLS_X] * (1 - fx) + (float) c[ART_CELLS_X + 1] * fx) * fy) +
		   1;
}

/* Adds one light. */
PIXEL_INLINE void add_light(int* sum, const u8* l, int table[3][256], int n)
{
	const int* r = table[0];
	const int* g = table[1];
	const int* b = table[2];
	int x;

	for (x = 0; x < n; x++) {
		int v = l[x];

		sum[3 * x] += r[v];
		sum[3 * x + 1] += g[v];
		sum[3 * x + 2] += b[v];
	}
}

/* Things that shine by themselves are as bright as the light of the sky says. */
static void add_own_light(int* sum, int table[3][256], int n)
{
	int x;

	for (x = 0; x < n; x++) {
		sum[3 * x] += table[0][255];
		sum[3 * x + 1] += table[1][255];
		sum[3 * x + 2] += table[2][255];
	}
}

/* Dims the light evenly from `sun0` to `sun1`, 0 to 256. */
PIXEL_INLINE void dim_light(int* sum, int n, int sun0, int sun1)
{
	int delta = sun1 - sun0;
	int direction = delta < 0 ? -1 : 1;
	int distance = delta * direction;
	int whole = distance / n;
	int remainder = distance - whole * n;
	int sun = sun0;
	int error = 0;
	int x;

	/* Carry the remainder to reproduce division that truncates toward zero. */
	for (x = 0; x < n; x++) {
		sum[3 * x] = sum[3 * x] * sun >> 8;
		sum[3 * x + 1] = sum[3 * x + 1] * sun >> 8;
		sum[3 * x + 2] = sum[3 * x + 2] * sun >> 8;
		sun += direction * whole;
		error += remainder;
		if (error >= n) {
			sun += direction;
			error -= n;
		}
	}
}

/* Lights `n` pixels from `at` on. The sun runs from `sun0` to `sun1`, 0 to 256. */
static void light_span(const Planes* p, LightSet* s, u32* o, int at, int n, int sun0, int sun1)
{
	int sum[SPAN * 3];
	int i;
	int k;
	int x;

	memset(sum, 0, (size_t) n * 3 * sizeof(int));
	for (i = ART_LIGHTS - 1; i >= 0; i--) {
		if (s->active[i] && p->light[i]) {
			add_light(sum, p->light[i] + at, s->table[i], n);
		}
		else if (s->active[i] && i == ART_SKY) {
			add_own_light(sum, s->table[i], n);
		}
		/* Clouds hold back every light but that of the sky itself. */
		if (i == ART_SKY + 1 && (sun0 & sun1) != 256) {
			dim_light(sum, n, sun0, sun1);
		}
	}
	for (x = 0; x < n; x++) {
		u32 a = p->alpha[at + x];
		int m;
		int c[3];
		int grey = 0;

		if (!a) {
			o[x] = 0;
			continue;
		}
		m = p->depth && !s->flat ? s->air[p->depth[at + x]] : 0;
		if (s->grey && p->color[0]) {
			grey = (54 * linear[p->color[0][at + x]] + 183 * linear[p->color[1][at + x]] +
					19 * linear[p->color[2][at + x]]) >>
				   8;
		}
		for (k = 0; k < 3; k++) {
			int v = sum[3 * x + k];

			if (p->color[k]) {
				int own = linear[p->color[k][at + x]];

				v = v * (own + ((grey - own) * s->grey >> 8)) >> 12;
			}
			if (p->lamps[k] && !s->flat) {
				v += s->lamp[p->lamps[k][at + x]];
			}
			v += (s->haze[k] - v) * m >> 8;
			c[k] = screen[v < 0 ? 0 : v < MOST ? v : MOST - 1];
		}
		if (a == 255) {
			o[x] = 0xff000000u | (u32) c[0] << 16 | (u32) c[1] << 8 | (u32) c[2];
		}
		else {
			a += a >> 7;
			o[x] = ((a - (a >> 8)) << 24) | ((u32) c[0] * a >> 8) << 16 | ((u32) c[1] * a >> 8) << 8 |
				   ((u32) c[2] * a >> 8);
		}
	}
}

void art_rows(Image* to, int picture, int set, int y0, int y1, int shade_only)
{
	const Planes* p = art_planes(picture);
	int w = p->frame.w;
	int y;

	if (!p->alpha || !p->from || to->w != w || to->h != p->frame.h) {
		return;
	}
	y1 = y1 < to->h ? y1 : to->h;
	for (y = y0; y < y1; y++) {
		int x = p->from[2 * y];
		int end = p->from[2 * y + 1];
		u32* o = to->px + y * w;
		u32* saved = p->sunlight + y * ((w + SPAN - 1) / SPAN);
		const AlphaRun* run = p->runs ? p->runs + y * p->runs_per_row : 0;
		int sun = 256;
		const u8* shade_row = 0;
		float fy = 0;

		if (shade && x < end) {
			float cy = clampf(((float) y / p->zoom + p->frame.y) / ART_CELL, 0, ART_CELLS_Y - 1.01f);
			int iy = (int) cy;

			fy = cy - (float) iy;
			shade_row = shade + iy * ART_CELLS_X;
			sun = shade_at(p, shade_row, fy, x);
		}
		if (!shade_only) {
			memset(o, 0, (size_t) x * 4);
			memset(o + end, 0, (size_t) (w - end) * 4);
		}
		while (x < end) {
			int n = end - x < SPAN ? end - x : SPAN;
			int next = shade_row ? shade_at(p, shade_row, fy, x + n) : 256;
			u32 ramp = (u32) sun << 16 | (u32) next;

			/* These two integer endpoints determine every shadow value in the span. */
			if (!shade_only || *saved != ramp) {
				while (run && run->end <= x) {
					run++;
				}
				if (run && run->kind == CLEAR_RUN && run->end >= x + n) {
					memset(o + x, 0, (size_t) n * sizeof(u32));
				}
				else {
					light_span(p, sets + set, o + x, y * w + x, n, sun, next);
				}
				*saved = ramp;
			}
			saved++;
			sun = next;
			x += n;
		}
		if (p->lit_rows) {
			p->lit_rows[y] = 1;
		}
	}
}

void art_part(Image* to, int picture, int set, int left, int top)
{
	const Planes* p = art_planes(picture);
	int y;
	int x;

	image_clear(to, 0);
	if (!p->alpha || left < 0 || top < 0 || left + to->w > p->frame.w || top + to->h > p->frame.h) {
		return;
	}
	for (y = 0; y < to->h; y++) {
		for (x = 0; x < to->w; x += SPAN) {
			int n = to->w - x < SPAN ? to->w - x : SPAN;

			light_span(p, sets + set, to->px + y * to->w + x, (y + top) * p->frame.w + left + x, n, 256, 256);
		}
	}
}

/* ---- Drawing what is lit ---- */

int art_covers(const Image* from, int picture, int x, const Box* clip)
{
	const Planes* p = art_planes(picture);
	int left = clip->x0 - x;
	int right = clip->x1 - x;
	int y;

	if (!p->runs || !from->px || p->frame.w != from->w || p->frame.h != from->h || clip->y0 < 0 || clip->y1 > from->h ||
		box_empty(clip)) {
		return 0;
	}
	for (y = clip->y0; y < clip->y1; y++) {
		const AlphaRun* run = p->runs + y * p->runs_per_row;

		if (!p->lit_rows[y] || left < p->from[2 * y] || right > p->from[2 * y + 1]) {
			return 0;
		}
		/* Adjacent opaque runs are coalesced by find_runs. */
		while (run->end <= left) {
			run++;
		}
		if (run->kind != OPAQUE_RUN || run->end < right) {
			return 0;
		}
	}
	return 1;
}

void art_blend_layer(Image* to, const Image* from, int picture, int x, const Box* clip)
{
	const Planes* p = art_planes(picture);
	Box b = box_cut(box_make(x, 0, x + from->w, from->h), box_make(0, 0, to->w, to->h));
	int y;

	if (!p->runs || p->frame.w != from->w || p->frame.h != from->h) {
		image_blend(to, from, x, 0, clip, 1);
		return;
	}
	b = box_cut(b, *clip);
	if (box_empty(&b)) {
		return;
	}
	for (y = b.y0; y < b.y1; y++) {
		const u32* src = from->px + y * from->w;
		u32* dst = to->px + y * to->w;
		const AlphaRun* run = p->runs + y * p->runs_per_row;
		int start = p->from[2 * y];
		int end = p->from[2 * y + 1];

		if (!p->lit_rows[y]) {
			image_over_span(dst + b.x0, src + b.x0 - x, b.x1 - b.x0);
			continue;
		}
		for (; start < end && x + start < b.x1; run++) {
			int first = x + start < b.x0 ? b.x0 : x + start;
			int last = x + run->end > b.x1 ? b.x1 : x + run->end;

			if (last > first && run->kind == OPAQUE_RUN) {
				memcpy(dst + first, src + first - x, (size_t) (last - first) * sizeof(u32));
			}
			else if (last > first && run->kind == MIXED_RUN) {
				image_over_span(dst + first, src + first - x, last - first);
			}
			start = run->end;
		}
	}
}
