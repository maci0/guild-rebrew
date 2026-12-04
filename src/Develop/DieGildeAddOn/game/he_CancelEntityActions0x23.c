#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
char* __cdecl he_StartHandlungSearch(int, ...);
char* __cdecl he_fn_Handlung(void);

/* ADDRESS: GOLDDE 0x005570b0 */
void __cdecl he_CancelEntityActions0x23(char* a)
{
	char* u;

	for (u = he_StartHandlungSearch(1, 0, 0x23); u != 0; u = he_fn_Handlung()) {
		if ((u[0x78] & 3) && ((HE_ACTION_RECORD*) u)->f_b0 == *(int*) (a + 4)) {
			he_AbortActionIfFlag2(u);
		}
	}
}
