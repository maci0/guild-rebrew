#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) int __stdcall AIL_set_stream_loop_count(int, int);

int msx_FindStreamIndex(int);
typedef int(__stdcall* f)(int, int);

/* ADDRESS: GOLDDETL 0x00425380 */
/* ADDRESS: GOLDTL 0x0042ae90 */
/* ADDRESS: GOLD 0x0042c090 */
/* ADDRESS: GOLDDE 0x0042c090 */
int msx_SetStreamLoopCount(int streamHandle, int loopCount)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_loop_count(streamHandle, loopCount);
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
