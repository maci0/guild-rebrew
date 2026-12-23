/* Inferred from the four fixed-point floor blend channels. */
/* ADDRESS: GOLD 0x0043f080 */
/* ADDRESS: GOLDDE 0x0043f080 */
void d3_BuildFloorBlendWeights(unsigned char* output, unsigned int size)
{
	int step;
	step = 256U / size;
	if (size > 0) {
		int y;
		unsigned char* pixel;
		unsigned int row;
		y = 0;
		pixel = output;
		row = size;
		do {
			int bottom;
			int top;
			int right_bottom;
			int right_top;
			int top_step;
			int bottom_step;
			int neg_top_step;
			int neg_bottom_step;
			unsigned char* p;
			unsigned int column;
			bottom = y << 8;
			top = 65535 - bottom;
			right_bottom = 0;
			right_top = 0;
			top_step = (top >> 8) * step;
			neg_top_step = -top_step;
			bottom_step = (bottom >> 8) * step;
			neg_bottom_step = -bottom_step;
			p = pixel;
			column = size;
			do {
				p[0] = (top >> 8);
				p[1] = (right_top >> 8);
				p[2] = (bottom >> 8);
				p[3] = (right_bottom >> 8);
				top += neg_top_step;
				right_bottom = bottom_step + right_bottom;
				p += 4;
				right_top = top_step + right_top;
				bottom = (-bottom_step) + bottom;
			} while (--column != 0);
			y += step;
			pixel += size * 4;
		} while (--row != 0);
	}
}
