


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

int __cdecl cm_GetCommandStatus(int);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x00536890 */
void __cdecl he_HandleAction0x4b(char* u)
{
	if (((HE_ACTION_RECORD*) u)->f_84 != -1 && cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_84) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) u)->f_84 = -1;
	switch (((HE_ACTION_RECORD*) u)->f_70) {
	case 0:
		if (u[0x78] & 2) {
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) u)->f_84 = cm_SendSetHE(-1, u);
		}
		break;
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	}
}
