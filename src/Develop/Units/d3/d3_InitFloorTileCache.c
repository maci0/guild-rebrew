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
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 8) = 0;
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 4) = 0;
		*patch_data_ptr = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 0x24;
		*patch_size_ptr = 25;
		memset(patch_data, 0, *patch_size_ptr);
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
