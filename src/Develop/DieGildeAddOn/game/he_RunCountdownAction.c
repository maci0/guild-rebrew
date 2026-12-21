#include "Develop/DieGildeAddOn/game/he_action_record.h"
void he_FreeAction(char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDETL 0x00540b50 */
/* ADDRESS: GOLDDE 0x00552520 */
void he_RunCountdownAction(char* action)
{
	if (((HE_ACTION_RECORD*) action)->action_state < 0 || ((HE_ACTION_RECORD*) action)->f_ac.s32 <= 0) {
		he_FreeAction(action);
		return;
	}
	if ((action[0x78] & 4) == 0) {
		(((HE_ACTION_RECORD*) action)->f_ac.s32)--;
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0, action);
	}
}
