#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/msx_dig_driver.h"

/* ADDRESS: GOLDTL 0x0042a700 */
int msx_ReleaseWaveDriverSamples(int wave_driver_address)
{
	int driver_index;
	int sample_index;
	int sample_handle_or_result;
	int release_result = 0;

	if (msx_Initialized != 0) {
		driver_index = msx_FindWaveDriverIndex(wave_driver_address);
		if (driver_index >= 0) {
			for (sample_index = 0; sample_index < ((MSX_DIG_DRIVER*) wave_driver_address)->sample_handle_limit;
				 sample_index++) {
				sample_handle_or_result = msx_SampleHandles[driver_index][sample_index];
				if (sample_handle_or_result != 0) {
					sample_handle_or_result = msx_ReleaseSampleHandle(sample_handle_or_result);
					if (sample_handle_or_result == -1) {
						release_result |= sample_handle_or_result;
					}
				}
			}
		}
		else {
			release_result = -1;
		}
	}
	else {
		release_result = -1;
	}
	return release_result;
}
