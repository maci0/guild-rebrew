/* clang-format off */
#include "Develop/Units/d2.v1/shp_shape_header.h"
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
extern char str_fmt_i_pct[5];
extern char str_fmt_i[3];
/*
 * Value gauge / progress bar renderer for one HUD element.
 *
 * Reads the element's bar geometry from the 0x2f4-byte element record, derives
 * the fill ratio from the recorded value fields, clamps both bar ends away from
 * the degenerate range and then draws the bar, its frame, its tick marks and
 * its label.
 *
 * The reconstruction carries the native frame as one local: `f`'s member
 * offsets are the native frame offsets, `f.buf` is the text buffer at 0x5c and
 * `f.v3c` the itoa scratch at 0x3c. Native frame is `sub esp,0x25c` with no
 * compiler temporary slots: native reuses the w0/w8/wc members as int-to-float
 * and 16-bit-load scratch, so those members are unions here. `f.w0.b` is the
 * byte view native writes the label colour triple through (offsets 0..2).
 * Native body 0x467920..0x468b7a.
 *
 * Native regions, in order:
 *   0x467920  element fetch, sprite handle lookups, fill ratio, clamps
 *   0x467a5c  flag 0x02: bar frame and fill loops
 *   0x467bc2  flag 0x400: split; else draws the label colour gradient, the
 *             clipped label bitmaps, the bar rect and the tick marks
 *   0x4681cc  gauge body rect, icon hit test, icon fills and end marks
 *   0x468554  label text and the 0x468700 icon text block
 *   0x46882f  trailing element text
 *   0x4688d7  flag 0x01: gauge ends and their fill loops
 *
 */

#if defined(REBREW_GOLD)
char* d2_GetResourceBankEntry(int bank, int idx);
int d2_DrawSpriteFromSet(int x, int y, void* surf, int bank, int idx);
int d2_DrawShapeFrameHighlighted(int x, int y, void* surf, int bank, int idx);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, void* dst);
void d2_SetClipRect(int x0, int y0, int x1, int y1);
void d2_SelectFont(int font);
void d2_DrawDefaultFontText(int x, int y, void* surf, char* text, int flags);
void d2_AddDirtyRect(int x, int y, int w, int h);
unsigned int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
void d2_WritePixel16(int x, int y, unsigned int col, void* surf);
void d2_SetPixel16(int x, int y, unsigned int col, void* surf);
void d2_DrawWrappedText(int slot, int val, char* out);
void d2_DrawWordWrappedText(int x, int y, int w, int h, void* surf, char* text, int flags);
int d2_MeasureTextWidth(char* text, int font);
int sprintf(char* buf, const char* fmt, ...);
char* itoa(int value, char* buf, int radix);

