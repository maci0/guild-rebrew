#pragma optimize("y", off)

/* ADDRESS: GOLDTL 0x00478eb0 */
void d2_DrawScaledSprite16(int x, int y, char* surface, char* sprite, int xStep, int yStep, int transparent)
{
	register int row;
	register int col;
	char* volatile src;
	char* volatile srcBase;
	volatile int byteStride;
	char* volatile dest;
	volatile unsigned int srcStep;
	char sprW;
	char sprH;
	register short px;
	register short* out;
	register char* p;

	src = sprite + 0x32;
	srcBase = src;
	sprW = sprite[6];
	sprH = sprite[0xa];
	dest = (char*) (*(int*) (surface + 0x1c) + (x + *(int*) (surface + 0x10) * y) * 2);
	srcStep = *(unsigned short*) (sprite + 6) * 2;
	byteStride = *(int*) (surface + 0x10) * 2;
	if (transparent == 0) {
		row = 0;
		do {
			col = 0;
			out = (short*) dest;
			do {
				p = src + ((((unsigned short) col >> 8)) << 1);
				*out = *(short*) p;
				col += xStep;
				out++;
			} while ((char) ((unsigned short) col >> 8) < sprW);
			dest += byteStride;
			row += yStep;
			src = srcBase + ((unsigned short) row >> 8) * srcStep;
		} while ((char) ((unsigned short) row >> 8) < sprH);
	}
	else {
		row = 0;
		do {
			col = 0;
			out = (short*) dest;
			do {
				p = src + ((((unsigned short) col >> 8)) << 1);
				px = *(short*) p;
				if (px != 0) {
					*out = px;
				}
				col += xStep;
				out++;
			} while ((char) ((unsigned short) col >> 8) < sprW);
			dest += byteStride;
			row += yStep;
			src = srcBase + ((unsigned short) row >> 8) * srcStep;
		} while ((char) ((unsigned short) row >> 8) < sprH);
	}
}
