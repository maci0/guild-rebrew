#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* Dispatch 0x58 -> cut_RemoveCutsceneCommand (ledger 1897). */
#define cmdt_REMOVE_CUTSCENE 0x58

/* ADDRESS: GOLD 0x004c5ef0 */
/* ADDRESS: GOLDTL 0x004c6a70 */
/* ADDRESS: GOLDDETL 0x004b4270 */
/* ADDRESS: GOLDDE 0x004c5ef0 */
void cm_RequestRemoveCutscene(int cutsceneId)
{
	char buf[0x9c];

	buf[0] = cmdt_REMOVE_CUTSCENE;
	*(int*) (buf + 0x10) = cutsceneId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
