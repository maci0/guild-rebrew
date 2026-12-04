


#include <string.h>

#pragma intrinsic(memcpy, memset)

void cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b44b0 */
void cm_SendAllocGraveyardWorker(char* source)
{
	char buf[0x9c];

	buf[0] = 0x62;
	memcpy(buf + 0x10, source, 0x19);
	cm_EnqueueClientPacket(buf);
}
