#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/net/net.h"
#include "Develop/client_types.h"

#pragma pack(push, 1)
/* Queue node (0x99 stride): type byte at +0, links at +0x91/+0x95.
 * Links sit 3 bytes before CLIENT_QUEUED_PACKET.prev/next (+0x94/+0x98);
 * cm_InitCommandQueuePool writes the same +0x91/+0x95 offsets. */
typedef struct CM_QUEUE_NODE_99 {
	unsigned char type;
	char pad[0x90];
	struct CM_QUEUE_NODE_99* prev;
	struct CM_QUEUE_NODE_99* next;
} CM_QUEUE_NODE_99;
#pragma pack(pop)
/* SIZE 0x99 */

extern int cm_SessionQuitEntityId;
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* game_data.h declares this for the other clients only. */
#if defined(REBREW_GOLD)
extern volatile int gm_GameTicks;
#endif
extern unsigned int cm_NextLocalTickDeadline;

/* ADDRESS: GOLD 0x004c3480 */
/* ADDRESS: GOLDTL 0x004c3d50 */
/* ADDRESS: GOLDDE 0x004b1800 */
void cm_ResetCommandQueue(void)
{
	int i;

	cm_SessionQuitEntityId = -1;
	for (i = 0; i < 0x2000; i++) {
		((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i].type = 0;
		if (i == 0) {
			((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[0].prev = 0;
		}
		else {
			((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i].prev = &((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i - 1];
		}
		if (i < 0x1fff) {
			((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i].next = &((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i + 1];
		}
		else {
			((CM_QUEUE_NODE_99*) cm_CommandQueuePool)[i].next = 0;
		}
	}
	cm_CommandQueueFreeHead = (char*) cm_CommandQueuePool;
	cm_CommandQueueHead = 0;
	cm_RecvCommandSlot.type = 0;
	cm_CommandTick = 0;
	cm_CommandQueueCount = 0;
	for (i = 0; i < 0x8000; i++) {
		cm_CommandStatusQueue[i].sequence_id = -1;
		cm_CommandStatusQueue[i].status = 1;
	}
	nt_RecvBuffer = (char*) &cm_RecvCommandSlot;
	cm_SendCommandQueueInit();
	if (cm_RecvSceneInitPacket() != 0) {
		nt_CloseClientConnection();
	}
	cm_NextLocalTickDeadline = gm_GameTicks;
}
