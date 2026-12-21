#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx_dig_driver.h"
int msx_FindWaveDriverIndex(char*);

/* ADDRESS: GOLD 0x0042c240 */
/* ADDRESS: GOLDDETL 0x00425530 */
/* ADDRESS: GOLDTL 0x0042b180 */
/* ADDRESS: GOLDDE 0x0042c240 */
int msx_FindFreeStreamSlot(char* wave_driver)
{
	int wave_driver_index;
	int stream_slot_index;

	wave_driver_index = msx_FindWaveDriverIndex(wave_driver);
	if (wave_driver_index >= 0 &&
		((MSX_DIG_DRIVER*) wave_driver)->active_handle_count < ((MSX_DIG_DRIVER*) wave_driver)->sample_handle_limit) {
		for (stream_slot_index = 0; stream_slot_index < ((MSX_DIG_DRIVER*) wave_driver)->sample_handle_limit;
			 stream_slot_index++) {
			if (msx_StreamHandles[wave_driver_index][stream_slot_index] == 0) {
				return stream_slot_index;
			}
		}
	}
	return -1;
}
