#include "art.h"

#include "jpeg.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define ONE 4096
#define MOST 32768
#define SPAN 64 /* pixels that are lit in one go */
#define HEAD 12
#define EXPOSURE 1.02

enum {
	KIND_ALPHA,
	KIND_LIGHT,
	KIND_LAMPS = KIND_LIGHT + ART_LIGHTS,
	KIND_DEPTH,
	KIND_SEASON,
	KINDS = KIND_SEASON + 4
};

#define ALPHA_RUN_PIXELS 32

enum {
	CLEAR_RUN,
	OPAQUE_RUN,
	MIXED_RUN
};

typedef struct {
	int end;
	int kind;
} AlphaRun;

typedef struct {
	ArtFrame frame;
	float zoom;
	int season;
	u8* alpha;
	u8* light[ART_LIGHTS];
	u8* lamps[3];
	u8* depth;
	u8* color[3];
	int* from;     /* first and last visible column of each row */
	u32* sunlight; /* previous pair of shade samples for each span */
	AlphaRun* runs;
	u8* lit_rows;
	int runs_per_row;
} Planes;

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

static struct {
	const u8* data;
	u32 size;
	Planes picture[ART_PICTURES];
	LightSet set[ART_SETS];
	const u8* shade;
	u16 linear[256];
	u8 screen[MOST];
} art;

static u32 word(const u8* p)
{
	return (u32) p[0] | (u32) p[1] << 8 | (u32) p[2] << 16 | (u32) p[3] << 24;
}

static void make_tables(void)
{
	int i;

	for (i = 0; i < 256; i++) {
		double v = i / 255.0;

		art.linear[i] = (u16) ((v <= 0.04045 ? v / 12.92 : pow((v + 0.055) / 1.055, 2.4)) * ONE + 0.5);
	}
	for (i = 0; i < MOST; i++) {
		/* Shadows keep their depth, bright light rolls off instead of clipping. */
		double x = (double) i / ONE * EXPOSURE;
		double y = x * (x * 2.51 + 0.03) / (x * (x * 2.43 + 0.59) + 0.14);

		y = y > 1 ? 1 : y;
		y = y <= 0.0031308 ? y * 12.92 : 1.055 * pow(y, 1 / 2.4) - 0.055;
		art.screen[i] = (u8) (y * 255 + 0.5);
	}
}

static float number(const u8* p)
{
	u32 bits = word(p);
	float v;

	memcpy(&v, &bits, sizeof(v));
	return v;
}

int art_open(const u8* data, u32 size)
{
	u32 pictures;
	u32 n;
	u32 i;
	u32 base;

	art_free();
	art.data = 0;
	if (size < HEAD || memcmp(data, "TOW2", 4) != 0) {
		return 0;
	}
	pictures = word(data + 4);
	n = word(data + 8);
	if (pictures != ART_PICTURES || n > 1000 || size < HEAD + 16 * pictures + 12 * n) {
		return 0;
	}
	for (i = 0; i < pictures; i++) {
		float w = number(data + HEAD + 16 * i + 8);
		float h = number(data + HEAD + 16 * i + 12);

		if (!(w >= 1 && w < 4000 && h >= 1 && h < 4000)) {
			return 0;
		}
	}
	base = HEAD + 16 * pictures;
	for (i = 0; i < n; i++) {
		u32 at = word(data + base + 12 * i + 4);
		u32 length = word(data + base + 12 * i + 8);

		if (at > size || length > size - at) {
			return 0;
		}
	}
	art.data = data;
	art.size = size;
	make_tables();
	return 1;
}

/* 1 if the picture was read, 0 if it is damaged, -1 if there is none. */
static int find(int picture, int kind, Picture* to, int wide)
{
	const u8* e = art.data + HEAD + 16 * ART_PICTURES;
	u32 n = word(art.data + 8);
	u32 i;

	for (i = 0; i < n; i++, e += 12) {
		if ((int) (word(e) & 0xffff) == picture && (int) (word(e) >> 16) == kind) {
			const u8* p = art.data + word(e + 4);
			u32 length = word(e + 8);

			if (!jpeg_read(to, p, length, 0)) {
				return 0;
			}
			/* Large pictures are read again at half size when that is still enough. */
			if (to->w >= 2 * wide - 2) {
				return jpeg_read(to, p, length, 1);
			}
			return 1;
		}
	}
	return -1;
}

