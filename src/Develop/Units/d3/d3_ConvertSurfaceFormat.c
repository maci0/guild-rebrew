void d3_ExpandIndexedSurface16(unsigned int* destination, unsigned int* source, unsigned char* palette);
void d3_ConvertSurface24To16(unsigned int* destination, unsigned int* source);

/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
 * destination boundary, then dwords, then the tail. Inputs: edi destination,
 * esi source, ebx byte count. Clobbers ebx, ecx, esi and edi; the compiler
 * saves the ebx, esi and edi it sees used. Asm because the original likely
 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this
 * sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x004205c0 */
void d3_ConvertSurfaceFormat(unsigned int* destination, void* dstPalette, unsigned int* source, unsigned char* srcPalette)
{
	unsigned int width;
	unsigned int srcBpp;
	unsigned int dstBpp;
	unsigned int indexed;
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
		indexed = source[0x13] & 0x20;
		if (!indexed || !(((unsigned char*) destination)[0x4c] & 0x20)) {
			if (dstBpp == 16 && indexed) {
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
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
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
}
