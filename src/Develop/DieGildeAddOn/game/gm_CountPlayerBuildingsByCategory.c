/* clang-format off */
#include "Develop/DieGildeAddOn/game/gm_slot_table_kind.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
extern GM_SLOT_TABLE_KIND gm_SlotTableKindView[768];

BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, ...);
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);

/* ADDRESS: GOLDTL 0x004b5360 */
int gm_CountPlayerBuildingsByCategory(int category)
{
	int count;
	BUILDING_RECORD* building;
	unsigned short ownerSlot;
	unsigned char kind;

	count = 0;
	for (building = gm_StartFilteredEntitySearch(1, 5, category); building != 0;
		 building = gm_FindNextFilteredEntity()) {
		ownerSlot = building->slot_index.u16;
		if (ownerSlot == 0xffff) {
			return -1;
		}
		kind = gm_SlotTableKindView[ownerSlot].kind;
		if (kind != 6 && kind != 7) {
			return -1;
		}
		count++;
	}
	return count;
}
