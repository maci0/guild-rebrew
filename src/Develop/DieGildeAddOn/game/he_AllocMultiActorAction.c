#include "Develop/DieGildeAddOn/game/he_action_record.h"
int cm_SendSetHE(int, char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x0053a480 */
/* ADDRESS: GOLDDE 0x0054be20 */
void he_AllocMultiActorAction(char* action)
{
	if ((action[0x78] & 4) == 0) {
		((HE_ACTION_RECORD*) action)->f_d4 = -1;
		action[0xdc] = 0;
		*(pos14_7f4c00*) (action + 0x44) = gm_GameTime;
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0, action);
	}
}
