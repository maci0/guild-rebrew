#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_participant_cmd.h"
/* ADDRESS: GOLD 0x004c4fd0 */
/* ADDRESS: GOLDTL 0x004c5a20 */
/* ADDRESS: GOLDDETL 0x004b3350 */
/* ADDRESS: GOLDDE 0x004c4fd0 */
void cm_RequestRemoveCutsceneParticipant(int cutsceneId, int participantId)
{
	char buf[0x9c];
	CM_CUTSCENE_PARTICIPANT_CMD* buf_record = (CM_CUTSCENE_PARTICIPANT_CMD*) buf;

	buf[0] = 0x2a;
	buf_record->cutscene_id = cutsceneId;
	buf_record->participant_id = participantId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
