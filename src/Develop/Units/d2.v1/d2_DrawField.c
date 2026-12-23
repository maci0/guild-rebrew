#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>

typedef struct {
	int i[0x2f4 / 4];
} D2_GLYPH_ENT;

typedef struct {
	unsigned short id;
	unsigned short w;
	unsigned short h;
	unsigned short pad6;
} D2_GLYPH;

extern UI_FIELD d2_UiFields[];
#ifndef REBREW_GOLD
#endif
extern int tp_d2_SelectedControl;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern double dbl_0_001;
extern double dbl_1_0_alt;
extern int d2_HitControlId;
extern int d2_ButtonPulldownResourceId;
extern int d2_TooltipTargetElemId;
extern int d2_TooltipTargetElement;

int d2_MeasureTextWidth(char* s, int font);
void d2_DrawDefaultFontText(int x, int y, int surf, char* text, int flags);
void d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, char* text, int flags);
void d2_SelectFont(int font);
void d2_SetClipRect(int left, int top, int right, int bottom);
D2_GLYPH* d2_GetBankEntry(char* font, int c);
#if defined(REBREW_GOLD)
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, unsigned char c);
void shp_ShowShapeFromBankMode2(int x, int y, int surf, char* bank, unsigned char c);
#else
void d2_DrawSpriteFromSet(int x, int y, int surf, char* font, int c);
#endif
void d2_DrawDimmedSpriteFrame(int x, int y, int surf, char* font, int c);
#if defined(REBREW_GOLD)
typedef struct {
	unsigned short f0;
	unsigned short f2;
	unsigned short f4;
	unsigned short w;
	unsigned short f8;
	unsigned short h;
} D2_FIELD_GLYPH_GOLD;

typedef struct {
	int id;
	char pad04[0xc];
	short x;
	short y;
	short w;
	short h;
	char pad18[0x14];
	int hover;
	int tooltip_id;
	char pad34[0x10];
	int shadow;
	char pad48[8];
	int dimmed;
	char pad54[0x68];
	char tooltip;
	char padbd[0x107];
	int img_w;
	int img_h;
	char pad1cc[0x18];
	float progress;
	char pad1e8[0x104];
} D2_FIELD_ENT_GOLD;

#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

int d2_MeasureTextWidth(char* s, int font);
void d2_SelectFont(int font);
D2_FIELD_GLYPH_GOLD* d2_GetResourceBankEntry(char* font, int c);
void d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, char* text, int flags);
#endif

extern char str_fmt_i_pct[5];
extern char str_fmt_i[3];
extern char str_0_ii_Stk[12];
extern char str_1f_t[7];
extern char str_1f_kg[8];
extern char str_li_g[6];
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x45a0d0: paired native operands (D18) */
#define ADDR_6629C8 ((int) &dbl_1_0_alt)
#define ADDR_662A20 0x615940
#define ADDR_662C38 ((int) &dbl_100_0)
#define ADDR_664060 0x616f60
#else
#define ADDR_6629C8 ((int) &dbl_1_0_alt)
#define ADDR_662A20 0x662a20
#define ADDR_662C38 ((int) &dbl_100_0)
#define ADDR_664060 0x664060
#endif
#if defined(REBREW_GOLD)
extern double dbl_0_001;
#endif
#if defined(REBREW_GOLD)
extern double dbl_1_0_alt;
extern double dbl_1e_6;
#endif

