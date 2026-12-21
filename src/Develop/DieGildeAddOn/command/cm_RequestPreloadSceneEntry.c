#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#include <string.h>

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLD 0x004cd820 */
/* ADDRESS: GOLDTL 0x004ce3e0 */
/* ADDRESS: GOLDDETL 0x004bbb80 */
/* ADDRESS: GOLDDE 0x004cd820 */
void cm_RequestPreloadSceneEntry(int entryId)
{
	char buf[0x9c];

	memset(buf + 0x10, 0, 0x80);
	buf[0] = 0x5f;
	*(int*) (buf + 0x10) = 5;
	*(int*) (buf + 0x14) = entryId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
