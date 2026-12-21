#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
/* ADDRESS: GOLD 0x004c5460 */
/* ADDRESS: GOLDTL 0x004c5f20 */
/* ADDRESS: GOLDDETL 0x004b37e0 */
/* ADDRESS: GOLDDE 0x004c5460 */
void cm_RequestUseGate(int actorId, int buildingId, int value)
{
	char buf[0x9c];

	buf[0] = 0x36;
	*(int*) (buf + 0x10) = actorId;
	*(int*) (buf + 0x14) = buildingId;
	*(int*) (buf + 0x18) = value;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
