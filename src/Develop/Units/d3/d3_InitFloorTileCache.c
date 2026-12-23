#include "Develop/Units/d3/d3_gold_cache_views.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern void d3_BlitWeightedFloorRows16NoMMX(
	char* output,
	unsigned char* weights,
	unsigned char** sources,
	unsigned int size
);

/* SIZE 0x44 */
typedef struct {
	int f0;
	int f4;
	int f8;
	char pad0c[0x18];
	char patches[25];
	char pad3d[3];
	unsigned char f40;
	char pad41[3];
} FLOOR_TILE_SLOT;

#define GOLD_FLOOR_CACHE_SLOTS (*(FLOOR_TILE_SLOT**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS)

/* Inferred from the floor-cache allocation and weight-table setup. */
/* ADDRESS: GOLD 0x0043f180 */
/* ADDRESS: GOLDDE 0x0043f180 */
void d3_InitFloorTileCache(unsigned int count)
{
	unsigned int i;
	unsigned char flag;

	GOLD_FLOOR_CACHE_CAPACITY = count;
	GOLD_FLOOR_CACHE_SLOTS = m_alloc(count * sizeof(FLOOR_TILE_SLOT), "d3_fl:TextureCache");
	for (i = 0; i < GOLD_FLOOR_CACHE_CAPACITY; i++) {
		GOLD_FLOOR_CACHE_SLOTS[i].f0 = 0;
		GOLD_FLOOR_CACHE_SLOTS[i].f40 = 0;
		GOLD_FLOOR_CACHE_SLOTS[i].f4 = 0;
		GOLD_FLOOR_CACHE_SLOTS[i].f8 = 0;
		{
			char* dst = GOLD_FLOOR_CACHE_SLOTS[i].patches;
			int n = sizeof(GOLD_FLOOR_CACHE_SLOTS[i].patches);
#ifdef NOASM
			{
				char* fill_dst_ = dst;
				int fill_len_ = n;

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
	}
	d3_BuildFloorBlendWeights((unsigned char*) 0xfbcd40, 64);
	d3_BuildFloorBlendWeights((unsigned char*) 0xfbbd40, 32);
	d3_BuildFloorBlendWeights((unsigned char*) 0xfbb900, 16);
	flag = *(unsigned char*) 0x631220;
	*(void**) 0x5fb970 = (void*) d3_BlitWeightedFloorRows16;
	if (flag == 0) {
		*(void**) 0x5fb970 = (void*) d3_BlitWeightedFloorRows16NoMMX;
	}
}
