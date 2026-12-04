

#include "Develop/DieGildeAddOn/game/he_action_record.h"
char* __cdecl he_fn_Handlung(void);

char* __cdecl he_FindAction0x18ByActor(char* b)
{
	char* r;

	for (r = he_fn_Handlung(); r != 0 && *r == 0x18; r = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) r)->f_c4.s32 == *(int*) (b + 4)) {
			return r;
		}
	}
	return 0;
}
