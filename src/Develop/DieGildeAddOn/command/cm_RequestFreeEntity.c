

#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b2b30 */
void __cdecl cm_RequestFreeEntity(unsigned short entityId)
{
	char buf[0x9c];

	buf[0] = cmdt_FREE;
	*(unsigned short*) (buf + 0x10) = entityId;
	cm_EnqueueClientPacket(buf);
}
