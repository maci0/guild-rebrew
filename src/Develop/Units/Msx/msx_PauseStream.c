#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) int __stdcall AIL_pause_stream(int, int);

int msx_FindStreamIndex(int);
typedef int(__stdcall* f)(int, int);

/* ADDRESS: GOLDDETL 0x00425300 */
/* ADDRESS: GOLDTL 0x0042ad90 */
/* ADDRESS: GOLD 0x0042c010 */
/* ADDRESS: GOLDDE 0x0042c010 */
int msx_PauseStream(int streamHandle, int paused)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_pause_stream(streamHandle, paused);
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
