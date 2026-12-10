#include <string.h>

/* ADDRESS: GOLD 0x0043b300 */
void d3_RadixSortRenderEntries(unsigned int count, unsigned char short_keys)
{
	unsigned char* source;
	unsigned char* destination;
	unsigned int* histogram;
	unsigned int i;
	unsigned int index;
	unsigned int offset;

	if (count < 2) {
		return;
	}
	histogram = (unsigned int*) 0xfc29c0;
	source = *(unsigned char**) 0xfc2de0;
	destination = *(unsigned char**) 0xfe75c0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;
	memset(histogram, 0, 0x400);
	for (i = 0; i < count; ++i) {
		++histogram[source[i * 8]];
	}
	for (i = 0; i < 255; ++i) {
		histogram[i + 1] += histogram[i];
	}
	i = count;
	do {
		--i;
		index = source[i * 8];
		offset = --histogram[index];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (source + i * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (source + i * 8 + 4);
	} while (i != 0);
	source = *(unsigned char**) 0xfe75c0;
	destination = *(unsigned char**) 0xfc2de0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;
	memset(histogram, 0, 0x400);
	for (i = 0; i < count; ++i) {
		++histogram[source[i * 8 + 1]];
	}
	for (i = 0; i < 255; ++i) {
		histogram[i + 1] += histogram[i];
	}
	i = count;
	do {
		--i;
		index = source[i * 8 + 1];
		offset = --histogram[index];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (source + i * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (source + i * 8 + 4);
	} while (i != 0);
	if (short_keys) {
		return;
	}
	source = *(unsigned char**) 0xfc2de0;
	destination = *(unsigned char**) 0xfe75c0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;
	memset(histogram, 0, 0x400);
	for (i = 0; i < count; ++i) {
		++histogram[source[i * 8 + 2]];
	}
	for (i = 0; i < 255; ++i) {
		histogram[i + 1] += histogram[i];
	}
	i = count;
	do {
		--i;
		index = source[i * 8 + 2];
		offset = --histogram[index];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (source + i * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (source + i * 8 + 4);
	} while (i != 0);
	source = *(unsigned char**) 0xfe75c0;
	destination = *(unsigned char**) 0xfc2de0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;
	memset(histogram, 0, 0x400);
	for (i = 0; i < count; ++i) {
		++histogram[source[i * 8 + 3]];
	}
	for (i = 0; i < 255; ++i) {
		histogram[i + 1] += histogram[i];
	}
	i = count;
	do {
		--i;
		index = source[i * 8 + 3];
		offset = --histogram[index];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (source + i * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (source + i * 8 + 4);
	} while (i != 0);
}
