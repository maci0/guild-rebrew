#include "Develop/DieGildeAddOn/game/he_action_record.h"
int __cdecl cm_SendSetHE(int, char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;




char* __cdecl he_StartHandlungSearch(int, int, int, ...);
char* __cdecl he_fn_Handlung(void);

/* ADDRESS: GOLDDE 0x00537d50 */
void __cdecl he_AllocApTraitAction(char* action)
{
	char* existing;

	for (existing = he_StartHandlungSearch(2, 0, 0x5f, 2, ((HE_ACTION_RECORD*) action)->house); existing != 0; existing = he_fn_Handlung()) {
		if (existing != action) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(-1, action);
			return;
		}
	}
	((HE_ACTION_RECORD*) action)->f_70 = 0;
	action[0xba] = 0;
}
