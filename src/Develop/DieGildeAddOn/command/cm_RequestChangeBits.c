#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c4a60 */
/* ADDRESS: GOLDTL 0x004c5420 */
/* ADDRESS: GOLDDETL 0x004b2de0 */
/* ADDRESS: GOLDDE 0x004c4a60 */
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_BITS;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = offset;
	*(int*) (buf + 0x18) = size;
	*(int*) (buf + 0x1c) = setMask;
	*(int*) (buf + 0x20) = clearMask;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
