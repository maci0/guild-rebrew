#include <string.h>
extern unsigned char* d3_RadixSource;
extern unsigned int d3_RadixHistogram[256];
extern void* d3_PolyList1;
extern void* d3_PolyList2;
extern float d3_FrustumPlanes[24];

/* ADDRESS: GOLD 0x0043b300 */
/* ADDRESS: GOLDDE 0x0043b300 */
void d3_RadixSortRenderEntries(unsigned int count, unsigned char short_keys)
{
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

	d3_RadixSource = *(unsigned char**) &d3_PolyList1;
	*(unsigned char**) ((char*) d3_FrustumPlanes + 0x60) = *(unsigned char**) &d3_PolyList2;

	size = 0x400;
	hist_ptr = (unsigned int*) d3_RadixHistogram;
	{
		int n;
		char* dst;
		n = (int) size;
		dst = (char*) hist_ptr;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) n;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
		 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
		 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}

	size = 0;
	counter = count;
	src_ptr = d3_RadixSource + size;
	index = 0;
	do {
		offset = *src_ptr;
		((unsigned int*) d3_RadixHistogram)[offset]++;
		src_ptr += 8;
	} while (--counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) d3_RadixHistogram;
	do {
		hist_ptr[1] += hist_ptr[0];
		hist_ptr++;
	} while (--counter != 0);

	destination = *(unsigned char**) ((char*) d3_FrustumPlanes + 0x60);
	base_ptr = d3_RadixSource;
	src_ptr = base_ptr + size;
	index = count - 1;
	do {
		offset = src_ptr[index * 8];
		offset = --((unsigned int*) d3_RadixHistogram)[offset];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + index * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + index * 8 + 4);
	} while ((int) --index >= 0);

	*(unsigned char**) ((char*) d3_FrustumPlanes + 0x60) = *(unsigned char**) &d3_PolyList1;
	d3_RadixSource = *(unsigned char**) &d3_PolyList2;

	size = 0x400;
	hist_ptr = (unsigned int*) d3_RadixHistogram;
	{
		int n;
		char* dst;
		n = (int) size;
		dst = (char*) hist_ptr;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) n;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
		 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
		 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}

	size = 1;
	counter = count;
	src_ptr = d3_RadixSource + size;
	index = 0;
	do {
		offset = *src_ptr;
		((unsigned int*) d3_RadixHistogram)[offset]++;
		src_ptr += 8;
	} while (--counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) d3_RadixHistogram;
	do {
		hist_ptr[1] += hist_ptr[0];
		hist_ptr++;
	} while (--counter != 0);

	destination = *(unsigned char**) ((char*) d3_FrustumPlanes + 0x60);
	base_ptr = d3_RadixSource;
	src_ptr = base_ptr + size;
	index = count - 1;
	do {
		offset = src_ptr[index * 8];
		offset = --((unsigned int*) d3_RadixHistogram)[offset];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + index * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + index * 8 + 4);
	} while ((int) --index >= 0);

	if (short_keys) {
		return;
	}

	d3_RadixSource = *(unsigned char**) &d3_PolyList1;
	*(unsigned char**) ((char*) d3_FrustumPlanes + 0x60) = *(unsigned char**) &d3_PolyList2;

	size = 0x400;
	hist_ptr = (unsigned int*) d3_RadixHistogram;
	{
		int n;
		char* dst;
		n = (int) size;
		dst = (char*) hist_ptr;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) n;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
		 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
		 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L3         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L3:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}

	counter = count;
	*(unsigned int*) &short_keys = 2;
	src_ptr = d3_RadixSource + *(unsigned int*) &short_keys;
	index = 0;
	do {
		offset = *src_ptr;
		((unsigned int*) d3_RadixHistogram)[offset]++;
		src_ptr += 8;
	} while (--counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) d3_RadixHistogram;
	do {
		hist_ptr[1] += hist_ptr[0];
		hist_ptr++;
	} while (--counter != 0);

	index = count - 1;
	base_ptr = d3_RadixSource;
	src_ptr = base_ptr + *(unsigned int*) &short_keys;
	destination = *(unsigned char**) ((char*) d3_FrustumPlanes + 0x60);
	do {
		offset = src_ptr[index * 8];
		offset = --((unsigned int*) d3_RadixHistogram)[offset];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + index * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + index * 8 + 4);
	} while ((int) --index >= 0);

	d3_RadixSource = *(unsigned char**) &d3_PolyList2;
	*(unsigned char**) ((char*) d3_FrustumPlanes + 0x60) = *(unsigned char**) &d3_PolyList1;

	size = 0x400;
	hist_ptr = (unsigned int*) d3_RadixHistogram;
	{
		int n;
		char* dst;
		n = (int) size;
		dst = (char*) hist_ptr;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) n;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
		 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
		 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L4         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L4:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}

	*(unsigned int*) &short_keys = 3;
	counter = count;
	src_ptr = d3_RadixSource + *(unsigned int*) &short_keys;
	index = 0;
	do {
		offset = *src_ptr;
		((unsigned int*) d3_RadixHistogram)[offset]++;
		src_ptr += 8;
	} while (--counter != 0);

	counter = 255;
	hist_ptr = (unsigned int*) d3_RadixHistogram;
	do {
		hist_ptr[1] += hist_ptr[0];
		hist_ptr++;
	} while (--counter != 0);

	destination = *(unsigned char**) ((char*) d3_FrustumPlanes + 0x60);
	base_ptr = d3_RadixSource;
	src_ptr = base_ptr + *(volatile unsigned int*) &short_keys;
	index = count - 1;
	do {
		offset = src_ptr[index * 8];
		offset = --((unsigned int*) d3_RadixHistogram)[offset];
		*(unsigned int*) (destination + offset * 8) = *(unsigned int*) (base_ptr + index * 8);
		*(unsigned int*) (destination + offset * 8 + 4) = *(unsigned int*) (base_ptr + index * 8 + 4);
	} while ((int) --index >= 0);
}
