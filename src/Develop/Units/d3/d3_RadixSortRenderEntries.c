#include <string.h>

/* ADDRESS: GOLD 0x0043b300 */
void d3_RadixSortRenderEntries(unsigned int count, unsigned char short_keys)
{
	unsigned char* destination;
	unsigned char* src_ptr;
	unsigned char* base_ptr;
	volatile unsigned int* hist_ptr;
	unsigned int i;
	unsigned int key;
	int counter;

	if (count <= 1) {
		return;
	}

	{
		volatile unsigned int size;

		*(unsigned char**) 0xfe73c0 = *(unsigned char**) 0xfc2de0;
		*(unsigned char**) 0xfc50c8 = *(unsigned char**) 0xfe75c0;

		size = 0x400;
		base_ptr = (unsigned char*) 0xfc29c0;
		memset(base_ptr, 0, size);

		size = 0;
		counter = count;
		src_ptr = *(unsigned char**) 0xfe73c0 + size;
		do {
			key = *src_ptr;
			((volatile unsigned int*) 0xfc29c0)[key]++;
			src_ptr += 8;
			--counter;
		} while (counter != 0);

		counter = 255;
		hist_ptr = (volatile unsigned int*) 0xfc29c0;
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
			key = src_ptr[counter * 8];
			i = --((volatile unsigned int*) 0xfc29c0)[key];
			*(unsigned int*) (destination + i * 8) = *(unsigned int*) (base_ptr + counter * 8);
			*(unsigned int*) (destination + i * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
			--counter;
		} while (counter >= 0);

		*(unsigned char**) 0xfe73c0 = *(unsigned char**) 0xfe75c0;
		*(unsigned char**) 0xfc50c8 = *(unsigned char**) 0xfc2de0;

		size = 0x400;
		base_ptr = (unsigned char*) 0xfc29c0;
		memset(base_ptr, 0, size);

		size = 1;
		counter = count;
		src_ptr = *(unsigned char**) 0xfe73c0 + size;
		do {
			key = *src_ptr;
			((volatile unsigned int*) 0xfc29c0)[key]++;
			src_ptr += 8;
			--counter;
		} while (counter != 0);

		counter = 255;
		hist_ptr = (volatile unsigned int*) 0xfc29c0;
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
			key = src_ptr[counter * 8];
			i = --((volatile unsigned int*) 0xfc29c0)[key];
			*(unsigned int*) (destination + i * 8) = *(unsigned int*) (base_ptr + counter * 8);
			*(unsigned int*) (destination + i * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
			--counter;
		} while (counter >= 0);

		if (short_keys) {
			return;
		}
	}
	{
		volatile unsigned int size;

		*(unsigned char**) 0xfe73c0 = *(unsigned char**) 0xfc2de0;
		*(unsigned char**) 0xfc50c8 = *(unsigned char**) 0xfe75c0;

		size = 0x400;
		base_ptr = (unsigned char*) 0xfc29c0;
		memset(base_ptr, 0, size);

		size = 2;
		counter = count;
		src_ptr = *(unsigned char**) 0xfe73c0 + size;
		do {
			key = *src_ptr;
			((volatile unsigned int*) 0xfc29c0)[key]++;
			src_ptr += 8;
			--counter;
		} while (counter != 0);

		counter = 255;
		hist_ptr = (volatile unsigned int*) 0xfc29c0;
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
			key = src_ptr[counter * 8];
			i = --((volatile unsigned int*) 0xfc29c0)[key];
			*(unsigned int*) (destination + i * 8) = *(unsigned int*) (base_ptr + counter * 8);
			*(unsigned int*) (destination + i * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
			--counter;
		} while (counter >= 0);

		*(unsigned char**) 0xfe73c0 = *(unsigned char**) 0xfe75c0;
		*(unsigned char**) 0xfc50c8 = *(unsigned char**) 0xfc2de0;

		size = 0x400;
		base_ptr = (unsigned char*) 0xfc29c0;
		memset(base_ptr, 0, size);

		size = 3;
		counter = count;
		src_ptr = *(unsigned char**) 0xfe73c0 + size;
		do {
			key = *src_ptr;
			((volatile unsigned int*) 0xfc29c0)[key]++;
			src_ptr += 8;
			--counter;
		} while (counter != 0);

		counter = 255;
		hist_ptr = (volatile unsigned int*) 0xfc29c0;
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
			key = src_ptr[counter * 8];
			i = --((volatile unsigned int*) 0xfc29c0)[key];
			*(unsigned int*) (destination + i * 8) = *(unsigned int*) (base_ptr + counter * 8);
			*(unsigned int*) (destination + i * 8 + 4) = *(unsigned int*) (base_ptr + counter * 8 + 4);
			--counter;
		} while (counter >= 0);
	}
}
