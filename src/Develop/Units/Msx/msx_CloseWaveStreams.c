#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx_dig_driver.h"

int msx_FindWaveDriverIndex(int*);
int msx_CloseStream(int);

/* ADDRESS: GOLDTL 0x0042aca0 */
int msx_CloseWaveStreams(int* wave_driver)
{
	int close_result = 0;
	int driver_index;
	int stream_index;
	int stream_handle;

	if (msx_Initialized != 0 && (driver_index = msx_FindWaveDriverIndex(wave_driver)) >= 0) {
		for (stream_index = 0; stream_index < ((MSX_DIG_DRIVER*) wave_driver)->sample_handle_limit; stream_index++) {
			stream_handle = (msx_StreamHandles[driver_index])[stream_index];
			if (stream_handle != 0 && msx_CloseStream(stream_handle) != 0) {
				close_result = -1;
			}
		}
	}
	else {
		close_result = -1;
	}
	return close_result;
}
