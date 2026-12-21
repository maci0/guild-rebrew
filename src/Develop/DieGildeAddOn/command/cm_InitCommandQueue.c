#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_status_queue.h" /* NOLINT(readability-duplicate-include): This source also compiles as a standalone translation unit. */
#include "Develop/client_types.h"
CLIENT_QUEUED_PACKET cm_CommandQueuePool[0x2000];
CLIENT_QUEUED_PACKET cm_RecvCommandSlot;

/* ADDRESS: GOLDTL 0x004c3e30 */
/* ADDRESS: GOLDDETL 0x004b18e0 */
/* ADDRESS: GOLDDE 0x004c3560 */
void cm_InitCommandQueue(void)
{
	int i;

	for (i = 0; i < 0x2000; i++) {
		cm_CommandQueuePool[i].type = 0;
		if (i == 0) {
			cm_CommandQueuePool[0].prev = 0;
		}
		else {
			cm_CommandQueuePool[i].prev = &cm_CommandQueuePool[i - 1];
		}
		if (i < 0x1fff) {
			cm_CommandQueuePool[i].next = &cm_CommandQueuePool[i + 1];
		}
		else {
			cm_CommandQueuePool[i].next = 0;
		}
	}
	cm_CommandQueueFreeHead = (char*) cm_CommandQueuePool;
	cm_CommandQueueHead = 0;
	cm_RecvCommandSlot.type = 0;
	cm_CommandTick = 0;
	cm_ClientPacketQueueHead = 0;
	for (i = 0; i < 0x8000; i++) {
		cm_CommandStatusQueue[i].sequence_id = -1;
		cm_CommandStatusQueue[i].status = 1;
	}
}
