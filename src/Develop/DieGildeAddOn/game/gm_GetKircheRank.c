#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x004f9340 */
/* ADDRESS: GOLDDE 0x0050b170 */
int gm_GetKircheRank(int entityIdx, int add)
{
	int rank;
	int value;
	int j;

	rank = 1;
	if (entityIdx < 0 || entityIdx >= 0x300) {
		return 0;
	}
	value = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entityIdx].wealth + add;
	for (j = 0; j < 768; j++) {
		if (value <= ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[j].wealth &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[j].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[j].entity_type < 10 && j != entityIdx) {
			rank++;
		}
	}
	return rank;
}
