typedef void(__stdcall* MSX_CLOSE_STREAM_FN)(int);
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx_dig_driver.h"
extern MSX_CLOSE_STREAM_FN imp_AIL_close_stream;

int msx_FindStreamDriverIndex(int);
int msx_FindStreamIndex(int);

/* ADDRESS: GOLDDETL 0x00425210 */
/* ADDRESS: GOLD 0x0042bf20 */
/* ADDRESS: GOLDTL 0x0042ac40 */
/* ADDRESS: GOLDDE 0x0042bf20 */
int msx_CloseStream(int stream_handle)
{
	int close_result = 0;
	int driver_index;
	int stream_index;

	if (msx_Initialized != 0 && (driver_index = msx_FindStreamDriverIndex(stream_handle)) >= 0 &&
		(stream_index = msx_FindStreamIndex(stream_handle)) >= 0) {
		imp_AIL_close_stream(stream_handle);
		((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->active_handle_count--;
		msx_StreamHandles[driver_index][stream_index] = close_result;
	}
	else {
		close_result = -1;
	}
	return close_result;
}
