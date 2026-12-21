/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
char* gm_LookupEntityRecordById(int);
float gm_GetEntityHealth(char*);

/* ADDRESS: GOLD 0x004b05e0 */
/* ADDRESS: GOLDTL 0x004b0720 */
/* ADDRESS: GOLDDETL 0x0049ea40 */
/* ADDRESS: GOLDDE 0x004b05e0 */
int hst_HandleKillPlayer(char* record, int index)
{
	char* p;

	if (record != 0 && index < 8) {
		p = gm_LookupEntityRecordById(*(int*) (record + index * 8 + 4));
		if (p != 0) {
			gm_ApplyEntityHealthDelta(((ENTITY_SLOT*) p)->entity_index.s16, -(gm_GetEntityHealth(p) + 1.0f));
			return 1;
		}
	}
	return 0;
}
