#include <string.h>

#pragma intrinsic(memcpy, memset)

#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLD 0x004c56d0 */
/* ADDRESS: GOLDTL 0x004c6190 */
/* ADDRESS: GOLDDE 0x004b3a50 */
void cm_SendUpdateSlot80(char* data, char slot_kind)
{
	char buf[0x9c];

	buf[0] = 0x3f;
	buf[0x10] = slot_kind;
	memcpy(buf + 0x11, data, 0x80);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
