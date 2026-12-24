/* Bilinear enlargement of a surface: every source pixel spreads over its block of destination pixels.
 * next_row is half the pitch in all three formats; only for 16-bit pixels is that one row. */
/* ADDRESS: GOLD 0x0041f2b0 */
/* ADDRESS: GOLDDE 0x0041f2b0 */
void d3_UpsampleSurface16(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rs, gs, bs;
	unsigned int row;
	unsigned int column;
	unsigned int first_y;
	unsigned int end_y;
	unsigned int first_x;
	unsigned int end_x;
	unsigned int width;
	unsigned int height;
	unsigned int next_row;
	unsigned int next_column;
	unsigned int r[4], g[4], b[4];
	unsigned int left_r, left_g, left_b, right_r, right_g, right_b;
	unsigned int x;
	unsigned int y;
	unsigned short* input;
	unsigned short* output;

	mask = source[0x16];
	for (rs = 0; !(mask & 1); rs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	mask = source[0x17];
	for (gs = 0; !(mask & 1); gs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	mask = source[0x18];
	for (bs = 0; !(mask & 1); bs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}

	end_y = 0;
	for (row = 0; row < source[2]; row++) {
		first_y = end_y;
		end_y = destination[2] * (row + 1) / source[2];
		input = (unsigned short*) (source[9] + source[4] * row);
		end_x = 0;
		for (column = 0; column < source[3]; column++) {
			first_x = end_x;
			end_x = destination[3] * (column + 1) / source[3];
			width = end_x - first_x;
			height = end_y - first_y;
			next_column = column + 1 < source[3] ? 1 : 0;
			next_row = row + 1 < source[2] ? (int) source[4] >> 1 : 0;
			r[0] = (input[column] & source[0x16]) >> rs;
			g[0] = (input[column] & source[0x17]) >> gs;
			b[0] = (input[column] & source[0x18]) >> bs;
			r[1] = (input[column + next_column] & source[0x16]) >> rs;
			g[1] = (input[column + next_column] & source[0x17]) >> gs;
			b[1] = (input[column + next_column] & source[0x18]) >> bs;
			r[2] = (input[column + next_row] & source[0x16]) >> rs;
			g[2] = (input[column + next_row] & source[0x17]) >> gs;
			b[2] = (input[column + next_row] & source[0x18]) >> bs;
			r[3] = (input[column + next_row + next_column] & source[0x16]) >> rs;
			g[3] = (input[column + next_row + next_column] & source[0x17]) >> gs;
			b[3] = (input[column + next_row + next_column] & source[0x18]) >> bs;
			for (y = 0; y < height; y++) {
				left_r = r[0] + (r[2] - r[0]) * y / height;
				left_g = g[0] + (g[2] - g[0]) * y / height;
				left_b = b[0] + (b[2] - b[0]) * y / height;
				right_r = r[1] + (r[3] - r[1]) * y / height;
				right_g = g[1] + (g[3] - g[1]) * y / height;
				right_b = b[1] + (b[3] - b[1]) * y / height;
				output = (unsigned short*) (destination[9] + destination[4] * (first_y + y));
				for (x = 0; x < width; x++) {
					output[first_x + x] = (unsigned short) (((left_b + (right_b - left_b) * x / width) << bs) |
															((left_g + (right_g - left_g) * x / width) << gs) |
															((left_r + (right_r - left_r) * x / width) << rs));
				}
			}
		}
	}
}

/* Inferred: interpolation of 24-bit surface pixels. */
/* ADDRESS: GOLD 0x0041f800 */
/* ADDRESS: GOLDDE 0x0041f800 */
void d3_UpsampleSurface24(unsigned int* destination, unsigned int* source)
{
	unsigned int row;
	unsigned int column;
	unsigned int first_y;
	unsigned int end_y;
	unsigned int first_x;
	unsigned int end_x;
	unsigned int width;
	unsigned int height;
	unsigned int next_row;
	unsigned int next_column;
	unsigned int r[4], g[4], b[4];
	unsigned int left_r, left_g, left_b, right_r, right_g, right_b;
	unsigned int x;
	unsigned int y;
	unsigned char* input;
	unsigned char* output;

	end_y = 0;
	for (row = 0; row < source[2]; row++) {
		first_y = end_y;
		end_y = destination[2] * (row + 1) / source[2];
		input = (unsigned char*) (source[9] + source[4] * row);
		end_x = 0;
		for (column = 0; column < source[3]; column++) {
			first_x = end_x;
			end_x = destination[3] * (column + 1) / source[3];
			width = end_x - first_x;
			height = end_y - first_y;
			next_column = column + 1 < source[3] ? 1 : 0;
			next_row = row + 1 < source[2] ? (int) source[4] >> 1 : 0;
			r[0] = input[3 * column + 0];
			g[0] = input[3 * column + 1];
			b[0] = input[3 * column + 2];
			r[1] = input[3 * (column + next_column) + 0];
			g[1] = input[3 * (column + next_column) + 1];
			b[1] = input[3 * (column + next_column) + 2];
			r[2] = input[next_row + 3 * column + 0];
			g[2] = input[next_row + 3 * column + 1];
			b[2] = input[next_row + 3 * column + 2];
			r[3] = input[next_row + 3 * (column + next_column) + 0];
			g[3] = input[next_row + 3 * (column + next_column) + 1];
			b[3] = input[next_row + 3 * (column + next_column) + 2];
			for (y = 0; y < height; y++) {
				left_r = r[0] + (r[2] - r[0]) * y / height;
				left_g = g[0] + (g[2] - g[0]) * y / height;
				left_b = b[0] + (b[2] - b[0]) * y / height;
				right_r = r[1] + (r[3] - r[1]) * y / height;
				right_g = g[1] + (g[3] - g[1]) * y / height;
				right_b = b[1] + (b[3] - b[1]) * y / height;
				output = (unsigned char*) (destination[9] + destination[4] * (first_y + y));
				for (x = 0; x < width; x++) {
					output[3 * (first_x + x) + 0] = (unsigned char) (left_r + (right_r - left_r) * x / width);
					output[3 * (first_x + x) + 1] = (unsigned char) (left_g + (right_g - left_g) * x / width);
					output[3 * (first_x + x) + 2] = (unsigned char) (left_b + (right_b - left_b) * x / width);
				}
			}
		}
	}
}

/* Inferred: interpolation of masked 32-bit surface pixels. */
/* ADDRESS: GOLD 0x0041fc00 */
/* ADDRESS: GOLDDE 0x0041fc00 */
void d3_UpsampleSurface32(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rs, gs, bs;
	unsigned int row;
	unsigned int column;
	unsigned int first_y;
	unsigned int end_y;
	unsigned int first_x;
	unsigned int end_x;
	unsigned int width;
	unsigned int height;
	unsigned int next_row;
	unsigned int next_column;
	unsigned int r[4], g[4], b[4];
	unsigned int left_r, left_g, left_b, right_r, right_g, right_b;
	unsigned int x;
	unsigned int y;
	unsigned int* input;
	unsigned int* output;

	mask = source[0x16];
	for (rs = 0; !(mask & 1); rs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	mask = source[0x17];
	for (gs = 0; !(mask & 1); gs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	mask = source[0x18];
	for (bs = 0; !(mask & 1); bs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}

	end_y = 0;
	for (row = 0; row < source[2]; row++) {
		first_y = end_y;
		end_y = destination[2] * (row + 1) / source[2];
		input = (unsigned int*) (source[9] + source[4] * row);
		end_x = 0;
		for (column = 0; column < source[3]; column++) {
			first_x = end_x;
			end_x = destination[3] * (column + 1) / source[3];
			width = end_x - first_x;
			height = end_y - first_y;
			next_column = column + 1 < source[3] ? 1 : 0;
			next_row = row + 1 < source[2] ? (int) source[4] >> 1 : 0;
			r[0] = (input[column] & source[0x16]) >> rs;
			g[0] = (input[column] & source[0x17]) >> gs;
			b[0] = (input[column] & source[0x18]) >> bs;
			r[1] = (input[column + next_column] & source[0x16]) >> rs;
			g[1] = (input[column + next_column] & source[0x17]) >> gs;
			b[1] = (input[column + next_column] & source[0x18]) >> bs;
			r[2] = (input[column + next_row] & source[0x16]) >> rs;
			g[2] = (input[column + next_row] & source[0x17]) >> gs;
			b[2] = (input[column + next_row] & source[0x18]) >> bs;
			r[3] = (input[column + next_row + next_column] & source[0x16]) >> rs;
			g[3] = (input[column + next_row + next_column] & source[0x17]) >> gs;
			b[3] = (input[column + next_row + next_column] & source[0x18]) >> bs;
			for (y = 0; y < height; y++) {
				left_r = r[0] + (r[2] - r[0]) * y / height;
				left_g = g[0] + (g[2] - g[0]) * y / height;
				left_b = b[0] + (b[2] - b[0]) * y / height;
				right_r = r[1] + (r[3] - r[1]) * y / height;
				right_g = g[1] + (g[3] - g[1]) * y / height;
				right_b = b[1] + (b[3] - b[1]) * y / height;
				output = (unsigned int*) (destination[9] + destination[4] * (first_y + y));
				for (x = 0; x < width; x++) {
					output[first_x + x] =
						(((left_b + (right_b - left_b) * x / width) << bs) |
						 ((left_g + (right_g - left_g) * x / width) << gs) |
						 ((left_r + (right_r - left_r) * x / width) << rs));
				}
			}
		}
	}
}
