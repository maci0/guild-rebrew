#include "font.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define CACHE_SLOTS 4096
#define SUBPIXELS 4

typedef struct {
	u32 key[2];
	int x;
	int y;
	int w;
	int h;
	u8* mask;
} Cached;

static Cached cache[CACHE_SLOTS];
static int cached;

static void cache_clear(void)
{
	int i;

	for (i = 0; i < CACHE_SLOTS; i++) {
		free(cache[i].mask);
	}
	memset(cache, 0, sizeof(cache));
	cached = 0;
}

void text_unload(void)
{
	cache_clear();
	memset(faces, 0, sizeof(faces));
}

u32 utf8_next(const char** s)
{
	const u8* p = (const u8*) *s;
	u32 c = *p;
	int more = 0;

	if (c == 0) {
		return 0;
	}
	p++;
	if (c >= 0xc2 && c < 0xe0) {
		c &= 31;
		more = 1;
	}
	else if (c >= 0xe0 && c < 0xf0) {
		c &= 15;
		more = 2;
	}
	else if (c >= 0x80) {
		c = '?';
	}
	while (more-- > 0) {
		if ((*p & 0xc0) != 0x80) {
			c = '?';
			break;
		}
		c = c << 6 | (*p++ & 63u);
	}
	*s = (const char*) p;
	return c;
}

/* Units per font unit. Small sizes move a little so that the lower case ends on whole pixels, which keeps it crisp. */
static float font_scale(const Gfx* g, const Face* f, float size)
{
	float zoom = gfx_zoom(g);
	float x_height = size * zoom * (float) f->x_height / (float) f->upem;

	if (x_height > 4 && x_height < 24 && g->m.b == 0) {
		size *= (float) below(x_height + 0.5f) / x_height;
	}
	return size / (float) f->upem;
}

/* `x` is the part of a pixel by which the letter is moved to the right. */
static void paint_glyph(Cached* c, const Face* f, const u8* glyph, float px, float x)
{
	Gfx g;
	Image none;
	float x0 = 1e9f;
	float y0 = 1e9f;
	float x1 = -1e9f;
	float y1 = -1e9f;
	int i;

	memset(&none, 0, sizeof(none));
	gfx_begin(&g, &none, 1);
	glyph_path(&g, f, glyph, x, 0, px);
	for (i = 0; i < g.path.points; i++) {
		if (g.path.pt[i].x < x0) {
			x0 = g.path.pt[i].x;
		}
		if (g.path.pt[i].x > x1) {
			x1 = g.path.pt[i].x;
		}
		if (g.path.pt[i].y < y0) {
			y0 = g.path.pt[i].y;
		}
		if (g.path.pt[i].y > y1) {
			y1 = g.path.pt[i].y;
		}
	}
	if (g.path.points) {
		c->x = below(x0);
		c->y = below(y0);
		c->w = below(x1) + 1 - c->x;
		c->h = below(y1) + 1 - c->y;
		c->mask = (u8*) gfx_alloc((unsigned int) (c->w * c->h));
		for (i = 0; i < g.path.points; i++) {
			g.path.pt[i].x -= (float) c->x;
			g.path.pt[i].y -= (float) c->y;
		}
		gfx_mask(&g, c->mask, c->w, c->h);
	}
	gfx_end(&g);
}

/* The mask of a letter, from the cache if it was drawn before. */
static const Cached* get_glyph(int face, const u8* glyph, float px, int sub)
{
	const Face* f = faces + face;
	u32 key0 = (u32) (glyph[0] | glyph[1] << 8) << 8 | (u32) face << 4 | (u32) sub | 0x80000000u;
	u32 key1 = (u32) (px * 1048576.0f);
	unsigned int slot = (key0 * 2654435761u ^ key1 * 2246822519u) >> 20 & (CACHE_SLOTS - 1);
	Cached* c;

	while (cache[slot].key[0] != 0) {
		if (cache[slot].key[0] == key0 && cache[slot].key[1] == key1) {
			return cache + slot;
		}
		slot = (slot + 1) & (CACHE_SLOTS - 1);
	}
	if (cached > CACHE_SLOTS * 3 / 4) {
		cache_clear();
		return get_glyph(face, glyph, px, sub);
	}
	c = cache + slot;
	c->key[0] = key0;
	c->key[1] = key1;
	cached++;
	paint_glyph(c, f, glyph, px, (float) sub / SUBPIXELS);
	return c;
}

static void blit(Gfx* g, const Cached* c, int x, int y, u32 color, int boost)
{
	Box b = box_cut(g->clip, box_make(x + c->x, y + c->y, x + c->x + c->w, y + c->y + c->h));
	int i;
	int j;
	u32 alpha = (u32) ((float) (color >> 24) * g->alpha + 0.5f);

	alpha += alpha >> 7;
	for (j = b.y0; j < b.y1; j++) {
		const u8* m = c->mask + (j - y - c->y) * c->w - x - c->x;
		u32* d = g->im->px + j * g->im->w;

		for (i = b.x0; i < b.x1; i++) {
			u32 a = m[i];

			if (a) {
				u32 inv;
				u32 p = d[i];

				a += a * (255 - a) * (u32) boost >> 16;
				a = a * alpha >> 8;
				a += a >> 7;
				inv = 256 - a;
				d[i] = (((p & 0x00ff00ffu) * inv + (color & 0x00ff00ffu) * a) >> 8 & 0x00ff00ffu) |
					   ((((p >> 8) & 0x00ff00ffu) * inv + ((color >> 8 & 0xffu) | 0x00ff0000u) * a) & 0xff00ff00u);
			}
		}
	}
}

