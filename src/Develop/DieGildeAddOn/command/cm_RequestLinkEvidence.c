#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_link_evidence_cmd.h"

/* ADDRESS: GOLD 0x004c4ed0 */
/* ADDRESS: GOLDTL 0x004c58b0 */
/* ADDRESS: GOLDDETL 0x004b3250 */
/* ADDRESS: GOLDDE 0x004c4ed0 */
void cm_RequestLinkEvidence(int evidenceKey, int ownerId)
{
	char buf[0x9c];
	CM_LINK_EVIDENCE_CMD* packet;

	packet = (CM_LINK_EVIDENCE_CMD*) buf;
	packet->command_id = 0x24;
	packet->owner_id = ownerId;
	packet->key = evidenceKey;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
