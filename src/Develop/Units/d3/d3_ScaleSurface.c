void d3_ScaleSurface8(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface16(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface24(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface32(unsigned int* destination, unsigned int* source);
void d3_ScatterSurface8(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface16(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface24(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface32(unsigned int* destination, unsigned int* source);

/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
 * destination boundary, then dwords, then the tail. Inputs: edi destination,
 * esi source, ebx byte count. Clobbers ebx, ecx, esi and edi; the compiler
 * saves the ebx, esi and edi it sees used. Asm because the original likely
 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this
 * sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x00420140 */
void d3_ScaleSurface(unsigned int* destination, unsigned int* source)
{
	unsigned int bpp;
	unsigned int indexed;
	unsigned int dstWidth;
	unsigned int srcWidth;
	unsigned int y;
	char* d;
	char* s;
	int n;

	bpp = source[0x15];
	if (bpp != destination[0x15]) {
		return;
	}
	indexed = source[0x13] & 0x20;
	if (!indexed && bpp != 16 && bpp != 24 && bpp != 32) {
		return;
	}
	dstWidth = destination[3];
	srcWidth = source[3];
	if (dstWidth < srcWidth) {
		if (indexed) {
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
	if (dstWidth == srcWidth) {
		if (indexed) {
			n = srcWidth;
		}
		else if (bpp == 16) {
			n = srcWidth * 2;
		}
		else if (bpp == 24) {
			n = srcWidth * 3;
		}
		else if (bpp == 32) {
			n = srcWidth * 4;
		}
		for (y = 0; y < destination[3]; y++) {
			s = (char*) source[9] + source[4] * y;
			d = (char*) destination[9] + destination[4] * y;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (d);
				const char* copy_src_ = (const char*) (s);
				int copy_len_ = (int) (n);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, d           ; edi = destination
				mov esi, s           ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short tail       ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			tail:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		return;
	}
	if (indexed) {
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
