#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/client_types.h"

/* ADDRESS: GOLD 0x004c3ae0 */
/* ADDRESS: GOLDTL 0x004c4450 */
/* ADDRESS: GOLDDETL 0x004b1e60 */
/* ADDRESS: GOLDDE 0x004c3ae0 */
int cm_GetCommandStatus(int command_handle)
{
	if (command_handle >= 0 && command_handle < 0x8000) {
		return (unsigned char) cm_CommandStatusQueue[command_handle].status;
	}
	return -1;
}
