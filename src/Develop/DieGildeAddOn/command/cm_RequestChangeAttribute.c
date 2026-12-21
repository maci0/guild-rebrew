#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

#include <string.h>
#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLD 0x004c49a0 */
/* ADDRESS: GOLDTL 0x004c5360 */
/* ADDRESS: GOLDDETL 0x004b2d20 */
/* ADDRESS: GOLDDE 0x004c49a0 */
void cm_RequestChangeAttribute(void)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_ATTRIBUTE;
	memcpy(buf + 0x10, &cm_AttributePacketData, sizeof(cm_AttributePacketData));
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
