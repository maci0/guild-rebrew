#include <string.h>

/* ADDRESS: GOLD 0x0043b300 */
void d3_RadixSortRenderEntries(unsigned int count, unsigned char short_keys)
{
	unsigned char* source;
	unsigned char* destination;
	unsigned char* src_ptr;
	unsigned char* base_ptr;
	unsigned int* hist_ptr;
	volatile unsigned int size;
	unsigned int index;
	unsigned int offset;
	unsigned int counter;

	if (count <= 1) {
		return;
	}

	source = *(unsigned char**) 0xfc2de0;
	destination = *(unsigned char**) 0xfe75c0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;

	size = 0x400;
	hist_ptr = (unsigned int*) 0xfc29c0;
	memset(hist_ptr, 0, size);

	size = 0;
	counter = count;
	src_ptr = *(unsigned char**) 0xfe73c0 + size;
	index = 0;
	do {
		offset = *src_ptr;
		((unsigned int*) 0xfc29c0)[offset]++;
		src_ptr += 8;
	} while (--counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		hist_ptr[1] += hist_ptr[0];
		hist_ptr++;
	} while (--counter != 0);

	index = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + size;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		offset = *src_ptr;
		offset = --((unsigned int*) 0xfc29c0)[offset];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + index * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + index * 8 + 4);
		src_ptr += 0;
	} while ((int) --index >= 0);

	source = *(unsigned char**) 0xfe75c0;
	destination = *(unsigned char**) 0xfc2de0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;

	size = 0x400;
	hist_ptr = (unsigned int*) 0xfc29c0;
	memset(hist_ptr, 0, size);

	size = 1;
	counter = count;
	src_ptr = *(unsigned char**) 0xfe73c0 + size;
	index = 0;
	do {
		offset = *src_ptr;
		((unsigned int*) 0xfc29c0)[offset]++;
		src_ptr += 8;
	} while (--counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		hist_ptr[1] += hist_ptr[0];
		hist_ptr++;
	} while (--counter != 0);

	index = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + size;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		offset = *src_ptr;
		offset = --((unsigned int*) 0xfc29c0)[offset];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + index * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + index * 8 + 4);
		src_ptr += 0;
	} while ((int) --index >= 0);

	if (short_keys) {
		return;
	}

	source = *(unsigned char**) 0xfc2de0;
	destination = *(unsigned char**) 0xfe75c0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;

	size = 0x400;
	hist_ptr = (unsigned int*) 0xfc29c0;
	memset(hist_ptr, 0, size);

	size = 2;
	counter = count;
	src_ptr = *(unsigned char**) 0xfe73c0 + size;
	index = 0;
	do {
		offset = *src_ptr;
		((unsigned int*) 0xfc29c0)[offset]++;
		src_ptr += 8;
	} while (--counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		hist_ptr[1] += hist_ptr[0];
		hist_ptr++;
	} while (--counter != 0);

	index = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + size;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		offset = *src_ptr;
		offset = --((unsigned int*) 0xfc29c0)[offset];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + index * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + index * 8 + 4);
		src_ptr += 0;
	} while ((int) --index >= 0);

	source = *(unsigned char**) 0xfe75c0;
	destination = *(unsigned char**) 0xfc2de0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;

	size = 0x400;
	hist_ptr = (unsigned int*) 0xfc29c0;
	memset(hist_ptr, 0, size);

	size = 3;
	counter = count;
	src_ptr = *(unsigned char**) 0xfe73c0 + size;
	index = 0;
	do {
		offset = *src_ptr;
		((unsigned int*) 0xfc29c0)[offset]++;
		src_ptr += 8;
	} while (--counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		hist_ptr[1] += hist_ptr[0];
		hist_ptr++;
	} while (--counter != 0);

	index = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + size;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		offset = *src_ptr;
		offset = --((unsigned int*) 0xfc29c0)[offset];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + index * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + index * 8 + 4);
		src_ptr += 0;
	} while ((int) --index >= 0);
}
