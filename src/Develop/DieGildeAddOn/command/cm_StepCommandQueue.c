

#include "Develop/DieGildeAddOn/command/command.h"
void cm_PollCommandQueue(void);
int cm_ExecCommand(void);

/* ADDRESS: GOLDDE 0x0051e1c0 */
void cm_StepCommandQueue(void)
{
	cm_FlushCommandQueue();
	cm_PollCommandQueue();
	cm_ExecCommand();
}
