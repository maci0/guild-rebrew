#include "Develop/DieGildeAddOn/command/command.h"

/* ADDRESS: GOLDTL 0x004c59b0 */
void cm_RequestCreateCutscene(void* source)
{
	char buf[0x9c];

	buf[0] = 0x28;
	cm_StageRawPacketPayload(0x114, source);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLDTL 0x004c59e0 */
int cm_RequestAddCutsceneParticipant(int cutscene_id, int participant_id)
{
	char buf[0x9c];

	buf[0] = 0x29;
	*(int*) (buf + 0x10) = cutscene_id;
	*(int*) (buf + 0x14) = participant_id;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
