#include "Develop/DieGildeAddOn/command/command.h"
#include <string.h>

#include "Develop/DieGildeAddOn/command/command_ids.h"
#pragma intrinsic(memcpy, memset)

void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b2d60 */
void __cdecl cm_SendSetAttribute(void)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_ATTRIBUTE;
	memcpy(buf + 0x10, cm_AttributePacketData, 0x7c);
	cm_EnqueueClientPacket(buf);
}
