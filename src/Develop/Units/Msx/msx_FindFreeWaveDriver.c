#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x004254b0 */
/* ADDRESS: GOLD 0x0042c1c0 */
/* ADDRESS: GOLDTL 0x0042b100 */
/* ADDRESS: GOLDDE 0x0042c1c0 */
int msx_FindFreeWaveDriver(void)
{
	int i;

	for (i = 0; i < 0x10; i++) {
		if (msx_WaveDrivers[i] == 0) {
			return i;
		}
	}
	return -1;
}
