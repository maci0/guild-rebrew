#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c4fa0 */
/* ADDRESS: GOLDDE 0x004c4fa0 */
int cm_EnqueueStagedPacket(void* source)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_CUTSCENE;
	cm_StageRawPacketPayload(0x114, source);
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
