


#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

typedef struct
{
	int v[6];
} Body6;
// SIZE 0x18

/* ADDRESS: GOLDDE 0x004b4530 */
void __cdecl cm_RequestAhmCommand(Body6* source)
{
	char buf[0x9c];

	buf[0] = cmdt_SIM_SPECIAL_ACTION;
	*(Body6*) (buf + 0x10) = *source;
	cm_EnqueueClientPacket(buf);
}
