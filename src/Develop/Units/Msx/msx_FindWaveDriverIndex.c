#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x004254d0 */
/* ADDRESS: GOLD 0x0042c1e0 */
/* ADDRESS: GOLDTL 0x0042b120 */
/* ADDRESS: GOLDDE 0x0042c1e0 */
int msx_FindWaveDriverIndex(int wave_driver_address)
{
	int driver_index;

	for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
		 driver_index++) {
		if ((int) msx_WaveDrivers[driver_index] == wave_driver_address) {
			return driver_index;
		}
	}
	return -1;
}
