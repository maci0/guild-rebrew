#include <string.h>

void d3_ExpandIndexedSurface16(unsigned int* destination, unsigned int* source, unsigned char* palette);
void d3_ConvertSurface24To16(unsigned int* destination, unsigned int* source);

/* ADDRESS: GOLD 0x004205c0 */
void d3_ConvertSurfaceFormat(void* destination, void* dstPalette, void* source, void* srcPalette)
{
	unsigned int* dst;
	unsigned int* src;
	unsigned int w;
	unsigned int src_bpp;
	unsigned int dst_bpp;
	unsigned int pal;
	unsigned int row_bytes;
	unsigned int y;

	(void) dstPalette;
	dst = (unsigned int*) destination;
	src = (unsigned int*) source;
	w = src[3];
	if (w != dst[3]) {
		return;
	}
	if (src[2] != dst[2]) {
		return;
	}
	src_bpp = src[0x15];
	dst_bpp = dst[0x15];
	if (src_bpp != dst_bpp) {
		pal = src[0x13] & 0x20;
		if (pal == 0 || (dst[0x13] & 0x20) == 0) {
			if (pal != 0 && dst_bpp == 16) {
				d3_ExpandIndexedSurface16(dst, src, (unsigned char*) srcPalette);
				return;
			}
			if (src_bpp == 24 && dst_bpp == 16) {
				d3_ConvertSurface24To16(dst, src);
				return;
			}
			return;
		}
	}
	if (src[0x13] & 0x20) {
		row_bytes = w;
	} else if (src_bpp == 16) {
		row_bytes = w * 2;
	} else if (src_bpp == 24) {
		row_bytes = w * 3;
	} else if (src_bpp == 32) {
		row_bytes = w * 4;
	} else {
		return;
	}
	for (y = 0; y < src[2]; y++) {
		memcpy((char*) dst[9] + dst[4] * y, (char*) src[9] + src[4] * y, row_bytes);
	}
}
