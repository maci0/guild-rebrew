#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef int(__stdcall* f)(int);
extern f imp_AIL_stream_loop_count;

/* ADDRESS: GOLDTL 0x0042b000 */
int msx_GetStreamLoopCount(int streamHandle, int* output)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			*output = imp_AIL_stream_loop_count(streamHandle);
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
