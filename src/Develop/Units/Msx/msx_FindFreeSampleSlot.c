#include "Develop/DieGildeAddOn/game/game_data.h"
int msx_FindWaveDriverIndex(char*);

/* ADDRESS: GOLD 0x0042c200 */
/* ADDRESS: GOLDDE 0x004254f0 */
/* ADDRESS: GOLDTL 0x0042b140 */
int msx_FindFreeSampleSlot(char* audioDevice)
{
	int i;
	int j;

	i = msx_FindWaveDriverIndex(audioDevice);
	if (i >= 0 && *(int*) (audioDevice + 0x14) < *(int*) (audioDevice + 0x18)) {
		for (j = 0; j < *(int*) (audioDevice + 0x18); j++) {
			if (msx_SampleHandles[i][j] == 0) {
				return j;
			}
		}
	}
	return -1;
}
