#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int cm_GetCommandStatus(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendSetHE(int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00536890 */
/* ADDRESS: GOLDDE 0x00548230 */
void he_HandleAction0x4b(char* u)
{
	if (((HE_ACTION_RECORD*) u)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		if (u[0x78] & 2) {
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
		}
		break;
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	}
}
