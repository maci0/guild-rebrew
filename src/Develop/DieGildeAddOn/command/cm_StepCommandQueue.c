#include "Develop/DieGildeAddOn/command/command.h"

/* cm_PollCommandQueue defined in cm_PollCommandQueue.c; cm_ExecCommand in
 * cm_IsQueuedCommandComplete.c. No canonical header declares them. */
int cm_PollCommandQueue(void);
int cm_ExecCommand(void);

/* ADDRESS: GOLD 0x0052fe30 */
/* ADDRESS: GOLDTL 0x00535960 */
/* ADDRESS: GOLDDETL 0x0051e1c0 */
/* ADDRESS: GOLDDE 0x0052fe00 */
void cm_StepCommandQueue(void)
{
	cm_FlushCommandQueue();
	cm_PollCommandQueue();
	cm_ExecCommand();
}
