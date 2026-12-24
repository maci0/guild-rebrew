#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) int __stdcall AIL_stream_ms_position(int, int, int);

int msx_FindStreamIndex(int);
typedef int(__stdcall* f)(int, int, int);

/* ADDRESS: GOLDDETL 0x00425470 */
/* ADDRESS: GOLDTL 0x0042b080 */
/* ADDRESS: GOLD 0x0042c180 */
/* ADDRESS: GOLDDE 0x0042c180 */
int msx_GetStreamLengthMs(int streamHandle, int outLengthMs)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_stream_ms_position(streamHandle, outLengthMs, 0);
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
