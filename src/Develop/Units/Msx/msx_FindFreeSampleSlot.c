#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx_dig_driver.h"
int msx_FindWaveDriverIndex(char*);

/* ADDRESS: GOLD 0x0042c200 */
/* ADDRESS: GOLDDETL 0x004254f0 */
/* ADDRESS: GOLDTL 0x0042b140 */
/* ADDRESS: GOLDDE 0x0042c200 */
int msx_FindFreeSampleSlot(char* wave_driver)
{
	int wave_driver_index;
	int sample_slot_index;

	wave_driver_index = msx_FindWaveDriverIndex(wave_driver);
	if (wave_driver_index >= 0 &&
		((MSX_DIG_DRIVER*) wave_driver)->active_handle_count < ((MSX_DIG_DRIVER*) wave_driver)->sample_handle_limit) {
		for (sample_slot_index = 0; sample_slot_index < ((MSX_DIG_DRIVER*) wave_driver)->sample_handle_limit;
			 sample_slot_index++) {
			if (msx_SampleHandles[wave_driver_index][sample_slot_index] == 0) {
				return sample_slot_index;
			}
		}
	}
	return -1;
}
