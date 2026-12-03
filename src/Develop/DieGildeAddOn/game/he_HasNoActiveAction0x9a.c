


#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);

/* ADDRESS: GOLDDE 0x0055d960 */
int __cdecl he_HasNoActiveAction0x9a(int a, ENTITY_SLOT* b)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(1, 0, 0x9a); r != 0; r = he_fn_Handlung()) {
		if (r->f_ac.s32 == a && r->f_b0 == b->entity_id.s32) {
			return 0;
		}
	}
	return 1;
}
