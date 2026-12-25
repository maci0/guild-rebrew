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
void d3_ExpandIndexedSurface16(unsigned int* destination, unsigned int* source, unsigned char* palette);
void d3_ConvertSurface24To16(unsigned int* destination, unsigned int* source);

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

/* Copies source rows into destination when both surfaces have the same size,
 * converting 8-bit indexed or 24-bit source pixels to 16-bit when the formats
 * differ. Other format pairs are left unchanged. */
/* ADDRESS: GOLD 0x004205c0 */
/* ADDRESS: GOLDDE 0x004205c0 */
void d3_ConvertSurfaceFormat(
	unsigned int* destination,
	void* dstPalette,
	unsigned int* source,
	unsigned char* srcPalette
)
{
	unsigned int width;
	unsigned int srcBpp;
	unsigned int dstBpp;

	unsigned int y;
	char* d;
	char* s;
	int n;

	width = source[3];
	if (width != destination[3]) {
		return;
	}
	if (source[2] != destination[2]) {
		return;
	}
	srcBpp = source[0x15];
	dstBpp = destination[0x15];
	if (srcBpp != dstBpp) {

		if (!(source[0x13] & 0x20) || !(((unsigned char*) destination)[0x4c] & 0x20)) {
			if ((source[0x13] & 0x20) && dstBpp == 16) {
				d3_ExpandIndexedSurface16(destination, source, srcPalette);
				return;
			}
			if (srcBpp == 24 && dstBpp == 16) {
				d3_ConvertSurface24To16(destination, source);
			}
			return;
		}
	}
	if (((unsigned char*) source)[0x4c] & 0x20) {
		n = width;
	}
	else if (srcBpp == 16) {
		n = width * 2;
	}
	else if (srcBpp == 24) {
		n = width * 3;
	}
	else if (srcBpp == 32) {
		n = width * 4;
	}
	else {
		return;
	}
	for (y = 0; y < source[2]; y++) {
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
}
