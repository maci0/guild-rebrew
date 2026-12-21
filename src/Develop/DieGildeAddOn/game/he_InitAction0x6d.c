/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDETL 0x0053c4c0 */
/* ADDRESS: GOLDDE 0x0054de60 */
void he_InitAction0x6d(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
		((HE_ACTION_RECORD*) e)->f_ac.s32 = 0;
		((HE_ACTION_RECORD*) e)->f_b0 = 0;
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
	}
}
