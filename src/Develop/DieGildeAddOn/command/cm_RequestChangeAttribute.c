#include "Develop/DieGildeAddOn/command/command_ids.h"
extern char cm_AttributePacketData[];
extern char cm_AttributePacketData[];



#include <string.h>

#pragma intrinsic(memcpy, memset)

void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b2d20 */
void __cdecl cm_RequestChangeAttribute(void)
{
	char buf[0x9c];

	buf[0] = cmdt_CHANGE_ATTRIBUTE;
	memcpy(buf + 0x10, cm_AttributePacketData, 0x7c);
	cm_EnqueueClientPacket(buf);
}
