/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int gm_AmountToUnits(int, char);

/* ADDRESS: GOLD 0x004b4830 */
/* ADDRESS: GOLDTL 0x004b49a0 */
/* ADDRESS: GOLDDETL 0x004a2c90 */
/* ADDRESS: GOLDDE 0x004b4830 */
int gm_CheckCombinedAmountThreshold(int id, char* thr)
{
	ENTITY_TABLE_ENTRY* p;

	p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (id));
	if (p == 0) {
		return 0;
	}
	return gm_AmountToUnits(p->f_34 + p->f_2c, (*(char*) &gm_ActiveTownIndex)) > *(int*) (thr + 0x14);
}

/* ADDRESS: GOLD 0x004b4870 */
/* ADDRESS: GOLDTL 0x004b49e0 */
/* ADDRESS: GOLDDETL 0x004a2cd0 */
/* ADDRESS: GOLDDE 0x004b4870 */
int gm_CheckPrimaryAmountThreshold(int id, char* thr)
{
	ENTITY_TABLE_ENTRY* p;

	p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (id));
	if (p == 0) {
		return 0;
	}
	return gm_AmountToUnits(p->f_30, (*(char*) &gm_ActiveTownIndex)) > *(int*) (thr + 0x14);
}

/* ADDRESS: GOLD 0x004b48b0 */
/* ADDRESS: GOLDTL 0x004b4a20 */
/* ADDRESS: GOLDDETL 0x004a2d10 */
/* ADDRESS: GOLDDE 0x004b48b0 */
int gm_CheckSecondaryAmountThreshold(int id, char* thr)
{
	ENTITY_TABLE_ENTRY* p;

	p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (id));
	if (p == 0) {
		return 0;
	}
	return gm_AmountToUnits(p->f_3c, (*(char*) &gm_ActiveTownIndex)) > *(int*) (thr + 0x14);
}
