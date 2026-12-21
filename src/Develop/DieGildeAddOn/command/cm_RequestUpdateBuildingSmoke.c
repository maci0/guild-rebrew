#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* ADDRESS: GOLD 0x004c5840 */
/* ADDRESS: GOLDTL 0x004c6300 */
/* ADDRESS: GOLDDETL 0x004b3bc0 */
/* ADDRESS: GOLDDE 0x004c5840 */
void cm_RequestUpdateBuildingSmoke(int building_id)
{
	char buf[0x9c];

	buf[0] = 0x42;
	*(int*) (buf + 0x10) = building_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
