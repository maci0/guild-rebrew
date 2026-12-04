#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/command.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

int __cdecl he_fn_Handlung(void);
struct unit* __cdecl he_StartHandlungSearch(int n, ...);

/* ADDRESS: GOLDTL 0x00551650 */
/* ADDRESS: GOLDDE 0x00537a00 */
void __cdecl he_AllocLevelTraining(char* e)
{
	int entry;

	entry = (int) he_StartHandlungSearch(2, 0, 0x5e, 2, (unsigned int) ((HE_ACTION_RECORD*) e)->house);
	while (entry != 0) {
		if (entry != (int) e) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->f_84 = cm_SendSetHE(-1, (unsigned char*) e);
			return;
		}
		entry = he_fn_Handlung();
	}
	((HE_ACTION_RECORD*) e)->f_70 = 0;
	e[0xb8] = 0;
	((HE_ACTION_RECORD*) e)->f_84 = cm_SendSetHE(0, (unsigned char*) e);
}
