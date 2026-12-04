


#include "Develop/DieGildeAddOn/game/he_action_record.h"
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);

/* ADDRESS: GOLDDE 0x005422f0 */
int __cdecl he_HasNoActiveAction0x62(char* a)
{
	HE_ACTION_RECORD* r;

	if (a != 0) {
		for (r = he_StartHandlungSearch(1, 0, 0x62); r != 0; r = he_fn_Handlung()) {
			if (r->f_b0 == *(int*) (a + 1) && r->f_b8 == 1) {
				return 0;
			}
		}
	}
	return 1;
}
