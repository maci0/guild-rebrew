#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int cm_SendSetHE(int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00540e50 */
/* ADDRESS: GOLDDE 0x00552820 */
void he_HandleAction0x82SkillModifier(char* u)
{
	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (u[0x78] & 4) {
			return;
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
	}
	else {
		he_FreeAction(u);
	}
}
