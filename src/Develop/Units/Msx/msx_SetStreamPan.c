#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) int __stdcall AIL_set_stream_pan(int, int);

/* ADDRESS: GOLDTL 0x0042ae50 */
int msx_SetStreamPan(int streamHandle, int pan)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_pan(streamHandle, pan);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}
