#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) int __stdcall AIL_stream_ms_position(int, int, int);

int msx_FindStreamIndex(int);
typedef int(__stdcall* f)(int, int, int);

/* ADDRESS: GOLDDE 0x00425430 */
/* ADDRESS: GOLD 0x0042c140 */
/* ADDRESS: GOLDTL 0x0042b040 */
int msx_GetStreamMsPosition(int streamHandle, int outMsPos)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_stream_ms_position(streamHandle, 0, outMsPos);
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
