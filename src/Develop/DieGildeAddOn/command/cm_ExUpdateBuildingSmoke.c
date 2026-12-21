#include "Develop/DieGildeAddOn/game/building_record.h"
char* gm_StartFilteredEntitySearch(int, int, int);
int gm_CheckEntityType(char*);
void gm_UpdateBuildingSmokeEffect(char*);

/* ADDRESS: GOLD 0x004cb7f0 */
/* ADDRESS: GOLDTL 0x004cc370 */
/* ADDRESS: GOLDDETL 0x004b9b50 */
/* ADDRESS: GOLDDE 0x004cb7f0 */
int cm_ExUpdateBuildingSmoke(char* packet, char* reply)
{
	char* building;

	building = gm_StartFilteredEntitySearch(1, 1, *(int*) (packet + 0x10));
	if (building != 0 && ((BUILDING_RECORD*) building)->scene_object.s32 != 0 && gm_CheckEntityType(building) == 0) {
		gm_UpdateBuildingSmokeEffect(building);
	}
	if (reply != 0) {
		reply[0] = 1;
		reply[1] = 0;
		*(int*) (reply + 6) = 0;
	}
	return 0;
}
