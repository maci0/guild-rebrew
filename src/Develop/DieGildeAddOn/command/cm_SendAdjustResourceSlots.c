#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
typedef struct CM_ADJUST_RESOURCE_SLOTS_BODY {
	int v[0x20];
} CM_ADJUST_RESOURCE_SLOTS_BODY;
/* SIZE 0x80 */

/* ADDRESS: GOLD 0x004c6260 */
/* ADDRESS: GOLDTL 0x004c6de0 */
/* ADDRESS: GOLDDETL 0x004b45e0 */
/* ADDRESS: GOLDDE 0x004c6260 */
void cm_SendAdjustResourceSlots(CM_ADJUST_RESOURCE_SLOTS_BODY* source)
{
	char buf[0x9c];

	buf[0] = 0x67;
	*(CM_ADJUST_RESOURCE_SLOTS_BODY*) (buf + 0x10) = *source;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
