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
				fmt = "%i%%";
			}
			else if (flags & 0x800) {
				fmt = "%i%%";
				val = (((double) curVal * 100.0) / (double) maxVal + 0.5);
			}
			else {
				val = elem[0xb9] * curVal;
				fmt = "%i";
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
		sprintf(numBuf, "%i", minVal);
		n = (d2_FontHeight - (int) ((SHP_SHAPE_HEADER*) ende_form)->f_a.u16) / 2 - 1;
		d2_DrawDefaultFontText(
			((short*) elem)[8] - d2_MeasureTextWidth(numBuf, g_5fe718) - 4,
			((short*) elem)[9] - n,
			surface,
			numBuf,
			0
		);
		d2_AddDirtyRect(((short*) elem)[8] - 0x16, ((short*) elem)[9] + n, d2_LastTextWidth, d2_LastTextHeight);
		sprintf(numBuf, "%i", maxVal);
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
#define d2_CurrentFont (*(int*) 0x627b80)
#define d2_DefaultFont d2_DefaultFontId
#define d2_MouseX (*(int*) 0xfb66e0)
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

		if (!(flags & 0x400)) {
			/* 0x467bcf: the limit run */
			if ((flags & 0x10) && limit > 0.0f) {
				d2_SetClipRect(e->x, SURF[0xc], (int) (e->x + cap->w + limit), SURF[0xe]);
				d2_SharedTempX = (int) (limit / tile->w + 1.0f);
				for (i = 0; i < d2_SharedTempX; i++) {
					d2_DrawSpriteFromSet(
						e->x + cap->w + tile->w * i,
						e->y + (knob->h - tile->h) / 2,
						surface,
						bank,
						4
					);
				}
				d2_SetClipRect(e->x, SURF[0xc], e->x + cap->w + page, SURF[0xe]);
			}

			if (fill > 0.0f) {
				/* 0x467cee: filled part */
				if (!(flags & 8)) {
					d2_SetClipRect(
						e->x + cap->w,
						SURF[0xc],
						(int) (e->x + cap->w + fill),
						SURF[0xe]
					);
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
					d2_SetClipRect(
						e->x + cap->w,
						SURF[0xc],
						(int) (e->x + cap->w + fill),
						SURF[0xe]
					);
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
			d2_SetClipRect(
				e->x + cap->w,
				SURF[0xc],
				(int) (e->x + cap->w + fill),
				SURF[0xe]
			);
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
					d2_DrawSpriteFromSet(
						e->x + cap->w + tile->w * i,
						e->y + (knob->h - tile->h) / 2,
						surface,
						bank,
						1
					);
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
					d2_DrawHighlightSprite(
						e->x + e->width - knob->w,
						e->y + (knob->h - n) / 2,
						surface,
						bank,
						3
					);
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
			d2_SetClipRect(
				e->x,
				e->y + cap->h,
				e->x + e->width,
				e->y - cap->h + e->height
			);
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
			d2_SetClipRect(
				e->x,
				(int) (e->y + e->height - cap->h - fill),
				e->x + e->width,
				e->y + e->height - cap->h
			);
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
#undef d2_CurrentFont
#undef d2_DefaultFont
#undef d2_MouseX
#undef str_67d43c
#undef str_67d444
#endif
}
#endif
