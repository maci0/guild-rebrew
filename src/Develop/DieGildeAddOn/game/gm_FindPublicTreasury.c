#include "Develop/DieGildeAddOn/game/client_actions.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
char* gm_GetGuildHall(int);
void* gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLDDE 0x004f2c50 */
char* gm_FindPublicTreasury(int building_slot)
{
	BUILDING_RECORD* building;

	building = gm_GetGuildHall(building_slot);
	if (building_slot == 1) {
		return gm_QueryEntities(((BUILDING_RECORD*) building)->f_5d.s32, 2, 6, 0, 0x115);
	} else {
		return gm_QueryEntities(((BUILDING_RECORD*) building)->f_5d.s32, 2, 6, 0, 0x142);
	}
}
