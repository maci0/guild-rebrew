#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLD 0x004c9090 */
/* ADDRESS: GOLDTL 0x004c9c30 */
/* ADDRESS: GOLDDETL 0x004b7410 */
/* ADDRESS: GOLDDE 0x004c9090 */
int cm_ExRemoveStraftat(char* request, char* output)
{
	switch (gs_RemoveStraftat(*(int*) (request + 0x10), *(int*) (request + 0x14))) {
	case 1:
		return 1;
	case 2:
		return 2;
	case 3:
		return 3;
	}
	if (output != 0) {
		*output = 1;
	}
	return 0;
}
