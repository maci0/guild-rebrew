/* Typefaces baked by tools/make_fonts.py. Strings are UTF-8. */
#ifndef LAUNCHER_TEXT_H
#define LAUNCHER_TEXT_H

#include "gfx.h"

enum {
	FACE_TITLE,
	FACE_LABEL,
	FACE_BODY,
	FACE_BOLD,
	FACE_ITALIC,
	FACE_COUNT
};
enum {
	ALIGN_LEFT,
	ALIGN_CENTER,
	ALIGN_RIGHT
};

/* `data` must stay valid. Returns 0 if it is not a font file of this launcher. */
int text_load(const u8* data, unsigned int size);
void text_unload(void);

/* Sizes and positions are in units, `y` is the baseline. */
float text_width(const Gfx* g, int face, float size, const char* s);
void text_draw(Gfx* g, int face, float size, float x, float y, int align, u32 color, const char* s);
/* Cuts the text at a word to fit `width` and marks the cut with an ellipsis. */
void text_draw_fit(Gfx* g, int face, float size, float x, float y, float width, u32 color, const char* s);
/* Breaks lines at spaces. Draws unless `draw` is 0 and returns the number of lines. */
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
);
/* Adds the outlines to the path, with letters turned along a circle for `radius` > 0 or straight for 0. */
void text_path(Gfx* g, int face, float size, float x, float y, const char* s);
void text_ring(
	Gfx* g,
	int face,
	float size,
	float cx,
	float cy,
	float radius,
	float middle,
	float space,
	const char* s
);

u32 utf8_next(const char** s);

#endif
