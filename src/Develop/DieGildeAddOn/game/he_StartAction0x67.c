





// SIZE 0xe

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

void __cdecl gm_AddTime(char*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDE 0x0053aed0 */
void __cdecl he_StartPacht(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
		gm_AddTime(e + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) e)->f_56.s16 = 9;
		((HE_ACTION_RECORD*) e)->f_58 = 0;
		((HE_ACTION_RECORD*) e)->f_84 = cm_SendSetHE(0, e);
	}
}
