#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
/* ADDRESS: GOLDDETL 0x004b4240 */
/* ADDRESS: GOLDDE 0x004c5ec0 */
void cm_SendEntityLookup(int entity_id)
{
	char buf[0x9c];

	buf[0] = 0x57;
	*(int*) (buf + 0x10) = entity_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