/* ADDRESS: GOLD 0x0046a9f0 */
/* ADDRESS: GOLDDE 0x0046aa00 */
void d2_DrawValueGauge(int slotIndex, int surfaceArg)
{
	void* surface;
	int* elem;
	int bank;
	char* fuell_kachel;
	char* ende_form;
	char* rahmen_form;
	char* marke_form;
	unsigned int flags;
	int barLen, curVal, minVal, maxVal, range;
	float fLen, fillPx, markPx;
	double rem, ratio;
	unsigned char hoverA, hoverB;
	int mx, my;
	int x, y, w, h, fnt, val, px, py, tileW, n, k, textFlag;
	unsigned char cr, cg, cb;
	unsigned int packed;
	char* fmt;
	char buf[512];
	char numBuf[32];

	surface = (void*) surfaceArg;
	hoverA = 0;
	hoverB = 0;
	elem = (int*) (d2_Controls + slotIndex * 0x2ec);
	bank = elem[3];
	fuell_kachel = d2_GetResourceBankEntry(bank, 1);
	ende_form = d2_GetResourceBankEntry(bank, 0);
	rahmen_form = d2_GetResourceBankEntry(bank, 3);
	marke_form = d2_GetResourceBankEntry(bank, 6);
	curVal = elem[0x1f];
	flags = elem[0x22];
	barLen = elem[0x23];
	minVal = elem[0x20];
	maxVal = elem[0x21];
	range = maxVal - minVal;
	if (range < 1) {
		range = 1;
	}
	fLen = barLen;
	fillPx = ((double) (curVal - minVal) * ((double) fLen / (double) range));
	markPx = ((double) (elem[0x24] - minVal) * ((double) fLen / (double) range));
	if (fillPx > 0.0f && fillPx < 1.0f) {
		fillPx = 1.0f;
	}
	if (markPx > 0.0f && markPx < 1.0f) {
		markPx = 1.0f;
	}
	if ((flags & 2) == 0) {
		if (flags & 1) {
			rem = (double) fLen - (double) fillPx;
			if (rem > 0.0 && (flags & 8) == 0) {
				w = ((SHP_SHAPE_HEADER*) fuell_kachel)->f_6.u16;
				d2_BlitSurfaceToSurface(
					w,
					0,
					w,
					((double) (float) rem + 1.0 + 1.5),
					elem[0x26],
					((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 - w) / 2 + (int) ((short*) elem)[8],
					(int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16 + (int) ((short*) elem)[9],
					surface
				);
			}
			if ((flags & 0x10) && markPx > 0.0f) {
				w = ((SHP_SHAPE_HEADER*) fuell_kachel)->f_6.u16;
				d2_BlitSurfaceToSurface(
					w * 2,
					(((double) fLen - (double) markPx) + 1.0 + 0.5),
					w,
					((double) markPx + 1.5),
					elem[0x26],
					((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 - w) / 2 + (int) ((short*) elem)[8],
					((((double) ((int) ((short*) elem)[11] + (int) ((short*) elem)[9]) - (double) markPx) -
					  (double) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16) +
					 0.5),
					surface
				);
			}
			if (!(fillPx <= 0.0f)) {
				w = ((SHP_SHAPE_HEADER*) fuell_kachel)->f_6.u16;
				y =
					((((double) ((int) ((short*) elem)[11] + (int) ((short*) elem)[9]) - (double) fillPx) -
					  (double) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16) +
					 0.5);
				x = ((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 - w) / 2 + (int) ((short*) elem)[8];
				h = ((double) fillPx + 1.5);
				if (flags & 8) {
					d2_BlitSurfaceToSurface(w, 0, w, h, elem[0x26], x, y, surface);
				}
				else {
					d2_BlitSurfaceToSurface(0, ((double) (float) rem + 1.0 + 0.5), w, h, elem[0x26], x, y, surface);
				}
			}
			if (0 == (flags & 0x20)) {
				if (d2_CurrentElementId == elem[0]) {
					if (elem[0x10] == 0 || *(int*) (elem[0x10] + 0x198) == 0) {
						my = g_f8a676;
					}
					else {
						my = d2_SliderCaptureY;
					}
					y = ((short*) elem)[9];
					if (my >= y && my < y + (int) ((SHP_SHAPE_HEADER*) marke_form)->f_a.u16) {
						hoverA = 1;
					}
					else if (
						my >= y + (int) ((short*) elem)[11] - (int) ((SHP_SHAPE_HEADER*) marke_form)->f_a.u16 &&
						my < y + (int) ((short*) elem)[11]
					) {
						hoverB = 1;
					}
				}
				((unsigned char*) elem)[0x2e0] = hoverA;
				((unsigned char*) elem)[0x2e1] = hoverB;
				d2_DrawSpriteFromSet(
					((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 -
					 (int) ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16) /
							2 +
						((short*) elem)[8],
					((short*) elem)[9],
					surface,
					bank,
					0
				);
				if (!d2_DrawSpriteFromSet(
						((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 -
						 (int) ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16) /
								2 +
							((short*) elem)[8],
						((short*) elem)[9] + barLen + (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16,
						surface,
						bank,
						5
					)) {
					d2_DrawSpriteFromSet(
						((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 -
						 (int) ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16) /
								2 +
							((short*) elem)[8],
						((short*) elem)[9] + barLen + (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16,
						surface,
						bank,
						0
					);
				}
				if (hoverA) {
					d2_DrawSpriteFromSet(
						((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 -
						 (int) ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16) /
								2 +
							((short*) elem)[8],
						((short*) elem)[9],
						surface,
						bank,
						6
					);
				}
				if (hoverB) {
					d2_DrawSpriteFromSet(
						((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 -
						 (int) ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16) /
								2 +
							((short*) elem)[8],
						((short*) elem)[9] + barLen + (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16,
						surface,
						bank,
						7
					);
				}
			}
			if ((flags & 0x48) == 0) {
				d2_DrawSpriteFromSet(
					((short*) elem)[8],
					(((double) ((int) ((short*) elem)[11] - (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16 +
								(int) ((short*) elem)[9]) -
					  (double) fillPx) -
					 (double) (((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 >> 1)),
					surface,
					bank,
					3
				);
			}
			if (flags & 4) {
				if (elem[0x19] != 0 && (flags & 8) == 0) {
					itoa(curVal, numBuf, 10);
					d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
					d2_SelectFont(d2_DefaultFontId + 1);
					d2_DrawDefaultFontText(
						((short*) elem)[8] - 0x18,
						((double) ((int) ((short*) elem)[11] + (int) ((short*) elem)[9]) - (double) fillPx),
						surface,
						numBuf,
						0
					);
					d2_AddDirtyRect(
						((short*) elem)[8] - 0x18,
						((double) ((int) ((short*) elem)[11] + (int) ((short*) elem)[9]) - (double) fillPx),
						d2_LastTextWidth,
						d2_LastTextHeight
					);
				}
				elem[0x19] = 0;
				return;
			}
		}
		elem[0x19] = 0;
		return;
	}
	rem = (double) fLen - (double) fillPx;
	if (rem > 0.0 && (flags & 8) == 0) {
		h = ((SHP_SHAPE_HEADER*) fuell_kachel)->f_a.u16;
		d2_BlitSurfaceToSurface(
			fillPx,
			h,
			((double) (float) rem + 1.0),
			h,
			elem[0x26],
			((double) ((int) ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16 + (int) ((short*) elem)[8]) + (double) fillPx),
			((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 - h) / 2 + (int) ((short*) elem)[9],
			surface
		);
	}
	if (!(flags & 0x400)) {
		if ((flags & 0x10) && markPx > 0.0f) {
			h = ((SHP_SHAPE_HEADER*) fuell_kachel)->f_a.u16;
			d2_BlitSurfaceToSurface(
				0,
				h * 2,
				markPx,
				h,
				elem[0x26],
				((SHP_SHAPE_HEADER*) ende_form)->f_6.u16 + ((short*) elem)[8],
				((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 - h) / 2 + ((short*) elem)[9],
				surface
			);
		}
		if (!(fillPx <= 0.0f)) {
			h = ((SHP_SHAPE_HEADER*) fuell_kachel)->f_a.u16;
			d2_BlitSurfaceToSurface(
				0,
				(flags & 8) ? h : 0,
				fillPx,
				h,
				elem[0x26],
				((SHP_SHAPE_HEADER*) ende_form)->f_6.u16 + ((short*) elem)[8],
				((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 - h) / 2 + ((short*) elem)[9],
				surface
			);
		}
	}
	else {
		ratio = (double) fillPx / (double) fLen + (double) fillPx / (double) fLen;
		d2_PackColorForPixelFormat(0xff, 0x80, 0);
		if (ratio < 1.0) {
			cg = (int) (220.0 * ratio);
			cr = (0xc4 - (int) (-24.0 * ratio));
			cb = 0;
		}
		else {
			ratio -= 1.0;
			cr = (0xdc - (int) (194.0 * ratio));
			cg = (0xdc - (int) (135.0 * ratio));
			cb = 0;
		}
		h = ((short*) elem)[11];
		if (h + ((short*) elem)[9] <= ((int*) surface)[0xc] && ((short*) elem)[9] >= ((int*) surface)[10]) {
			for (y = 0; y < h; y++) {
				for (x = 0; (double) fillPx > (double) x; x++) {
					packed = d2_PackColorForPixelFormat(cr, cg, cb);
					d2_WritePixel16(
						((short*) elem)[8] + x + ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16,
						((short*) elem)[9] + y +
							((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 -
							 (int) ((SHP_SHAPE_HEADER*) fuell_kachel)->f_a.u16) /
								2,
						packed,
						surface
					);
				}
			}
		}
		else {
			for (y = 0; y < h; y++) {
				for (x = 0; (double) fillPx > (double) x; x++) {
					packed = d2_PackColorForPixelFormat(cr, cg, cb);
					d2_SetPixel16(
						((short*) elem)[8] + x + ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16,
						((short*) elem)[9] + y +
							((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 -
							 (int) ((SHP_SHAPE_HEADER*) fuell_kachel)->f_a.u16) /
								2,
						packed,
						surface
					);
				}
			}
		}
		d2_SetClipRect(
			((short*) elem)[8],
			((int*) surface)[10],
			(int) ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16 + ((short*) elem)[8] + barLen,
			((int*) surface)[0xc]
		);
		tileW = ((SHP_SHAPE_HEADER*) fuell_kachel)->f_6.u16;
		for (k = 0; (double) k <= (double) (barLen / tileW) + 0.5; k++) {
			d2_DrawSpriteFromSet(
				tileW * k + ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16 + ((short*) elem)[8],
				((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 - (int) ((SHP_SHAPE_HEADER*) fuell_kachel)->f_a.u16) /
						2 +
					((short*) elem)[9],
				surface,
				bank,
				1
			);
			tileW = ((SHP_SHAPE_HEADER*) fuell_kachel)->f_6.u16;
		}
		d2_SetClipRect(((short*) elem)[15], ((short*) elem)[17], ((short*) elem)[16], ((short*) elem)[18]);
	}
	if (0 == (flags & 0x20)) {
		if (d2_CurrentElementId == elem[0]) {
			if (elem[0x10] == 0 || *(int*) (elem[0x10] + 0x198) == 0) {
				mx = g_f8a674;
			}
			else {
				mx = d2_SliderCaptureX;
			}
			x = ((short*) elem)[8];
			if (mx >= x && mx < x + (int) ((SHP_SHAPE_HEADER*) marke_form)->f_6.u16) {
				hoverA = 1;
			}
			else if (
				mx >= x + (int) ((short*) elem)[10] - (int) ((SHP_SHAPE_HEADER*) marke_form)->f_6.u16 &&
				mx < x + (int) ((short*) elem)[10]
			) {
				hoverB = 1;
			}
		}
		((unsigned char*) elem)[0x2e0] = hoverA;
		((unsigned char*) elem)[0x2e1] = hoverB;
		d2_DrawSpriteFromSet(
			((short*) elem)[8],
			((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 - (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16) / 2 +
				((short*) elem)[9],
			surface,
			bank,
			0
		);
		if (hoverA) {
			d2_DrawShapeFrameHighlighted(
				((short*) elem)[8],
				((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 - (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16) /
						2 +
					((short*) elem)[9],
				surface,
				bank,
				6
			);
		}
		if (!d2_DrawSpriteFromSet(
				((short*) elem)[8] + barLen + ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16,
				((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 - (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16) /
						2 +
					((short*) elem)[9],
				surface,
				bank,
				5
			)) {
			d2_DrawSpriteFromSet(
				((short*) elem)[8] + barLen + ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16,
				((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 - (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16) /
						2 +
					((short*) elem)[9],
				surface,
				bank,
				0
			);
		}
		if (hoverB) {
			d2_DrawShapeFrameHighlighted(
				((short*) elem)[10] - ((SHP_SHAPE_HEADER*) marke_form)->f_6.u16 + ((short*) elem)[8],
				((int) ((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 - (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16) /
						2 +
					((short*) elem)[9],
				surface,
				bank,
				7
			);
		}
	}
	if ((flags & 0x48) == 0) {
		d2_DrawSpriteFromSet(
			(((double) ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16 + (double) ((short*) elem)[8] + (double) fillPx) -
			 (double) (((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 >> 1) + 0.5),
			((short*) elem)[9],
			surface,
			bank,
			3
		);
		if (((char*) elem)[0xdc] != 0) {
			d2_DrawWrappedText(slotIndex, curVal, buf);
			d2_SelectFont(((short*) elem)[0x3a] ? ((short*) elem)[0x3a] : (d2_DefaultFontId + 1));
			px =
				(((double) ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16 + (double) ((short*) elem)[8] + (double) fillPx) -
				 (double) (((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 >> 1));
			py = ((short*) elem)[9] + 1 + ((((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 >> 1) - d2_FontHeight / 2);
			d2_DrawWordWrappedText(
				px,
				py,
				((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16,
				((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16,
				surface,
				buf,
				8
			);
		}
		else {
			d2_SelectFont(((short*) elem)[0x3a] ? ((short*) elem)[0x3a] : (d2_DefaultFontId + 1));
			px =
				(((double) ((SHP_SHAPE_HEADER*) ende_form)->f_6.u16 + (double) ((short*) elem)[8] + (double) fillPx) -
				 (double) (((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16 >> 1));
			py = ((((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16 >> 1) - d2_FontHeight / 2) + 2 + ((short*) elem)[9];
			if (flags & 0x1000) {
				val = elem[0xb9] * curVal;
				fmt = str_fmt_i_pct;
			}
			else if (flags & 0x800) {
				fmt = str_fmt_i_pct;
				val = (((double) curVal * 100.0) / (double) maxVal + 0.5);
			}
			else {
				val = elem[0xb9] * curVal;
				fmt = str_fmt_i;
			}
			sprintf(buf, fmt, val);
			d2_DrawWordWrappedText(
				px,
				py,
				((SHP_SHAPE_HEADER*) rahmen_form)->f_6.u16,
				((SHP_SHAPE_HEADER*) rahmen_form)->f_a.u16,
				surface,
				buf,
				8
			);
		}
		d2_AddDirtyRect(px, py, d2_LastTextWidth, d2_LastTextHeight);
	}
	if (flags & 4) {
		if (((short*) elem)[0x3a] != 0) {
			fnt = ((short*) elem)[0x3a];
		}
		else if (elem[0xc] != 0) {
			fnt = *(short*) (elem[0xc] + 0x27c);
		}
		else {
			fnt = d2_DefaultFontId + 1;
		}
		d2_SelectFont(fnt);
		if (elem[0x19] != 0) {
			itoa(elem[0xb9] * curVal, numBuf, 10);
			d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
			d2_DrawDefaultFontText(
				((double) ((short*) elem)[8] + (double) fillPx),
				((short*) elem)[9] - 0x10,
				surface,
				numBuf,
				0
			);
			d2_AddDirtyRect(
				((double) ((short*) elem)[8] + (double) fillPx),
				((short*) elem)[9] - 0x10,
				d2_LastTextWidth,
				d2_LastTextHeight
			);
		}
		sprintf(numBuf, str_fmt_i, minVal);
		n = (d2_FontHeight - (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16) / 2 - 1;
		d2_DrawDefaultFontText(
			((short*) elem)[8] - d2_MeasureTextWidth(numBuf, g_5fe718) - 4,
			((short*) elem)[9] - n,
			surface,
			numBuf,
			0
		);
		d2_AddDirtyRect(((short*) elem)[8] - 0x16, ((short*) elem)[9] + n, d2_LastTextWidth, d2_LastTextHeight);
		sprintf(numBuf, str_fmt_i, maxVal);
		d2_DrawDefaultFontText(
			((short*) elem)[8] + 4 + ((short*) elem)[10],
			((short*) elem)[9] - n,
			surface,
			numBuf,
			0
		);
		d2_AddDirtyRect(
			((short*) elem)[8] + 4 + ((short*) elem)[10],
			((short*) elem)[9] - n,
			d2_LastTextWidth,
			d2_LastTextHeight
		);
	}
	if (((char*) elem)[0x9c] != 0) {
		fnt = ((short*) elem)[0x3a] ? ((short*) elem)[0x3a] : (d2_DefaultFontId + 1);
		d2_SelectFont(fnt);
		px = ((short*) elem)[8];
		w = ((short*) elem)[10];
		py = ((short*) elem)[9] - 0xd;
		if ((char) flags < 0) {
			w = d2_MeasureTextWidth((char*) &elem[0x27], d2_DefaultFontId);
			py = ((short*) elem)[9];
			px = ((short*) elem)[8] - w - 0x18;
			textFlag = 0x10;
		}
		else {
			textFlag = 8;
		}
		d2_DrawWordWrappedText(px, py, w, 0x20, surface, (char*) &elem[0x27], textFlag);
		d2_AddDirtyRect(px, py, d2_LastTextWidth, d2_LastTextHeight);
	}
	elem[0x19] = 0;
}
#else
extern float flt_0_0;         /* 0x006628a8 */
extern float flt_1_0;         /* 0x006628a0 */
extern float flt_100_0;       /* 0x00662cf8 */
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

/* Native frame image; member offsets are the native frame offsets. The
 * unions are native's own scratch reuse, not extra members. */
typedef struct {
	union {
		struct {
			char v00, v01, v02, v03;
		} b;
		int idx;
		float fl;
	} w0;
	int v04;
	union {
		int i;
		float f;
	} w8;
	union {
		float f;
		int i;
	} wc;
	int v10, v14;
	float v18;
	int v1c, v20, v24, v28, v2c, v30, v34, v38;
	char v3c[0x20];
	char buf[0x200];
} D2_GAUGE_DRAW_FRAME;

#define GLYPH_W(p) (*(unsigned short*) ((char*) (p) + 2))
#define GLYPH_H(p) (*(unsigned short*) ((char*) (p) + 6))
#define H3 ((char*) f.v1c)
#define H6 ((char*) f.v28)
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
#define d2_CurrentFont (*(int*) 0x627b80)
#define d2_DefaultFont d2_DefaultFontId
#define d2_MouseX (*(int*) 0xfb66e0)
#define str_67d43c str_fmt_i_pct
#define str_67d444 ((char*) "%i")
#endif
	D2_GAUGE_DRAW_FRAME f;
	int* e;
	int* b;
	char* fuell_kachel_tl;
	char* ende_form_tl;
	char* bank_handle;
	int n;
	int x;
	int y;
	float ratio;

	e = (int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[slotIndex]);
	bank_handle = (char*) *(int*) (&(*(D2_CONTROL_TL*) e).data);
	f.v34 = 0;
	f.v2c = 0;
	f.v14 = (int) bank_handle;
	fuell_kachel_tl = d2_GetBankEntry(bank_handle, 1);
	ende_form_tl = d2_GetBankEntry(bank_handle, 0);
	f.v1c = (int) d2_GetBankEntry(bank_handle, 3);
	f.v28 = (int) d2_GetBankEntry(bank_handle, 6);
	f.v30 = (*(D2_CONTROL_TL*) e).payload.fields.value_08c;
	f.v10 = (*(D2_CONTROL_TL*) e).payload.fields.value_094;
	f.v24 = (*(D2_CONTROL_TL*) e).payload.fields.value_09c;
	f.v38 = (*(D2_CONTROL_TL*) e).payload.fields.value_090;
	f.v20 = (*(D2_CONTROL_TL*) e).payload.fields.value_098;
	f.w8.i = f.v10 - f.v38;
	if (!f.w8.i) {
		f.wc.f = f.v38;
		f.v18 = f.wc.f;
	}
	else {
		ratio = (float) f.v24 / (float) f.w8.i;
		f.w8.i = f.v30 - f.v38;
		f.v18 = (float) f.w8.i * ratio;
		f.w8.i = (*(D2_CONTROL_TL*) e).payload.fields.value_0a0 - f.v38;
		f.wc.f = (float) f.w8.i * ratio;
	}
	if (f.v18 > flt_0_0 && f.v18 < flt_1_0) {
		f.v18 = 1.0f;
	}
	if (f.wc.f > flt_0_0 && f.wc.f < flt_1_0) {
		f.wc.f = 1.0f;
	}

	if (f.v20 & 2) {
		b = (int*) surface;

		/* 0x467a69: bar frame */
		d2_SetClipRect(
			(*(D2_CONTROL_TL*) e).x,
			b[0xc],
			(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + f.v24,
			b[0xe]
		);

		/* 0x467a90: fill run of the value bar */
		f.w8.f = f.v24;
		if (f.w8.f - f.v18 > 0.0f && !(f.v20 & 8)) {
			f.w0.idx = GLYPH_W(fuell_kachel_tl);
			n = (f.w8.f / (float) f.w0.idx + flt_1_0);
			d2_SharedTempX = n;
			if (f.v38 == f.v10) {
				d2_SharedTempX = 1;
			}
			if ((*(D2_CONTROL_TL*) e).disabled) {
				for (f.w0.idx = 0; f.w0.idx < d2_SharedTempX; f.w0.idx++) {
					x = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + GLYPH_W(fuell_kachel_tl) * f.w0.idx;
					y = (*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(fuell_kachel_tl)) / 2;
					d2_DrawDimmedSpriteFrame(x, y, (int) b, (char*) f.v14, 1);
				}
			}
			else {
				for (f.w0.idx = 0; f.w0.idx < d2_SharedTempX; f.w0.idx++) {
					x = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + GLYPH_W(fuell_kachel_tl) * f.w0.idx;
					y = (*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(fuell_kachel_tl)) / 2;
					d2_DrawSpriteFromSet(x, y, surface, (char*) f.v14, 1);
				}
			}
		}

		/* 0x467bc2: bar end marks, or the label colour gradient */
		if (!(f.v20 & 0x400)) {
			/* 0x467bcf: the end mark of the fill run */
			if (f.v20 & 0x10) {
				if (f.wc.f > 0.0f) {
					f.w8.i = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl);
					d2_SetClipRect((*(D2_CONTROL_TL*) e).x, b[0xc], ((float) f.w8.i + f.wc.f), b[0xe]);
					f.w8.i = GLYPH_W(fuell_kachel_tl);
					n = (f.wc.f / (float) f.w8.i + flt_1_0);
					d2_SharedTempX = n;
					for (f.w0.idx = 0; f.w0.idx < d2_SharedTempX; f.w0.idx++) {
						x = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + GLYPH_W(fuell_kachel_tl) * f.w0.idx;
						y = (*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(fuell_kachel_tl)) / 2;
						d2_DrawSpriteFromSet(x, y, (int) b, (char*) f.v14, 4);
					}

					/* Bar frame of the fill run. */
					d2_SetClipRect(
						(*(D2_CONTROL_TL*) e).x,
						b[0xc],
						(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + f.v24,
						b[0xe]
					);
				}
			}

			if (f.v18 > 0.0f) {
				/* 0x467cce: filled part, no tick offset */
				if (!(f.v20 & 8)) {
					f.wc.i = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl);
					d2_SetClipRect(f.wc.i, b[0xc], ((float) f.wc.i + f.v18), b[0xe]);
					f.w8.i = GLYPH_W(fuell_kachel_tl);
					n = (f.v18 / (float) f.w8.i + flt_1_0);
					d2_SharedTempX = n;
					if ((*(D2_CONTROL_TL*) e).disabled) {
						for (f.w0.idx = 0; f.w0.idx < d2_SharedTempX; f.w0.idx++) {
							x = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + GLYPH_W(fuell_kachel_tl) * f.w0.idx;
							y = (*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(fuell_kachel_tl)) / 2;
							d2_DrawDimmedSpriteFrame(x, y, (int) b, (char*) f.v14, 2);
						}
					}
					else {
						for (f.w0.idx = 0; f.w0.idx < d2_SharedTempX; f.w0.idx++) {
							x = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + GLYPH_W(fuell_kachel_tl) * f.w0.idx;
							y = (*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(fuell_kachel_tl)) / 2;
							d2_DrawSpriteFromSet(x, y, (int) b, (char*) f.v14, 2);
						}
					}
					d2_SetClipRect(
						(*(D2_CONTROL_TL*) e).x,
						b[0xc],
						(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + f.v24,
						b[0xe]
					);
				}
				/* 0x467e39: filled part with the tick offset */
				else {
					f.wc.i = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl);
					d2_SetClipRect(f.wc.i, b[0xc], ((float) f.wc.i + f.v18), b[0xe]);
					f.w8.i = GLYPH_W(fuell_kachel_tl);
					n = (f.v18 / (float) f.w8.i + flt_1_0);
					d2_SharedTempX = n;
					if ((*(D2_CONTROL_TL*) e).disabled) {
						for (f.w0.idx = 0; f.w0.idx < d2_SharedTempX; f.w0.idx++) {
							x = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + GLYPH_W(fuell_kachel_tl) * f.w0.idx;
							y = (*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(fuell_kachel_tl)) / 2;
							d2_DrawDimmedSpriteFrame(x, y, (int) b, (char*) f.v14, 1);
						}
					}
					else {
						for (f.w0.idx = 0; f.w0.idx < d2_SharedTempX; f.w0.idx++) {
							x = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + GLYPH_W(fuell_kachel_tl) * f.w0.idx;
							y = (*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(fuell_kachel_tl)) / 2;
							d2_DrawSpriteFromSet(x, y, (int) b, (char*) f.v14, 1);
						}
					}
				}
			}

			/* 0x467f5c: closing rect of the bar frame */
			d2_SetClipRect(
				(*(D2_CONTROL_TL*) e).x,
				b[0xc],
				(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) * 2 + f.v24,
				b[0xe]
			);
		}
		else {
			/* 0x467f7d: label colour gradient */
			d2_PackColorForPixelFormat(0xff, 0x80, 0);
			ratio = f.v18 / f.w8.f * 2.0f;
			if (ratio < 1.0) {
				f.w0.b.v00 = 0xc4 - (int) (-24.0f * ratio);
				f.w0.b.v01 = (int) (220.0f * ratio);
				f.w0.b.v02 = (int) (flt_0_0 * ratio);
			}
			else {
				f.w0.b.v00 = 0xdc - (int) ((ratio - 1.0) * 194.0);
				f.w0.b.v01 = 0xdc - (int) ((ratio - 1.0) * 135.0);
				f.w0.b.v02 = (int) ((ratio - 1.0) * 0.0);
			}
			d2_SetActiveTextColor(f.w0.b.v00, f.w0.b.v01, f.w0.b.v02);

			/* 0x46802e: label bitmap clipped into the bar rect */
			n = d2_QueueTexturedQuad(
				(*(D2_CONTROL_TL*) e).x,
				(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(fuell_kachel_tl)) / 2,
				(*(D2_CONTROL_TL*) e).width,
				(*(D2_CONTROL_TL*) e).height,
				(int) d2_WhiteSurface->surface,
				0
			);
			if (n) {
				d2_SetQuadVertexColor((int*) n, 1, 1, 1);
			}
			f.wc.i = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl);
			d2_SetClipRect(f.wc.i, ((int*) surface)[0xc], ((float) f.wc.i + f.v18), ((int*) surface)[0xe]);

			/* 0x4680b3: clamped label bitmap */
			n = d2_QueueTexturedQuad(
				(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl),
				(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(fuell_kachel_tl)) / 2,
				f.v18,
				(*(D2_CONTROL_TL*) e).height,
				(int) d2_WhiteSurface->surface,
				0
			);
			if (n) {
				d2_SetQuadVertexColor((int*) n, f.w0.b.v00, f.w0.b.v01, f.w0.b.v02);
			}

			/* 0x468119: bar rect and tick marks */
			d2_SetClipRect(
				(*(D2_CONTROL_TL*) e).x,
				((int*) surface)[0xc],
				(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + f.v24,
				((int*) surface)[0xe]
			);
			if (!(f.v20 & 8)) {
				f.wc.i = GLYPH_W(fuell_kachel_tl);
				f.w8.i = (f.w8.f / (float) f.wc.i + flt_1_0);
				for (f.w0.idx = 0; f.w0.idx < f.w8.i; f.w0.idx++) {
					x = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + GLYPH_W(fuell_kachel_tl) * f.w0.idx;
					y = (*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(fuell_kachel_tl)) / 2;
					d2_DrawSpriteFromSet(x, y, surface, (char*) f.v14, 1);
				}
			}

			/* 0x4681cc: gauge body rect */
			d2_SetClipRect(
				(*(D2_CONTROL_TL*) e).clip_left,
				(*(D2_CONTROL_TL*) e).clip_top,
				(*(D2_CONTROL_TL*) e).clip_right,
				(*(D2_CONTROL_TL*) e).clip_bottom
			);
		}
		if (f.v20 & 0x20) {
			goto body;
		}

		/* 0x4681f0: icon hit test */
		if (d2_CurrentElementId == (*(D2_CONTROL_TL*) e).value_000 && !(f.v20 & 0x40)) {
			if ((*(D2_CONTROL_TL*) e).value_050 && FLD((*(D2_CONTROL_TL*) e).value_050, 0x198)) {
				n = d2_SliderCaptureX;
			}
			else {
				n = d2_MouseX;
			}
			if (f.v28) {
				if (n >= (*(D2_CONTROL_TL*) e).x && (*(D2_CONTROL_TL*) e).x + GLYPH_W(H6) > n) {
					f.v34 = 1;
				}
				else if (
					n >= (*(D2_CONTROL_TL*) e).x + (*(D2_CONTROL_TL*) e).width - GLYPH_W(H6) &&
					n < (*(D2_CONTROL_TL*) e).x + (*(D2_CONTROL_TL*) e).width
				) {
					f.v2c = 1;
				}
			}
			else {
				if (n >= (*(D2_CONTROL_TL*) e).x && n < (*(D2_CONTROL_TL*) e).x + GLYPH_W(H3)) {
					f.v34 = 1;
				}
				else if (
					n >= (*(D2_CONTROL_TL*) e).x + (*(D2_CONTROL_TL*) e).width - GLYPH_W(H3) &&
					n < (*(D2_CONTROL_TL*) e).x + (*(D2_CONTROL_TL*) e).width
				) {
					f.v2c = 1;
				}
			}
		}
		*((char*) e + 0x2ec) = f.v34;
		*((char*) e + 0x2ed) = f.v2c;
		if ((*(D2_CONTROL_TL*) e).value_060) {
			d2_DrawDimmedSpriteFrame(
				(*(D2_CONTROL_TL*) e).x,
				(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(ende_form_tl)) / 2,
				surface,
				(char*) f.v14,
				0
			);
			if (d2_DrawDimmedSpriteFrame(
					(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + f.v24,
					(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(ende_form_tl)) / 2,
					surface,
					(char*) f.v14,
					5
				)) {
				goto ticks;
			}
			d2_DrawDimmedSpriteFrame(
				(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + f.v24,
				(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(ende_form_tl)) / 2,
				surface,
				(char*) f.v14,
				0
			);
		}
		else {
			d2_DrawSpriteFromSet(
				(*(D2_CONTROL_TL*) e).x,
				(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(ende_form_tl)) / 2,
				surface,
				(char*) f.v14,
				0
			);
			if (d2_DrawSpriteFromSet(
					(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + f.v24,
					(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(ende_form_tl)) / 2,
					surface,
					(char*) f.v14,
					5
				)) {
				goto ticks;
			}
			d2_DrawSpriteFromSet(
				(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) + f.v24,
				(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(ende_form_tl)) / 2,
				surface,
				(char*) f.v14,
				0
			);
		}

	ticks:
		/* 0x46843c: end marks */
		if (f.v34) {
			if (f.v28) {
				d2_DrawHighlightSprite(
					(*(D2_CONTROL_TL*) e).x,
					(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(ende_form_tl)) / 2,
					surface,
					(char*) f.v14,
					6
				);
			}
			if (!f.v28) {
				d2_DrawHighlightSprite(
					(*(D2_CONTROL_TL*) e).x,
					(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(ende_form_tl)) / 2,
					surface,
					(char*) f.v14,
					3
				);
			}
		}
		else if (f.v2c) {
			d2_SetClipRect(
				(*(D2_CONTROL_TL*) e).clip_left,
				(*(D2_CONTROL_TL*) e).clip_top,
				(*(D2_CONTROL_TL*) e).clip_right,
				(*(D2_CONTROL_TL*) e).clip_bottom
			);
			if (f.v28) {
				d2_DrawHighlightSprite(
					(*(D2_CONTROL_TL*) e).x + (*(D2_CONTROL_TL*) e).width - GLYPH_W(H6),
					(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H6) - GLYPH_H(ende_form_tl)) / 2,
					surface,
					(char*) f.v14,
					7
				);
			}
			if (!f.v28) {
				d2_DrawHighlightSprite(
					(*(D2_CONTROL_TL*) e).x + (*(D2_CONTROL_TL*) e).width - GLYPH_W(H3),
					(*(D2_CONTROL_TL*) e).y + (GLYPH_H(H3) - GLYPH_H(ende_form_tl)) / 2,
					surface,
					(char*) f.v14,
					3
				);
			}
		}

	body:
		/* 0x468554: label text */
		if (!(f.v20 & 0x48)) {
			f.v28 = f.v18;
			d2_DrawSpriteFromSet(
				(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) - GLYPH_W(H3) / 2 + f.v28,
				(*(D2_CONTROL_TL*) e).y,
				(int) b,
				(char*) f.v14,
				3
			);
			if (*((char*) e + 0xe8)) {
				d2_GetValueGaugeStepLabel(slotIndex, f.v30, f.buf);
				d2_SelectFont((*(D2_CONTROL_TL*) e).font ? (*(D2_CONTROL_TL*) e).font : d2_DefaultFont + 1);
				f.v2c = GLYPH_W(H3);
				d2_DrawWordWrappedText(
					(*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) - f.v2c / 2 + f.v28,
					(*(D2_CONTROL_TL*) e).y + GLYPH_H(H3) / 2 - d2_FontHeight / 2 + 1,
					GLYPH_W(H3),
					GLYPH_H(H3),
					(int) b,
					(int) f.buf,
					8
				);
			}
			else {
				d2_SelectFont((*(D2_CONTROL_TL*) e).font ? (*(D2_CONTROL_TL*) e).font : d2_DefaultFont + 1);
				f.v2c = (*(D2_CONTROL_TL*) e).x + GLYPH_W(ende_form_tl) - GLYPH_W(H3) / 2 + f.v28;
				f.v28 = (*(D2_CONTROL_TL*) e).y + GLYPH_H(H3) / 2 - d2_FontHeight / 2 + 2;
				if (f.v20 & 0x1000) {
					sprintf(f.buf, str_67d43c, f.v30);
				}
				else if (f.v20 & 0x800) {
					sprintf(f.buf, str_67d43c, (int) ((float) f.v30 * flt_100_0 / (float) f.v10 + 0.5));
				}
				else {
					sprintf(f.buf, str_67d444, f.v30);
				}
				d2_DrawWordWrappedText(f.v2c, f.v28, GLYPH_W(H3), GLYPH_H(H3), (int) b, (int) f.buf, 8);
			}
		}

		/* 0x468700: icon block */
		if (f.v20 & 0x04) {
			d2_SetClipRect(0, 0, b[1], b[2]);
			d2_SelectFont(
				(*(D2_CONTROL_TL*) e).font
					? (*(D2_CONTROL_TL*) e).font
					: (*(int*) (&(*(D2_CONTROL_TL*) e).parent) ? FLD(*(int*) (&(*(D2_CONTROL_TL*) e).parent), 0x28c)
															   : d2_DefaultFont + 1)
			);
			if ((*(D2_CONTROL_TL*) e).value_074) {
				itoa(f.v30, f.v3c, 10);
				d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
				d2_DrawDefaultFontText(
					(*(D2_CONTROL_TL*) e).x + (int) f.v18,
					(*(D2_CONTROL_TL*) e).y - 0x10,
					(int) b,
					f.v3c,
					0
				);
			}
			sprintf(f.v3c, str_67d444, f.v38);
			n = (d2_FontHeight - GLYPH_H(ende_form_tl)) / 2 - 1;
			d2_DrawDefaultFontText(
				(*(D2_CONTROL_TL*) e).x - d2_MeasureTextWidth(f.v3c, d2_CurrentFont) - 4,
				(*(D2_CONTROL_TL*) e).y - n,
				(int) b,
				f.v3c,
				0
			);
			sprintf(f.v3c, str_67d444, f.v10);
			d2_DrawDefaultFontText(
				(*(D2_CONTROL_TL*) e).x + (*(D2_CONTROL_TL*) e).width + 4,
				(*(D2_CONTROL_TL*) e).y - n,
				(int) b,
				f.v3c,
				0
			);
		}

		/* 0x46882f: trailing text of the element */
		if (*((char*) e + 0xa8)) {
			d2_SetClipRect(0, 0, FLD(b, 4), FLD(b, 8));
			/* Four pending pushes make 0x46884f the v10 scratch, not flags. */
			d2_SelectFont((*(D2_CONTROL_TL*) e).font ? (*(D2_CONTROL_TL*) e).font : d2_DefaultFont + 1);
			x = (*(D2_CONTROL_TL*) e).x;
			y = (*(D2_CONTROL_TL*) e).y - 0xd;
			n = 8;
			if (f.v20 & 0x80) {
				x = (*(D2_CONTROL_TL*) e).x - d2_MeasureTextWidth((char*) e + 0xa8, d2_DefaultFont) - 0x18;
				y = (*(D2_CONTROL_TL*) e).y;
				n = 0x10;
			}
			d2_DrawWordWrappedText(x, y, (*(D2_CONTROL_TL*) e).width, 0x20, (int) b, (int) ((char*) e + 0xa8), n);
		}

		(*(D2_CONTROL_TL*) e).value_074 = 0;
		return;
	}

	if (!(f.v20 & 1)) {
		(*(D2_CONTROL_TL*) e).value_074 = 0;
		return;
	}

	/* 0x4688d7: gauge ends */
	f.w8.f = f.v24;
	if (f.w8.f - f.v18 > 0.0f && !(f.v20 & 8)) {
		f.v10 = GLYPH_H(fuell_kachel_tl);
		d2_SharedTempY = (f.w8.f / (float) f.v10 + flt_1_0);
		for (f.w0.idx = 0; f.w0.idx < d2_SharedTempY; f.w0.idx++) {
			y = (*(D2_CONTROL_TL*) e).y + GLYPH_H(ende_form_tl) + GLYPH_H(fuell_kachel_tl) * (f.w0.idx - 1);
			x = (*(D2_CONTROL_TL*) e).x + (GLYPH_W(H3) - GLYPH_W(fuell_kachel_tl)) / 2;
			d2_DrawSpriteFromSet(x, y, surface, (char*) f.v14, 1);
		}
	}
	/* 0x468997: end cap */
	if ((f.v20 & 0x10) && f.wc.f > 0.0f) {
		d2_SetClipRect(
			(*(D2_CONTROL_TL*) e).x,
			(*(D2_CONTROL_TL*) e).y + GLYPH_H(ende_form_tl),
			(*(D2_CONTROL_TL*) e).x + (*(D2_CONTROL_TL*) e).width,
			(*(D2_CONTROL_TL*) e).y + (*(D2_CONTROL_TL*) e).height - GLYPH_H(ende_form_tl)
		);
		f.v10 = GLYPH_H(fuell_kachel_tl);
		d2_SharedTempY = (f.wc.f / (float) f.v10 + flt_1_0);
		for (f.w0.idx = 0; f.w0.idx < d2_SharedTempY; f.w0.idx++) {
			f.v10 = GLYPH_H(ende_form_tl);
			f.w8.i = (*(D2_CONTROL_TL*) e).y + GLYPH_H(fuell_kachel_tl) * f.w0.idx;
			y = ((float) (*(D2_CONTROL_TL*) e).height - f.wc.f - (float) f.v10 + (float) f.w8.i);
			x = (*(D2_CONTROL_TL*) e).x + (GLYPH_W(H3) - GLYPH_W(fuell_kachel_tl)) / 2;
			d2_DrawSpriteFromSet(x, y, surface, (char*) f.v14, 4);
		}
	}
	/* 0x468a74 */
	if (f.v18 > 0.0f) {
		f.v10 = (*(D2_CONTROL_TL*) e).y + (*(D2_CONTROL_TL*) e).height - GLYPH_H(ende_form_tl);
		d2_SetClipRect(
			(*(D2_CONTROL_TL*) e).x,
			((float) f.v10 - f.v18),
			(*(D2_CONTROL_TL*) e).x + (*(D2_CONTROL_TL*) e).width,
			f.v10
		);
		f.v10 = GLYPH_H(fuell_kachel_tl);
		d2_SharedTempY = (f.v18 / (float) f.v10 + flt_1_0);
		for (f.w0.idx = 0; f.w0.idx < d2_SharedTempY; f.w0.idx++) {
			f.v10 = GLYPH_H(ende_form_tl);
			f.w8.i = (*(D2_CONTROL_TL*) e).y + GLYPH_H(fuell_kachel_tl) * f.w0.idx;
			y = ((float) (*(D2_CONTROL_TL*) e).height - f.v18 - (float) f.v10 + (float) f.w8.i);
			x = (*(D2_CONTROL_TL*) e).x + (GLYPH_W(H3) - GLYPH_W(fuell_kachel_tl)) / 2;
			d2_DrawSpriteFromSet(x, y, surface, (char*) f.v14, 1);
		}
		(*(D2_CONTROL_TL*) e).value_074 = 0;
		return;
	}

	(*(D2_CONTROL_TL*) e).value_074 = 0;
#if defined(REBREW_GOLDDETL)
#undef d2_Controls
#undef d2_CurrentElementId
#undef d2_CurrentFont
#undef d2_DefaultFont
#undef d2_MouseX
#undef str_67d43c
#undef str_67d444
#endif
}
#endif
