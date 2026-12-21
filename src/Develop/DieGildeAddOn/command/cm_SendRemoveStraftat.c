#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* ADDRESS: GOLD 0x004c4e90 */
/* ADDRESS: GOLDTL 0x004c5870 */
/* ADDRESS: GOLDDETL 0x004b3210 */
/* ADDRESS: GOLDDE 0x004c4e90 */
int cm_SendRemoveStraftat(int crime_id, int entity_id)
{
	char buf[0x9c];

	buf[0] = 0x23;
	*(int*) (buf + 0x10) = crime_id;
	*(int*) (buf + 0x14) = entity_id;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
