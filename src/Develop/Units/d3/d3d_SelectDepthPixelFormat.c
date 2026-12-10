#include <string.h>

/* Inferred name: native depth-format enumeration callback, RET 8. */
/* ADDRESS: GOLD 0x00436070 */
int __stdcall d3d_SelectDepthPixelFormat(unsigned int* format, unsigned int* selection)
{
	unsigned int type;
	unsigned int count;
	unsigned int first;
	unsigned int last;
	unsigned int span;

	type = format[1];
	if (type != 0x400) {
		return 1;
	}

	count = selection[5];
	if (count != 0) {
		first = selection[0];
		last = format[3];
		if (last < first) {
			return 1;
		}
		span = count - first;
		if (last - first > span) {
			return 1;
		}
	}

	memcpy(selection + 2, format, 32);

	return 1;
}
