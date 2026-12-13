#include <string.h>

void d3_ExpandIndexedSurface16(unsigned int* destination, unsigned int* source, unsigned char* palette);
void d3_ConvertSurface24To16(unsigned int* destination, unsigned int* source);

/* ADDRESS: GOLD 0x004205c0 */
void d3_ConvertSurfaceFormat(void* destination, void* dstPalette, void* source, void* srcPalette)
{
	unsigned int w;
	unsigned int src_bpp;
	unsigned int dst_bpp;
	unsigned int y;
	char* dst_ptr;

	w = ((unsigned int*) destination)[3];
	if (w != ((unsigned int*) source)[3]) {
		return;
	}
	if (((unsigned int*) source)[2] != ((unsigned int*) destination)[2]) {
		return;
	}
	src_bpp = ((unsigned int*) source)[0x15];
	dst_bpp = ((unsigned int*) destination)[0x15];
	if (src_bpp != dst_bpp) {
		if ((((unsigned int*) source)[0x13] & 0x20) == 0 || (((unsigned char*) destination)[0x4c] & 0x20) == 0) {
			if ((((unsigned int*) source)[0x13] & 0x20) != 0 && dst_bpp == 16) {
				d3_ExpandIndexedSurface16(
					(unsigned int*) destination,
					(unsigned int*) source,
					(unsigned char*) srcPalette
				);
				return;
			}
			if (src_bpp == 24 && dst_bpp == 16) {
				d3_ConvertSurface24To16((unsigned int*) destination, (unsigned int*) source);
				return;
			}
			return;
		}
	}
	if (((unsigned char*) source)[0x4c] & 0x20) {
		source = (void*) w;
	}
	else if (src_bpp == 16) {
		source = (void*) (w * 2);
	}
	else if (src_bpp == 24) {
		source = (void*) (w * 3);
	}
	else if (src_bpp == 32) {
		source = (void*) (w * 4);
	}
	else {
		return;
	}
	y = 0;
	if (y < ((unsigned int*) source)[2]) {
		do {
			srcPalette = (char*) ((unsigned int*) source)[9] + ((unsigned int*) source)[4] * y;
			dst_ptr = *(char**) ((char*) destination + 0x24) + ((unsigned int*) destination)[4] * y;
			memcpy(dst_ptr, srcPalette, (unsigned int) source);
			y++;
		} while (y < ((unsigned int*) source)[2]);
	}
}
