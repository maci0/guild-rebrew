#include "Develop/DieGildeAddOn/game/game_data.h"
int msx_FindWaveDriverIndex(char*);

/* ADDRESS: GOLD 0x0042c240 */
/* ADDRESS: GOLDDE 0x00425530 */
/* ADDRESS: GOLDTL 0x0042b180 */
int msx_FindFreeStreamSlot(char* context)
{
	int i;
	int j;

	i = msx_FindWaveDriverIndex(context);
	if (i >= 0 && *(int*) (context + 0x14) < *(int*) (context + 0x18)) {
		for (j = 0; j < *(int*) (context + 0x18); j++) {
			if (msx_StreamHandles[i][j] == 0) {
				return j;
			}
		}
	}
	return -1;
}
