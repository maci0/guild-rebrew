/* clang-format off */
#include "Develop/Units/d2.v1/shp_shape_header.h"
#include "Develop/Units/d2.v1/d2_control_view_gold.h"
#if defined(REBREW_GOLD)
extern char * d2_Controls;
extern int d2_CurrentElementId;
extern int d2_DefaultFontId;
extern int d2_FontHeight;
extern int d2_LastTextHeight;
extern int d2_LastTextWidth;
extern short d2_ScreenHeight;
extern int d2_SliderCaptureX;
extern int d2_SliderCaptureY;
extern short d2_ViewportWidth;
extern short g_f8a674;
extern short g_f8a676;
extern int g_5fe718;
#endif

/* clang-format on */
/*
 * Value gauge / progress bar renderer for one HUD element.
 *
 * Reads the element's bar geometry from the 0x2f4-byte element record, derives
 * the fill ratio from the recorded value fields, clamps both bar ends away from
 * the degenerate range and then draws the bar, its frame, its tick marks and
 * its label.
 *
 * T&L regions, in order:
 *   0x467920  element fetch, sprite handle lookups, fill ratio, clamps
 *   0x467a5c  flag 0x02: bar frame and fill loops
 *   0x467bc2  flag 0x400: split; else draws the label colour gradient, the
 *             clipped label bitmaps, the bar rect and the tick marks
 *   0x4681cc  gauge body rect, icon hit test, icon fills and end marks
 *   0x468554  label text and the 0x468700 icon text block
 *   0x46882f  trailing element text
 *   0x4688d7  flag 0x01: gauge ends and their fill loops
 */

#if defined(REBREW_GOLD)
char* d2_GetResourceBankEntry(int bank, int idx);
int d2_DrawSpriteFromSet(int x, int y, int surf, int bank, int idx);
int d2_DrawShapeFrameHighlighted(int x, int y, int surf, int bank, int idx);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
void d2_SetClipRect(int x0, int y0, int x1, int y1);
void d2_SelectFont(int font);
void d2_DrawDefaultFontText(int x, int y, int surf, char* text, int flags);
void d2_AddDirtyRect(int x, int y, int w, int h);
unsigned int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
void d2_WritePixel16(int x, int y, unsigned int col, int surf);
void d2_SetPixel16(int x, int y, unsigned int col, int surf);
void d2_DrawWrappedText(int slot, int val, char* out);
void d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, char* text, int flags);
int d2_MeasureTextWidth(char* text, int font);
int sprintf(char* buf, const char* fmt, ...);
char* itoa(int value, char* buf, int radix);

