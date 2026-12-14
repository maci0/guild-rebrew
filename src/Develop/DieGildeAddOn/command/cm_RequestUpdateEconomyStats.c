#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c5800 */
/* ADDRESS: GOLDTL 0x004c62c0 */
/* ADDRESS: GOLDDE 0x004b3b80 */
void cm_RequestUpdateEconomyStats(void* src)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	pkt->type = 0x41;
	memcpy(pkt->data, src, 0x3a);
	cm_EnqueueClientPacket(pkt);
}
