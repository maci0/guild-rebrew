

#include "Develop/DieGildeAddOn/command/command.h"
void __cdecl cm_PollCommandQueue(void);
int __cdecl cm_ExecCommand(void);

/* ADDRESS: GOLDDE 0x0051e1c0 */
void __cdecl cm_StepCommandQueue(void)
{
	cm_FlushCommandQueue();
	cm_PollCommandQueue();
	cm_ExecCommand();
}
