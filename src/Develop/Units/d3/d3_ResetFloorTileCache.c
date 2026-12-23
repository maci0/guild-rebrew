#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_gold_cache_views.h"
extern char d3_Universes[];
void d3_ReleaseTexture(void*);
void d3_InvalidateFloorChunks(void*);

/* ADDRESS: GOLD 0x0043f990 */
/* ADDRESS: GOLDDE 0x0043f990 */
void d3_ResetFloorTileCache(void)
{
	unsigned int slot_index;
	unsigned int offset;
	char* resource;
	char* base;
	char* fillDst;
	int fillCount;

	for (slot_index = 0; slot_index < GOLD_FLOOR_CACHE_CAPACITY; slot_index++) {
		offset = slot_index * 0x44;
		base = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
		resource = *(char**) (base + offset);
		if (resource != 0) {
			if (*resource == '*') {
				while (*(int*) (resource + 0x40) > 0) {
					d3_ReleaseTexture(resource);
					base = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
					resource = *(char**) (base + offset);
				}
			}
			*(int*) (base + offset) = 0;
			base = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
		}
		*(base + offset + 0x40) = 0;
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 4) = 0;
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 8) = 0;
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 0xc) = 0;
		fillCount = 0x19;
		fillDst = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 0x24;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fillDst);
			int fill_len_ = (int) (fillCount);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, fillDst        ; edi = destination
			mov ebx, fillCount      ; ebx = byte count
			xor eax, eax            ; fill value 0
			lea ecx, [edi+edi*2]    ; ecx = 3 * destination
			and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx            ; bytes left after the head
			jle short ClearFillTail ; too short for the aligned path: do it all bytewise
			rep stosb               ; fill one byte at a time
			mov ecx, ebx            ; ecx = bytes after the head
			and ebx, 3              ; ebx = tail bytes
			shr ecx, 2              ; ecx = whole dwords
			rep stosd               ; fill four bytes at a time
		ClearFillTail:
			add ecx, ebx            ; ecx = remaining bytes
			rep stosb               ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	if ((void*) d3_CurrentFloor != 0) {
		d3_InvalidateFloorChunks((void*) d3_CurrentFloor);
	}
	for (offset = 0; offset < 0xf800; offset += 0x3e0) {
		resource = *(char**) (((int) d3_Universes + 0xac) + offset);
		if (resource != 0 && resource != (char*) d3_CurrentFloor) {
			d3_InvalidateFloorChunks(resource);
		}
	}
}
