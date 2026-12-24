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
#include "Develop/client_types.h"
extern char d2_MarkupTokens[];
extern Win_1015f40 d2_Windows[0x60];
extern char* d2_CurrentFontBank;
extern int d2_DefaultFontSpacing;
extern int d2_SuppressTextOutput;
extern int d2_MarkupRunCount;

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
int d2_GetResourceBankEntry(int, unsigned short);
void d2_SetTextColor(unsigned char, unsigned char, unsigned char);
int d2_DrawSpriteFromSet(int, int, int, void*, unsigned char);
int shp_ShowShapeFromBankWithMode(int, int, int, void*, unsigned char);
int d2_DrawShapeFrameHighlighted(int, int, int, char*, unsigned char);
typedef int (*D2_MARKUP_DRAW)(int, int, int, void*, unsigned char);

#define MARKUP_WINDOW(n) ((D2_MARKUP_WINDOW*) (((int) d2_Windows) + (n) * 0x3c4))
#define MARKUP_FLAGS(w) ((w)->flags)
#define MARKUP_CHILD_BASE(f) (((f) & 8) >> 3)
#define MARKUP_TILES ((D2_MARKUP_TILE*) d2_Controls)
#define MARKUP_SKIP(t) (*(int*) ((char*) (t) + 0x68))
#define MARKUP_X(t) ((t)->x)
#define MARKUP_Y(t) ((t)->y)
#define MARKUP_WIDTH(t) ((t)->width)
#define MARKUP_HEIGHT(t) ((t)->height)
#define MARKUP_LENGTH(text) strlen(text)
#define MARKUP_COUNT d2_MarkupRunCount
#define MARKUP_TOKEN(i) (&((D2_MARKUP_TOKEN*) d2_MarkupTokens)[i])
#define MARKUP_TOKEN_X_POSITION(i) (MARKUP_TOKEN(i)->x_position)
#define MARKUP_GAP (d2_DefaultFontSpaceWidth)
#define MARKUP_SPACING d2_DefaultFontSpacing
#define MARKUP_FONT_HEIGHT d2_FontHeight
#define MARKUP_SKIP_DRAW (d2_SuppressTextOutput)
#define MARKUP_FONT_BANK d2_CurrentFontBank
#define MARKUP_GLYPH(bank, index) ((D2_MARKUP_GLYPH*) d2_GetResourceBankEntry((int) (bank), (index)))
#define MARKUP_DRAW_PLAIN d2_DrawSpriteFromSet
#define MARKUP_DRAW_COLORED shp_ShowShapeFromBankWithMode
#define MARKUP_DRAW_HIGHLIGHT d2_DrawSpriteFromSet
#else
typedef D2_WIN D2_MARKUP_WINDOW;
extern char* d2_CurrentFontBank;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_DefaultFontSpacing;
extern int d2_SuppressTextOutput;
#include "Develop/Units/d2.v1/d2_window_view.h"

extern int d2_HeadlineGoldBigResourceId;

int d2_GetResourceData(int);
int d2_SetTextColor(unsigned char, unsigned char, unsigned char);
void d2_SelectFont(int);
int d2_GetBankEntry(char*, int);
int d2_DrawSpriteFromSet(int, int, int, char*, int);
int d2_DrawHighlightSprite(int, int, int, char*, int);
int d2_DrawBankSpriteColored(int, int, int, char*, int);

#define ADDR_10119E0 ((int) d2_MarkupTokens)
#define ADDR_1011AE8 ((int) d2_MarkupTokens + 0x108)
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
#define MARKUP_LENGTH(text) ((int) strlen(text))
#define MARKUP_COUNT d2_MarkupRunCount
#define MARKUP_TOKEN(i) ((D2_MARKUP_TOKEN*) (ADDR_10119E0 + (i) * 0x10c))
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

