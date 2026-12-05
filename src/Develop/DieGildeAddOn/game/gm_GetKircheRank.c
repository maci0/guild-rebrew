#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

/* ADDRESS: GOLDDE 0x004f9340 */
int gm_GetKircheRank(int entityIdx, int add)
{
	int rank;
	int value;
	int j;

	rank = 1;
	if (entityIdx < 0 || entityIdx >= 0x300) {
		return 0;
	}
	value = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entityIdx].value_1ac + add;
	for (j = 0; j < 768; j++) {
		if (value <= ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[j].value_1ac &&
		    ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[j].entity_index != 0xffff &&
		    ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[j].entity_type < 10 && j != entityIdx) {
			rank++;
		}
	}
	return rank;
}
