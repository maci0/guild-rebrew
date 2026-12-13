#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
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
	int row;
	int end;
	int step;
	int total;

	srcWidth = ((unsigned short*) shape)[3];
	drawHeight = ((unsigned short*) shape)[5];
	width = srcWidth;
	skipLeft = 0;
	skipRight = 0;
	skipTop = 0;
	clipped = 0;
	if (x < d2_ClipLeft) {
		skipLeft = d2_ClipLeft - x;
		x = d2_ClipLeft;
		width -= skipLeft;
		clipped = 1;
	}
	else {
		if (x > *(int*) 0x5fed5c) {
			return;
		}
		end = x + width;
		if (end < d2_ClipLeft) {
			return;
		}
		if (end > *(int*) 0x5fed5c) {
			skipRight = width - *(int*) 0x5fed5c + x;
			width -= skipRight;
			clipped = 1;
		}
	}
	if (y < *(int*) 0x6f045c) {
		skipTop = *(int*) 0x6f045c - y;
		drawHeight -= skipTop;
		y = *(int*) 0x6f045c;
		clipped = 1;
	}
	else {
		if (y > *(int*) 0x5fed60) {
			return;
		}
		end = drawHeight + y;
		if (end < *(int*) 0x6f045c) {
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
						*dst = (*(unsigned short**) 0x6f0460)[*dst];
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
							*dst = (*(unsigned short**) 0x6f0460)[*dst];
						}
						dst++;
						src++;
					}
					src = (unsigned short*) ((char*) src + total);
					dst += ((int*) surface)[4] - width;
				}
			}
		}
	}
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = ((unsigned short*) shape)[5];
}
