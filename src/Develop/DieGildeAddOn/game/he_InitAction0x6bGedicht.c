/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDETL 0x0053c080 */
/* ADDRESS: GOLDDE 0x0054da20 */
void he_InitAction0x6bGedicht(char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(short*) (e + 0xac) = gm_GetGedichtCount();
		((HE_ACTION_RECORD*) e)->f_b4.s32 = -1;
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
	}
}
