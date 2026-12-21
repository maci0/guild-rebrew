#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

typedef struct {
	int v[0xa];
} SCHEDULER_STATE_CMD;
/* SIZE 0x28 */

/* ADDRESS: GOLD 0x004c5e80 */
/* ADDRESS: GOLDTL 0x004c6a00 */
/* ADDRESS: GOLDDETL 0x004b4200 */
/* ADDRESS: GOLDDE 0x004c5e80 */
void cm_SendRandomEventState(SCHEDULER_STATE_CMD* body)
{
	char buf[0x9c];

	buf[0] = cmdt_COND_WRITE2;
	*(SCHEDULER_STATE_CMD*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
