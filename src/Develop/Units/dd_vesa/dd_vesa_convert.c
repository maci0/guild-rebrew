/* clang-format off */
/* clang-format on */

void d3_ScaleSurface8(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface16(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface24(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface32(unsigned int* destination, unsigned int* source);
void d3_ScatterSurface8(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface16(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface24(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface32(unsigned int* destination, unsigned int* source);

/* Inferred: nearest-neighbor scaling of an 8-bit surface. */
/* ADDRESS: GOLD 0x0041ebc0 */
/* ADDRESS: GOLDDE 0x0041ebc0 */
void d3_ScaleSurface8(unsigned int* destination, unsigned int* source)
{
	unsigned int row;
	unsigned int column;
	unsigned char* output;
	unsigned char* input;
	for (row = 0; row < destination[2]; row++) {
		output = (unsigned char*) (destination[9] + destination[4] * row);
		input = (unsigned char*) (source[9] + source[4] * (source[2] * row / destination[2]));
		for (column = 0; column < destination[3]; column++) {
			output[column] = input[source[3] * column / destination[3]];
		}
	}
}

/* ADDRESS: GOLD 0x0041ec50 */
/* ADDRESS: GOLDDE 0x0041ec50 */
void d3_DownsampleSurface16(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rshift;
	unsigned int gshift;
	unsigned int bshift;
	unsigned int row;
	unsigned int column;
	unsigned int first_row;
	unsigned int end_row;
	unsigned int first_column;
	unsigned int end_column;
	unsigned int y;
	unsigned int x;
	unsigned int cols;
	unsigned int red;
	unsigned int green;
	unsigned int blue;
	unsigned int samples;
	unsigned short* input;
	unsigned short* output;
	rshift = 0;
	mask = source[0x16];
	while (!(mask & 1)) {
		rshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	gshift = 0;
	mask = source[0x17];
	while (!(mask & 1)) {
		gshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	bshift = 0;
	mask = source[0x18];
	while (!(mask & 1)) {
		bshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	end_row = 0;
	for (row = 0; row < destination[2]; row++) {
		output = (unsigned short*) (destination[9] + destination[4] * row);
		first_row = end_row;
		end_row = source[2] * (row + 1) / destination[2];
		end_column = 0;
		for (column = 0; column < destination[3]; column++) {
			first_column = end_column;
			end_column = source[3] * (column + 1) / destination[3];
			red = 0;
			green = 0;
			blue = 0;
			cols = end_column - first_column;
			samples = 0;
			for (y = 0; y < end_row - first_row; y++) {
				input = (unsigned short*) (source[9] + source[4] * (first_row + y));
				for (x = 0; x < cols; x++) {
					red += (input[first_column + x] & source[0x16]) >> rshift;
					green += (input[first_column + x] & source[0x17]) >> gshift;
					blue += (input[first_column + x] & source[0x18]) >> bshift;
					samples++;
				}
			}
			output[column] = (unsigned short) (((blue / samples) << bshift) | ((green / samples) << gshift) |
											   ((red / samples) << rshift));
		}
	}
}

/* Inferred: box-filter downsampling of 24-bit surface channels. */
/* ADDRESS: GOLD 0x0041ee70 */
/* ADDRESS: GOLDDE 0x0041ee70 */
void d3_DownsampleSurface24(unsigned int* destination, unsigned int* source)
{
	unsigned int row;
	unsigned int column;
	unsigned int first_row;
	unsigned int end_row;
	unsigned int first_column;
	unsigned int end_column;
	unsigned int y;
	unsigned int x;
	unsigned int cols;
	unsigned int red;
	unsigned int green;
	unsigned int blue;
	unsigned int samples;
	unsigned char* input;
	unsigned char* output;
	end_row = 0;
	for (row = 0; row < destination[2]; row++) {
		output = (unsigned char*) (destination[9] + destination[4] * row);
		first_row = end_row;
		end_row = source[2] * (row + 1) / destination[2];
		end_column = 0;
		for (column = 0; column < destination[3]; column++) {
			first_column = end_column;
			end_column = source[3] * (column + 1) / destination[3];
			red = 0;
			green = 0;
			blue = 0;
			samples = 0;
			cols = end_column - first_column;
			for (y = 0; y < end_row - first_row; y++) {
				input = (unsigned char*) (source[9] + source[4] * (first_row + y));
				for (x = 0; x < cols; x++) {
					red += input[3 * (first_column + x)];
					green += input[3 * (first_column + x) + 1];
					blue += input[3 * (first_column + x) + 2];
					samples++;
				}
			}
			output[3 * column] = (unsigned char) (red / samples);
			output[3 * column + 1] = (unsigned char) (green / samples);
			output[3 * column + 2] = (unsigned char) (blue / samples);
		}
	}
}

/* Inferred: box-filter downsampling of masked 32-bit pixels. */
/* ADDRESS: GOLD 0x0041f000 */
/* ADDRESS: GOLDDE 0x0041f000 */
void d3_DownsampleSurface32(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rshift;
	unsigned int gshift;
	unsigned int bshift;
	unsigned int row;
	unsigned int column;
	unsigned int first_row;
	unsigned int end_row;
	unsigned int first_column;
	unsigned int end_column;
	unsigned int y;
	unsigned int x;
	unsigned int cols;
	unsigned int red;
	unsigned int green;
	unsigned int blue;
	unsigned int samples;
	unsigned int* input;
	unsigned int* output;
	rshift = 0;
	mask = source[0x16];
	while (!(mask & 1)) {
		rshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	gshift = 0;
	mask = source[0x17];
	while (!(mask & 1)) {
		gshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	bshift = 0;
	mask = source[0x18];
	while (!(mask & 1)) {
		bshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	end_row = 0;
	for (row = 0; row < destination[2]; row++) {
		output = (unsigned int*) (destination[9] + destination[4] * row);
		first_row = end_row;
		end_row = source[2] * (row + 1) / destination[2];
		end_column = 0;
		for (column = 0; column < destination[3]; column++) {
			first_column = end_column;
			end_column = source[3] * (column + 1) / destination[3];
			red = 0;
			green = 0;
			blue = 0;
			cols = end_column - first_column;
			samples = 0;
			for (y = 0; y < end_row - first_row; y++) {
				input = (unsigned int*) (source[9] + source[4] * (first_row + y));
				for (x = 0; x < cols; x++) {
					red += (input[first_column + x] & source[0x16]) >> rshift;
					green += (input[first_column + x] & source[0x17]) >> gshift;
					blue += (input[first_column + x] & source[0x18]) >> bshift;
					samples++;
				}
			}
			output[column] = ((blue / samples << bshift) | (green / samples << gshift) | (red / samples << rshift));
		}
	}
}

/* Inferred: scatter source bytes to proportionally scaled coordinates. */
/* ADDRESS: GOLD 0x0041f220 */
/* ADDRESS: GOLDDE 0x0041f220 */
void d3_ScatterSurface8(unsigned int* destination, unsigned int* source)
{
	unsigned int row;
	unsigned int column;
	unsigned char* input;
	unsigned char* output;
	for (row = 0; row < source[2]; row++) {
		input = (unsigned char*) (source[9] + source[4] * row);
		output = (unsigned char*) (destination[9] + destination[4] * (destination[2] * row / source[2]));
		for (column = 0; column < source[3]; column++) {
			output[destination[3] * column / source[3]] = input[column];
		}
	}
}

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

/* Copies or rescales source into destination when both surfaces have the same
 * pixel format: smaller destinations are downsampled, larger ones upsampled
 * and equal sizes copied row by row. Only 8-bit indexed, 16, 24 and 32 bit
 * formats are handled. */
/* ADDRESS: GOLD 0x00420140 */
/* ADDRESS: GOLDDE 0x00420140 */
void d3_ScaleSurface(unsigned int* destination, unsigned int* source)
{
	unsigned int bpp;
	unsigned int srcWidth;
	unsigned int dstWidth;
	unsigned int indexed;
	unsigned int y;
	char* s;
	char* d;
	int n;

	bpp = source[0x15];
	if (bpp != destination[0x15]) {
		return;
	}
	if (!(source[0x13] & 0x20) && bpp != 16 && bpp != 24 && bpp != 32) {
		return;
	}
	if (destination[3] < source[3]) {
		if (source[0x13] & 0x20) {
			d3_ScaleSurface8(destination, source);
		}
		else if (bpp == 16) {
			d3_DownsampleSurface16(destination, source);
		}
		else if (bpp == 24) {
			d3_DownsampleSurface24(destination, source);
		}
		else if (bpp == 32) {
			d3_DownsampleSurface32(destination, source);
		}
		return;
	}
	if (destination[3] == source[3]) {
		if (source[0x13] & 0x20) {
			n = source[3];
		}
		else if (bpp == 16) {
			n = source[3] * 2;
		}
		else if (bpp == 24) {
			n = source[3] * 3;
		}
		else if (bpp == 32) {
			n = source[3] * 4;
		}
		for (y = 0; y < destination[3]; y++) {
			s = (char*) source[9] + source[4] * y;
			d = (char*) destination[9] + destination[4] * y;
			/* clang-format off */
			__asm {
				mov edi, d
				mov esi, s
				mov ebx, n
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short tail
				rep movsb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep movsd
			tail:
				add ecx, ebx
				rep movsb
			}
			/* clang-format on */
		}
		return;
	}
	if (source[0x13] & 0x20) {
		d3_ScatterSurface8(destination, source);
	}
	else if (bpp == 16) {
		d3_UpsampleSurface16(destination, source);
	}
	else if (bpp == 24) {
		d3_UpsampleSurface24(destination, source);
	}
	else if (bpp == 32) {
		d3_UpsampleSurface32(destination, source);
	}
}
