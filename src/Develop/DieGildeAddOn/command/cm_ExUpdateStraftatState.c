#include "Develop/DieGildeAddOn/command/cm_ex_update_straftat_state_cmd.h"
#include "Develop/DieGildeAddOn/command/command.h"

/* ADDRESS: GOLD 0x004cb210 */
/* ADDRESS: GOLDTL 0x004cbda0 */
/* ADDRESS: GOLDDETL 0x004b9580 */
/* ADDRESS: GOLDDE 0x004cb210 */
int cm_ExUpdateStraftatState(CM_EX_UPDATE_STRAFTAT_STATE_CMD* input, char* response)
{
	char b;

	b = 2;
	if (cm_UpdateStraftatState(input->actor_id, input->target_id, input->action_id, input->mode) > 0) {
		b = 1;
	}
	if (response != 0) {
		response[0] = b;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	return 0;
}