extern int d2_DefaultFontSpaceWidth;
/* ADDRESS: GOLD 0x0046eac0 */
/* ADDRESS: GOLDTL 0x0046b5f0 */
/* ADDRESS: GOLDDETL 0x0045ec70 */
/* ADDRESS: GOLDDE 0x0046ead0 */
void d2_RenderMarkupLine(int unused, int y, int surf, int win, char flag, int newflags, int xstart, int xlimit)
{
	D2_MARKUP_WINDOW* w;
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
	int* kp;
	int nrem;
	int lim;
	int tval;

	w = MARKUP_WINDOW(win);
	savedFlags = MARKUP_FLAGS(w);
#if defined(REBREW_GOLD)
	step = d2_DefaultFontSpaceWidth;
	sum = 0;
	rem = 0;
	hflag = 0;
#else
	lastc = 0;
	step = d2_DefaultFontSpaceWidth;
	rem = hflag = 0;
	sum = 0;
	lastc = 0;
	back = -1;
#endif
	special = -1;
	if (newflags != 0) {
		MARKUP_FLAGS(w) = newflags;
	}
	if (MARKUP_SKIP_DRAW == 1) {
		goto out;
	}
	for (i = 0; i < MARKUP_COUNT; i++) {
		sum += MARKUP_TOKEN(i)->x_position;
	}
#if defined(REBREW_GOLD)
	if (MARKUP_FLAGS(w) & 8) {
		base = 1;
	}
	else {
		base = 0;
	}
#else
	base = MARKUP_CHILD_BASE(MARKUP_FLAGS(w));
#endif
	for (; base < w->count; base++) {
		tile = &MARKUP_TILES[w->children[base]];
		if (MARKUP_SKIP(tile) == 0 && y + MARKUP_FONT_HEIGHT > MARKUP_Y(tile) &&
			y < MARKUP_Y(tile) + MARKUP_HEIGHT(tile) && newflags != 0x40) {
			sum += 6 + MARKUP_WIDTH(tile) + MARKUP_SPACING;
		}
	}
	x = xstart;
	if ((MARKUP_FLAGS(w) & 0x80) && MARKUP_COUNT > 1 && flag == 0) {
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
	for (i = 0; i < MARKUP_COUNT; i++) {
#if defined(REBREW_GOLD)
		if (MARKUP_FLAGS(w) & 8) {
			base = 1;
		}
		else {
			base = 0;
		}
#else
		tval = MARKUP_FLAGS(w);
		base = (unsigned int) ((char) tval & 8) >> 3;
		if ((char) tval & 0x20) {
			base += 2;
		}
#endif
		flag = 0;
		special = -1;
		if (MARKUP_TOKEN(i)->text[0] == '$') {
			switch (MARKUP_TOKEN(i)->text[1]) {
			case 'T':
				x = MARKUP_TOKEN(i)->x_position;
				flag = 1;
				break;
			case 'H':
				hflag = 1;
				/* fall through */
			case 'M':
				flag = 1;
				break;
			case '[':
#if defined(REBREW_GOLD)
				tex = MARKUP_FONT_BANK;
				special = 0;
#else
				tex = (char*) d2_GetResourceData(d2_HeadlineGoldBigResourceId + (d2_CurrentFont - d2_DefaultFont) * 2);
				special = 0;
#endif
				break;
			case ']':
#if defined(REBREW_GOLD)
				tex = MARKUP_FONT_BANK;
				special = 0;
#else
				tex = (char*) d2_GetResourceData(d2_HeadlineGoldBigResourceId + (d2_CurrentFont - d2_DefaultFont) * 2);
				special = 1;
#endif
				break;
			}
		}
		if (MARKUP_TOKEN(i)->color_flags & MARKUP_TOKEN_COLOR_ENABLED) {
			d2_SetTextColor(MARKUP_TOKEN(i)->red, MARKUP_TOKEN(i)->green, MARKUP_TOKEN(i)->blue);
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
		if (flag == 0) {
			if (base < w->count) {
				kp = w->children + base;
				nrem = w->count - base;
				do {
					tile = &MARKUP_TILES[*kp];
					if (MARKUP_SKIP(tile) == 0) {
						tval = MARKUP_TOKEN(i)->x_position;
						lim = MARKUP_X(tile);
						do {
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
						} while (1);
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
					for (j = 0; j < MARKUP_LENGTH(MARKUP_TOKEN(i)->text); j++) {
						lastc = MARKUP_TOKEN(i)->text[j];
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
					}
				}
				else {
					for (j = 0;; j++) {
						if (j >= MARKUP_LENGTH(MARKUP_TOKEN(i)->text)) {
							break;
						}
						lastc = MARKUP_TOKEN(i)->text[j];
						if (lastc != '~') {
							glyph = MARKUP_GLYPH(MARKUP_FONT_BANK, (unsigned char) lastc);
							if (j != 0) {
								x -= glyph->width;
							}
							if (draw(x, y, surf, MARKUP_FONT_BANK, (unsigned char) lastc)) {
								x += glyph->advance + MARKUP_SPACING;
#if !defined(REBREW_GOLD)
								d2_DrawDepthIndex--;
#endif
							}
						}
						if (x > xlimit) {
							break;
						}
					}
				}
				hflag = 0;
			}
		}
		if (lastc != '~' && flag == 0) {
			x += step;
			if (rem != 0) {
				x++;
				rem--;
			}
		}
#if !defined(REBREW_GOLD)
		if ((MARKUP_TOKEN(i)->color_flags & MARKUP_TOKEN_COLOR_ENABLED) && d2_CurrentFont != back) {
			d2_SelectFont(back);
		}
#endif
	}
	MARKUP_COUNT = 0;
out:
	MARKUP_FLAGS(w) = savedFlags;
}
