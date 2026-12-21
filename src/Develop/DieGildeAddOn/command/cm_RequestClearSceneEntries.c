#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#include <string.h>

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLD 0x004cd610 */
/* ADDRESS: GOLDTL 0x004ce1d0 */
/* ADDRESS: GOLDDETL 0x004bb970 */
/* ADDRESS: GOLDDE 0x004cd610 */
void cm_RequestClearSceneEntries(void)
{
	char buf[0x9c];

	memset(buf + 0x10, 0, 0x80);
	*(int*) (buf + 0x10) = 0;
	buf[0] = 0x5f;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
