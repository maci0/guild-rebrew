#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* ADDRESS: GOLD 0x004c5d00 */
/* ADDRESS: GOLDTL 0x004c6880 */
/* ADDRESS: GOLDDETL 0x004b4080 */
/* ADDRESS: GOLDDE 0x004c5d00 */
void cm_RequestReduceLifespan(int entityId, int amount, int flag)
{
	char buf[0x9c];

	buf[0] = 0x52;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = amount;
	*(int*) (buf + 0x18) = flag;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