/* ADDRESS: GOLD 0x0046a9f0 */
/* ADDRESS: GOLDDE 0x0046aa00 */
void d2_DrawValueGauge(int slotIndex, int surface)
{
#define SURF ((int*) surface)
	int page;
	int min;
	int max;
	int value;
	int flags;
	int range;
	SHP_SHAPE_HEADER* arrow;
	SHP_SHAPE_HEADER* knob;
	SHP_SHAPE_HEADER* cap;
	SHP_SHAPE_HEADER* tile;
	int bank;
	D2_CONTROL_VIEW_GOLD* e;
	int left;
	int right;
	int i;
	int n;
	int row;
	int x;
	int labelX;
	int labelY;
	int tx;
	int ty;
	int mx;
	int my;
	int width;
	int align;
	int mark;
	unsigned int packed;
	float total;
	float fill;
	float limit;
	float rest;
	double ratio;
	char* text;
	struct {
		unsigned char r;
		unsigned char g;
		unsigned char b;
	} col;
	char num[0x20];
	char buf[0x200];

	e = &((D2_CONTROL_VIEW_GOLD*) d2_Controls)[slotIndex];
	left = 0;
	right = 0;
	bank = e->data.s32;
	tile = (SHP_SHAPE_HEADER*) d2_GetResourceBankEntry(bank, 1);
	cap = (SHP_SHAPE_HEADER*) d2_GetResourceBankEntry(bank, 0);
	knob = (SHP_SHAPE_HEADER*) d2_GetResourceBankEntry(bank, 3);
	arrow = (SHP_SHAPE_HEADER*) d2_GetResourceBankEntry(bank, 6);
	value = e->f_7c.s32;
	flags = e->f_88;
	page = e->f_8c;
	min = e->f_80;
	max = e->f_84;
	mark = e->f_90;
	range = max - min;
	if (range < 1) {
		range = 1;
	}
	total = (float) page;
	ratio = total / range;
	fill = (float) ((value - min) * ratio);
	limit = (float) ((mark - min) * ratio);
	if (fill > 0.0f && fill < 1.0f) {
		fill = 1.0f;
	}
	if (limit > 0.0f && limit < 1.0f) {
		limit = 1.0f;
	}

	if (flags & 2) {
		/* 0x46ab3a: rest of the bar behind the fill */
		rest = total - fill;
		if (rest > 0.0f && !(flags & 8)) {
			d2_BlitSurfaceToSurface(
				(int) fill,
				tile->f_a.u16,
				(int) (rest + 1.0f),
				tile->f_a.u16,
				e->f_98,
				(int) (e->x + cap->f_6.u16 + fill),
				e->y + (knob->f_a.u16 - tile->f_a.u16) / 2,
				surface
			);
		}

		if (!(flags & 0x400)) {
			/* 0x46abe3: the limit run */
			if ((flags & 0x10) && limit > 0.0f) {
				d2_BlitSurfaceToSurface(
					0,
					tile->f_a.u16 * 2,
					(int) limit,
					tile->f_a.u16,
					e->f_98,
					e->x + cap->f_6.u16,
					e->y + (knob->f_a.u16 - tile->f_a.u16) / 2,
					surface
				);
			}
			/* 0x46ac4e: filled part */
			if (fill > 0.0f) {
				if (!(flags & 8)) {
					d2_BlitSurfaceToSurface(
						0,
						0,
						(int) fill,
						tile->f_a.u16,
						e->f_98,
						e->x + cap->f_6.u16,
						e->y + (knob->f_a.u16 - tile->f_a.u16) / 2,
						surface
					);
				}
				else {
					d2_BlitSurfaceToSurface(
						0,
						tile->f_a.u16,
						(int) fill,
						tile->f_a.u16,
						e->f_98,
						e->x + cap->f_6.u16,
						e->y + (knob->f_a.u16 - tile->f_a.u16) / 2,
						surface
					);
				}
			}
		}
		else {
			float ratio;
			d2_PackColorForPixelFormat(0xff, 0x80, 0);
			ratio = (float) (fill / total * 2.0);
			if (ratio < 1.0) {
				col.r = 0xc4 - (int) (-24.0f * ratio);
				col.g = (int) (220.0f * ratio);
				col.b = (int) (0.0f * ratio);
			}
			else {
				col.r = 0xdc - (int) ((ratio - 1.0) * 194.0);
				col.g = 0xdc - (int) ((ratio - 1.0) * 135.0);
				col.b = (int) ((ratio - 1.0) * 0.0);
			}

			/* 0x46ada4: colour rows, unclipped when the bar lies inside the surface */
			if (e->y + e->height <= SURF[0xc] && e->y >= SURF[0xa]) {
				for (row = 0; row < e->height; row++) {
					for (x = 0; x < fill; x++) {
						packed = d2_PackColorForPixelFormat(col.r, col.g, col.b);
						d2_WritePixel16(
							e->x + cap->f_6.u16 + x,
							e->y + (knob->f_a.u16 - tile->f_a.u16) / 2 + row,
							packed,
							surface
						);
					}
				}
			}
			else {
				for (row = 0; row < e->height; row++) {
					for (x = 0; x < fill; x++) {
						packed = d2_PackColorForPixelFormat(col.r, col.g, col.b);
						d2_SetPixel16(
							e->x + cap->f_6.u16 + x,
							e->y + (knob->f_a.u16 - tile->f_a.u16) / 2 + row,
							packed,
							surface
						);
					}
				}
			}

			/* 0x46af27: tick marks */
			d2_SetClipRect(e->x, SURF[0xa], e->x + cap->f_6.u16 + page, SURF[0xc]);
			for (i = 0; i < page / tile->f_6.u16 + 0.5; i++) {
				d2_DrawSpriteFromSet(
					e->x + cap->f_6.u16 + tile->f_6.u16 * i,
					e->y + (knob->f_a.u16 - tile->f_a.u16) / 2,
					surface,
					bank,
					1
				);
			}
			d2_SetClipRect(e->clip_left, e->clip_top, e->clip_right, e->clip_bottom);
		}

		if (!(flags & 0x20)) {
			/* 0x46b035: end mark hit test */
			if (d2_CurrentElementId == e->id) {
				if (e->f_40.s32 && *(int*) (e->f_40.p + 0x198)) {
					mx = d2_SliderCaptureX;
				}
				else {
					mx = g_f8a674;
				}
				if (mx >= e->x && mx < e->x + arrow->f_6.u16) {
					left = 1;
				}
				else if (mx >= e->x + e->width - arrow->f_6.u16 && mx < e->x + e->width) {
					right = 1;
				}
			}
			*((char*) e + 0x2e0) = left;
			*((char*) e + 0x2e1) = right;
			d2_DrawSpriteFromSet(e->x, e->y + (knob->f_a.u16 - cap->f_a.u16) / 2, surface, bank, 0);
			if (left) {
				d2_DrawShapeFrameHighlighted(e->x, e->y + (knob->f_a.u16 - cap->f_a.u16) / 2, surface, bank, 6);
			}
			if (!d2_DrawSpriteFromSet(
					e->x + cap->f_6.u16 + page,
					e->y + (knob->f_a.u16 - cap->f_a.u16) / 2,
					surface,
					bank,
					5
				)) {
				d2_DrawSpriteFromSet(
					e->x + cap->f_6.u16 + page,
					e->y + (knob->f_a.u16 - cap->f_a.u16) / 2,
					surface,
					bank,
					0
				);
			}
			if (right) {
				d2_DrawShapeFrameHighlighted(
					e->x + e->width - arrow->f_6.u16,
					e->y + (knob->f_a.u16 - cap->f_a.u16) / 2,
					surface,
					bank,
					7
				);
			}
		}

		/* 0x46b1f9: knob and its label */
		if (!(flags & 0x48)) {
			d2_DrawSpriteFromSet(
				(int) (e->x + fill + cap->f_6.u16 - (knob->f_6.u16 >> 1) + 0.5f),
				e->y,
				surface,
				bank,
				3
			);
			if (*((char*) e + 0xdc)) {
				d2_DrawWrappedText(slotIndex, value, buf);
				if (e->font) {
					d2_SelectFont(e->font);
				}
				else {
					d2_SelectFont(d2_DefaultFontId + 1);
				}
				labelX = (int) (e->x + fill + cap->f_6.u16 - (knob->f_6.u16 >> 1));
				labelY = e->y + (knob->f_a.u16 >> 1) - d2_FontHeight / 2 + 1;
				d2_DrawWordWrappedText(labelX, labelY, knob->f_6.u16, knob->f_a.u16, surface, buf, 8);
				d2_AddDirtyRect(labelX, labelY, d2_LastTextWidth, d2_LastTextHeight);
			}
			else {
				if (e->font) {
					d2_SelectFont(e->font);
				}
				else {
					d2_SelectFont(d2_DefaultFontId + 1);
				}
				tx = (int) (e->x + fill + cap->f_6.u16 - (knob->f_6.u16 >> 1));
				ty = e->y + (knob->f_a.u16 >> 1) - d2_FontHeight / 2 + 2;
				if (flags & 0x1000) {
					sprintf(buf, "%i%%", e->f_2e4 * value);
				}
				else if (flags & 0x800) {
					sprintf(buf, "%i%%", (int) (value * 100.0f / max + 0.5));
				}
				else {
					sprintf(buf, "%i", e->f_2e4 * value);
				}
				d2_DrawWordWrappedText(tx, ty, knob->f_6.u16, knob->f_a.u16, surface, buf, 8);
				d2_AddDirtyRect(tx, ty, d2_LastTextWidth, d2_LastTextHeight);
			}
		}

		/* 0x46b458: value, minimum and maximum numbers */
		if (flags & 4) {
			if (e->font) {
				d2_SelectFont(e->font);
			}
			else if (e->parent.p) {
				d2_SelectFont(*(short*) (e->parent.p + 0x27c));
			}
			else {
				d2_SelectFont(d2_DefaultFontId + 1);
			}
			if (e->f_64) {
				itoa(e->f_2e4 * value, num, 10);
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
				d2_DrawDefaultFontText((int) (e->x + fill), e->y - 0x10, surface, num, 0);
				d2_AddDirtyRect((int) (e->x + fill), e->y - 0x10, d2_LastTextWidth, d2_LastTextHeight);
			}
			sprintf(num, "%i", min);
			n = (d2_FontHeight - cap->f_a.u16) / 2 - 1;
			d2_DrawDefaultFontText(e->x - d2_MeasureTextWidth(num, g_5fe718) - 4, e->y - n, surface, num, 0);
			d2_AddDirtyRect(e->x - 0x16, e->y + n, d2_LastTextWidth, d2_LastTextHeight);
			sprintf(num, "%i", max);
			d2_DrawDefaultFontText(e->x + e->width + 4, e->y - n, surface, num, 0);
			d2_AddDirtyRect(e->x + e->width + 4, e->y - n, d2_LastTextWidth, d2_LastTextHeight);
		}

		/* 0x46b612: trailing text of the element */
		text = (char*) e + 0x9c;
		if (*text) {
			align = 8;
			if (e->font) {
				d2_SelectFont(e->font);
			}
			else {
				d2_SelectFont(d2_DefaultFontId + 1);
			}
			tx = e->x;
			ty = e->y - 0xd;
			width = e->width;
			if (flags & 0x80) {
				width = d2_MeasureTextWidth(text, d2_DefaultFontId);
				tx = e->x - width - 0x18;
				ty = e->y;
				align = 0x10;
			}
			d2_DrawWordWrappedText(tx, ty, width, 0x20, surface, text, align);
			d2_AddDirtyRect(tx, ty, d2_LastTextWidth, d2_LastTextHeight);
		}
	}
	else if (flags & 1) {
		/* 0x46b6cd: vertical gauge, rest of the bar above the fill */
		rest = total - fill;
		if (rest > 0.0f && !(flags & 8)) {
			d2_BlitSurfaceToSurface(
				tile->f_6.u16,
				0,
				tile->f_6.u16,
				(int) (rest + 1.0f + 1.5),
				e->f_98,
				e->x + (knob->f_6.u16 - tile->f_6.u16) / 2,
				e->y + cap->f_a.u16,
				surface
			);
		}
		/* 0x46b755: the limit run */
		if ((flags & 0x10) && limit > 0.0f) {
			d2_BlitSurfaceToSurface(
				tile->f_6.u16 * 2,
				(int) (total - limit + 1.0f + 0.5),
				tile->f_6.u16,
				(int) (limit + 1.5),
				e->f_98,
				e->x + (knob->f_6.u16 - tile->f_6.u16) / 2,
				(int) (e->y + e->height - limit - cap->f_a.u16 + 0.5),
				surface
			);
		}
		/* 0x46b81d: the filled part */
		if (fill > 0.0f) {
			if (!(flags & 8)) {
				d2_BlitSurfaceToSurface(
					0,
					(int) (rest + 1.0f + 0.5),
					tile->f_6.u16,
					(int) (fill + 1.5),
					e->f_98,
					e->x + (knob->f_6.u16 - tile->f_6.u16) / 2,
					(int) (e->y + e->height - fill - cap->f_a.u16 + 0.5),
					surface
				);
			}
			else {
				d2_BlitSurfaceToSurface(
					tile->f_6.u16,
					0,
					tile->f_6.u16,
					(int) (fill + 1.5),
					e->f_98,
					e->x + (knob->f_6.u16 - tile->f_6.u16) / 2,
					(int) (e->y + e->height - fill - cap->f_a.u16 + 0.5),
					surface
				);
			}
		}

		if (!(flags & 0x20)) {
			/* 0x46b93b: end mark hit test */
			if (d2_CurrentElementId == e->id) {
				if (e->f_40.s32 && *(int*) (e->f_40.p + 0x198)) {
					my = d2_SliderCaptureY;
				}
				else {
					my = g_f8a676;
				}
				if (my >= e->y && my < e->y + arrow->f_a.u16) {
					left = 1;
				}
				else if (my >= e->y + e->height - arrow->f_a.u16 && my < e->y + e->height) {
					right = 1;
				}
			}
			*((char*) e + 0x2e0) = left;
			*((char*) e + 0x2e1) = right;
			d2_DrawSpriteFromSet(e->x + (knob->f_6.u16 - cap->f_6.u16) / 2, e->y, surface, bank, 0);
			if (!d2_DrawSpriteFromSet(
					e->x + (knob->f_6.u16 - cap->f_6.u16) / 2,
					e->y + cap->f_a.u16 + page,
					surface,
					bank,
					5
				)) {
				d2_DrawSpriteFromSet(
					e->x + (knob->f_6.u16 - cap->f_6.u16) / 2,
					e->y + cap->f_a.u16 + page,
					surface,
					bank,
					0
				);
			}
			if (left) {
				d2_DrawSpriteFromSet(e->x + (knob->f_6.u16 - cap->f_6.u16) / 2, e->y, surface, bank, 6);
			}
			if (right) {
				d2_DrawSpriteFromSet(
					e->x + (knob->f_6.u16 - cap->f_6.u16) / 2,
					e->y + cap->f_a.u16 + page,
					surface,
					bank,
					7
				);
			}
		}

		/* 0x46bb08: knob and its value */
		if (!(flags & 8) && !(flags & 0x40)) {
			d2_DrawSpriteFromSet(
				e->x,
				(int) (e->y + e->height - cap->f_a.u16 - fill - (knob->f_a.u16 >> 1)),
				surface,
				bank,
				3
			);
		}
		if ((flags & 4) && e->f_64 && !(flags & 8)) {
			itoa(value, num, 10);
			d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
			d2_SelectFont(d2_DefaultFontId + 1);
			d2_DrawDefaultFontText(e->x - 0x18, (int) (e->y + e->height - fill), surface, num, 0);
			d2_AddDirtyRect(e->x - 0x18, (int) (e->y + e->height - fill), d2_LastTextWidth, d2_LastTextHeight);
		}
	}

	e->f_64 = 0;
#undef SURF
}
#else
extern float flt_0_0;         /* 0x006628a8 */
extern int d2_CurrentFont;    /* 0x0067d378 */
extern int d2_DefaultFont;    /* 0x0067d398 */
extern int d2_SharedTempX;    /* 0x0102d020 */
extern int d2_SharedTempY;    /* 0x0102d024 */
extern int d2_SliderCaptureX; /* 0x0102d028 */
extern int d2_MouseX;         /* 0x0100f1e8 */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"			/* 0x01040490 */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"			/* 0x01040494 */

