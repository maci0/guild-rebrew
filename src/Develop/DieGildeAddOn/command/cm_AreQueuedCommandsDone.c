#include "Develop/client_types.h"

extern unsigned int cm_CommandSyncStart;
extern unsigned int cm_CommandSyncEnd;
#include "Develop/DieGildeAddOn/command/command_status_queue.h"

/* ADDRESS: GOLD 0x004c3b50 */
/* ADDRESS: GOLDTL 0x004c44c0 */
/* ADDRESS: GOLDDE 0x004b1ed0 */
int cm_AreQueuedCommandsDone(void)
{
	unsigned int i;
	unsigned int end;
	int r;

	i = cm_CommandSyncStart;
	end = cm_CommandSyncEnd;
	r = 1;
	while (i != end) {
		if (i >= end) {
			break;
		}
		if (cm_CommandStatusQueue[i & 0x7fff].f0 == 0) {
			return 0;
		}
		if (cm_CommandStatusQueue[i & 0x7fff].f0 == 2) {
			r = -1;
		}
		i++;
		if (i >= end) {
			break;
		}
	}
	return r;
}
