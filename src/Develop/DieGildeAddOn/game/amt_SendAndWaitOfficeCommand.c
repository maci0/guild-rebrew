#include "Develop/DieGildeAddOn/command/command.h"
int amt_SendSameOfficeCommand(char*, int, int);
void cm_StepCommandQueue(void);

/* ADDRESS: GOLDDETL 0x005b8e30 */
/* ADDRESS: GOLDDE 0x005cb1e0 */
int amt_SendAndWaitOfficeCommand(char* entity, int firstEntity, int secondEntity)
{
	int handle;

	handle = amt_SendSameOfficeCommand(entity, firstEntity, secondEntity);
	if (handle != -1) {
		if (entity[2] == 6) {
			while (cm_GetCommandStatus(handle) == 0) {
				cm_StepCommandQueue();
			}
			return cm_GetCommandStatus(handle) != 2;
		}
		return 1;
	}
	return 0;
}
