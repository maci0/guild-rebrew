#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx_dig_driver.h"

/* ADDRESS: GOLDDETL 0x00425570 */
/* ADDRESS: GOLDTL 0x0042b1c0 */
/* ADDRESS: GOLD 0x0042c280 */
/* ADDRESS: GOLDDE 0x0042c280 */
int msx_FindSampleHandleIndex(int sample_handle)
{
	int driver_index;
	int slot_index;

	for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
		 driver_index++) {
		if (msx_WaveDrivers[driver_index] != 0) {
			for (slot_index = 0; slot_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
				 slot_index++) {
				if (msx_SampleHandles[driver_index][slot_index] == sample_handle) {
					return slot_index;
				}
			}
		}
	}
	return -1;
}
