#include "Develop/DieGildeAddOn/command/command.h"

/* ADDRESS: GOLDTL 0x004c59b0 */
void cm_RequestCreateCutscene(void* source)
{
	char buf[0x9c];

	buf[0] = 0x28;
	cm_StageRawPacketPayload(0x114, source);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
