#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern unsigned short* shp_ColorRemapTable16;
/* ADDRESS: GOLDDE 0x0047ba60 */
void d2_BlitRawShape16(int x, int y, void* surface, void* shape)
{
	int srcWidth;
	int drawHeight;
	int width;
	int skipLeft;
	int skipRight;
	int skipTop;
	int clipped;
	char mode;
	unsigned short* dst;
	unsigned short* src;
	int col;
	int end;
	int step;
	int total;

	srcWidth = ((unsigned short*) shape)[3];
	drawHeight = ((unsigned short*) shape)[5];
	skipTop = 0;
	skipLeft = 0;
	skipRight = 0;
	width = srcWidth;
	clipped = 0;
	if (x < d2_ClipLeft) {
		skipLeft = d2_ClipLeft - x;
		x = d2_ClipLeft;
		end = skipLeft;
		clipped = 1;
	}
	else {
		if (x > d2_ClipRight) {
			return;
		}
		end = width + x;
		if (end < d2_ClipLeft) {
			return;
		}
		else if (end > d2_ClipRight) {
			skipRight = width - d2_ClipRight + x;
			end = skipRight;
			clipped = 1;
		}
	}
	if (clipped) {
		width -= end;
	}
	if (y < d2_ClipTop) {
		skipTop = d2_ClipTop - y;
		y = d2_ClipTop;
		drawHeight -= skipTop;
		clipped = 1;
	}
	else {
		if (y > d2_ClipBottom) {
			return;
		}
		end = drawHeight + y;
		if ((d2_ClipTop) -1 >= end) {
			return;
		}
		if (end > *(int*) 0x5fed60) {
			drawHeight = *(int*) 0x5fed60 - y;
			clipped = 1;
		}
	}
	dst = (unsigned short*) (((int*) surface)[4] * y + x);
	mode = ((char*) shape)[0xd];
	dst = (unsigned short*) (((int*) surface)[7] + (int) dst * 2);
	src = (unsigned short*) ((char*) shape + 0x32);
	if (clipped == 0) {
		if (mode == 0) {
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
		else if (mode == 2) {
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
		else if (mode == 3) {
			for (; drawHeight > 0; drawHeight--) {
				for (col = width; col > 0; col--) {
					if (*src != 0) {
						*dst = (shp_ColorRemapTable16)[*dst];
					}
					dst++;
					src++;
				}
				dst += ((int*) surface)[4] - width;
			}
		}
	}
	else {
		if (mode == 0) {
			src = (unsigned short*) ((char*) src + srcWidth * skipTop * 2);
			if (drawHeight > 0) {
				step = skipLeft * 2;
				total = skipRight * 2;
				for (; drawHeight > 0; drawHeight--) {
					src = (unsigned short*) ((char*) src + step);
					for (col = width; col > 0; col--) {
						if (*src != 0) {
							*dst = *src;
						}
						dst++;
						src++;
					}
					src = (unsigned short*) ((char*) src + total);
					dst += ((int*) surface)[4] - width;
				}
			}
		}
		else if (mode == 2) {
			src = (unsigned short*) ((char*) src + srcWidth * skipTop * 2);
			if (drawHeight > 0) {
				step = skipLeft * 2;
				total = skipRight * 2;
				for (; drawHeight > 0; drawHeight--) {
					src = (unsigned short*) ((char*) src + step);
					for (col = width; col > 0; col--) {
						if (*src != 0) {
							*dst = (unsigned short) ((*dst >> 1) & shp_HalfPixelMask16);
						}
						dst++;
						src++;
					}
					src = (unsigned short*) ((char*) src + total);
					dst += ((int*) surface)[4] - width;
				}
			}
		}
		else if (mode == 3) {
			src = (unsigned short*) ((char*) src + srcWidth * skipTop * 2);
			if (drawHeight > 0) {
				step = skipLeft * 2;
				total = skipRight * 2;
				for (; drawHeight > 0; drawHeight--) {
					src = (unsigned short*) ((char*) src + step);
					for (col = width; col > 0; col--) {
						if (*src != 0) {
							*dst = (shp_ColorRemapTable16)[*dst];
						}
						dst++;
						src++;
					}
					dst += ((int*) surface)[4] - width;
					src = (unsigned short*) ((char*) src + total);
				}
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
