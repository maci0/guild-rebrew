#include "Develop/DieGildeAddOn/game/entity_slot.h"
int gm_RandomMod(int);
void gm_ModifyHealth(int, int);

/* ADDRESS: GOLDDETL 0x00563b70 */
/* ADDRESS: GOLDDE 0x00575540 */
void he_GrantSmallSkillOrFavor0a4(ENTITY_SLOT* entry)
{
	gm_ModifyHealth(entry->entity_id.s32, (gm_RandomMod(4) & 0xffff) + 3);
}
