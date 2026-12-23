#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_gold_cache_views.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern void* d3_BlitWeightedFloorRowsProc;
extern void d3_BlitWeightedFloorRows16NoMMX(
	char* output,
	unsigned char* weights,
	unsigned char** sources,
	unsigned int size
);

typedef struct D3_FLOOR_CACHE_SLOT {
	char* record;
	char pad4[0x3c];
	char flag;
} D3_FLOOR_CACHE_SLOT;

/* ADDRESS: GOLD 0x0043f270 */
/* ADDRESS: GOLDDE 0x0043f270 */
void d3_ShutdownFloorTileCache(void)
{
	unsigned int slot_index;
	unsigned int count;
	D3_FLOOR_CACHE_SLOT* table;
	char* record;

	count = GOLD_FLOOR_CACHE_CAPACITY;
	table = *(D3_FLOOR_CACHE_SLOT**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
	slot_index = 0;
	if (slot_index < count) {
		do {
			record = table[slot_index].record;
			if (record != 0) {
				if (record[0] == 0x2a) {
					while (*(int*) (record + 0x40) > 0) {
						d3_ReleaseTexture((SCENE_RESOURCE*) record);
						table = *(D3_FLOOR_CACHE_SLOT**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
						record = table[slot_index].record;
					}
				}
				table[slot_index].record = 0;
				table = *(D3_FLOOR_CACHE_SLOT**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
				table[slot_index].flag = 0;
				table = *(D3_FLOOR_CACHE_SLOT**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
			}
			slot_index++;
			count = GOLD_FLOOR_CACHE_CAPACITY;
		} while (slot_index < count);
	}
	GOLD_FLOOR_CACHE_CAPACITY = 0;
	m_FreeTracked(table);
	*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS = 0;
	*(int*) &d3_BlitWeightedFloorRowsProc = ((int) d3_BlitWeightedFloorRows16NoMMX);
}
