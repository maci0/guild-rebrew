#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/cm_clear_evidence_link_cmd.h"

/* ADDRESS: GOLD 0x004c4f10 */
/* ADDRESS: GOLDTL 0x004c58f0 */
/* ADDRESS: GOLDDETL 0x004b3290 */
/* ADDRESS: GOLDDE 0x004c4f10 */
void cm_RequestClearEvidenceLink(int key, int owner, int unused)
{
	CM_CLEAR_EVIDENCE_LINK_CMD buf;

	buf.owner_id = owner;
	buf.pad_0[0] = 0x25;
	buf.key = key;
	*(int*) buf.pad_18 = unused;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &buf);
}
