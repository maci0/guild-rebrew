#include <string.h>

/* Inferred name: native depth-format enumeration callback, RET 8. */
/* ADDRESS: GOLD 0x00436070 */
int __stdcall d3d_SelectDepthPixelFormat(unsigned int* format, unsigned int* selection)
{
	unsigned int type;
	unsigned int count;
	unsigned int first;
	unsigned int last;
	unsigned int length;
	volatile unsigned int* dest[1];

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
		if (last - first > count - first) {
			return 1;
		}
	}

	length = 32;
	dest[0] = selection + 2;
	memcpy(dest[0], format, *(volatile unsigned int*) &length);

	return 1;
}
