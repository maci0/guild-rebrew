#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

#define MARKUP_TOKEN_COLOR_ENABLED 0x40
#define MARKUP_WINDOW_ALIGN_RIGHT 0x40
#define MARKUP_WINDOW_JUSTIFY 0x80
#define MARKUP_WINDOW_ALIGN_CENTER 0x100

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
typedef D2_CONTROL_GOLD D2_MARKUP_TILE;
typedef struct {
	char pad0[0xc];
	int flags;
	char pad10[8];
	int* children;
	short count;
} D2_MARKUP_WINDOW;
#else
/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x10];
	int x;
	int y;
	int width;
	int height;
	char pad20[0x58];
	int skip_draw;
	char pad7c[0x2f4 - 0x7c];
} D2_MARKUP_TILE;
#endif

/* SIZE 0x10c */
typedef struct {
	char text[0x100];
	unsigned char red;
	unsigned char green;
	unsigned char blue;
	char pad103;
	unsigned char color_flags;
	char pad105[3];
#if defined(REBREW_GOLD)
	short x_position;
	short pad10a;
#else
	int x_position;
#endif
} D2_MARKUP_TOKEN;

/* SIZE 0x3cc */
#include "Develop/Units/d2.v1/d2_win.h"
extern char* d2_CurrentFontBank;
extern int d2_DefaultFontSpacing;
extern int d2_SuppressTextOutput;

#pragma pack(push, 1)
typedef struct {
#if defined(REBREW_GOLD)
	char pad0[0x16];
#else
	char pad0[0x11];
#endif
	unsigned short width;
	char pad13[2];
	unsigned short advance;
} D2_MARKUP_GLYPH;
#pragma pack(pop)

#if defined(REBREW_GOLD)
int d2_GetResourceBankEntry(int, unsigned int);
void d2_SetTextColor(unsigned char, unsigned char, unsigned char);
int d2_DrawSpriteFromSet(int, int, int, void*, int);
int d2_DrawShapeFrameHighlighted(int, int, int, char*, unsigned char);
typedef int (*D2_MARKUP_DRAW)(int, int, int, void*, int);

#define MARKUP_WINDOW(n) ((D2_MARKUP_WINDOW*) (0xf8f120 + (n) * 0x3c4))
#define MARKUP_FLAGS(w) ((w)->flags)
#define MARKUP_CHILD_BASE(f) (((f) & 8) >> 3)
#define MARKUP_TILES ((D2_MARKUP_TILE*) d2_Controls)
#define MARKUP_SKIP(t) (*(int*) ((char*) (t) + 0x68))
#define MARKUP_X(t) ((t)->x)
#define MARKUP_Y(t) ((t)->y)
#define MARKUP_WIDTH(t) ((t)->width)
#define MARKUP_HEIGHT(t) ((t)->height)
#define MARKUP_COUNT (*(int*) 0x6ed954)
#define MARKUP_TOKEN(i) (&((D2_MARKUP_TOKEN*) 0xf8abe0)[i])
#define MARKUP_TOKEN_X_POSITION(i) (MARKUP_TOKEN(i)->x_position)
#define MARKUP_GAP (d2_DefaultFontSpaceWidth)
#define MARKUP_SPACING (*(int*) 0x5fe728)
#define MARKUP_FONT_HEIGHT d2_FontHeight
#define MARKUP_SKIP_DRAW (d2_SuppressTextOutput)
#define MARKUP_FONT_BANK (*(char**) 0x6ed948)
#define MARKUP_GLYPH(bank, index) ((D2_MARKUP_GLYPH*) d2_GetResourceBankEntry((int) (bank), (index)))
#define MARKUP_DRAW_PLAIN d2_DrawSpriteFromSet
#define MARKUP_DRAW_COLORED ((D2_MARKUP_DRAW) 0x47ca30)
#define MARKUP_DRAW_HIGHLIGHT d2_DrawSpriteFromSet
#else
typedef D2_WIN D2_MARKUP_WINDOW;
extern char* d2_CurrentFontBank;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_DefaultFontSpacing;
extern int d2_SuppressTextOutput;
#include "Develop/Units/d2.v1/d2_window_view.h"

