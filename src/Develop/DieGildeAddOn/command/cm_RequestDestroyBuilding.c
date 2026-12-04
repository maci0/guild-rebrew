


#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b3890 */
void __cdecl cm_RequestDestroyBuilding(int value)
{
	char buf[0x9c];

	buf[0] = cmdt_DESTROY_BUILDING;
	*(int*) (buf + 0x10) = value;
	cm_EnqueueClientPacket(buf);
}
