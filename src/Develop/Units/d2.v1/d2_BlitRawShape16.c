#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern unsigned short* shp_ColorRemapTable16;
/* ADDRESS: GOLD 0x0047ba50 */
/* ADDRESS: GOLDDE 0x0047ba60 */
void d2_BlitRawShape16(int x, int y, void* surface, void* shape)
{
	int drawHeight;
	int width;
	int skipLeft;
	int skipRight;
	int skipTop;
	int clipped;
	unsigned short* dst;
	unsigned short* src;
	int col;

	clipped = 0;
	skipLeft = 0;
	skipRight = 0;
	skipTop = 0;
	width = ((unsigned short*) shape)[3];
	drawHeight = ((unsigned short*) shape)[5];
	if (x < d2_ClipLeft) {
		skipLeft = d2_ClipLeft - x;
		x = d2_ClipLeft;
		width -= skipLeft;
		clipped = 1;
	}
	else {
		if (x > d2_ClipRight || width + x < d2_ClipLeft) {
			return;
		}
		if (width + x > d2_ClipRight) {
			skipRight = width - d2_ClipRight + x;
			width -= skipRight;
			clipped = 1;
		}
	}
	if (y < d2_ClipTop) {
		skipTop = d2_ClipTop - y;
		y = d2_ClipTop;
		drawHeight -= skipTop;
		clipped = 1;
	}
	else {
		if (y > d2_ClipBottom || drawHeight + y < d2_ClipTop) {
			return;
		}
		if (drawHeight + y > d2_ClipBottom) {
			drawHeight = d2_ClipBottom - y;
			clipped = 1;
		}
	}
	dst = (unsigned short*) ((int*) surface)[7] + ((int*) surface)[4] * y + x;
	src = (unsigned short*) ((char*) shape + 0x32);
	if (clipped == 0) {
		if (((char*) shape)[0xd] == 0) {
			for (; drawHeight > 0; drawHeight--) {
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = *src;
					}
					dst++;
					src++;
				}
				dst += ((int*) surface)[4] - width;
			}
		}
		else if (((char*) shape)[0xd] == 2) {
			for (; drawHeight > 0; drawHeight--) {
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = (unsigned short) ((*dst >> 1) & shp_HalfPixelMask16);
					}
					dst++;
					src++;
				}
				dst += ((int*) surface)[4] - width;
			}
		}
		else if (((char*) shape)[0xd] == 3) {
			for (; drawHeight > 0; drawHeight--) {
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = shp_ColorRemapTable16[*dst];
					}
					dst++;
					src++;
				}
				dst += ((int*) surface)[4] - width;
			}
		}
	}
	else {
		if (((char*) shape)[0xd] == 0) {
			src += ((unsigned short*) shape)[3] * skipTop;
			for (; drawHeight > 0; drawHeight--) {
				src += skipLeft;
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = *src;
					}
					dst++;
					src++;
				}
				src += skipRight;
				dst += ((int*) surface)[4] - width;
			}
		}
		else if (((char*) shape)[0xd] == 2) {
			src += ((unsigned short*) shape)[3] * skipTop;
			for (; drawHeight > 0; drawHeight--) {
				src += skipLeft;
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = (unsigned short) ((*dst >> 1) & shp_HalfPixelMask16);
					}
					dst++;
					src++;
				}
				src += skipRight;
				dst += ((int*) surface)[4] - width;
			}
		}
		else if (((char*) shape)[0xd] == 3) {
			src += ((unsigned short*) shape)[3] * skipTop;
			for (; drawHeight > 0; drawHeight--) {
				src += skipLeft;
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = shp_ColorRemapTable16[*dst];
					}
					dst++;
					src++;
				}
				dst += ((int*) surface)[4] - width;
				src += skipRight;
			}
		}
	}
	{
		extern short d2_LastDrawnShapeWidth;
		extern short d2_LastDrawnShapeHeight;
		d2_LastDrawnShapeWidth = ((unsigned short*) shape)[3];
		d2_LastDrawnShapeHeight = ((unsigned short*) shape)[5];
	}
}
#else
extern short d2_LastDrawnShapeHeight;
extern short d2_LastDrawnShapeWidth;
/* ADDRESS: GOLDTL 0x00478fa0 */
void d2_BlitRawShape16(int x, int y, int surf, short* shape)
{
	d2_LastDrawnShapeWidth = shape[3];
	d2_LastDrawnShapeHeight = shape[5];
}
#endif
