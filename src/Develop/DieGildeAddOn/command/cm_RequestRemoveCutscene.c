
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* ADDRESS: GOLD 0x004c5ef0 */
/* ADDRESS: GOLDTL 0x004c6a70 */
/* ADDRESS: GOLDDE 0x004b4270 */
void cm_RequestRemoveCutscene(int cutsceneId)
{
	char buf[0x9c];

	buf[0] = 0x58;
	*(int*) (buf + 0x10) = cutsceneId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
