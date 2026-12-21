#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

extern void he_FreeAction(void* action);
extern void gm_AddTime(unsigned int* p, int a, int b, int c);
extern int cm_SendSetHE(int a, void* b);

/* ADDRESS: GOLD 0x00549180 */
/* ADDRESS: GOLDTL 0x005511a0 */
/* ADDRESS: GOLDDETL 0x00537590 */
/* ADDRESS: GOLDDE 0x00548f30 */
void he_RunAction0x5a(char* action)
{
	int state;

	state = ((HE_ACTION_RECORD*) action)->action_state;
	if (state >= -2) {
		if (state >= 0) {
			if (state == 0) {
				if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) != 0) {
					*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
					gm_AddTime((unsigned int*) (action + 0x52), 0, 2, 0);
					((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
				}
			}
		}
		else {
			he_FreeAction(action);
		}
	}
}
