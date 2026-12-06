#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x0042c340 */
/* ADDRESS: GOLDTL 0x0042b280 */
/* ADDRESS: GOLDDE 0x00425630 */
int msx_FindStreamDriverIndex(int id)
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
