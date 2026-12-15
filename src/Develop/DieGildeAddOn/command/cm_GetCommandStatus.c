#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/client_types.h"

/* ADDRESS: GOLD 0x004c3ae0 */
/* ADDRESS: GOLDTL 0x004c4450 */
/* ADDRESS: GOLDDE 0x004b1e60 */
int cm_GetCommandStatus(int i)
{
	if (i >= 0 && i < 0x8000) {
		return (unsigned char) cm_CommandStatusQueue[i].status;
	}
	return -1;
}
