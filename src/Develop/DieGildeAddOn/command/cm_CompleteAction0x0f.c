#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);

/* ADDRESS: GOLD 0x005ae9c0 */
/* ADDRESS: GOLDTL 0x005b9fb0 */
/* ADDRESS: GOLDDETL 0x0059c7b0 */
/* ADDRESS: GOLDDE 0x005ae870 */
void cm_CompleteAction0x0f(char* e)
{
	char* p;

	for (p = he_StartHandlungSearch(1, 0, 0xf); p != 0; p = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) p)->f_ac.s32 == *(int*) (e + 2)) {
			*(pos14_7f4c00*) (p + 0x52) = gm_GameTime;
			cm_SendSetHE(-1, (unsigned char*) p);
			return;
		}
	}
}
