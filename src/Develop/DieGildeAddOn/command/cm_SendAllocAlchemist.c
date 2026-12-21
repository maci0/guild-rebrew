#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

typedef struct CM_ALLOC_ALCHEMIST_BODY {
	int payload[9];
} CM_ALLOC_ALCHEMIST_BODY;
/* SIZE 0x24 */

/* ADDRESS: GOLDDETL 0x004b44f0 */
/* ADDRESS: GOLDDE 0x004c6170 */
void cm_SendAllocAlchemist(CM_ALLOC_ALCHEMIST_BODY* source)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_ALCHEMIST;
	*(CM_ALLOC_ALCHEMIST_BODY*) (buf + 0x10) = *source;
	cm_EnqueueClientPacket(buf);
}
