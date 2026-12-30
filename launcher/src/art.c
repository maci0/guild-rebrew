#include "art_planes.h"
#include "jpeg.h"

#include <stdlib.h>
#include <string.h>

/* The file: "TOW2", the numbers of pictures and planes, the place and size of each picture as four floats, and for each
 * plane its picture and kind, offset and length. */
#define HEAD 12
#define PICTURE_BYTES 16
#define PLANE_BYTES 12

#define ALPHA_RUN_PIXELS 32

enum {
	KIND_ALPHA,
	KIND_LIGHT,
	KIND_LAMPS = KIND_LIGHT + ART_LIGHTS,
	KIND_DEPTH,
	KIND_SEASON,
	KINDS = KIND_SEASON + 4
};

static struct {
	const u8* data;
	Planes picture[ART_PICTURES];
} art;

/* ---- The file ---- */

static u32 word(const u8* p)
{
	return (u32) p[0] | (u32) p[1] << 8 | (u32) p[2] << 16 | (u32) p[3] << 24;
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
	if (pictures != ART_PICTURES || n > 1000 || size < HEAD + PICTURE_BYTES * pictures + PLANE_BYTES * n) {
		return 0;
	}
	for (i = 0; i < pictures; i++) {
		float w = number(data + HEAD + PICTURE_BYTES * i + 8);
		float h = number(data + HEAD + PICTURE_BYTES * i + 12);

		if (!(w >= 1 && w < 4000 && h >= 1 && h < 4000)) {
			return 0;
		}
	}
	base = HEAD + PICTURE_BYTES * pictures;
	for (i = 0; i < n; i++) {
		u32 at = word(data + base + PLANE_BYTES * i + 4);
		u32 length = word(data + base + PLANE_BYTES * i + 8);

		if (at > size || length > size - at) {
			return 0;
		}
	}
	art.data = data;
	art_curves();
	return 1;
}

/* 1 if the picture was read, 0 if it is damaged, -1 if there is none. */
static int find(int picture, int kind, Picture* to, int wide)
{
	const u8* e = art.data + HEAD + PICTURE_BYTES * ART_PICTURES;
	u32 n = word(art.data + 8);
	u32 i;

	for (i = 0; i < n; i++, e += PLANE_BYTES) {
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

/* ---- Unpacking ---- */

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

const Planes* art_planes(int picture)
{
	return art.picture + picture;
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
		const u8* e = art.data + HEAD + PICTURE_BYTES * picture;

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
