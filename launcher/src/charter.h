/* The parchment and its ornaments. */
#ifndef LAUNCHER_CHARTER_H
#define LAUNCHER_CHARTER_H

#include "gfx.h"

/* The sheet covers this rectangle of the window, with its shadow. */
#define SHEET_X 14
#define SHEET_Y 6
#define SHEET_W 652
#define SHEET_H 714

#define CHARTER_INK HEX(0x2b1a12)
#define FADED HEX(0x7a5f45)
#define RUBRIC HEX(0xa3261b)
#define LAPIS HEX(0x1f4f7a)
#define GOLD HEX(0xd9a021)
#define PARCHMENT HEX(0xf1e4c6)

/* ---- charter.c ---- */

int charter_paint(Image* sheet, float zoom);
/* The roll of parchment while it opens down to `y`. */
void charter_roll(Gfx* g, float y, float r);
/* A tick by hand, drawn as far as `t` says, in its ruled box. */
void charter_tick(Gfx* g, float x, float y, float s, float t, float hover);
/* A ring of ink around a chosen word, drawn as far as `t` says. */
void charter_circle(Gfx* g, float x, float y, float w, float h, float t, u32 color);
/* A flourish under a word, and a rule with a lozenge between two parts of a page. */
void charter_flourish(Gfx* g, float x, float y, float w, float t, u32 color);
void charter_rule(Gfx* g, float x, float y, float w);
/* A pointing hand, as scribes drew in margins. Its fingertip is at x, y. */
void charter_hand(Gfx* g, float x, float y, float s, u32 color);
/* Gilded foliage around a shield centered at x, its top edge at y. */
void charter_mantling(Gfx* g, float x, float y, float width);

/* ---- vine.c ---- */

/* The vine in the margin with one leaf for each fix. `grown` holds 0 to 1 for each leaf. */
void charter_vine(Gfx* g, const float* grown, int leaves);
/* Where a leaf of the vine hangs. */
Point charter_leaf(int leaf, int leaves);

/* ---- initial.c ---- */

/* An illuminated initial in a square of size `s`. `sheen` from 0 to 1 moves the shine across the gold.
 * Pass a zeroed image to reuse the vines. Free it when the geometry or clip changes. */
void charter_initial(Gfx* g, float x, float y, float s, const char* letter, float sheen, Image* cache);
/* The frame of a miniature, gilded as far as `t` says. Paint the picture after it. */
void charter_frame(Gfx* g, float x, float y, float w, float h, float t, float sheen);

#endif
