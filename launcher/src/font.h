/* The letters of the font file, as text.c needs them. */
#ifndef LAUNCHER_FONT_H
#define LAUNCHER_FONT_H

#include "text.h"

/* Sizes are in font units, of which `upem` make the size of the letters. */
typedef struct {
	int upem;
	int ascent;
	int descent;
	int x_height;
	int cap_height;
	int glyphs;
	int pairs;
	const u8* glyph;
	const u8* pair;
	const u8* data;
	unsigned int data_size;
} Face;

extern Face faces[FACE_COUNT];

/* Every glyph starts with a number of its own, 16 bits. Unknown characters give a question mark. */
const u8* find_glyph(const Face* f, u32 c);
int glyph_advance(const u8* glyph);
/* How much closer or further apart two letters stand. */
int kern(const Face* f, u32 left, u32 right);
/* Adds the outline of a letter to the path. `s` is the size of a font unit. */
void glyph_path(Gfx* g, const Face* f, const u8* glyph, float x, float y, float s);

#endif
