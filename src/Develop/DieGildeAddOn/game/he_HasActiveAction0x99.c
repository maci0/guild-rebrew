


#include "Develop/DieGildeAddOn/game/he_action_record.h"
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);

/* ADDRESS: GOLDDE 0x0055d770 */
int __cdecl he_HasActiveAction0x99(int k)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(1, 0, 0x99); r != 0; r = he_fn_Handlung()) {
		if (r->f_b0 == k) {
			return 1;
		}
	}
	return 0;
}