/* ADDRESS: GOLDTL 0x00466550 */
/* ADDRESS: GOLDDETL 0x0045a0d0 */
/* ADDRESS: GOLD 0x004694b0 */
/* ADDRESS: GOLDDE 0x004694c0 */
void d2_DrawField(int idx, int surf)
{
#if defined(REBREW_GOLD)
	UI_FIELD* f;
	D2_FIELD_ENT_GOLD* e;
	D2_FIELD_GLYPH_GOLD* g0;
	D2_FIELD_GLYPH_GOLD* g1;
	D2_FIELD_GLYPH_GOLD* g2;
	char* font;
	unsigned int flags;
	int w0;
	int v;
	int n;
	int i;
	int y;
	int width;
	char buf[32];
	char buf2[32];
	char buf3[64];

	f = &d2_UiFields[idx];
	d2_SelectFont(f->font);
	flags = f->flags;
	if (flags & 1) {
		if (f->def == -1 && !(flags & 0x200)) {
			f->w = d2_MeasureTextWidth(((char*) f + 0x2c), f->font);
		}
		else {
			f->w = ((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].w;
		}
		if (f->w < 0x30) {
			f->w = 0x30;
		}
		v = *(int*) ((char*) f + 0x15c);
		if (v > 0) {
			if (f->w < v) {
				v = f->w;
			}
			f->w = v;
		}
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].w = f->w;
		if (((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].hover != 0 || d2_CurrentElementId == f->ent) {
			d2_DrawDefaultFontText(f->x, f->y, surf, ((char*) f + 0x2c), 2);
		}
		else {
			d2_DrawDefaultFontText(f->x, f->y, surf, ((char*) f + 0x2c), 0);
		}
	}
	else if (flags & 2) {
		v = f->max;
		for (n = 0; n < 10; n++) {
			if (v <= 0) {
				break;
			}
			v /= 10;
		}
		f->digits = n;
		if (flags & 4) {
			v = f->f140 * f->f12c;
			if (v < 1000) {
				sprintf(buf, "%li g", v);
			}
			else if (v < 1000000) {
				sprintf(buf, "%.1f kg", (double) v * dbl_0_001);
			}
			else {
				sprintf(buf, "%.1f t", (double) v * dbl_1e_6);
			}
		}
		else if (flags & 8) {
			sprintf(buf2, "%%0%ii Stk.", f->digits);
			sprintf(buf, buf2, f->f140 * f->f12c);
		}
		else {
			sprintf(buf, "%i", f->f12c);
		}
		if (f->def == -1) {
			e = &((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent];
			font = d2_GetResourceData(d2_ButtonPulldownResourceId);
			g0 = d2_GetResourceBankEntry(font, 0);
			g1 = d2_GetResourceBankEntry(font, 1);
			g2 = d2_GetResourceBankEntry(font, 2);
			f->w = g0->w + f->digits * 14 + g2->w;
			e->w = f->w;
			e->x = f->x;
			v = e->w - g0->w - g2->w;
			d2_DrawSpriteFromSet(e->x, e->y, surf, font, 0);
			d2_DrawSpriteFromSet(e->w - g1->w + e->x, e->y, surf, font, 1);
			w0 = g0->w + e->x;
			d2_SetClipRect(w0 - 1, d2_ClipTop, w0 + v, d2_ClipBottom);
			i = 0;
			if (0.0 < (double) (v / g2->w) + 0.5) {
				do {
					d2_DrawSpriteFromSet(g2->w * i + g0->w + e->x, e->y, surf, font, 2);
					i++;
				} while ((double) i < (double) (v / g2->w) + 0.5);
			}
			d2_SelectFont(d2_DefaultFontId);
			d2_DrawWordWrappedText(e->x, e->y + 1, v, e->h, surf, buf, 0x10);
		}
		else {
			font = d2_GetResourceData(f->def);
			((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].img_w = *(unsigned short*) (font + 0x2c);
			((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].img_h = *(unsigned short*) (font + 0x2e);
			if (((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].shadow != 0) {
				shp_ShowShapeFromBankMode2(f->x + 8, f->y + 8, d2_ScreenSurface, font, d2_ResourceOffset);
			}
			d2_DrawSpriteFromSet(f->x, f->y, surf, font, d2_ResourceOffset);
			if (((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].dimmed != 0 &&
				((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].progress == flt_0_0) {
				shp_ShowShapeFromBankMode2(f->x, f->y, surf, font, d2_ResourceOffset);
			}
			if (((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].progress != flt_0_0) {
				e = &((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent];
				v = d2_ClipBottom;
				y = ((dbl_1_0_alt - e->progress) * e->h + f->y);
				if (v < y) {
					y = v;
				}
				d2_SetClipRect(d2_ClipLeft, d2_ClipTop, d2_ClipRight, y);
				shp_ShowShapeFromBankMode2(f->x, f->y, d2_ScreenSurface, font, d2_ResourceOffset);
				d2_SetClipRect(d2_ClipLeft, d2_ClipTop, d2_ClipRight, v);
				if (d2_CurrentElementId != e->id) {
					width =
						(((((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].progress > dbl_1_0_alt)
							  ? dbl_1_0_alt
							  : ((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].progress) *
						 *(double*) &dbl_100_0);
					sprintf(buf3, "%i%%", width);
					d2_SelectFont(d2_DefaultFontId + 1);
					d2_DrawWordWrappedText(
						f->x,
						e->y + e->h - 0xf,
						*(unsigned short*) (font + 0x2c),
						f->h,
						surf,
						buf3,
						0x28
					);
				}
			}
		}
		if (f->def != -1 && !(f->flags & 0x100) && f->f12c != 0 && !(f->flags & 0x20)) {
			if (((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].hover != 0) {
				d2_DrawDefaultFontText(f->x, f->y + *(short*) (d2_FileObjTable + f->def * 0x54 + 0x52), surf, buf, 2);
			}
			else {
				d2_DrawDefaultFontText(f->x, f->y + *(short*) (d2_FileObjTable + f->def * 0x54 + 0x52), surf, buf, 0);
			}
		}
		else {
			strcpy(((char*) f + 0x2c), buf);
		}
	}
	if (d2_HitControlId != -1 && ((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent].tooltip != 0 &&
		&((D2_FIELD_ENT_GOLD*) d2_Controls)[d2_HitControlId] == &((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent] &&
		tp_d2_SelectedControl == 0) {
		e = &((D2_FIELD_ENT_GOLD*) d2_Controls)[f->ent];
		d2_TooltipTargetElement = (int) e;
		d2_TooltipTargetElemId = e->tooltip_id;
	}
#else
	UI_FIELD* f;
	D2_GLYPH_ENT* e;
	D2_GLYPH* g0;
	D2_GLYPH* g1;
	D2_GLYPH* g2;
	char* font;
	unsigned int flags;
	int w0;
	int v;
	int n;
	int i;
	int y;
	int width;
	char buf[32];
	char buf2[32];
	char buf3[64];

	f = &d2_UiFields[idx];
	d2_SelectFont(f->font);
	flags = f->flags;
	if (flags & 1) {
		if (f->def == -1 && !(flags & 0x200)) {
			f->w = d2_MeasureTextWidth(((char*) f + 0x2c), f->font);
		}
		else {
			f->w = ((D2_CONTROL_TL*) (d2_Controls))[f->ent].width;
		}
		if (f->w < 0x30) {
			f->w = 0x30;
		}
		v = *(int*) ((char*) f + 0x15c);
		if (v > 0) {
			if (f->w < v) {
				v = f->w;
			}
			f->w = v;
		}
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
		((D2_CONTROL_TL*) (d2_Controls))[f->ent].width = f->w;
		if (((D2_CONTROL_TL*) (d2_Controls))[f->ent].value_03c != 0 || d2_CurrentElementId == f->ent) {
			d2_DrawDefaultFontText(f->x, f->y, surf, ((char*) f + 0x2c), 2);
		}
		else {
			d2_DrawDefaultFontText(f->x, f->y, surf, ((char*) f + 0x2c), 0);
		}
	}
	else if (flags & 2) {
		v = f->max;
		n = 0;
		while (1) {
			if (v <= 0) {
				break;
			}
			v /= 10;
			n++;
			if (n >= 10) {
				break;
			}
		}
		f->digits = n;
		if (flags & 4) {
			v = f->f140 * f->f12c;
			if (v < 1000) {
				sprintf(buf, (char*) ((int) str_li_g), v);
			}
			else if (v < 1000000) {
				sprintf(buf, (char*) ((int) str_1f_kg), (double) v * *(double*) ADDR_662A20);
			}
			else {
				sprintf(buf, (char*) ((int) str_1f_t), (double) v * *(double*) ADDR_664060);
			}
		}
		else if (flags & 8) {
			sprintf(buf2, (char*) ((int) str_0_ii_Stk), f->digits);
			sprintf(buf, buf2, f->f140 * f->f12c);
		}
		else {
			sprintf(buf, (char*) ((int) str_fmt_i), f->f12c);
		}
		if (f->def == -1) {
			e = (D2_GLYPH_ENT*) &((D2_CONTROL_TL*) d2_Controls)[f->ent];
			font = d2_GetResourceData(d2_ButtonPulldownResourceId);
			g0 = d2_GetBankEntry(font, 0);
			g1 = d2_GetBankEntry(font, 1);
			g2 = d2_GetBankEntry(font, 2);
			f->w = g0->w + f->digits * 14 + g2->w;
			((D2_CONTROL_TL*) e)->width = f->w;
			((D2_CONTROL_TL*) e)->x = f->x;
			v = ((D2_CONTROL_TL*) e)->width - g0->w - g2->w;
			d2_DrawSpriteFromSet(f->x, ((D2_CONTROL_TL*) e)->y, surf, font, 0);
			d2_DrawSpriteFromSet(
				((D2_CONTROL_TL*) e)->width - g1->w + ((D2_CONTROL_TL*) e)->x,
				((D2_CONTROL_TL*) e)->y,
				surf,
				font,
				1
			);
			w0 = g0->w + ((D2_CONTROL_TL*) e)->x;
			d2_SetClipRect(w0 - 1, d2_ClipTop, w0 + v, d2_ClipBottom);
			i = 0;
			if (0.0 < (double) (v / g2->w) + 0.5) {
				do {
					d2_DrawSpriteFromSet(
						g2->w * i + g0->w + ((D2_CONTROL_TL*) e)->x,
						((D2_CONTROL_TL*) e)->y,
						surf,
						font,
						2
					);
					i++;
				} while ((double) i < (double) (v / g2->w) + 0.5);
			}
			d2_SelectFont(d2_DefaultFont);
			d2_DrawWordWrappedText(
				((D2_CONTROL_TL*) e)->x,
				((D2_CONTROL_TL*) e)->y + 1,
				v,
				((D2_CONTROL_TL*) e)->height,
				surf,
				buf,
				0x10
			);
		}
		else {
			font = d2_GetResourceData(f->def);
			((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1d4 = *(unsigned short*) (font + 6);
			((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1d8 = *(unsigned short*) (font + 8);
			if (((D2_CONTROL_TL*) d2_Controls)[f->ent].value_060 != 0 &&
				((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1f4.real == flt_0_0) {
				d2_DrawDimmedSpriteFrame(f->x, f->y, surf, font, d2_ResourceOffset);
			}
			else {
				d2_DrawSpriteFromSet(f->x, f->y, surf, font, d2_ResourceOffset);
			}
			if (((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1f4.real != flt_0_0) {
				e = (D2_GLYPH_ENT*) &((D2_CONTROL_TL*) d2_Controls)[f->ent];
				v = d2_ClipBottom;
				y =
					((*(double*) ADDR_6629C8 - ((D2_CONTROL_TL*) e)->value_1f4.real) * ((D2_CONTROL_TL*) e)->height +
					 f->y);
				if (v < y) {
					y = v;
				}
				d2_SetClipRect(d2_ClipLeft, d2_ClipTop, d2_ClipRight, y);
				d2_DrawDimmedSpriteFrame(f->x, f->y, d2_ScreenSurface, font, d2_ResourceOffset);
				d2_SetClipRect(d2_ClipLeft, d2_ClipTop, d2_ClipRight, d2_ClipBottom);
				if (d2_CurrentElementId != ((D2_CONTROL_TL*) e)->value_000) {
					width =
						(((((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1f4.real > *(double*) ADDR_6629C8)
							  ? *(double*) ADDR_6629C8
							  : ((D2_CONTROL_TL*) d2_Controls)[f->ent].value_1f4.real) *
						 *(double*) ADDR_662C38);
					sprintf(buf3, (char*) ((int) str_fmt_i_pct), width);
					d2_SelectFont(d2_DefaultFont + 1);
					d2_DrawWordWrappedText(
						f->x,
						((D2_CONTROL_TL*) e)->y + ((D2_CONTROL_TL*) e)->height - 0xf,
						*(unsigned short*) (font + 6),
						f->h,
						surf,
						buf3,
						0x28
					);
				}
			}
		}
		if (f->def != -1 && !(f->flags & 0x100) && f->f12c != 0 && !(f->flags & 0x20)) {
			if (((D2_CONTROL_TL*) d2_Controls)[f->ent].value_03c != 0) {
				d2_DrawDefaultFontText(f->x, f->y + *(short*) (d2_FileObjTable + f->def * 0x54 + 0x52), surf, buf, 2);
			}
			else {
				d2_DrawDefaultFontText(f->x, f->y + *(short*) (d2_FileObjTable + f->def * 0x54 + 0x52), surf, buf, 0);
			}
		}
		else {
			strcpy(((char*) f + 0x2c), buf);
		}
	}
	if (d2_HitControlId != -1 && *((char*) &((D2_CONTROL_TL*) (d2_Controls))[f->ent] + 0xcc) != 0 &&
		(char*) &((D2_CONTROL_TL*) d2_Controls)[d2_HitControlId] == (char*) &((D2_CONTROL_TL*) d2_Controls)[f->ent] &&
		tp_d2_SelectedControl == 0) {
		d2_TooltipTargetElement = (int) ((char*) &((D2_CONTROL_TL*) d2_Controls)[f->ent]);
		d2_TooltipTargetElemId = *(int*) (&((D2_CONTROL_TL*) (d2_Controls))[f->ent].parent);
	}
#endif
}
