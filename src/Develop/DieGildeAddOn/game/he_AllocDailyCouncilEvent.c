#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);

/* ADDRESS: GOLDTL 0x0055ac00 */
/* ADDRESS: GOLDDE 0x00540eb0 */
void __cdecl he_AllocDailyCouncilEvent(char* e)
{
	if ((e[0x78] & 4) != 0) {
		return;
	}
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	if (((HE_ACTION_RECORD*) e)->f_56.u16 >= 0x11) {
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0x18, 0, 0);
	}
	((HE_ACTION_RECORD*) e)->f_56.u16 = 0x11;
	((HE_ACTION_RECORD*) e)->f_58 = 0;
	((HE_ACTION_RECORD*) e)->f_ac.s32 = 0;
	((HE_ACTION_RECORD*) e)->f_b0 = 0x1b;
	((HE_ACTION_RECORD*) e)->f_b4.s32 = -1;
	((HE_ACTION_RECORD*) e)->f_b8 = -1;
	((HE_ACTION_RECORD*) e)->f_84 = cm_SendSetHE(0, e);
}
