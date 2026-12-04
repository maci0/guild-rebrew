


#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b2ce0 */
void __cdecl cm_RequestClearLagerslot(int entity_id, unsigned short item_id)
{
	char buf[0x9c];

	buf[0] = cmdt_CLEAR_LAGERSLOT;
	*(int*) (buf + 0x10) = entity_id;
	*(unsigned short*) (buf + 0x14) = item_id;
	cm_EnqueueClientPacket(buf);
}
