#include "Develop/DieGildeAddOn/game/he_action_record.h"
int he_FreeAction(int*);

/* ADDRESS: GOLDDETL 0x005369a0 */
/* ADDRESS: GOLDDE 0x00548380 */
int he_RunAction0x52(int* action)
{
	int v;

	v = ((HE_ACTION_RECORD*) action)->action_state;
	if (v == -2 || v == 0) {
		return he_FreeAction(action);
	}
	return v;
}
