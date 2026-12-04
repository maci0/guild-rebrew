#include "Develop/DieGildeAddOn/game/he_action_record.h"
void __cdecl he_FreeAction(char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;




void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDE 0x00540b50 */
void __cdecl he_RunCountdownAction(char* action)
{
	if (((HE_ACTION_RECORD*) action)->f_70 < 0 || ((HE_ACTION_RECORD*) action)->f_ac.s32 <= 0) {
		he_FreeAction(action);
		return;
	}
	if ((action[0x78] & 4) == 0) {
		(((HE_ACTION_RECORD*) action)->f_ac.s32)--;
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(0, action);
	}
}
