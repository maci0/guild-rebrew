#include "Develop/Units/d3/d3_gold_cache_views.h"
/* ADDRESS: GOLD 0x0043faa0 */
/* ADDRESS: GOLDDE 0x0043faa0 */
void* d3_AcquireFloorTextureCacheSlot(void)
{
	char* slot;
	char* oldest;
	unsigned int count;
	unsigned int now;
	unsigned int stamp;
	unsigned int slot_index;

	slot = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
	count = GOLD_FLOOR_CACHE_CAPACITY;
	now = *(unsigned int*) GOLD_D3_TICK_ADDRESS;
	oldest = 0;
	stamp = now;
	for (slot_index = 0; slot_index < count; slot_index++, slot += 0x44) {
		if (*(char**) slot == 0) {
			*(unsigned int*) (slot + 4) = now;
			return slot;
		}
		if (*(unsigned int*) (slot + 4) < stamp) {
			stamp = *(unsigned int*) (slot + 4);
			oldest = slot;
		}
	}
	if (oldest) {
		char* resource;
		resource = *(char**) oldest;
		*(unsigned int*) (oldest + 4) = now;
		if (resource) {
			*(int*) (resource + 0x58) = 0;
		}
	}
	return oldest;
}
