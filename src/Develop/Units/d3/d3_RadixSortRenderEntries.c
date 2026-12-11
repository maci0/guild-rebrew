#include <string.h>

/* ADDRESS: GOLD 0x0043b300 */
void d3_RadixSortRenderEntries(unsigned int count, unsigned char short_keys)
{
	unsigned char* source;
	unsigned char* destination;
	unsigned char* src_ptr;
	unsigned char* base_ptr;
	unsigned int* hist_ptr;
	unsigned int size;
	unsigned int i;
	unsigned int index;
	unsigned int offset;
	unsigned int counter;

	if (count < 2) {
		return;
	}

	source = *(unsigned char**) 0xfc2de0;
	destination = *(unsigned char**) 0xfe75c0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;

	size = 0x400;
	base_ptr = (unsigned char*) 0xfc29c0;
	memset(base_ptr, 0, size);

	size = 0;
	counter = count;
	hist_ptr = (unsigned int*) 0xfc29c0;
	src_ptr = *(unsigned char**) 0xfe73c0 + size;
	do {
		index = *src_ptr;
		++(hist_ptr[index]);
		src_ptr += 8;
		--counter;
	} while (counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		offset = *hist_ptr;
		*(hist_ptr + 1) += offset;
		hist_ptr++;
		--counter;
	} while (counter != 0);

	counter = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + size;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		index = src_ptr[counter * 8];
		hist_ptr = (unsigned int*) 0xfc29c0;
		offset = --(hist_ptr[index]);
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + counter * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
		--counter;
	} while ((int) counter >= 0);

	source = *(unsigned char**) 0xfe75c0;
	destination = *(unsigned char**) 0xfc2de0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;

	size = 0x400;
	base_ptr = (unsigned char*) 0xfc29c0;
	memset(base_ptr, 0, size);

	size = 1;
	counter = count;
	hist_ptr = (unsigned int*) 0xfc29c0;
	src_ptr = *(unsigned char**) 0xfe73c0 + size;
	do {
		index = *src_ptr;
		++(hist_ptr[index]);
		src_ptr += 8;
		--counter;
	} while (counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		offset = *hist_ptr;
		*(hist_ptr + 1) += offset;
		hist_ptr++;
		--counter;
	} while (counter != 0);

	counter = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + size;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		index = src_ptr[counter * 8 + 1];
		hist_ptr = (unsigned int*) 0xfc29c0;
		offset = --(hist_ptr[index]);
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + counter * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
		--counter;
	} while ((int) counter >= 0);

	if (short_keys) {
		return;
	}

	source = *(unsigned char**) 0xfc2de0;
	destination = *(unsigned char**) 0xfe75c0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;

	size = 0x400;
	base_ptr = (unsigned char*) 0xfc29c0;
	memset(base_ptr, 0, size);

	size = 2;
	counter = count;
	hist_ptr = (unsigned int*) 0xfc29c0;
	src_ptr = *(unsigned char**) 0xfe73c0 + size;
	do {
		index = *src_ptr;
		++(hist_ptr[index]);
		src_ptr += 8;
		--counter;
	} while (counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		offset = *hist_ptr;
		*(hist_ptr + 1) += offset;
		hist_ptr++;
		--counter;
	} while (counter != 0);

	counter = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + size;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		index = src_ptr[counter * 8 + 2];
		hist_ptr = (unsigned int*) 0xfc29c0;
		offset = --(hist_ptr[index]);
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + counter * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
		--counter;
	} while ((int) counter >= 0);

	source = *(unsigned char**) 0xfe75c0;
	destination = *(unsigned char**) 0xfc2de0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;

	size = 0x400;
	base_ptr = (unsigned char*) 0xfc29c0;
	memset(base_ptr, 0, size);

	size = 3;
	counter = count;
	hist_ptr = (unsigned int*) 0xfc29c0;
	src_ptr = *(unsigned char**) 0xfe73c0 + size;
	do {
		index = *src_ptr;
		++(hist_ptr[index]);
		src_ptr += 8;
		--counter;
	} while (counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		offset = *hist_ptr;
		*(hist_ptr + 1) += offset;
		hist_ptr++;
		--counter;
	} while (counter != 0);

	counter = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + size;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		index = src_ptr[counter * 8 + 3];
		hist_ptr = (unsigned int*) 0xfc29c0;
		offset = --(hist_ptr[index]);
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + counter * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
		--counter;
	} while ((int) counter >= 0);
}
