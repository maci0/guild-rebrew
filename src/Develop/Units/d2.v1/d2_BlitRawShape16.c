extern int d2_ClipLeft;
extern int d2_ClipRight;
extern unsigned short shp_HalfPixelMask16;
void __cdecl d2_BlitRawShape16(int x, int y, void* surface, void* shape)
{
	int clipLeft;
	int clipTop;
	int clipRight;
	int clipBottom;
	unsigned int srcWidth;
	unsigned int drawWidth;
	int drawHeight;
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
	unsigned int col;
	int row;

	clipLeft = d2_ClipLeft;
	clipTop = *(int*) 0x6f045c;
	clipRight = d2_ClipRight;
	clipBottom = *(int*) 0x5fed60;
	srcWidth = ((unsigned short*) shape)[3];
	drawHeight = ((unsigned short*) shape)[5];
	clipped = 0;
	skipLeft = 0;
	skipRight = 0;
	if (x >= clipLeft) {
		if (x > clipRight) {
			return;
		}
		if ((int) (srcWidth + x) < clipLeft) {
			return;
		}
		drawWidth = srcWidth;
		if ((int) (srcWidth + x) > clipRight) {
			skipRight = (int) (srcWidth + x) - clipRight;
			clipped = 1;
			drawWidth = srcWidth - (unsigned int) skipRight;
		}
	} else {
		skipLeft = clipLeft - x;
		x = clipLeft;
		clipped = 1;
		drawWidth = srcWidth - (unsigned int) skipLeft;
	}
	if (y >= clipTop) {
		if (y > clipBottom) {
			return;
		}
		if (drawHeight + y < clipTop) {
			return;
		}
		skipTop = 0;
		if (drawHeight + y > clipBottom) {
			drawHeight = clipBottom - y;
			clipped = 1;
		}
	} else {
		skipTop = clipTop - y;
		drawHeight -= skipTop;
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
			for (row = drawHeight; row > 0; row--) {
				src += skipLeft;
				for (col = drawWidth; (int) col > 0; col--) {
					if (*src != 0) {
						*dst = *src;
					}
					dst++;
					src++;
				}
				src += skipRight;
				dst += pitch - (int) drawWidth;
			}
		} else if (mode == 2) {
			for (row = drawHeight; row > 0; row--) {
				src += skipLeft;
				for (col = drawWidth; (int) col > 0; col--) {
					if (*src != 0) {
						*dst = ((*dst >> 1) & halfMask);
					}
					dst++;
					src++;
				}
				src += skipRight;
				dst += pitch - (int) drawWidth;
			}
		} else if (mode == 3) {
			for (row = drawHeight; row > 0; row--) {
				src += skipLeft;
				for (col = drawWidth; (int) col > 0; col--) {
					if (*src != 0) {
						*dst = lightTable[*dst];
					}
					dst++;
					src++;
				}
				src += skipRight;
				dst += pitch - (int) drawWidth;
			}
		}
	} else {
		switch (mode) {
		case 0:
			for (row = drawHeight; row > 0; row--) {
				for (col = drawWidth; (int) col > 0; col--) {
					if (*src != 0) {
						*dst = *src;
					}
					dst++;
					src++;
				}
				dst += pitch - (int) drawWidth;
			}
			break;
		case 2:
			for (row = drawHeight; row > 0; row--) {
				for (col = drawWidth; (int) col > 0; col--) {
					if (*src != 0) {
						*dst = ((*dst >> 1) & halfMask);
					}
					dst++;
					src++;
				}
				dst += pitch - (int) drawWidth;
			}
			break;
		case 3:
			for (row = drawHeight; row > 0; row--) {
				for (col = drawWidth; (int) col > 0; col--) {
					if (*src != 0) {
						*dst = lightTable[*dst];
					}
					dst++;
					src++;
				}
				dst += pitch - (int) drawWidth;
			}
			break;
		}
	}
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = ((unsigned short*) shape)[5];
}
