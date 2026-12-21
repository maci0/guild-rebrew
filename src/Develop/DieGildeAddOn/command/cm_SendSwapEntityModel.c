#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#include <string.h>
#pragma intrinsic(strlen, strcpy, strcat)

/* ADDRESS: GOLD 0x004c5690 */
/* ADDRESS: GOLDTL 0x004c6150 */
/* ADDRESS: GOLDDETL 0x004b3a10 */
/* ADDRESS: GOLDDE 0x004c5690 */
void cm_SendSwapEntityModel(int entityId, char* modelName)
{
	char buf[0x9c];

	*(int*) (buf + 0x10) = entityId;
	buf[0] = 0x3e;
	strcpy(buf + 0x14, modelName);
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
