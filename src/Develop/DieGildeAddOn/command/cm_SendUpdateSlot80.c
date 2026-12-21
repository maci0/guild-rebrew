#include <string.h>

#pragma intrinsic(memcpy, memset)

#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* Dispatch 0x3f -> cm_ExSetMarktSlot (ledger 2323). */
#define cmdt_EX_SET_MARKT_SLOT 0x3f

/* ADDRESS: GOLD 0x004c56d0 */
/* ADDRESS: GOLDTL 0x004c6190 */
/* ADDRESS: GOLDDETL 0x004b3a50 */
/* ADDRESS: GOLDDE 0x004c56d0 */
void cm_SendUpdateSlot80(char* data, char slot_kind)
{
	char buf[0x9c];

	buf[0] = cmdt_EX_SET_MARKT_SLOT;
	buf[0x10] = slot_kind;
	memcpy(buf + 0x11, data, 0x80);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
