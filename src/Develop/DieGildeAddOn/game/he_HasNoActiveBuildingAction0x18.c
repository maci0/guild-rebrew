

#include "Develop/DieGildeAddOn/game/he_action_record.h"
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);

int __cdecl he_HasNoActiveBuildingAction0x18(unsigned short* e, char* b)
{
	HE_ACTION_RECORD* r;

	for (r = he_StartHandlungSearch(2, 2, *e, 0, 0x18); r != 0; r = he_fn_Handlung()) {
		if (*(int*) (b + 4) == r->f_c4.s32) {
			return 0;
		}
	}
	return 1;
}
