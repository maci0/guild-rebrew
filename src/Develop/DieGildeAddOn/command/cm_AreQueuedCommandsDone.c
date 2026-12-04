


// SIZE 0xa
typedef struct {
	unsigned char state;
	char pad[9];
} Slot10;

extern unsigned int cm_CommandSyncStart;
extern unsigned int cm_CommandSyncEnd;
#include "Develop/client_types.h"
extern COMMAND_STATUS_SLOT cm_CommandStatusQueue[0x8000];

/* ADDRESS: GOLDDE 0x004b1ed0 */
int __cdecl cm_AreQueuedCommandsDone(void)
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
		if (((Slot10*)cm_CommandStatusQueue)[i & 0x7fff].state == 0) {
			return 0;
		}
		if (((Slot10*)cm_CommandStatusQueue)[i & 0x7fff].state == 2) {
			r = -1;
		}
		i++;
		if (i >= end) {
			break;
		}
	}
	return r;
}
