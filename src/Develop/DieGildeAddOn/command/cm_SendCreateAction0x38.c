#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
/* ADDRESS: GOLD 0x004c5260 */
/* ADDRESS: GOLDTL 0x004c5d20 */
/* ADDRESS: GOLDDE 0x004b35e0 */
void cm_SendCreateAction0x38(int actor_id, int target_id)
{
	char buf[0x9c];

	buf[0] = 0x33;
	*(int*) (buf + 0x10) = actor_id;
	*(int*) (buf + 0x14) = target_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
