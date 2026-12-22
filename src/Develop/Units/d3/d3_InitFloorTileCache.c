#include "Develop/Units/d3/d3_gold_cache_views.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

/* Inferred from the floor-cache allocation and weight-table setup. */
/* ADDRESS: GOLD 0x0043f180 */
/* ADDRESS: GOLDDE 0x0043f180 */
void d3_InitFloorTileCache(unsigned int count)
{
	unsigned int slot_index, offset;
	char* patch_data;

	unsigned int* patch_size_ptr;
	char** patch_data_ptr;
	unsigned char flag;
	GOLD_FLOOR_CACHE_CAPACITY = count;
	*(void**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS = m_alloc(count * 68, "d3_fl:TextureCache");
	patch_size_ptr = &count;
	patch_data_ptr = &patch_data;
	offset = 0;
	for (slot_index = 0; slot_index < GOLD_FLOOR_CACHE_CAPACITY;) {
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset) = 0;
		(*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS)[offset + 0x40] = 0;
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 4) = 0;
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 8) = 0;
		*patch_data_ptr = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 0x24;
		*patch_size_ptr = 25;
		{
			int n;
			n = (int) (*patch_size_ptr);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) patch_data;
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
				mov edi, patch_data  ; edi = destination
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
		++slot_index;
		offset += 0x44;
	}
	d3_BuildFloorBlendWeights((unsigned char*) 0xfbcd40, 64);
	d3_BuildFloorBlendWeights((unsigned char*) 0xfbbd40, 32);
	d3_BuildFloorBlendWeights((unsigned char*) 0xfbb900, 16);
	flag = *(unsigned char*) 0x631220;
	*(void**) 0x5fb970 = (void*) d3_BlitWeightedFloorRows16;
	if (flag == 0) {
		*(void**) 0x5fb970 = (void*) 0x43eab0;
	}
}
