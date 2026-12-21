#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

BUILDING_RECORD* gm_SearchTable67(int id);
float gm_GetSeasonPrice(int id, unsigned char k);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);

/* ADDRESS: GOLD 0x00497c70 */
/* ADDRESS: GOLDTL 0x00497670 */
/* ADDRESS: GOLDDETL 0x004860f0 */
/* ADDRESS: GOLDDE 0x00497c80 */
int ai_RunRaumKaufen(int unused, char* it, char* x)
{
	BUILDING_RECORD* t;

	t = gm_SearchTable67(*(int*) (x + 4));
	if (!t) {
		return 0;
	}
	if (it[0] != 2) {
		return 0;
	}
	cm_SendSellObjekt(
		t->entity_id.s32,
		-1,
		*(int*) (it + 4),
		*(int*) (it + 8),
		gm_ActiveTownIndex,
		gm_GetSeasonPrice(*(int*) (it + 4), gm_ActiveTownIndex)
	);
	return 0xe;
}
