/* he_RunAction0x42EntityMsg -- if([a+0x70]!=-2) gm_DispatchEntityMessage(a+0xac); he_FreeAction(a). */

#include "Develop/DieGildeAddOn/game/he_action_record.h"
int gm_DispatchEntityMessage(void*);
int he_FreeAction(int);

/* ADDRESS: GOLDDETL 0x00533cb0 */
/* ADDRESS: GOLDDE 0x00545640 */
void he_RunAction0x42EntityMsg(char* action)
{
	if (((HE_ACTION_RECORD*) action)->action_state != -2) {
		gm_DispatchEntityMessage(action + 0xac);
	}
	he_FreeAction((int) action);
}
