


#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b2b60 */
void __cdecl cm_RequestMoveCredits(int dst_id, int src_id, char kind, int amount)
{
	char buf[0x9c];

	buf[0] = cmdt_MOVE_CREDITS;
	*(int*) (buf + 0x10) = dst_id;
	*(int*) (buf + 0x14) = src_id;
	buf[0x1c] = kind;
	*(int*) (buf + 0x1d) = amount;
	cm_EnqueueClientPacket(buf);
}
