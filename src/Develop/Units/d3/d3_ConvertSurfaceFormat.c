void d3_ExpandIndexedSurface16(unsigned int* destination, unsigned int* source, unsigned char* palette);
void d3_ConvertSurface24To16(unsigned int* destination, unsigned int* source);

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
