#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) void __stdcall AIL_stream_ms_position(int, int*, int*);

int msx_FindStreamIndex(int);

/* ADDRESS: GOLDDETL 0x00425430 */
/* ADDRESS: GOLD 0x0042c140 */
/* ADDRESS: GOLDTL 0x0042b040 */
/* ADDRESS: GOLDDE 0x0042c140 */
int msx_GetStreamMsPosition(int streamHandle, int* outMsPos)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_stream_ms_position(streamHandle, 0, outMsPos);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
