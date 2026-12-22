#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_gold_cache_views.h"
#include "Develop/Units/vfs/vfs.h"

#include <string.h>

/* Inferred from wrapped patch hashing and the 68-byte cache-entry scan. */
/* ADDRESS: GOLD 0x0043fb00 */
/* ADDRESS: GOLDDE 0x0043fb00 */
char* d3_FindFloorTileCacheEntry(
	unsigned char* grid,
	unsigned int dimension,
	unsigned int x,
	unsigned int y,
	unsigned int extent,
	unsigned int* checksum
)
{
	unsigned char patch[25];
	volatile unsigned int patchSize;
	volatile unsigned char* patchPtr;
	unsigned int row, column, mask, side, key, count, slot_index;
	char* entries;
	char* entry;
	mask = dimension - 1;
	side = extent + 1;
	patchSize = 25;
	patchPtr = patch;
	{
		char* dst;
		dst = (char*) ((void*) patchPtr);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) patchSize;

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
			mov ebx, patchSize   ; ebx = byte count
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
	for (row = 0; row < side; ++row) {
		for (column = 0; column < side; ++column) {
			patch[row * 5 + column] = grid[((y + row) & mask) * dimension + ((x + column) & mask)];
		}
	}
	key = vfs_CalcCrc32(patch, 25) + *(unsigned int*) &d3_CurrentContextIndex;
	if (checksum) {
		*checksum = key;
	}
	count = GOLD_FLOOR_CACHE_CAPACITY;
	entries = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
	for (slot_index = 0; slot_index < count; ++slot_index) {
		entry = entries + slot_index * 68;
		if (*(void**) entry != 0 && *(unsigned int*) (entry + 8) == extent && *(unsigned int*) (entry + 12) == key) {
			*(int*) (entry + 4) = *(int*) GOLD_D3_TICK_ADDRESS;
			return entry;
		}
	}
	return 0;
}
