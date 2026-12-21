#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004c6a60 */
/* ADDRESS: GOLDTL 0x004c7600 */
/* ADDRESS: GOLDDETL 0x004b4de0 */
/* ADDRESS: GOLDDE 0x004c6a60 */
int cm_OrCommandFlags(unsigned char* command, char* result)
{
	nt_NetSyncFlags |= command[0x10];
	if (result != 0) {
		*result = 1;
	}
	return 0;
}
