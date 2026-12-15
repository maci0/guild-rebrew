#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) int __stdcall AIL_set_stream_playback_rate(int, int);

/* ADDRESS: GOLDTL 0x0042add0 */
int msx_SetStreamPlaybackRate(int streamHandle, int rate)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_playback_rate(streamHandle, rate);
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