float text_width(const Gfx* g, int face, float size, const char* s)
{
	const Face* f = faces + face;
	float scale = font_scale(g, f, size);
	int units = 0;
	u32 last = 0;
	u32 c;

	while ((c = utf8_next(&s)) != 0) {
		units += glyph_advance(find_glyph(f, c)) + (last ? kern(f, last, c) : 0);
		last = c;
	}
	return (float) units * scale;
}

static void draw_part(Gfx* g, int face, float size, float x, float y, u32 color, const char* s, const char* end)
{
	const Face* f = faces + face;
	float scale = font_scale(g, f, size);
	float zoom = gfx_zoom(g);
	float px = x * g->m.a + g->m.e;
	int base = below(y * g->m.d + g->m.f + 0.5f);
	int light = (color >> 8 & 255) > 150;
	int boost = size * zoom > 30 ? 0 : light ? 40 : 110;
	u32 last = 0;

	while (s < end) {
		u32 c = utf8_next(&s);
		const u8* glyph = find_glyph(f, c);
		float at;
		int whole;
		int sub;

		if (last) {
			px += (float) kern(f, last, c) * scale * zoom;
		}
		at = px + 0.5f / SUBPIXELS;
		whole = below(at);
		sub = (int) ((at - (float) whole) * SUBPIXELS);
		if (c != ' ' && whole < g->clip.x1 && base - (int) (size * zoom * 1.5f) < g->clip.y1) {
			const Cached* mask = get_glyph(face, glyph, scale * zoom, sub);

			if (mask->mask) {
				blit(g, mask, whole, base, color, boost);
			}
		}
		px += (float) glyph_advance(glyph) * scale * zoom;
		last = c;
	}
}

void text_draw(Gfx* g, int face, float size, float x, float y, int align, u32 color, const char* s)
{
	if (align != ALIGN_LEFT) {
		float w = text_width(g, face, size, s);

		x -= align == ALIGN_CENTER ? w / 2 : w;
	}
	draw_part(g, face, size, x, y, color, s, s + strlen(s));
}

/* Width of s..end. */
static float part_width(const Gfx* g, int face, float size, const char* s, const char* end)
{
	const Face* f = faces + face;
	int units = 0;
	u32 last = 0;

	while (s < end) {
		u32 c = utf8_next(&s);

		units += glyph_advance(find_glyph(f, c)) + (last ? kern(f, last, c) : 0);
		last = c;
	}
	return (float) units * font_scale(g, f, size);
}

void text_draw_fit(Gfx* g, int face, float size, float x, float y, float width, u32 color, const char* s)
{
	static const char dots[] = "\xe2\x80\xa6";
	const char* p = s;
	const char* fit = s;
	float room = width - text_width(g, face, size, dots);

	if (text_width(g, face, size, s) <= width) {
		text_draw(g, face, size, x, y, ALIGN_LEFT, color, s);
		return;
	}
	while (*p) {
		utf8_next(&p);
		if (part_width(g, face, size, s, p) > room) {
			break;
		}
		fit = p;
	}
	while (fit > s && fit[-1] == ' ') {
		fit--;
	}
	draw_part(g, face, size, x, y, color, s, fit);
	text_draw(g, face, size, x + part_width(g, face, size, s, fit), y, ALIGN_LEFT, color, dots);
}

int text_block(
	Gfx* g,
	int face,
	float size,
	float x,
	float y,
	float width,
	float leading,
	u32 color,
	const char* s,
	int draw
)
{
	int lines = 0;

	while (*s) {
		const char* end = 0;
		const char* p = s;

		for (;;) {
			while (*p && *p != ' ' && *p != '\n') {
				p++;
			}
			if (end && part_width(g, face, size, s, p) > width) {
				break;
			}
			end = p;
			if (*p == 0 || *p == '\n') {
				break;
			}
			p++;
		}
		if (draw) {
			draw_part(g, face, size, x, y + leading * (float) lines, color, s, end);
		}
		lines++;
		s = end;
		if (*s) {
			s++;
		}
	}
	return lines;
}

void text_path(Gfx* g, int face, float size, float x, float y, const char* s)
{
	const Face* f = faces + face;
	float scale = size / (float) f->upem;
	u32 last = 0;
	u32 c;

	while ((c = utf8_next(&s)) != 0) {
		const u8* glyph = find_glyph(f, c);

		if (last) {
			x += (float) kern(f, last, c) * scale;
		}
		glyph_path(g, f, glyph, x, y, scale);
		x += (float) glyph_advance(glyph) * scale;
		last = c;
	}
}

void text_ring(Gfx* g, int face, float size, float cx, float cy, float radius, float middle, float space, const char* s)
{
	const Face* f = faces + face;
	float scale = size / (float) f->upem;
	const char* p = s;
	float total = -space;
	float at;
	u32 c;

	while ((c = utf8_next(&p)) != 0) {
		total += (float) glyph_advance(find_glyph(f, c)) * scale + space;
	}
	at = middle - total / 2 / radius;
	while ((c = utf8_next(&s)) != 0) {
		const u8* glyph = find_glyph(f, c);
		float w = (float) glyph_advance(glyph) * scale;
		float turn = at + w / 2 / radius;
		Matrix keep = g->m;

		gfx_translate(g, cx + radius * (float) sin(turn), cy - radius * (float) cos(turn));
		gfx_rotate(g, turn);
		glyph_path(g, f, glyph, -w / 2, 0, scale);
		g->m = keep;
		at += (w + space) / radius;
	}
}
