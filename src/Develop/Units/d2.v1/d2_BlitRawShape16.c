#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
void d2_BlitRawShape16(int x, int y, void* surface, void* shape)
{
	int clipLeft;
	int clipTop;
	int clipRight;
	int clipBottom;
	unsigned short srcWidth;
	unsigned short drawHeight;
	int skipLeft;
	int skipRight;
	int skipTop;
	int clipped;
	int pitch;
	char mode;
	unsigned short* dst;
	unsigned short* src;
	unsigned short* lightTable;
	unsigned short halfMask;
	int col;
	int row;
	int end;
	int step;
	int total;
	int tmp;

	clipLeft = d2_ClipLeft;
	clipTop = *(int*) 0x6f045c;
	clipRight = *(int*) 0x5fed5c;
	clipBottom = *(int*) 0x5fed60;
	srcWidth = ((unsigned short*) shape)[3];
	drawHeight = ((unsigned short*) shape)[5];
	skipLeft = 0;
	skipRight = 0;
	skipTop = 0;
	clipped = 0;
	if (x >= clipLeft) {
		if (x > clipRight) {
			goto done;
		}
		end = x + (int) srcWidth;
		if (end < clipLeft) {
			goto done;
		}
		if (end > clipRight) {
			skipRight = end - clipRight;
			clipped = 1;
		}
	}
	else {
		skipLeft = clipLeft - x;
		x = clipLeft;
		clipped = 1;
	}
	if (y >= clipTop) {
		if (y > clipBottom) {
			goto done;
		}
		end = y + (int) drawHeight;
		if (end < clipTop) {
			goto done;
		}
		if (end > clipBottom) {
			drawHeight = (unsigned short) (clipBottom - y);
			clipped = 1;
		}
	}
	else {
		skipTop = clipTop - y;
		drawHeight = (unsigned short) (drawHeight - skipTop);
		y = clipTop;
		clipped = 1;
	}
	pitch = ((int*) surface)[4];
	dst = (unsigned short*) (((int*) surface)[7] + (pitch * y + x) * 2);
	mode = ((char*) shape)[0xd];
	src = &((unsigned short*) shape)[0x19];
	lightTable = *(unsigned short**) 0x6f0460;
	halfMask = shp_HalfPixelMask16;
	if (clipped != 0) {
		src += srcWidth * (unsigned int) skipTop;
		if (mode == 0) {
			step = skipLeft * 2;
			total = skipRight * 2;
			for (row = drawHeight; row > 0; row--) {
				src = (unsigned short*) ((char*) src + step);
				for (col = drawHeight; col > 0; col--) {
					if (*src != 0) {
						*dst = *src;
					}
					dst++;
					src++;
				}
				src = (unsigned short*) ((char*) src + total);
				dst += pitch - (int) drawHeight;
			}
		}
		else if (mode == 2) {
			step = skipLeft * 2;
			total = skipRight * 2;
			for (row = drawHeight; row > 0; row--) {
				src = (unsigned short*) ((char*) src + step);
				for (col = drawHeight; col > 0; col--) {
					if (*src != 0) {
						tmp = (*dst >> 1) & halfMask;
						*dst = (unsigned short) tmp;
					}
					dst++;
					src++;
				}
				src = (unsigned short*) ((char*) src + total);
				dst += pitch - (int) drawHeight;
			}
		}
		else if (mode == 3) {
			step = skipLeft * 2;
			total = skipRight * 2;
			for (row = drawHeight; row > 0; row--) {
				src = (unsigned short*) ((char*) src + step);
				for (col = drawHeight; col > 0; col--) {
					if (*src != 0) {
						*dst = lightTable[*dst];
					}
					dst++;
					src++;
				}
				src = (unsigned short*) ((char*) src + total);
				dst += pitch - (int) drawHeight;
			}
		}
	}
	else {
		if (mode == 0) {
			for (row = drawHeight; row > 0; row--) {
				for (col = drawHeight; col > 0; col--) {
					if (*src != 0) {
						*dst = *src;
					}
					dst++;
					src++;
				}
				dst += pitch - (int) drawHeight;
			}
		}
		else if (mode == 2) {
			for (row = drawHeight; row > 0; row--) {
				for (col = drawHeight; col > 0; col--) {
					if (*src != 0) {
						tmp = (*dst >> 1) & halfMask;
						*dst = (unsigned short) tmp;
					}
					dst++;
					src++;
				}
				dst += pitch - (int) drawHeight;
			}
		}
		else if (mode == 3) {
			for (row = drawHeight; row > 0; row--) {
				for (col = drawHeight; col > 0; col--) {
					if (*src != 0) {
						*dst = lightTable[*dst];
					}
					dst++;
					src++;
				}
				dst += pitch - (int) drawHeight;
			}
		}
	}
done:
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = ((unsigned short*) shape)[5];
}
