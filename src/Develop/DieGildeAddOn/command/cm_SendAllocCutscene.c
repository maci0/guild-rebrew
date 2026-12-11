#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/command/command.h"

/* ADDRESS: GOLD 0x004c4fa0 */
int cm_SendAllocCutscene(void* source)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_CUTSCENE;
	cm_StageRawPacketPayload(0x114, source);
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