#include "Develop/Units/d2.v1/d2_surface.h"
/* clang-format on */

extern char str_67d43c[];
extern char str_67d444[];

char* d2_GetBankEntry(char* p, int i);
void d2_SetClipRect(int, int, int, int);
int d2_DrawSpriteFromSet(int, int, int, char*, int);
int d2_DrawDimmedSpriteFrame(int, int, int, char*, int);
int d2_DrawHighlightSprite(int, int, int, char*, int);
int d2_QueueTexturedQuad(int, int, int, int, int, int*);
void d2_SetQuadVertexColor(int*, unsigned char, unsigned char, unsigned char);
char* d2_SelectFont(int idx);
void d2_GetValueGaugeStepLabel(int slot, int n, char* out);
int d2_MeasureTextWidth(char* text, int font);
void d2_DrawDefaultFontText(int x, int y, int surf, char* text, unsigned char flags);
int d2_DrawWordWrappedText(int, int, int, int, int, int, int);
void d2_SetActiveTextColor(unsigned char r, unsigned char g, unsigned char b);
int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
int sprintf(char* buf, const char* fmt, ...);
char* itoa(int value, char* buf, int radix);

#define FLD(base, off) (*(int*) ((char*) (base) + (off)))
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x00467920 */
/* ADDRESS: GOLDDETL 0x0045b2a0 */
void d2_DrawValueGauge(int slotIndex, int surface)
{
#if defined(REBREW_GOLDDETL)
/* German operands paired with the native TL body; raw ones have no GOLDDETL
 * owner yet. */
#define d2_DefaultFont d2_DefaultFontId
#define str_67d43c "%i%%"
#define str_67d444 ((char*) "%i")
#endif
#define SURF ((int*) surface)
	typedef struct {
		unsigned short unk_00;
		unsigned short w;
		unsigned short unk_04;
		unsigned short h;
	} D2_GAUGE_GLYPH;
	int page;
	int min;
	int max;
	int value;
	int flags;
	D2_GAUGE_GLYPH* arrow;
	D2_GAUGE_GLYPH* knob;
	D2_GAUGE_GLYPH* cap;
	D2_GAUGE_GLYPH* tile;
	char* bank;
	D2_CONTROL_TL* e;
	int left;
	int right;
	int i;
	int n;
	int pos;
	int tx;
	int ty;
	int mx;
	int quad;
	int width;
	float total;
	float fill;
	float limit;
	double ratio;
	char* text;
	unsigned char align;
	struct {
		unsigned char r;
		unsigned char g;
		unsigned char b;
	} col;
	char num[0x20];
	char buf[0x200];

	e = &((D2_CONTROL_TL*) d2_Controls)[slotIndex];
	left = 0;
	right = 0;
	bank = (char*) e->data;
	tile = (D2_GAUGE_GLYPH*) d2_GetBankEntry(bank, 1);
	cap = (D2_GAUGE_GLYPH*) d2_GetBankEntry(bank, 0);
	knob = (D2_GAUGE_GLYPH*) d2_GetBankEntry(bank, 3);
	arrow = (D2_GAUGE_GLYPH*) d2_GetBankEntry(bank, 6);
	value = e->payload.fields.value_08c;
	max = e->payload.fields.value_094;
	flags = e->payload.fields.value_098;
	min = e->payload.fields.value_090;
	page = e->payload.fields.value_09c;
	if (max - min == 0) {
		limit = (float) min;
		fill = limit;
	}
	else {
		ratio = (float) page / (max - min);
		fill = (float) ((value - min) * ratio);
		limit = (float) ((e->payload.fields.value_0a0 - min) * ratio);
	}
	if (fill > 0.0f && fill < 1.0f) {
		fill = 1.0f;
	}
	if (limit > 0.0f && limit < 1.0f) {
		limit = 1.0f;
	}

	if (flags & 2) {
		/* 0x467a69: bar frame */
		d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w + page, SURF[0xe]);

		/* 0x467a90: fill run of the value bar */
		total = (float) page;
		if (total - fill > 0.0f && !(flags & 8)) {
			d2_SharedTempX = (int) (total / tile->w + 1.0f);
			if (max == min) {
				d2_SharedTempX = 1;
			}
			if (e->disabled) {
				for (i = 0; i < d2_SharedTempX; i++) {
					d2_DrawDimmedSpriteFrame(
						e->x + cap->w + tile->w * i,
						e->y + (knob->h - tile->h) / 2,
						surface,
						bank,
						1
					);
				}
			}
			else {
				for (i = 0; i < d2_SharedTempX; i++) {
					d2_DrawSpriteFromSet(e->x + cap->w + tile->w * i, e->y + (knob->h - tile->h) / 2, surface, bank, 1);
				}
			}
		}

		if (!(flags & 0x400)) {
			/* 0x467bcf: the limit run */
			if ((flags & 0x10) && limit > 0.0f) {
				d2_SetClipRect(e->x, SURF[0xc], (int) (e->x + cap->w + limit), SURF[0xe]);
				d2_SharedTempX = (int) (limit / tile->w + 1.0f);
				for (i = 0; i < d2_SharedTempX; i++) {
					d2_DrawSpriteFromSet(e->x + cap->w + tile->w * i, e->y + (knob->h - tile->h) / 2, surface, bank, 4);
				}
				d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w + page, SURF[0xe]);
			}

			if (fill > 0.0f) {
				/* 0x467cee: filled part */
				if (!(flags & 8)) {
					d2_SetClipRect(e->x + cap->w, SURF[0xc], (int) (e->x + cap->w + fill), SURF[0xe]);
					d2_SharedTempX = (int) (fill / tile->w + 1.0f);
					if (e->disabled) {
						for (i = 0; i < d2_SharedTempX; i++) {
							d2_DrawDimmedSpriteFrame(
								e->x + cap->w + tile->w * i,
								e->y + (knob->h - tile->h) / 2,
								surface,
								bank,
								2
							);
						}
					}
					else {
						for (i = 0; i < d2_SharedTempX; i++) {
							d2_DrawSpriteFromSet(
								e->x + cap->w + tile->w * i,
								e->y + (knob->h - tile->h) / 2,
								surface,
								bank,
								2
							);
						}
					}
					d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w + page, SURF[0xe]);
				}
				/* 0x467e39: filled part without a rest run */
				else {
					d2_SetClipRect(e->x + cap->w, SURF[0xc], (int) (e->x + cap->w + fill), SURF[0xe]);
					d2_SharedTempX = (int) (fill / tile->w + 1.0f);
					if (e->disabled) {
						for (i = 0; i < d2_SharedTempX; i++) {
							d2_DrawDimmedSpriteFrame(
								e->x + cap->w + tile->w * i,
								e->y + (knob->h - tile->h) / 2,
								surface,
								bank,
								1
							);
						}
					}
					else {
						for (i = 0; i < d2_SharedTempX; i++) {
							d2_DrawSpriteFromSet(
								e->x + cap->w + tile->w * i,
								e->y + (knob->h - tile->h) / 2,
								surface,
								bank,
								1
							);
						}
					}
				}
			}

			/* 0x467f5c: closing rect of the bar frame */
			d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w * 2 + page, SURF[0xe]);
		}
		else {
			float ratio;
			d2_PackColorForPixelFormat(0xff, 0x80, 0);
			ratio = fill / total * 2.0f;
			if (ratio < 1.0) {
				col.r = 0xc4 - (int) (-24.0f * ratio);
				col.g = (int) (220.0f * ratio);
				col.b = (int) (0.0f * ratio);
			}
			else {
				col.r = 0xdc - (int) ((ratio - 1.0) * 194.0);
				col.g = 0xdc - (int) ((ratio - 1.0) * 135.0);
				col.b = (int) ((ratio - 1.0) * 0.0);
			}
			d2_SetActiveTextColor(col.r, col.g, col.b);

			/* 0x46802e: background quad, then the filled part */
			quad = d2_QueueTexturedQuad(
				e->x,
				e->y + (knob->h - tile->h) / 2,
				e->width,
				e->height,
				(int) d2_WhiteSurface->surface,
				0
			);
			if (quad) {
				d2_SetQuadVertexColor((int*) quad, 1, 1, 1);
			}
			d2_SetClipRect(e->x + cap->w, SURF[0xc], (int) (e->x + cap->w + fill), SURF[0xe]);
			quad = d2_QueueTexturedQuad(
				e->x + cap->w,
				e->y + (knob->h - tile->h) / 2,
				(int) fill,
				e->height,
				(int) d2_WhiteSurface->surface,
				0
			);
			if (quad) {
				d2_SetQuadVertexColor((int*) quad, col.r, col.g, col.b);
			}

			/* 0x468119: bar rect and tick marks */
			d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w + page, SURF[0xe]);
			if (!(flags & 8)) {
				n = (int) (total / tile->w + 1.0f);
				for (i = 0; i < n; i++) {
					d2_DrawSpriteFromSet(e->x + cap->w + tile->w * i, e->y + (knob->h - tile->h) / 2, surface, bank, 1);
				}
			}

			/* 0x4681cc: gauge body rect */
			d2_SetClipRect(e->clip_left, e->clip_top, e->clip_right, e->clip_bottom);
		}

		if (!(flags & 0x20)) {
			/* 0x4681f0: end mark hit test */
			if (d2_CurrentElementId == e->value_000 && !(flags & 0x40)) {
				if (e->value_050 && FLD(e->value_050, 0x198)) {
					mx = d2_SliderCaptureX;
				}
				else {
					mx = d2_MouseX;
				}
				if (arrow) {
					if (mx >= e->x && mx < e->x + arrow->w) {
						left = 1;
					}
					else if (mx >= e->x + e->width - arrow->w && mx < e->x + e->width) {
						right = 1;
					}
				}
				else {
					if (mx >= e->x && mx < e->x + knob->w) {
						left = 1;
					}
					else if (mx >= e->x + e->width - knob->w && mx < e->x + e->width) {
						right = 1;
					}
				}
			}
			*((char*) e + 0x2ec) = left;
			*((char*) e + 0x2ed) = right;
			if (e->value_060) {
				d2_DrawDimmedSpriteFrame(e->x, e->y + (knob->h - cap->h) / 2, surface, bank, 0);
				if (!d2_DrawDimmedSpriteFrame(e->x + cap->w + page, e->y + (knob->h - cap->h) / 2, surface, bank, 5)) {
					d2_DrawDimmedSpriteFrame(e->x + cap->w + page, e->y + (knob->h - cap->h) / 2, surface, bank, 0);
				}
			}
			else {
				d2_DrawSpriteFromSet(e->x, e->y + (knob->h - cap->h) / 2, surface, bank, 0);
				if (!d2_DrawSpriteFromSet(e->x + cap->w + page, e->y + (knob->h - cap->h) / 2, surface, bank, 5)) {
					d2_DrawSpriteFromSet(e->x + cap->w + page, e->y + (knob->h - cap->h) / 2, surface, bank, 0);
				}
			}

			/* 0x46843c: highlighted end marks */
			if (left) {
				if (arrow) {
					d2_DrawHighlightSprite(e->x, e->y + (knob->h - cap->h) / 2, surface, bank, 6);
				}
				else {
					d2_DrawHighlightSprite(e->x, e->y + (knob->h - cap->h) / 2, surface, bank, 3);
				}
			}
			else if (right) {
				d2_SetClipRect(e->clip_left, e->clip_top, e->clip_right, e->clip_bottom);
				if (arrow) {
					d2_DrawHighlightSprite(
						e->x + e->width - arrow->w,
						e->y + (arrow->h - cap->h) / 2,
						surface,
						bank,
						7
					);
				}
				else {
					n = cap->h;
					d2_DrawHighlightSprite(e->x + e->width - knob->w, e->y + (knob->h - n) / 2, surface, bank, 3);
				}
			}
		}

		/* 0x468554: knob and label text */
		if (!(flags & 0x48)) {
			pos = (int) fill;
			d2_DrawSpriteFromSet(e->x + (cap->w - knob->w / 2 + pos), e->y, surface, bank, 3);
			if (*((char*) e + 0xe8)) {
				d2_GetValueGaugeStepLabel(slotIndex, value, buf);
				if (e->font) {
					d2_SelectFont(e->font);
				}
				else {
					d2_SelectFont(d2_DefaultFont + 1);
				}
				d2_DrawWordWrappedText(
					e->x + (cap->w - knob->w / 2 + pos),
					e->y + knob->h / 2 - d2_FontHeight / 2 + 1,
					knob->w,
					knob->h,
					surface,
					(int) buf,
					8
				);
			}
			else {
				if (e->font) {
					d2_SelectFont(e->font);
				}
				else {
					d2_SelectFont(d2_DefaultFont + 1);
				}
				tx = e->x + (cap->w - knob->w / 2 + pos);
				ty = e->y + knob->h / 2 - d2_FontHeight / 2 + 2;
				if (flags & 0x1000) {
					sprintf(buf, str_67d43c, value);
				}
				else if (flags & 0x800) {
					sprintf(buf, str_67d43c, (int) (value * 100.0f / max + 0.5));
				}
				else {
					sprintf(buf, str_67d444, value);
				}
				d2_DrawWordWrappedText(tx, ty, knob->w, knob->h, surface, (int) buf, 8);
			}
		}

		/* 0x468700: value, minimum and maximum numbers */
		if (flags & 4) {
			d2_SetClipRect(0, 0, SURF[1], SURF[2]);
			if (e->font) {
				d2_SelectFont(e->font);
			}
			else if (e->parent) {
				d2_SelectFont(FLD(e->parent, 0x28c));
			}
			else {
				d2_SelectFont(d2_DefaultFont + 1);
			}
			if (e->value_074) {
				itoa(value, num, 10);
				d2_SetClipRect(0, 0, *(int*) &d2_ViewportWidth, *(int*) &d2_ScreenHeight);
				d2_DrawDefaultFontText(e->x + (int) fill, e->y - 0x10, surface, num, 0);
			}
			sprintf(num, str_67d444, min);
			n = (d2_FontHeight - cap->h) / 2 - 1;
			d2_DrawDefaultFontText(e->x - d2_MeasureTextWidth(num, d2_CurrentFont) - 4, e->y - n, surface, num, 0);
			sprintf(num, str_67d444, max);
			d2_DrawDefaultFontText(e->x + e->width + 4, e->y - n, surface, num, 0);
		}

		/* 0x46882f: trailing text of the element */
		text = (char*) e + 0xa8;
		if (*text) {
			align = 8;
			d2_SetClipRect(0, 0, SURF[1], SURF[2]);
			if (e->font) {
				d2_SelectFont(e->font);
			}
			else {
				d2_SelectFont(d2_DefaultFont + 1);
			}
			tx = e->x;
			ty = e->y - 0xd;
			width = e->width;
			if (flags & 0x80) {
				width = d2_MeasureTextWidth(text, d2_DefaultFont);
				tx = e->x - width - 0x18;
				ty = e->y;
				align = 0x10;
			}
			d2_DrawWordWrappedText(tx, ty, width, 0x20, surface, (int) text, align);
		}
	}
	else if (flags & 1) {
		/* 0x4688dc: vertical gauge */
		total = (float) page;
		if (total - fill > 0.0f && !(flags & 8)) {
			d2_SharedTempY = (int) (total / tile->h + 1.0f);
			for (i = 0; i < d2_SharedTempY; i++) {
				d2_DrawSpriteFromSet(
					e->x + (knob->w - tile->w) / 2,
					e->y + cap->h + tile->h * (i - 1),
					surface,
					bank,
					1
				);
			}
		}
		/* 0x468997: the limit run */
		if ((flags & 0x10) && limit > 0.0f) {
			d2_SetClipRect(e->x, e->y + cap->h, e->x + e->width, e->y - cap->h + e->height);
			d2_SharedTempY = (int) (limit / tile->h + 1.0f);
			for (i = 0; i < d2_SharedTempY; i++) {
				n = tile->w;
				d2_DrawSpriteFromSet(
					e->x + (knob->w - n) / 2,
					(int) (e->y + tile->h * i + (e->height - limit - cap->h)),
					surface,
					bank,
					4
				);
			}
		}
		/* 0x468a74: the filled part */
		if (fill > 0.0f) {
			d2_SetClipRect(e->x, (int) (e->y + e->height - cap->h - fill), e->x + e->width, e->y + e->height - cap->h);
			d2_SharedTempY = (int) (fill / tile->h + 1.0f);
			for (i = 0; i < d2_SharedTempY; i++) {
				d2_DrawSpriteFromSet(
					e->x + (knob->w - tile->w) / 2,
					(int) (tile->h * i + e->y + (e->height - fill - cap->h)),
					surface,
					bank,
					1
				);
			}
		}
	}

	e->value_074 = 0;
#undef SURF
#if defined(REBREW_GOLDDETL)
#undef d2_Controls
#undef d2_CurrentElementId
#undef d2_DefaultFont
#undef str_67d43c
#undef str_67d444
#endif
}
#endif