/* Fits a plane to the size of the picture, smooth between samples. */
static u8* fit(const u8* from, int fw, int fh, int w, int h)
{
	u8* to = (u8*) gfx_alloc((unsigned int) w * (unsigned int) h);
	float kx = (float) fw / (float) w;
	float ky = (float) fh / (float) h;
	int* at;
	int x;
	int y;

	if (fw == w && fh == h) {
		memcpy(to, from, (size_t) fw * (size_t) fh);
		return to;
	}
	at = (int*) gfx_alloc((unsigned int) w * sizeof(int));
	for (x = 0; x < w; x++) {
		at[x] = (int) (clampf(((float) x + 0.5f) * kx - 0.5f, 0, (float) (fw - 1) - 0.004f) * 256);
	}
	for (y = 0; y < h; y++) {
		int fy = (int) (clampf(((float) y + 0.5f) * ky - 0.5f, 0, (float) (fh - 1) - 0.004f) * 256);
		const u8* a = from + (fy >> 8) * fw;
		const u8* b = a + ((fy >> 8) + 1 < fh ? fw : 0);
		u8* o = to + y * w;

		fy &= 255;
		for (x = 0; x < w; x++) {
			int i = at[x] >> 8;
			int f = at[x] & 255;
			int k = i + 1 < fw ? i + 1 : i;

			o[x] = (u8) (((a[i] * (256 - f) + a[k] * f) * (256 - fy) + (b[i] * (256 - f) + b[k] * f) * fy) >> 16);
		}
	}
	free(at);
	return to;
}

/* The same results as `find`. */
static int load(int picture, int kind, u8** to, int parts)
{
	const ArtFrame* f = &art.picture[picture].frame;
	Picture p;
	int i;
	int found;

	memset(&p, 0, sizeof(p));
	found = find(picture, kind, &p, f->w);
	if (found > 0 && p.parts == parts) {
		for (i = 0; i < parts; i++) {
			free(to[i]);
			to[i] = fit(p.part[i], p.w, p.h, f->w, f->h);
		}
	}
	else if (found > 0) {
		found = 0;
	}
	picture_free(&p);
	return found;
}

static void free_planes(Planes* p)
{
	int i;

	free(p->alpha);
	free(p->depth);
	free(p->from);
	free(p->sunlight);
	free(p->runs);
	free(p->lit_rows);
	for (i = 0; i < 3; i++) {
		free(p->lamps[i]);
		free(p->color[i]);
	}
	for (i = 0; i < ART_LIGHTS; i++) {
		free(p->light[i]);
	}
	memset(p, 0, sizeof(*p));
}

void art_free(void)
{
	int i;

	for (i = 0; i < ART_PICTURES; i++) {
		free_planes(art.picture + i);
	}
}

const ArtFrame* art_frame(int picture)
{
	return &art.picture[picture].frame;
}

static void find_edges(Planes* p)
{
	int w = p->frame.w;
	int x;
	int y;

	p->from = (int*) gfx_alloc((unsigned int) p->frame.h * 2 * sizeof(int));
	p->sunlight = (u32*) gfx_alloc((unsigned int) p->frame.h * ((w + SPAN - 1) / SPAN) * sizeof(u32));
	for (y = 0; y < p->frame.h; y++) {
		u8* a = p->alpha + y * w;
		int x0 = 0;
		int x1 = w;

		/* Compression leaves a trace of the outline around it. */
		for (x = 0; x < w; x++) {
			a[x] = (u8) (a[x] < 10 ? 0 : a[x] > 245 ? 255 : a[x]);
		}
		while (x0 < x1 && !a[x0]) {
			x0++;
		}
		while (x1 > x0 && !a[x1 - 1]) {
			x1--;
		}
		p->from[2 * y] = x0;
		p->from[2 * y + 1] = x1;
	}
}

static void find_runs(Planes* p)
{
	int y;
	int width = p->frame.w;

	p->runs_per_row = (width + ALPHA_RUN_PIXELS - 1) / ALPHA_RUN_PIXELS;
	p->runs = (AlphaRun*) gfx_alloc((unsigned int) p->runs_per_row * p->frame.h * sizeof(AlphaRun));
	p->lit_rows = (u8*) gfx_alloc(p->frame.h);
	for (y = 0; y < p->frame.h; y++) {
		const u8* alpha = p->alpha + y * width;
		int x = p->from[2 * y];
		int end = p->from[2 * y + 1];
		AlphaRun* row = p->runs + y * p->runs_per_row;
		int count = 0;

		while (x < end) {
			int next = end - x > ALPHA_RUN_PIXELS ? x + ALPHA_RUN_PIXELS : end;
			int kind = alpha[x] == 255 ? OPAQUE_RUN : alpha[x] == 0 ? CLEAR_RUN : MIXED_RUN;
			int i;

			for (i = x + 1; i < next && kind != MIXED_RUN; i++) {
				if (alpha[i] != alpha[x]) {
					kind = MIXED_RUN;
				}
			}
			if (count == 0 || row[count - 1].kind != kind) {
				row[count++].kind = kind;
			}
			row[count - 1].end = next;
			x = next;
		}
	}
}

