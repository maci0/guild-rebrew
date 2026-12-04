#include "Develop/DieGildeAddOn/game/game_data.h"
extern int* msx_WaveDrivers[16];


/* ADDRESS: GOLD 0x0042c340 */
int __cdecl fcn_0042c340(int id)
{
	int i;
	int j;

	for (i = 0; i < 16; i++) {
		if (msx_WaveDrivers[i] != 0) {
			for (j = 0; j < msx_WaveDrivers[i][6]; j++) {
				if (msx_StreamHandles[i][j] == id) {
					return i;
				}
			}
		}
	}
	return -1;
}
