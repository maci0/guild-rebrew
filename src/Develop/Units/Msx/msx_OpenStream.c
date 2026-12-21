#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx_dig_driver.h"

int msx_FindWaveDriverIndex(int*);
int msx_FindFreeStreamSlot(int*);
typedef int(__stdcall* AILOpenStreamFn)(int, int, int);
typedef void(__stdcall* AILLastErrorFn)(void);
extern AILOpenStreamFn imp_AIL_open_stream;
extern AILLastErrorFn imp_AIL_last_error;

/* ADDRESS: GOLDDETL 0x004251a0 */
/* ADDRESS: GOLD 0x0042beb0 */
/* ADDRESS: GOLDTL 0x0042abd0 */
/* ADDRESS: GOLDDE 0x0042beb0 */
int msx_OpenStream(int* wave_driver, int filename, int* out_handle)
{
	int result = 0;
	int wave_driver_index;
	int stream_slot_index;

	if (msx_Initialized != 0 && (wave_driver_index = msx_FindWaveDriverIndex(wave_driver)) >= 0 &&
		(stream_slot_index = msx_FindFreeStreamSlot(wave_driver)) >= 0) {
		*out_handle = imp_AIL_open_stream(((MSX_DIG_DRIVER*) wave_driver)->driver_handle, filename, result);
		if (*out_handle != 0) {
			msx_StreamHandles[wave_driver_index][stream_slot_index] = *out_handle;
			((MSX_DIG_DRIVER*) wave_driver)->active_handle_count++;
		}
		else {
			imp_AIL_last_error();
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
