#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLDTL 0x004c6ba0 */
/* ADDRESS: GOLD 0x004c6020 */
/* ADDRESS: GOLDDE 0x004b43a0 */
void cm_RequestModifyEntityLevel(int entityId, int index, int delta)
{
	char buf[0x9c];

	buf[0] = cmdt_MODIFY_STAT;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = index;
	*(int*) (buf + 0x18) = delta;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
