#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"


/* ADDRESS: GOLDTL 0x004c3fa0 */
/* ADDRESS: GOLDDE 0x004b19b0 */
int __cdecl cm_RecvSceneInitPacket(void)
{
	char* p;

	p = cm_WaitForQueuedCommand(3, 0x165);
	if (p == 0)
		return 1;
	if (*(unsigned int*) (p + 0x10) != 0xa03ef57c)
		return 1;
	d3_InitSceneState(*(int*) (p + 0x14), *(int*) (p + 0x18));
	cm_RecycleCommandQueueNode(p);
	return 0;
}
