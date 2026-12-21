#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c47b0 */
/* ADDRESS: GOLDTL 0x004c5120 */
/* ADDRESS: GOLDDETL 0x004b2b30 */
/* ADDRESS: GOLDDE 0x004c47b0 */
void cm_RequestFreeEntity(unsigned short entityId)
{
	char buf[0x9c];

	buf[0] = cmdt_FREE;
	*(unsigned short*) (buf + 0x10) = entityId;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
