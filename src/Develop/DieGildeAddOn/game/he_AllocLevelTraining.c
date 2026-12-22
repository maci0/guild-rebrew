#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int he_fn_Handlung(void);
struct unit* he_StartHandlungSearch(int n, ...);

/* ADDRESS: GOLDTL 0x00551650 */
/* ADDRESS: GOLDDETL 0x00537a00 */
/* ADDRESS: GOLDDE 0x005493a0 */
/* ADDRESS: GOLD 0x005495f0 */
void he_AllocLevelTraining(char* e)
{
	int entry;

	entry = (int) he_StartHandlungSearch(2, 0, 0x5e, 2, (unsigned int) ((HE_ACTION_RECORD*) e)->house);
	while (entry != 0) {
		if (entry != (int) e) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, (unsigned char*) e);
			return;
		}
		entry = he_fn_Handlung();
	}
	((HE_ACTION_RECORD*) e)->action_state = 0;
	e[0xb8] = 0;
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, (unsigned char*) e);
}
