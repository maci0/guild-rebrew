#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/client_types.h"

/* ADDRESS: GOLD 0x004c3b10 */
/* ADDRESS: GOLDTL 0x004c4480 */
/* ADDRESS: GOLDDETL 0x004b1e90 */
/* ADDRESS: GOLDDE 0x004c3b10 */
int cm_GetCommandResult(int slot_idx)
{
	if (slot_idx >= 0 && slot_idx < 0x8000) {
		return cm_CommandStatusQueue[slot_idx].result;
	}
	return 0;
}
