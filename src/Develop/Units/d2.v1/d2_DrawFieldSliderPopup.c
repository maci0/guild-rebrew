#include <stdlib.h>

typedef struct
{
	unsigned short f0;
	unsigned short w;
	unsigned short f4;
	unsigned short h;
} D2_POPUP_GLYPH;
// SIZE 0x8

typedef struct
{
	int i[0x2f4 / 4];
} D2_POPUP_ELEMENT;
// SIZE 0x2f4

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern int d2_SliderInputResourceId;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_SliderCaptureX;
extern int d2_SliderCaptureY;
extern int d2_DefaultFontId;

char* __cdecl d2_GetResourceData(int id);
D2_POPUP_GLYPH* __cdecl d2_GetBankEntry(char* font, int c);
void __cdecl d2_SetClipRect(int a, int b, int c, int d);
void __cdecl d2_DrawSpriteFromSet(int x, int y, int surf, char* font, int c);
void __cdecl d2_SelectFont(int font);
void __cdecl d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, char* text, int flags);
#if !defined(REBREW_GOLD)
extern int d2_ScreenHeight;
extern int d2_ViewportWidth;
#endif
#if defined(REBREW_GOLD)
typedef struct
{
	unsigned short f0;
	unsigned short f2;
	unsigned short f4;
	unsigned short w;
	unsigned short f8;
	unsigned short h;
} D2_POPUP_GLYPH_GOLD;

typedef struct
{
	char pad0[0x10];
	short x;
	char pad12[0x2ec - 0x12];
} D2_POPUP_ELEMENT_GOLD;

extern char* d2_Controls;
extern short d2_ScreenHeight;
extern short d2_ViewportWidth;
extern short io_CursorYGold;

D2_POPUP_GLYPH_GOLD* __cdecl d2_GetResourceBankEntry(char* font, int c);
void __cdecl d2_DrawShapeFrame(int x, int y, int surf, char* font, int c);
void __cdecl d2_AddDirtyRect(int x, int y, int w, int h);
void __cdecl d2_SetCurrentFont(int font);
void __cdecl d2_RenderWrappedText(int x, int y, int w, int h, int surf, char* text, int flags);
#endif

/* ADDRESS: GOLDTL 0x004663e0 */
/* ADDRESS: GOLDDE 0x00459f60 */
/* ADDRESS: GOLD 0x00469300 */
void __cdecl d2_DrawFieldSliderPopup(char* f, int surf)
{
#if defined(REBREW_GOLD)
	D2_POPUP_ELEMENT_GOLD* e;
	char* font;
	D2_POPUP_GLYPH_GOLD* g0;
	D2_POPUP_GLYPH_GOLD* g1;
	D2_POPUP_GLYPH_GOLD* g2;
	D2_POPUP_GLYPH_GOLD* g3;
	int x;
	int y;
	char buf[24];

	e = &((D2_POPUP_ELEMENT_GOLD*) d2_Controls)[*(int*) (f + 0x134)];
	font = d2_GetResourceData(*(int*) 0x5fe738);
	g0 = d2_GetResourceBankEntry(font, 0);
	g1 = d2_GetResourceBankEntry(font, 1);
	g2 = d2_GetResourceBankEntry(font, 2);
	g3 = d2_GetResourceBankEntry(font, 3);
	x = e->x - 0x20;
	y = *(int*) (f + 0x20) - g0->h - 0x64;
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	d2_DrawShapeFrame(x, y, surf, font, 0);
	d2_DrawShapeFrame(x, g0->h + y + 0x64, surf, font, 1);
	d2_DrawShapeFrame(x, g0->h + y, surf, font, 2);
	d2_AddDirtyRect(x - 0xc, y, 0x40, g1->h + g0->h + 0x64);
	y = io_CursorYGold - g3->h / 2;
	x += g0->w / 2 - g3->w / 2;
	d2_DrawShapeFrame(x, y, surf, font, 3);
	*(int*) 0xfa5f08 = x;
	*(int*) 0xfa5f0c = y;
	if (*(int*) (f + 0x12c) < 100000 && *(int*) (f + 0x12c) > -100000) {
		d2_SetCurrentFont(d2_DefaultFontId + 1);
		_itoa(*(int*) (f + 0x12c), buf, 10);
		d2_RenderWrappedText(*(int*) 0xfa5f08, *(int*) 0xfa5f0c, g3->w, g3->h, surf, buf, 8);
	}
#else
	D2_POPUP_ELEMENT* e;
	char* font;
	D2_POPUP_GLYPH* g0;
	D2_POPUP_GLYPH* g1;
	D2_POPUP_GLYPH* g2;
	D2_POPUP_GLYPH* g3;
	int x;
	int y;
	char buf[24];

	e = &((D2_POPUP_ELEMENT*)d2_Controls)[*(int*) (f + 0x134)];
	font = d2_GetResourceData(d2_SliderInputResourceId);
	g0 = d2_GetBankEntry(font, 0);
	g1 = d2_GetBankEntry(font, 1);
	g2 = d2_GetBankEntry(font, 2);
	g3 = d2_GetBankEntry(font, 3);
	x = e->i[0x10 / 4] - 0x20;
	y = *(int*) (f + 0x20) - g0->h - 0x64;
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	d2_DrawSpriteFromSet(x, y, surf, font, 0);
	d2_DrawSpriteFromSet(x, g0->h + y + 0x64, surf, font, 1);
	d2_DrawSpriteFromSet(x, g0->h + y, surf, font, 2);
	y = io_ActiveCursorY - g3->h / 2;
	x += g0->w / 2 - g3->w / 2;
	d2_DrawSpriteFromSet(x, y, surf, font, 3);
	d2_SliderCaptureX = x;
	d2_SliderCaptureY = y;
	if (*(int*) (f + 0x12c) < 100000 && *(int*) (f + 0x12c) > -100000) {
		d2_SelectFont(d2_DefaultFont + 1);
		_itoa(*(int*) (f + 0x12c), buf, 10);
		d2_DrawWordWrappedText(x, y, g3->w, g3->h, surf, buf, 8);
	}
#endif
}
