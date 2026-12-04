#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

extern void __cdecl he_FreeAction(void* a0);
extern void __cdecl gm_AddTime(unsigned int* p, int a, int b, int c);
extern int __cdecl cm_SendSetHE(int a, void* b);


/* ADDRESS: GOLDTL 0x005511a0 */
/* ADDRESS: GOLDDE 0x00537590 */
void __cdecl he_RunAction0x5a(char* a0)
{
	int state;

	state = ((HE_ACTION_RECORD*) a0)->f_70;
	if (state >= -2) {
		if (state >= 0) {
			if (state == 0) {
				if ((((HE_ACTION_RECORD*) a0)->flags.u8 & 2) != 0) {
					*(pos14_7f4c00*)(a0 + 0x52) = gm_GameTime;
					gm_AddTime((unsigned int*)(a0 + 0x52), 0, 2, 0);
					((HE_ACTION_RECORD*) a0)->f_84 = cm_SendSetHE(-1, a0);
				}
			}
		} else {
			he_FreeAction(a0);
		}
	}
}
