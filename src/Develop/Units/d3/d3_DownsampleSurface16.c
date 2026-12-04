/* ADDRESS: GOLD 0x0041ec50 */
void __cdecl d3_DownsampleSurface16(unsigned int* destination, unsigned int* source)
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
			output[column] = (unsigned short) (((blue / samples) << bshift)
				| ((green / samples) << gshift) | ((red / samples) << rshift));
		}
	}
}

/* Inferred: box-filter downsampling of 24-bit surface channels. */
/* ADDRESS: GOLD 0x0041ee70 */
void __cdecl d3_DownsampleSurface24(unsigned int* destination, unsigned int* source)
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
void __cdecl d3_DownsampleSurface32(unsigned int* destination, unsigned int* source)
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
			output[column] = ((blue / samples << bshift)
				| (green / samples << gshift) | (red / samples << rshift));
		}
	}
}

/* Inferred: scatter source bytes to proportionally scaled coordinates. */
/* ADDRESS: GOLD 0x0041f220 */
void __cdecl d3_ScatterSurface8(unsigned int* destination, unsigned int* source)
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
