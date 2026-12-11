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
	unsigned char* src_ptr;
	unsigned int* hist_ptr;

	if (count < 2) {
		return;
	}
	histogram = (unsigned int*) 0xfc29c0;
	source = *(unsigned char**) 0xfc2de0;
	destination = *(unsigned char**) 0xfe75c0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;
	memset(histogram, 0, 0x400);
	src_ptr = source;
	i = count;
	do {
		index = *src_ptr;
		hist_ptr = histogram + index;
		++(*hist_ptr);
		src_ptr += 8;
		--i;
	} while (i != 0);
	i = 255;
	hist_ptr = histogram;
	do {
		offset = *hist_ptr;
		*(hist_ptr + 1) += offset;
		hist_ptr++;
		--i;
	} while (i != 0);
	i = count - 1;
	src_ptr = source;
	do {
		index = src_ptr[i * 8];
		hist_ptr = histogram + index;
		offset = --(*hist_ptr);
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (src_ptr + i * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (src_ptr + i * 8 + 4);
		--i;
	} while ((int) i >= 0);
	source = *(unsigned char**) 0xfe75c0;
	destination = *(unsigned char**) 0xfc2de0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;
	memset(histogram, 0, 0x400);
	src_ptr = source;
	i = count;
	do {
		index = src_ptr[1];
		hist_ptr = histogram + index;
		++(*hist_ptr);
		src_ptr += 8;
		--i;
	} while (i != 0);
	i = 255;
	hist_ptr = histogram;
	do {
		offset = *hist_ptr;
		*(hist_ptr + 1) += offset;
		hist_ptr++;
		--i;
	} while (i != 0);
	i = count - 1;
	src_ptr = source;
	do {
		index = src_ptr[i * 8 + 1];
		hist_ptr = histogram + index;
		offset = --(*hist_ptr);
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (src_ptr + i * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (src_ptr + i * 8 + 4);
		--i;
	} while ((int) i >= 0);
	if (short_keys) {
		return;
	}
	source = *(unsigned char**) 0xfc2de0;
	destination = *(unsigned char**) 0xfe75c0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;
	memset(histogram, 0, 0x400);
	src_ptr = source;
	i = count;
	do {
		index = src_ptr[2];
		hist_ptr = histogram + index;
		++(*hist_ptr);
		src_ptr += 8;
		--i;
	} while (i != 0);
	i = 255;
	hist_ptr = histogram;
	do {
		offset = *hist_ptr;
		*(hist_ptr + 1) += offset;
		hist_ptr++;
		--i;
	} while (i != 0);
	i = count - 1;
	src_ptr = source;
	do {
		index = src_ptr[i * 8 + 2];
		hist_ptr = histogram + index;
		offset = --(*hist_ptr);
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (src_ptr + i * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (src_ptr + i * 8 + 4);
		--i;
	} while ((int) i >= 0);
	source = *(unsigned char**) 0xfe75c0;
	destination = *(unsigned char**) 0xfc2de0;
	*(unsigned char**) 0xfe73c0 = source;
	*(unsigned char**) 0xfc50c8 = destination;
	memset(histogram, 0, 0x400);
	src_ptr = source;
	i = count;
	do {
		index = src_ptr[3];
		hist_ptr = histogram + index;
		++(*hist_ptr);
		src_ptr += 8;
		--i;
	} while (i != 0);
	i = 255;
	hist_ptr = histogram;
	do {
		offset = *hist_ptr;
		*(hist_ptr + 1) += offset;
		hist_ptr++;
		--i;
	} while (i != 0);
	i = count - 1;
	src_ptr = source;
	do {
		index = src_ptr[i * 8 + 3];
		hist_ptr = histogram + index;
		offset = --(*hist_ptr);
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (src_ptr + i * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (src_ptr + i * 8 + 4);
		--i;
	} while ((int) i >= 0);
}
