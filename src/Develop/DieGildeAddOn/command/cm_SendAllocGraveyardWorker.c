#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

#include <string.h>
#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLD 0x004c6130 */
/* ADDRESS: GOLDTL 0x004c6cb0 */
/* ADDRESS: GOLDDETL 0x004b44b0 */
/* ADDRESS: GOLDDE 0x004c6130 */
void cm_SendAllocGraveyardWorker(char* source)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_GRAVEYARD_WORKER;
	memcpy(buf + 0x10, source, 0x19);
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
