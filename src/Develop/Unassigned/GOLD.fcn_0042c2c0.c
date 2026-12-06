#include "Develop/DieGildeAddOn/game/game_data.h"
extern int* msx_WaveDrivers[16];
/* ADDRESS: GOLD 0x0042c2c0 */

int msx_FindStreamIndexGold(int streamHandle)
{
	int i;
	int j;

	for (i = 0; i < 0x10; i++) {
		if (msx_WaveDrivers[i] != 0) {
			for (j = 0; j < msx_WaveDrivers[i][6]; j++) {
				if (msx_StreamHandles[i][j] == streamHandle) {
					return j;
				}
			}
		}
	}
	return -1;
}
