#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
/* ADDRESS: GOLD 0x004c4fd0 */
/* ADDRESS: GOLDTL 0x004c5a20 */
/* ADDRESS: GOLDDE 0x004b3350 */
void cm_RequestRemoveCutsceneParticipant(int cutsceneId, int participantId)
{
	char buf[0x9c];

	buf[0] = 0x2a;
	*(int*) (buf + 0x10) = cutsceneId;
	*(int*) (buf + 0x14) = participantId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
