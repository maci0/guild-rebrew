#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_gold_cache_views.h"
void d3_ReleaseSceneResourceRef(void*);
void d3_InvalidateFloorChunks(void*);

/* ADDRESS: GOLD 0x0043f990 */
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
					d3_ReleaseSceneResourceRef(resource);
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
		__asm {
			mov edi, fillDst
			mov ebx, fillCount
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short ClearFillTail
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		ClearFillTail:
			add ecx, ebx
			rep stosb
		}
	}
	if ((void*) d3_CurrentFloor != 0) {
		d3_InvalidateFloorChunks((void*) d3_CurrentFloor);
	}
	for (offset = 0; offset < 0xf800; offset += 0x3e0) {
		resource = *(char**) (0xfd7c4c + offset);
		if (resource != 0 && resource != (char*) d3_CurrentFloor) {
			d3_InvalidateFloorChunks(resource);
		}
	}
}
