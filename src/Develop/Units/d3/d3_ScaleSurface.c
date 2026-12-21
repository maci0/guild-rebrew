void d3_ScaleSurface8(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface16(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface24(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface32(unsigned int* destination, unsigned int* source);
void d3_ScatterSurface8(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface16(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface24(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface32(unsigned int* destination, unsigned int* source);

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

/* Inferred: expand indexed RGB palette entries to a masked 16-bit surface. */
/* ADDRESS: GOLD 0x004202d0 */
/* ADDRESS: GOLDDE 0x004202d0 */
void d3_ExpandIndexedSurface16(unsigned int* destination, unsigned int* source, unsigned char* palette)
{
	unsigned int mask;
	unsigned int row;
	unsigned int rs;
	unsigned int bs;
	unsigned int gs;
	unsigned int rb;
	unsigned int gb;
	unsigned int bb;
	unsigned int column;
	unsigned char* input;
	unsigned short* output;

	mask = destination[0x16];
	rs = 0;
	while (!(mask & 1)) {
		mask >>= 1;
		rs++;
	}
	rb = 0;
	while (mask) {
		mask >>= 1;
		rb++;
	}
	mask = destination[0x17];
	gs = 0;
	while (!(mask & 1)) {
		mask >>= 1;
		gs++;
	}
	gb = 0;
	while (mask) {
		mask >>= 1;
		gb++;
	}
	mask = destination[0x18];
	bs = 0;
	while (!(mask & 1)) {
		mask >>= 1;
		bs++;
	}
	bb = 0;
	while (mask) {
		mask >>= 1;
		bb++;
	}

	for (row = 0; row < source[2]; row++) {
		input = (unsigned char*) (source[9] + source[4] * row);
		output = (unsigned short*) (destination[9] + destination[4] * row);
		for (column = 0; column < source[3]; column++) {
			output[column] = (unsigned short) ((((unsigned int) palette[input[column] * 4 + 2] >>
												 (unsigned char) (8 - (unsigned char) bb))
												<< bs) |
											   (((unsigned int) palette[input[column] * 4 + 1] >>
												 (unsigned char) (8 - (unsigned char) gb))
												<< gs) |
											   (((unsigned int) palette[input[column] * 4 + 0] >>
												 (unsigned char) (8 - (unsigned char) rb))
												<< rs));
		}
	}
}

/* Inferred: convert packed RGB24 pixels to a masked 16-bit surface. */
/* ADDRESS: GOLD 0x00420450 */
/* ADDRESS: GOLDDE 0x00420450 */
void d3_ConvertSurface24To16(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rs, gs, bs;
	unsigned int rb, gb, bb;
	unsigned int row;
	unsigned int column;
	unsigned char* input;
	unsigned short* output;
	unsigned char* color;
	unsigned char shift_r, shift_g, shift_b;

	rs = 0;
	mask = destination[0x16];
	while (!(mask & 1)) {
		mask >>= 1;
		rs++;
	}
	rb = 0;
	while (mask) {
		mask >>= 1;
		rb++;
	}
	gs = 0;
	mask = destination[0x17];
	while (!(mask & 1)) {
		mask >>= 1;
		gs++;
	}
	gb = 0;
	while (mask) {
		mask >>= 1;
		gb++;
	}
	bs = 0;
	mask = destination[0x18];
	while (!(mask & 1)) {
		mask >>= 1;
		bs++;
	}
	bb = 0;
	while (mask) {
		mask >>= 1;
		bb++;
	}

	for (row = 0; row < source[2]; row++) {
		input = (unsigned char*) (source[9] + source[4] * row);
		output = (unsigned short*) (destination[9] + destination[4] * row);
		for (column = 0; column < source[3]; column++) {
			color = input + 3 * column;
			shift_r = (unsigned char) (8 - rb);
			shift_g = (unsigned char) (8 - gb);
			shift_b = (unsigned char) (8 - bb);
			output[column] = (unsigned short) (((unsigned int) color[1] >> shift_g << gs) |
											   ((unsigned int) color[2] >> shift_b << bs) |
											   ((unsigned int) color[0] >> shift_r << rs));
		}
	}
}
