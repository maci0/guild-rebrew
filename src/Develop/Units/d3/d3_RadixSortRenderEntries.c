#include <string.h>

/* ADDRESS: GOLD 0x0043b300 */
void d3_RadixSortRenderEntries(unsigned int count, unsigned char short_keys)
{
	unsigned char* destination;
	unsigned char* src_ptr;
	unsigned char* base_ptr;
	unsigned int* hist_ptr;
	volatile unsigned int size;
	unsigned char index;
	int counter;

	if (count <= 1) {
		return;
	}

	*(unsigned char**) 0xfe73c0 = *(unsigned char**) 0xfc2de0;
	*(unsigned char**) 0xfc50c8 = *(unsigned char**) 0xfe75c0;

	size = 0x400;
	memset((unsigned char*) 0xfc29c0, 0, size);

	size = 0;
	counter = count;
	src_ptr = *(unsigned char**) 0xfe73c0 + size;
	do {
		index = *src_ptr;
		hist_ptr = (unsigned int*) 0xfc29c0 + index;
		++*hist_ptr;
		src_ptr += 8;
		--counter;
	} while (counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		*(hist_ptr + 1) += *hist_ptr;
		hist_ptr++;
		--counter;
	} while (counter != 0);

	counter = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + size;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		index = src_ptr[counter * 8];
		hist_ptr = (unsigned int*) 0xfc29c0 + index;
		--*hist_ptr;
		*(unsigned int*) (destination + *hist_ptr * 8) = *(unsigned int*) (base_ptr + counter * 8);
		*(unsigned int*) (destination + *hist_ptr * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
		--counter;
	} while (counter >= 0);

	*(unsigned char**) 0xfe73c0 = *(unsigned char**) 0xfe75c0;
	*(unsigned char**) 0xfc50c8 = *(unsigned char**) 0xfc2de0;

	size = 0x400;
	memset((unsigned char*) 0xfc29c0, 0, size);

	size = 1;
	counter = count;
	src_ptr = *(unsigned char**) 0xfe73c0 + size;
	do {
		index = *src_ptr;
		hist_ptr = (unsigned int*) 0xfc29c0 + index;
		++*hist_ptr;
		src_ptr += 8;
		--counter;
	} while (counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		*(hist_ptr + 1) += *hist_ptr;
		hist_ptr++;
		--counter;
	} while (counter != 0);

	counter = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + size;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		index = src_ptr[counter * 8 + 1];
		hist_ptr = (unsigned int*) 0xfc29c0 + index;
		--*hist_ptr;
		*(unsigned int*) (destination + *hist_ptr * 8) = *(unsigned int*) (base_ptr + counter * 8);
		*(unsigned int*) (destination + *hist_ptr * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
		--counter;
	} while (counter >= 0);

	if (short_keys) {
		return;
	}

	*(unsigned char**) 0xfe73c0 = *(unsigned char**) 0xfc2de0;
	*(unsigned char**) 0xfc50c8 = *(unsigned char**) 0xfe75c0;

	*(volatile unsigned int*) &short_keys = 0x400;
	memset((unsigned char*) 0xfc29c0, 0, *(volatile unsigned int*) &short_keys);

	*(volatile unsigned int*) &short_keys = 2;
	counter = count;
	src_ptr = *(unsigned char**) 0xfe73c0 + *(volatile unsigned int*) &short_keys;
	do {
		index = *src_ptr;
		hist_ptr = (unsigned int*) 0xfc29c0 + index;
		++*hist_ptr;
		src_ptr += 8;
		--counter;
	} while (counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		*(hist_ptr + 1) += *hist_ptr;
		hist_ptr++;
		--counter;
	} while (counter != 0);

	counter = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + *(volatile unsigned int*) &short_keys;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		index = src_ptr[counter * 8 + 2];
		hist_ptr = (unsigned int*) 0xfc29c0 + index;
		--*hist_ptr;
		*(unsigned int*) (destination + *hist_ptr * 8) = *(unsigned int*) (base_ptr + counter * 8);
		*(unsigned int*) (destination + *hist_ptr * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
		--counter;
	} while (counter >= 0);

	*(unsigned char**) 0xfe73c0 = *(unsigned char**) 0xfe75c0;
	*(unsigned char**) 0xfc50c8 = *(unsigned char**) 0xfc2de0;

	*(volatile unsigned int*) &short_keys = 0x400;
	memset((unsigned char*) 0xfc29c0, 0, *(volatile unsigned int*) &short_keys);

	*(volatile unsigned int*) &short_keys = 3;
	counter = count;
	src_ptr = *(unsigned char**) 0xfe73c0 + *(volatile unsigned int*) &short_keys;
	do {
		index = *src_ptr;
		hist_ptr = (unsigned int*) 0xfc29c0 + index;
		++*hist_ptr;
		src_ptr += 8;
		--counter;
	} while (counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) 0xfc29c0;
	do {
		*(hist_ptr + 1) += *hist_ptr;
		hist_ptr++;
		--counter;
	} while (counter != 0);

	counter = count - 1;
	base_ptr = *(unsigned char**) 0xfe73c0;
	src_ptr = base_ptr + *(volatile unsigned int*) &short_keys;
	destination = *(unsigned char**) 0xfc50c8;
	do {
		index = src_ptr[counter * 8 + 3];
		hist_ptr = (unsigned int*) 0xfc29c0 + index;
		--*hist_ptr;
		*(unsigned int*) (destination + *hist_ptr * 8) = *(unsigned int*) (base_ptr + counter * 8);
		*(unsigned int*) (destination + *hist_ptr * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
		--counter;
	} while (counter >= 0);
}
