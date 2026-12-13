#include <string.h>

/* Inferred name: native depth-format enumeration callback, RET 8. */
/* ADDRESS: GOLD 0x00436070 */
int __stdcall d3d_SelectDepthPixelFormat(unsigned int* format, unsigned int* selection)
{
	unsigned int type;
	unsigned int count;
	unsigned int first;
	unsigned int last;
	unsigned char* dst;

	type = format[1];
	last = format[3];
	if (type != 0x400) {
		return 1;
	}

	count = selection[5];
	if (count != 0) {
		first = selection[0];
		if (last < first) {
			return 1;
		}
		count = count - first;
		last = last - first;
		if (last > count) {
			return 1;
		}
	}

	*(volatile unsigned int*) &selection = 32;
	*(volatile unsigned char**) &dst = (unsigned char*) selection + 8;
	memcpy(dst, format, *(volatile unsigned int*) &selection);

	return 1;
}
