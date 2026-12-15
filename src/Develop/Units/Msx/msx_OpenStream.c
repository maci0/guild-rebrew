#include "Develop/DieGildeAddOn/game/game_data.h"

int msx_FindWaveDriverIndex(int*);
int msx_FindFreeStreamSlot(int*);
typedef int(__stdcall* AILOpenStreamFn)(int, int, int);
typedef void(__stdcall* AILLastErrorFn)(void);
extern AILOpenStreamFn imp_AIL_open_stream;
extern AILLastErrorFn imp_AIL_last_error;

/* ADDRESS: GOLDDE 0x004251a0 */
/* ADDRESS: GOLD 0x0042beb0 */
/* ADDRESS: GOLDTL 0x0042abd0 */
int msx_OpenStream(int* device, int filename, int* outHandle)
{
	int result = 0;
	int wave_driver_index;
	int stream_slot_index;

	if (msx_Initialized != 0 && (wave_driver_index = msx_FindWaveDriverIndex(device)) >= 0 &&
		(stream_slot_index = msx_FindFreeStreamSlot(device)) >= 0) {
		*outHandle = imp_AIL_open_stream(*device, filename, result);
		if (*outHandle != 0) {
			msx_StreamHandles[wave_driver_index][stream_slot_index] = *outHandle;
			device[5]++;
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
