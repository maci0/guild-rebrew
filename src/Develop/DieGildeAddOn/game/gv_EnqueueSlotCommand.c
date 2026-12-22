#include <string.h>

#pragma intrinsic(memcpy, memset)

void cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLD 0x004c60b0 */
/* ADDRESS: GOLDDETL 0x004b4430 */
/* ADDRESS: GOLDDE 0x004c60b0 */
void gv_EnqueueSlotCommand(char* data)
{
	char buf[0x9c];

	buf[0] = 0x60;
	memcpy(buf + 0x10, data, 0x1f);
	cm_EnqueueClientPacket(buf);
}
