#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/msx_dig_driver.h"

/* ADDRESS: GOLDDETL 0x00424f90 */
/* ADDRESS: GOLD 0x0042bca0 */
/* ADDRESS: GOLDTL 0x0042a760 */
/* ADDRESS: GOLDDE 0x0042bca0 */
int msx_ReleaseAllWaveSamples(void)
{
	int release_result = 0;
	int driver_index;
	int sample_index;

	if (msx_Initialized != 0) {
		for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
			 driver_index++) {
			if (msx_WaveDrivers[driver_index] != 0) {
				for (sample_index = 0;
					 sample_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
					 sample_index++) {
					if (msx_SampleHandles[driver_index][sample_index] != 0 &&
						msx_ReleaseSampleHandle(msx_SampleHandles[driver_index][sample_index]) == -1) {
						release_result = -1;
					}
				}
			}
		}
	}
	else {
		release_result = -1;
	}
	return release_result;
}
