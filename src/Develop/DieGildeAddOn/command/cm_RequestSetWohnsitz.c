


#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b38c0 */
void __cdecl cm_RequestSetWohnsitz(int entity_id, int building_id)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_WOHNSITZ;
	*(int*) (buf + 0x14) = entity_id;
	*(int*) (buf + 0x10) = building_id;
	cm_EnqueueClientPacket(buf);
}
