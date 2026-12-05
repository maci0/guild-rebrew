#include "Develop/DieGildeAddOn/game/building_prototype.h"
#ifndef REBREW_SERVERDE
#include "Develop/DieGildeAddOn/game/game_data.h"


void* FindSlotEntryFiltered(void* argument, void* record, void* prev, void* filter, int mask);
int gm_SameEntityId(int* wanted, int* entry);
#endif

/* ADDRESS: GOLDDE 0x004e07a0 */
int gv_FindEntityGraveSlot(int entity, unsigned char** out_building, void** out_slot)
{
	unsigned char* rec;
	void* r;
	int i;

	*out_building = 0;
	*out_slot = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 256; i++, rec += 0xa9) {
		if (rec[0] != 0 && ((BUILDING_PROTOTYPE *)lpGebaeudePROT)[rec[0]].category == 0x1d) {
			r = FindSlotEntryFiltered((void*) entity, rec, 0, (void*) gm_SameEntityId, 0xff);
			if (r != 0) {
				*out_building = rec;
				*out_slot = r;
				return 1;
			}
		}
	}
	return 0;
}
