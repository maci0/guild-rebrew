#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLDDETL 0x004fb1d0 */
/* ADDRESS: GOLDDE 0x0050d060 */
int gm_GetBuildingBonusTier(BUILDING_RECORD* building)
{
	int n;

	n = 1;
	if (gm_QueryEntities(building->object_list_head.s32, 2, 6, 0, 0x285)) {
		n = 2;
	}
	if (gm_QueryEntities(building->object_list_head.s32, 2, 6, 0, 0x288)) {
		n++;
	}
	return n;
}