int d2_GetResourceData(int);
int d2_SetTextColor(int, int, int);
void d2_SelectFont(int);
int d2_GetBankEntry(char*, int);
int d2_DrawSpriteFromSet(int, int, int, char*, int);
int d2_DrawHighlightSprite(int, int, int, char*, int);
int d2_DrawBankSpriteColored(int, int, int, char*, int);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x45ec70: addresses read from its body (D18) */
#define ADDR_1011AE8 0xfb6f68
#else
#define ADDR_1011AE8 0x1011ae8
#endif
typedef int (*D2_MARKUP_DRAW)(int, int, int, char*, int);

#define MARKUP_WINDOW(n) ((D2_MARKUP_WINDOW*) &d2_Windows[n])
#define MARKUP_FLAGS(w) (*(int*) &(w)->pad14[0])
#define MARKUP_CHILD_BASE(f) ((((f) & 8) >> 3) + (((f) & 0x20) ? 2 : 0))
#define MARKUP_TILES ((D2_MARKUP_TILE*) d2_Controls)
#define MARKUP_SKIP(t) ((t)->skip_draw)
#define MARKUP_X(t) ((t)->x)
#define MARKUP_Y(t) ((t)->y)
#define MARKUP_WIDTH(t) ((t)->width)
#define MARKUP_HEIGHT(t) ((t)->height)
#define MARKUP_COUNT (*(int*) 0x772530)
#define MARKUP_TOKEN(i) ((D2_MARKUP_TOKEN*) (0x10119e0 + (i) * 0x10c))
#define MARKUP_TOKEN_X_POSITION(i) (*(int*) (ADDR_1011AE8 + (i) * 0x10c))
#define MARKUP_GAP d2_DefaultFontSpaceWidth
#define MARKUP_SPACING d2_DefaultFontSpacing
#define MARKUP_FONT_HEIGHT d2_FontHeight
#define MARKUP_SKIP_DRAW d2_SuppressTextOutput
#define MARKUP_FONT_BANK d2_CurrentFontBank
#define MARKUP_GLYPH(bank, index) ((D2_MARKUP_GLYPH*) d2_GetBankEntry((bank), (index)))
#define MARKUP_DRAW_PLAIN d2_DrawSpriteFromSet
#define MARKUP_DRAW_COLORED d2_DrawBankSpriteColored
#define MARKUP_DRAW_HIGHLIGHT d2_DrawHighlightSprite
#endif

