#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
char* gm_GetGuildHall(int);
void* gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLDDETL 0x004f2c50 */
/* ADDRESS: GOLDDE 0x00504a80 */
char* gm_FindPublicTreasury(int building_slot)
{
	char* building;

	building = gm_GetGuildHall(building_slot);
	if (building_slot == 1) {
		return gm_QueryEntities(((BUILDING_RECORD*) building)->object_list_head.s32, 2, 6, 0, 0x115);
	}
	else {
		return gm_QueryEntities(((BUILDING_RECORD*) building)->object_list_head.s32, 2, 6, 0, 0x142);
	}
}
