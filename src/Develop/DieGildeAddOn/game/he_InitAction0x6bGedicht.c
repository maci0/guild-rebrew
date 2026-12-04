// SIZE 0xe

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

int __cdecl cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDE 0x0053c080 */
void __cdecl he_InitAction0x6bGedicht(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(short*) (e + 0xac) = gm_GetGedichtCount();
		((HE_ACTION_RECORD*) e)->f_b4.s32 = -1;
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
		((HE_ACTION_RECORD*) e)->f_84 = cm_SendSetHE(0, e);
	}
}
