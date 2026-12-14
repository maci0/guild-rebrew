extern volatile int gm_GameTicks;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/command.h"

int cm_PollCommandQueue(void);

/* ADDRESS: GOLD 0x004c4030 */
/* ADDRESS: GOLDTL 0x004c49a0 */
/* ADDRESS: GOLDDE 0x004b23b0 */
char* cm_WaitForQueuedCommand(char kind, int timeout)
{
	unsigned int end;
	CLIENT_QUEUED_PACKET* p;

	end = (unsigned int)gm_GameTicks + timeout;
	while ((unsigned int)gm_GameTicks < end) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		for (p = (CLIENT_QUEUED_PACKET*) cm_CommandQueueHead; p != 0; p = p->next) {
			if (p->type == kind) {
				return (char*) p;
			}
		}
	}
	return 0;
}
