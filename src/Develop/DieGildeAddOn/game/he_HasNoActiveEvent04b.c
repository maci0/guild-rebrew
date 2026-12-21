#include "Develop/DieGildeAddOn/game/he_action_record.h"
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);

/* ADDRESS: GOLDDETL 0x00542390 */
/* ADDRESS: GOLDDE 0x00553d60 */
int he_HasNoActiveEvent04b(char* a, char* b)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(1, 0, 0x4b); r != 0; r = he_fn_Handlung()) {
		if (*(int*) (b + 4) == r->f_b0 && *(int*) (a + 4) == r->f_ac.s32) {
			return 0;
		}
	}
	return 1;
}
