


#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

typedef struct
{
	int v[9];
} Body9;
// SIZE 0x24

/* ADDRESS: GOLDDE 0x004b44f0 */
void __cdecl cm_SendAllocAlchemist(Body9* source)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_ALCHEMIST;
	*(Body9*) (buf + 0x10) = *source;
	cm_EnqueueClientPacket(buf);
}
