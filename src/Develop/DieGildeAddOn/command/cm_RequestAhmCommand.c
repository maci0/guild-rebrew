

#include "Develop/DieGildeAddOn/command/command_ids.h"
void cm_EnqueueClientPacket(void*);

typedef struct {
	int v[6];
} CM_AHM_COMMAND_BODY;
/* SIZE 0x18 */

/* ADDRESS: GOLDDE 0x004b4530 */
void cm_RequestAhmCommand(CM_AHM_COMMAND_BODY* source)
{
	char buf[0x9c];

	buf[0] = cmdt_SIM_SPECIAL_ACTION;
	*(CM_AHM_COMMAND_BODY*) (buf + 0x10) = *source;
	cm_EnqueueClientPacket(buf);
}
