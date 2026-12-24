#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLDTL 0x004c5980 */
/* ADDRESS: GOLDDETL 0x004b3320 */
/* ADDRESS: GOLD 0x004c4fa0 */
/* ADDRESS: GOLDDE 0x004c4fa0 */
int cm_EnqueueStagedPacket(void* data)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_CUTSCENE;
	cm_StageRawPacketPayload(0x114, data);
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}
