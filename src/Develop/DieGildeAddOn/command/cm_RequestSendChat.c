#include <string.h>

#pragma intrinsic(memcpy, memset)

#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLD 0x004c5aa0 */
/* ADDRESS: GOLDTL 0x004c6560 */
/* ADDRESS: GOLDDETL 0x004b3e20 */
/* ADDRESS: GOLDDE 0x004c5aa0 */
void cm_RequestSendChat(char* src)
{
	char buf[0x9c];
	char* p;

	p = buf;
	*p = 0x4b;
	memcpy(p + 0x10, src, 0x80);
	cm_EnqueueClientPacket(p);
}
