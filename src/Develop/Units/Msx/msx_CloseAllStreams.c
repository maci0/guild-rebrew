#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx_dig_driver.h"
int msx_CloseStream(int);

/* ADDRESS: GOLDDETL 0x00425270 */
/* ADDRESS: GOLD 0x0042bf80 */
/* ADDRESS: GOLDTL 0x0042ad00 */
/* ADDRESS: GOLDDE 0x0042bf80 */
int msx_CloseAllStreams(void)
{
	int close_result = 0;
	int driver_index;
	int stream_index;

	if (msx_Initialized != 0) {
		for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
			 driver_index++) {
			if (msx_WaveDrivers[driver_index] != 0) {
				for (stream_index = 0;
					 stream_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
					 stream_index++) {
					if (msx_StreamHandles[driver_index][stream_index] != 0 &&
						msx_CloseStream(msx_StreamHandles[driver_index][stream_index]) != 0) {
						close_result = -1;
					}
				}
			}
		}
	}
	else {
		close_result = -1;
	}
	return close_result;
}
