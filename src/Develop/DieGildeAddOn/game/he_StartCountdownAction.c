#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
/* ADDRESS: GOLD 0x00552730 */
/* ADDRESS: GOLDTL 0x0055a820 */
/* ADDRESS: GOLDDETL 0x00540b10 */
/* ADDRESS: GOLDDE 0x005524e0 */
void he_StartCountdownAction(unsigned char* e)
{
	if ((e[0x78] & 4) == 0) {
		*(pos14_7f4c00*) (e + 0x52) = *(pos14_7f4c00*) (e + 0x44);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
	}
}