int art_fit(int picture, float zoom, int season)
{
	Planes* p = art.picture + picture;
	int ok = 1;
	int i;

	if (!art.data) {
		return 0;
	}
	if (zoom != p->zoom) {
		const u8* e = art.data + HEAD + 16 * picture;

		free_planes(p);
		p->zoom = zoom;
		p->season = -1;
		p->frame.x = number(e);
		p->frame.y = number(e + 4);
		p->frame.w = (int) (number(e + 8) * zoom + 0.5f);
		p->frame.h = (int) (number(e + 12) * zoom + 0.5f);
		ok = load(picture, KIND_ALPHA, &p->alpha, 1) > 0 && load(picture, KIND_DEPTH, &p->depth, 1) &&
			 load(picture, KIND_LAMPS, p->lamps, 3);
		for (i = 0; i < ART_LIGHTS && ok; i++) {
			ok = load(picture, KIND_LIGHT + i, p->light + i, 1);
		}
		if (ok) {
			find_edges(p);
			if (picture <= ART_FRONT) {
				find_runs(p);
			}
		}
	}
	if (ok && season != p->season) {
		int found = load(picture, KIND_SEASON + season, p->color, 3);

		/* Things without seasons keep their one coat, clouds have none and stay white. */
		if (found < 0 && !p->color[0]) {
			found = load(picture, KIND_SEASON + 1, p->color, 3);
		}
		ok = found != 0;
		p->season = season;
	}
	if (!ok) {
		free_planes(p);
	}
	return ok;
}

int art_light(int set, const ArtLight* light)
{
	static const float full[2] = {1.2f, 1.7f}; /* what the packer stored as 255 */
	LightSet* s = art.set + set;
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
	art.shade = cells;
}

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

static void light_span(const Planes* p, const LightSet* s, u32* o, int at, int n, int sun0, int sun1)
{
	int sum[SPAN * 3];
	int i;
	int k;
	int x;

	memset(sum, 0, (size_t) n * 3 * sizeof(int));
	for (i = ART_LIGHTS - 1; i >= 0; i--) {
		if (s->active[i] && !p->light[i]) {
			/* Things that shine by themselves are as bright as the light of the sky says. */
			if (i == ART_SKY) {
				for (x = 0; x < n; x++) {
					sum[3 * x] += s->table[i][0][255];
					sum[3 * x + 1] += s->table[i][1][255];
					sum[3 * x + 2] += s->table[i][2][255];
				}
			}
		}
		else if (s->active[i]) {
			const u8* l = p->light[i] + at;
			const int* r = s->table[i][0];
			const int* g = s->table[i][1];
			const int* b = s->table[i][2];

			for (x = 0; x < n; x++) {
				int v = l[x];

				sum[3 * x] += r[v];
				sum[3 * x + 1] += g[v];
				sum[3 * x + 2] += b[v];
			}
		}
		/* Clouds hold back every light but that of the sky itself. */
		if (i == ART_SKY + 1 && (sun0 & sun1) != 256) {
			int delta = sun1 - sun0;
			int direction = delta < 0 ? -1 : 1;
			int distance = delta * direction;
			int whole = distance / n;
			int remainder = distance - whole * n;
			int sun = sun0;
			int error = 0;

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
			grey = (54 * art.linear[p->color[0][at + x]] + 183 * art.linear[p->color[1][at + x]] +
					19 * art.linear[p->color[2][at + x]]) >>
				   8;
		}
		for (k = 0; k < 3; k++) {
			int v = sum[3 * x + k];

			if (p->color[k]) {
				int own = art.linear[p->color[k][at + x]];

				v = v * (own + ((grey - own) * s->grey >> 8)) >> 12;
			}
			if (p->lamps[k] && !s->flat) {
				v += s->lamp[p->lamps[k][at + x]];
			}
			v += (s->haze[k] - v) * m >> 8;
			c[k] = art.screen[v < 0 ? 0 : v < MOST ? v : MOST - 1];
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
	const Planes* p = art.picture + picture;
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

		if (art.shade && x < end) {
			float cy = clampf(((float) y / p->zoom + p->frame.y) / ART_CELL, 0, ART_CELLS_Y - 1.01f);
			int iy = (int) cy;

			fy = cy - (float) iy;
			shade_row = art.shade + iy * ART_CELLS_X;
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
					light_span(p, art.set + set, o + x, y * w + x, n, sun, next);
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

int art_covers(const Image* from, int picture, int x, const Box* clip)
{
	const Planes* p = art.picture + picture;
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
	const Planes* p = art.picture + picture;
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

void art_part(Image* to, int picture, int set, int left, int top)
{
	const Planes* p = art.picture + picture;
	int y;
	int x;

	image_clear(to, 0);
	if (!p->alpha || left < 0 || top < 0 || left + to->w > p->frame.w || top + to->h > p->frame.h) {
		return;
	}
	for (y = 0; y < to->h; y++) {
		for (x = 0; x < to->w; x += SPAN) {
			int n = to->w - x < SPAN ? to->w - x : SPAN;

			light_span(p, art.set + set, to->px + y * to->w + x, (y + top) * p->frame.w + left + x, n, 256, 256);
		}
	}
}
