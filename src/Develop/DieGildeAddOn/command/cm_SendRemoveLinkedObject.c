

#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLDDE 0x004b3390 */
void cm_SendRemoveLinkedObject(int entityId, int slotKind, int nodeId)
{
	char buf[0x9c];

	buf[0] = cmdt_REMOVE_LINKED_OBJECT;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = slotKind;
	*(int*) (buf + 0x18) = nodeId;
	cm_EnqueueClientPacket(buf);
}
