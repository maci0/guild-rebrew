#include "Develop/DieGildeAddOn/game/he_action_record.h"
int he_FreeAction(int*);

/* ADDRESS: GOLDDETL 0x00562700 */
/* ADDRESS: GOLDDE 0x005740d0 */
int he_RunAction0x9f(int* event)
{
	int state;

	state = ((HE_ACTION_RECORD*) event)->action_state;
	if (state == -1 || state == -2) {
		return he_FreeAction(event);
	}
	return state;
}
