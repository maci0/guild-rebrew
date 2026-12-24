#include <string.h>
extern unsigned char* d3_RadixSource;
extern unsigned int d3_RadixHistogram[256];
extern void* d3_PolyList1;
extern void* d3_PolyList2;
extern unsigned char* d3_RadixDestination;

/* ADDRESS: GOLD 0x0043b300 */
/* ADDRESS: GOLDDE 0x0043b300 */
void d3_RadixSortRenderEntries(unsigned int count, unsigned char short_keys)
{
	if (count <= 1) {
		return;
	}
	d3_RadixSource = d3_PolyList1;
	d3_RadixDestination = d3_PolyList2;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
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
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 0;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count1:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count1
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum1:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum1
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place1:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place1
		}
		/* clang-format on */
#endif
	}
	d3_RadixSource = d3_PolyList2;
	d3_RadixDestination = d3_PolyList1;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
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
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 1;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count2:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count2
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum2:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum2
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place2:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place2
		}
		/* clang-format on */
#endif
	}
	if (short_keys) {
		return;
	}
	d3_RadixSource = d3_PolyList1;
	d3_RadixDestination = d3_PolyList2;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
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
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill3         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill3:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 2;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count3:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count3
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum3:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum3
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place3:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place3
		}
		/* clang-format on */
#endif
	}
	d3_RadixSource = d3_PolyList2;
	d3_RadixDestination = d3_PolyList1;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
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
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill4         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill4:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 3;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count4:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count4
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum4:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum4
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place4:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place4
		}
		/* clang-format on */
#endif
	}
}
