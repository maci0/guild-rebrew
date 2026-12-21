/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int gm_AmountToUnits(int, char);

/* ADDRESS: GOLDTL 0x004b46c0 */
/* ADDRESS: GOLDDETL 0x004a29b0 */
/* ADDRESS: GOLDDE 0x004b4550 */
int ai_ExceedsEntityGoldThreshold(int id, char* thr)
{
	ENTITY_TABLE_ENTRY* p;

	p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (id));
	if (p == 0) {
		return 0;
	}
	return gm_AmountToUnits(p->f_38, (*(char*) &gm_ActiveTownIndex)) > *(int*) (thr + 0x14);
}
