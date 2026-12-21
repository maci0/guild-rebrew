#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

#include <string.h>

/* Opcode 0x41; cmdt_UPDATE_ECONOMY_STATS belongs in command_ids.h. */
#define cmdt_UPDATE_ECONOMY_STATS 0x41

/* ADDRESS: GOLD 0x004c5800 */
/* ADDRESS: GOLDTL 0x004c62c0 */
/* ADDRESS: GOLDDETL 0x004b3b80 */
/* ADDRESS: GOLDDE 0x004c5800 */
void cm_RequestUpdateEconomyStats(void* src)
{
	char buf[0x9c];
	CLIENT_QUEUED_PACKET* pkt;

	pkt = (CLIENT_QUEUED_PACKET*) buf;
	pkt->type = cmdt_UPDATE_ECONOMY_STATS;
	memcpy(pkt->data, src, 0x3a);
	cm_EnqueueClientPacket(pkt);
}
