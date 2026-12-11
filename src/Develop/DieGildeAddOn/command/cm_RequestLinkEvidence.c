
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* ADDRESS: GOLD 0x004c4ed0 */
/* ADDRESS: GOLDTL 0x004c58b0 */
/* ADDRESS: GOLDDE 0x004b3250 */
void cm_RequestLinkEvidence(int evidenceKey, int ownerId)
{
	char buf[0x9c];

	buf[0] = 0x24;
	*(int*) (buf + 0x14) = ownerId;
	*(int*) (buf + 0x10) = evidenceKey;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
