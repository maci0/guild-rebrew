#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c5010 */
/* ADDRESS: GOLDTL 0x004c5a60 */
/* ADDRESS: GOLDDETL 0x004b3390 */
/* ADDRESS: GOLDDE 0x004c5010 */
void cm_SendRemoveLinkedObject(int entityId, int slotKind, int nodeId)
{
	char buf[0x9c];

	buf[0] = cmdt_REMOVE_LINKED_OBJECT;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = slotKind;
	*(int*) (buf + 0x18) = nodeId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
