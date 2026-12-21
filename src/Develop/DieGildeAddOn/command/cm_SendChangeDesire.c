/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include <string.h>

#include "Develop/DieGildeAddOn/command/command_ids.h"
/* clang-format on */
#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLD 0x004c4a20 */
/* ADDRESS: GOLDTL 0x004c53e0 */
/* ADDRESS: GOLDDETL 0x004b2da0 */
/* ADDRESS: GOLDDE 0x004c4a20 */
void cm_SendChangeDesire(void)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_DESIRE;
	memcpy(buf + 0x10, &cm_SecondaryPacketDelta, sizeof(cm_SecondaryPacketDelta));
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
