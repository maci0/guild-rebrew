#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
HE_ACTION_RECORD* he_StartHandlungSearch(int, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);

/* ADDRESS: GOLDDETL 0x0055f4a0 */
/* ADDRESS: GOLDDE 0x00570ea0 */
int he_HasNoActiveAction0x88(ENTITY_SLOT* a, char* b)
{
	HE_ACTION_RECORD* u;

	for (u = he_StartHandlungSearch(1, 0, 0x88); u != 0; u = he_fn_Handlung()) {
		if (*(int*) (b + 4) == u->house && u->f_b0 == a->entity_id.s32) {
			return 0;
		}
	}
	return 1;
}
