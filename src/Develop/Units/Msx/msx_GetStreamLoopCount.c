#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) int __stdcall AIL_stream_loop_count(int);

/* ADDRESS: GOLDTL 0x0042b000 */
int msx_GetStreamLoopCount(int streamHandle, int* output)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			*output = AIL_stream_loop_count(streamHandle);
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