#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x45ec70: paired native operands (D18) */
#define ADDR_67D3B4 0x627bbc
#define ADDR_772608 0x71b928
#else
#define ADDR_67D3B4 0x67d3b4
#define ADDR_772608 0x772608
#endif
extern int d2_DefaultFontSpaceWidth;
/* ADDRESS: GOLDTL 0x0046b5f0 */
/* ADDRESS: GOLDDETL 0x0045ec70 */
/* ADDRESS: GOLDDE 0x0046ead0 */
void d2_RenderMarkupLine(int unused, int y, int surf, int win, int flag, int newflags, int xstart, int xlimit)
{
	D2_MARKUP_WINDOW* w;
	D2_MARKUP_TOKEN* rec;
	D2_MARKUP_TILE* tile;
	D2_MARKUP_GLYPH* glyph;
	char* tex;
	int savedFlags;
#if !defined(REBREW_GOLD)
	int back;
#endif
	int n;
	int i;
	int j;
	int base;
	int step;
	int rem;
	int special;
	int hflag;
	int cnt;
	D2_MARKUP_DRAW draw;
	int x;
	int sum;
	char lastc;
	int off;
	int* kp;
	int nrem;
	int fh;
	int lim;
	int tval;

	w = MARKUP_WINDOW(win);
	savedFlags = MARKUP_FLAGS(w);
#if defined(REBREW_GOLD)
	lastc = (unsigned char) xstart;
#else
	lastc = 0;
#endif
	step = d2_DefaultFontSpaceWidth;
	rem = hflag = 0;
	sum = 0;
	lastc = 0;
#if !defined(REBREW_GOLD)
	back = -1;
#endif
	special = -1;
	if (newflags != 0) {
		MARKUP_FLAGS(w) = newflags;
	}
	fh = MARKUP_FONT_HEIGHT;
	if (MARKUP_SKIP_DRAW == 1) {
		goto out;
	}
	cnt = MARKUP_COUNT;
	kp = (int*) ((char*) MARKUP_TOKEN(0) + 0x108);
	if (cnt >= (0) + 1) {
		do {
			sum += *kp;
			kp = (int*) ((char*) kp + 0x10c);
		} while (--cnt != 0);
	}
	base = MARKUP_CHILD_BASE(MARKUP_FLAGS(w));
	if (base < w->count) {
		kp = w->children + base;
		nrem = w->count - base;
		do {
			tile = &MARKUP_TILES[*kp];
			if (MARKUP_SKIP(tile) != 0) {
				goto next1;
			}
			if (y + fh <= MARKUP_Y(tile)) {
				goto next1;
			}
			if (y >= MARKUP_Y(tile) + MARKUP_HEIGHT(tile)) {
				goto next1;
			}
			if (newflags == 0x40) {
				goto next1;
			}
			sum += 6 + MARKUP_WIDTH(tile) + MARKUP_SPACING;
		next1:
			kp++;
			nrem--;
		} while (nrem != 0);
	}
	x = xstart;
	if ((MARKUP_FLAGS(w) & 0x80) && MARKUP_COUNT > 1 && (char) flag == 0) {
		n = (xlimit - sum) - xstart;
		cnt = MARKUP_COUNT - 1;
		rem = n % cnt;
		step = n / cnt;
	}
	else if (MARKUP_FLAGS(w) & MARKUP_WINDOW_ALIGN_RIGHT) {
		x = (xlimit - (MARKUP_COUNT - 1) * step) - sum;
	}
	else if (MARKUP_FLAGS(w) & MARKUP_WINDOW_ALIGN_CENTER) {
		x = xstart + (((xlimit - (MARKUP_COUNT - 1) * step) - sum) - xstart) / 2;
	}
	for (i = 0, off = 0; i < MARKUP_COUNT; i++, off += 0x10c) {
		rec = (D2_MARKUP_TOKEN*) ((char*) MARKUP_TOKEN(0) + off);
		tval = off;
		tval = MARKUP_FLAGS(w);
		base = (((char) tval & 8) >> 3);
		if ((char) tval & 0x20) {
			base += 2;
		}
		flag = 0;
		special = -1;
		if (rec->text[0] == '$') {
			switch (rec->text[1]) {
			case 'H':
				hflag = 1;
				/* fall through */
			case 'M':
				flag = 1;
				break;
			case 'T':
				x = rec->x_position;
				flag = 1;
				break;
			case '[':
#if defined(REBREW_GOLD)
				tex = MARKUP_FONT_BANK;
				special = 0;
#else
				tex = (char*) d2_GetResourceData(*(int*) ADDR_67D3B4 + (d2_CurrentFont - d2_DefaultFont) * 2);
				special = 0;
#endif
				break;
			case ']':
#if defined(REBREW_GOLD)
				tex = MARKUP_FONT_BANK;
				special = 0;
#else
				tex = (char*) d2_GetResourceData(*(int*) ADDR_67D3B4 + (d2_CurrentFont - d2_DefaultFont) * 2);
				special = 1;
#endif
				break;
			}
		}
		if (rec->color_flags & MARKUP_TOKEN_COLOR_ENABLED) {
			d2_SetTextColor(rec->red, rec->green, rec->blue);
			draw = MARKUP_DRAW_COLORED;
#if !defined(REBREW_GOLD)
			back = d2_CurrentFont;
			if (d2_CurrentFont == 0x55) {
				d2_SelectFont(0x53);
			}
			else if (d2_CurrentFont == 0x56) {
				d2_SelectFont(0x54);
			}
#endif
		}
		else {
			draw = MARKUP_DRAW_PLAIN;
		}
		if ((char) flag == 0) {
			if (base < w->count) {
				nrem = w->count - base;
				kp = w->children + base;
				do {
					tile = &MARKUP_TILES[*kp];
					if (MARKUP_SKIP(tile) == 0) {
						tval = rec->x_position;
						lim = MARKUP_X(tile);
						for (;;) {
							if (tval + x <= lim) {
								break;
							}
							base = MARKUP_X(tile) + MARKUP_WIDTH(tile) + 6;
							if (x >= base) {
								break;
							}
							if (MARKUP_FONT_HEIGHT + y <= MARKUP_Y(tile)) {
								break;
							}
							if (y >= MARKUP_Y(tile) + MARKUP_HEIGHT(tile)) {
								break;
							}
							if (newflags == 0x40) {
								break;
							}
							x = base;
						}
					}
					kp++;
					nrem--;
				} while (nrem != 0);
			}
			if (special != -1) {
				glyph = MARKUP_GLYPH(tex, special);
				if (MARKUP_DRAW_PLAIN(x, y, surf, tex, special)) {
					x += glyph->advance + MARKUP_SPACING;
				}
			}
			else {
				if (hflag != 0) {
					j = 0;
					if ((int) strlen(rec->text) > 0) {
						do {
							lastc = rec->text[j];
							if (lastc != '~') {
								glyph = MARKUP_GLYPH(MARKUP_FONT_BANK, (unsigned char) lastc);
								if (j != 0) {
									x -= glyph->width;
								}
								if (MARKUP_DRAW_HIGHLIGHT(x, y, surf, MARKUP_FONT_BANK, (unsigned char) lastc)) {
#if defined(REBREW_GOLD)
									d2_DrawShapeFrameHighlighted(x, y, surf, MARKUP_FONT_BANK, lastc);
#endif
									x += glyph->advance + MARKUP_SPACING;
								}
							}
							if (x > xlimit) {
								break;
							}
							j++;
						} while (j < (int) strlen(rec->text));
					}
				}
				else {
					j = 0;
					if ((int) strlen(rec->text) > 0) {
						do {
							lastc = rec->text[j];
							if (lastc != '~') {
								glyph = MARKUP_GLYPH(MARKUP_FONT_BANK, (unsigned char) lastc);
								if (j != 0) {
									x -= glyph->width;
								}
								if (draw(x, y, surf, MARKUP_FONT_BANK, (unsigned char) lastc)) {
									x += glyph->advance + MARKUP_SPACING;
#if !defined(REBREW_GOLD)
									*(int*) ADDR_772608 = *(int*) ADDR_772608 - 1;
#endif
								}
							}
							if (x > xlimit) {
								break;
							}
							j++;
						} while (j < (int) strlen(rec->text));
					}
				}
				hflag = 0;
			}
		}
		if (lastc != '~' && (char) flag == 0) {
			x += step;
			if (rem != 0) {
				x++;
				rem--;
			}
		}
#if !defined(REBREW_GOLD)
		if ((rec->color_flags & MARKUP_TOKEN_COLOR_ENABLED) && d2_CurrentFont != back) {
			d2_SelectFont(back);
		}
#endif
	}
	MARKUP_COUNT = 0;
out:
	MARKUP_FLAGS(w) = savedFlags;
}
