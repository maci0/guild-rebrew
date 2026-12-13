


#include <string.h>

#include "Develop/DieGildeAddOn/command/command_ids.h"
#pragma intrinsic(memcpy, memset)

void cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLD 0x004c60f0 */
/* ADDRESS: GOLDTL 0x004c6c70 */
/* ADDRESS: GOLDDE 0x004b4470 */
void cm_RequestMoveSlot(char* source)
{
	char buf[0x9c];

	buf[0] = cmdt_MOVE_SLOT;
	memcpy(buf + 0x10, source, 0x19);
	cm_EnqueueClientPacket(buf);
}
