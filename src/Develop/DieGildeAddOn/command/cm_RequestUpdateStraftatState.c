
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* ADDRESS: GOLD 0x004c5580 */
/* ADDRESS: GOLDTL 0x004c6040 */
/* ADDRESS: GOLDDE 0x004b3900 */
void cm_RequestUpdateStraftatState(int actorId, int targetId, int actionId, int mode)
{
	char buf[0x9c];

	buf[0] = 0x3c;
	*(int*) (buf + 0x10) = actorId;
	*(int*) (buf + 0x14) = targetId;
	*(int*) (buf + 0x18) = actionId;
	*(int*) (buf + 0x1c) = mode;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
