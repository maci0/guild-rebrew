


#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* ADDRESS: GOLD 0x004c5540 */
/* ADDRESS: GOLDTL 0x004c6000 */
/* ADDRESS: GOLDDE 0x004b38c0 */
void cm_RequestSetWohnsitz(int entity_id, int building_id)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_WOHNSITZ;
	*(int*) (buf + 0x14) = entity_id;
	*(int*) (buf + 0x10) = building_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
