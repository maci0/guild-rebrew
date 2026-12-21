#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLDDETL 0x004f80b0 */
/* ADDRESS: GOLDDE 0x00509ee0 */
int gm_GetSeasonTreasury(char* entity, char season)
{
	int result;
	OBJECT_INSTANCE* r;

	result = 0;
	r = gm_QueryEntities(
		*(int*) (entity + 0x178),
		1,
		result,
		(int) (unsigned short) ((int*) gm_TownRegionTable)[season * 189]
	);
	if (r) {
		result = r->quantity;
	}
	return result;
}
