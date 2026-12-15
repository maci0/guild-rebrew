#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef int(__stdcall* f)(int);
extern f imp_AIL_stream_playback_rate;

/* ADDRESS: GOLDTL 0x0042af40 */
int msx_GetStreamPlaybackRate(int streamHandle, int* out)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			*out = imp_AIL_stream_playback_rate(streamHandle);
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
