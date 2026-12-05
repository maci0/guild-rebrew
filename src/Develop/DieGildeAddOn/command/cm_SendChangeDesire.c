#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include <string.h>

#include "Develop/DieGildeAddOn/command/command_ids.h"
#pragma intrinsic(memcpy, memset)


/* ADDRESS: GOLDDE 0x004b2da0 */
void cm_SendChangeDesire(void)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_DESIRE;
	memcpy(buf + 0x10, &cm_SecondaryPacketDelta, sizeof(cm_SecondaryPacketDelta));
	cm_EnqueueClientPacket((struct pkt99*)buf);
}
