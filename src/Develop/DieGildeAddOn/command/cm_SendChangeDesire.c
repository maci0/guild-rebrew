#include "Develop/DieGildeAddOn/command/command.h"
#include <string.h>

#include "Develop/DieGildeAddOn/command/command_ids.h"
#pragma intrinsic(memcpy, memset)

void cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b2da0 */
void cm_SendChangeDesire(void)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_DESIRE;
	memcpy(buf + 0x10, cm_SecondaryPacketDelta, 0x7c);
	cm_EnqueueClientPacket(buf);
}
