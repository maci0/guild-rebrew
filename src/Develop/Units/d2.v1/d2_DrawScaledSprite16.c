#pragma optimize("y", off)

/* ADDRESS: GOLDTL 0x00478eb0 */
void d2_DrawScaledSprite16(int x, int y, char* surface, char* sprite, int xStep, int yStep, int transparent)
{
	char* src;
	char* srcBase;
	int byteStride;
	short* dest;
	int srcStep;
	char sprW;
	char sprH;
	unsigned int row;
	unsigned int col;
	short px;
	short* out;

	src = sprite + 0x32;
	sprW = sprite[6];
	dest = (short*) (*(int*) (surface + 0x1c) + (x + *(int*) (surface + 0x10) * y) * 2);
	srcStep = *(unsigned short*) (sprite + 6) * 2;
	srcBase = src;
	sprH = sprite[0xa];
	byteStride = *(int*) (surface + 0x10) * 2;
	if (transparent == 0) {
		row = 0;
		do {
			col = 0;
			out = dest;
			do {
				*out = *(short*) (src + ((col >> 8) & 0xff) * 2);
				col += xStep;
				out++;
			} while ((char) (col >> 8) < sprW);
			dest += byteStride;
			row += yStep;
			src = srcBase + ((row >> 8) & 0xff) * srcStep;
		} while ((char) (row >> 8) < sprH);
		return;
	}
	row = 0;
	do {
		col = 0;
		out = dest;
		do {
			px = *(short*) (src + ((col >> 8) & 0xff) * 2);
			if (px != 0) {
				*out = px;
			}
			col += xStep;
			out++;
		} while ((char) (col >> 8) < sprW);
		dest += byteStride;
		row += yStep;
		src = srcBase + ((row >> 8) & 0xff) * srcStep;
	} while ((char) (row >> 8) < sprH);
}
