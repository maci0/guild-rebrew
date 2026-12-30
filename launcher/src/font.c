#include "font.h"

#include <string.h>

Face faces[FACE_COUNT];

static int get16(const u8* p)
{
	return p[0] | p[1] << 8;
}

static int gets16(const u8* p)
{
	int v = get16(p);

	return v > 32767 ? v - 65536 : v;
}

static u32 get32(const u8* p)
{
	return (u32) get16(p) | (u32) get16(p + 2) << 16;
}

int text_load(const u8* data, unsigned int size)
{
	unsigned int at = 6;
	int i;

	if (size < 6 || memcmp(data, "GFNT", 4) != 0 || get16(data + 4) != FACE_COUNT) {
		return 0;
	}
	for (i = 0; i < FACE_COUNT; i++) {
		Face* f = faces + i;

		if (at + 14 > size) {
			return 0;
		}
		f->upem = get16(data + at);
		f->ascent = gets16(data + at + 2);
		f->descent = gets16(data + at + 4);
		f->x_height = gets16(data + at + 6);
		f->cap_height = gets16(data + at + 8);
		f->glyphs = get16(data + at + 10);
		f->pairs = get16(data + at + 12);
		f->glyph = data + at + 14;
		f->pair = f->glyph + f->glyphs * 8;
		at += 14u + (unsigned int) f->glyphs * 8u + (unsigned int) f->pairs * 6u;
		if (at + 4 > size || f->upem == 0 || f->x_height <= 0) {
			return 0;
		}
		f->data_size = get32(data + at);
		f->data = data + at + 4;
		if (f->data_size > size - at - 4) {
			return 0;
		}
		at += 4 + f->data_size;
	}
	return 1;
}

int glyph_advance(const u8* glyph)
{
	return gets16(glyph + 2);
}

const u8* find_glyph(const Face* f, u32 c)
{
	int low = 0;
	int high = f->glyphs - 1;

	while (low <= high) {
		int mid = (low + high) / 2;
		u32 v = (u32) get16(f->glyph + mid * 8);

		if (v == c) {
			return f->glyph + mid * 8;
		}
		if (v < c) {
			low = mid + 1;
		}
		else {
			high = mid - 1;
		}
	}
	return c == '?' || f->glyphs == 0 ? f->glyph : find_glyph(f, '?');
}

int kern(const Face* f, u32 left, u32 right)
{
	int low = 0;
	int high = f->pairs - 1;
	u32 key = left << 16 | right;

	while (low <= high) {
		int mid = (low + high) / 2;
		const u8* p = f->pair + mid * 6;
		u32 v = (u32) get16(p) << 16 | (u32) get16(p + 2);

		if (v == key) {
			return gets16(p + 4);
		}
		if (v < key) {
			low = mid + 1;
		}
		else {
			high = mid - 1;
		}
	}
	return 0;
}

void glyph_path(Gfx* g, const Face* f, const u8* glyph, float x, float y, float s)
{
	u32 at = get32(glyph + 4);
	int contours;
	const u8* p;

	if (at >= f->data_size) {
		return;
	}
	p = f->data + at;
	contours = *p++;
	while (contours-- > 0) {
		int n = get16(p);
		const u8* pt = p + 2;
		int i;
		int first = 0;
		float sx;
		float sy;
		float cx = 0;
		float cy = 0;
		int curve = 0;

		p = pt + n * 5;
		if (n < 2) {
			continue;
		}
		while (first < n && !pt[first * 5 + 4]) {
			first++;
		}
		if (first == n) {
			/* Only control points: start between the last and the first. */
			first = 0;
			sx = (float) (gets16(pt) + gets16(pt + (n - 1) * 5)) / 2;
			sy = (float) (gets16(pt + 2) + gets16(pt + (n - 1) * 5 + 2)) / 2;
			i = 0;
		}
		else {
			sx = (float) gets16(pt + first * 5);
			sy = (float) gets16(pt + first * 5 + 2);
			i = 1;
		}
		gfx_move(g, x + sx * s, y - sy * s);
		for (; i <= n; i++) {
			const u8* q = pt + (first + i) % n * 5;
			float qx = (float) gets16(q);
			float qy = (float) gets16(q + 2);
			int on = q[4];

			if (i == n) {
				qx = sx;
				qy = sy;
				on = 1;
			}
			if (on) {
				if (curve) {
					gfx_quad(g, x + cx * s, y - cy * s, x + qx * s, y - qy * s);
				}
				else {
					gfx_line(g, x + qx * s, y - qy * s);
				}
				curve = 0;
			}
			else {
				if (curve) {
					gfx_quad(g, x + cx * s, y - cy * s, x + (cx + qx) / 2 * s, y - (cy + qy) / 2 * s);
				}
				cx = qx;
				cy = qy;
				curve = 1;
			}
		}
	}
}
