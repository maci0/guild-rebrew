#include "Develop/DieGildeAddOn/game/g_7f4ca2.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
extern Slot7f4ca2 gm_SlotTableKindView[768];

BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int arg_count, ...);
char* __cdecl gm_AddObjekt(void);
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity(void);


/* ADDRESS: GOLDTL 0x004b5360 */
int __cdecl gm_CountPlayerBuildingsByCategory(int category)
{
	int count;
	BUILDING_RECORD* building;
	unsigned short ownerSlot;
	unsigned char kind;

	count = 0;
	for (building = gm_StartFilteredEntitySearch(1, 5, category); building != 0; building = gm_FindNextFilteredEntity()) {
		ownerSlot = building->slot_index.u16;
		if (ownerSlot == 0xffff)
			return -1;
		kind = gm_SlotTableKindView[ownerSlot].kind;
		if (kind != 6 && kind != 7)
			return -1;
		count++;
	}
	return count;
}
