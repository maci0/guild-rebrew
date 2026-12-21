/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
/* clang-format on */
#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLD 0x004c60f0 */
/* ADDRESS: GOLDTL 0x004c6c70 */
/* ADDRESS: GOLDDETL 0x004b4470 */
/* ADDRESS: GOLDDE 0x004c60f0 */
void cm_RequestMoveSlot(char* source)
{
	char buf[0x9c];

	buf[0] = cmdt_MOVE_SLOT;
	memcpy(buf + 0x10, source, 0x19);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
