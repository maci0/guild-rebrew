#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

#include <string.h>
#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLD 0x004c49e0 */
/* ADDRESS: GOLDTL 0x004c53a0 */
/* ADDRESS: GOLDDETL 0x004b2d60 */
/* ADDRESS: GOLDDE 0x004c49e0 */
void cm_SendSetAttribute(void)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_ATTRIBUTE;
	memcpy(buf + 0x10, &cm_AttributePacketData, sizeof(cm_AttributePacketData));
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
