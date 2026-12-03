


#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLDDE 0x004fb1d0 */
int __cdecl gm_GetBuildingBonusTier(BUILDING_RECORD* building)
{
	int n;

	n = 1;
	if (gm_QueryEntities(building->f_5d.s32, 2, 6, 0, 0x285)) {
		n = 2;
	}
	if (gm_QueryEntities(building->f_5d.s32, 2, 6, 0, 0x288)) {
		n++;
	}
	return n;
}
