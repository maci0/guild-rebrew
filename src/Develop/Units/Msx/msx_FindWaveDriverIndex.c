#include "Develop/DieGildeAddOn/game/game_data.h"

#define MSX_WAVE_DRIVER_COUNT 16

/* ADDRESS: GOLDDE 0x004254d0 */
int msx_FindWaveDriverIndex(int waveDriver)
{
	int i;

	for (i = 0; i < MSX_WAVE_DRIVER_COUNT; i++) {
		if ((int) msx_WaveDrivers[i] == waveDriver) {
			return i;
		}
	}
	return -1;
}
