


#include "Develop/DieGildeAddOn/game/building_record.h"
extern char* gm_CityEntity;

int __cdecl gm_QueryEntities(int a, int b, int c, int d, int e);
unsigned char* __cdecl FindSlotEntryFiltered(int a, char* e, unsigned char* prev, void* filter, int mask);
int __cdecl gm_IsSlotEntryValid(void);

/* ADDRESS: GOLDDE 0x004e0470 */
unsigned char* __cdecl gv_FindLowestCostSlot(BUILDING_RECORD* building, unsigned char lim)
{
	unsigned char* best;
	unsigned char* entry;

	best = 0;
	if (building->slot_index.u16 == 0xffff || building->slot_index.u16 == *((unsigned short*)gm_CityEntity)) {
		return 0;
	}
	if (!gm_QueryEntities(building->f_5d.s32, 2, 4, 0x1f8, 6)) {
		return 0;
	}
	entry = FindSlotEntryFiltered(0, (char *) building, best, (void*) gm_IsSlotEntryValid, 0xff);
	while (entry != 0) {
		if (entry[0xc] < lim && (best == 0 || entry[0xc] < best[0xc])) {
			best = entry;
		}
		entry = FindSlotEntryFiltered(0, (char *) building, entry, (void*) gm_IsSlotEntryValid, 0xff);
	}
	return best;
}
