


#include "Develop/DieGildeAddOn/game/entity_slot.h"
int __cdecl gm_RandomMod(int);
void __cdecl gm_ModifyHealth(int, int);

/* ADDRESS: GOLDDE 0x00563b70 */
void __cdecl he_GrantSmallSkillOrFavor0a4(ENTITY_SLOT* entry)
{
	gm_ModifyHealth(entry->entity_id.s32, (gm_RandomMod(4) & 0xffff) + 3);
}
