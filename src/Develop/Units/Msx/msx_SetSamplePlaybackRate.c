#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"

extern int msx_Initialized;
/* ADDRESS: GOLDTL 0x0042a8b0 */
int msx_SetSamplePlaybackRate(int sampleHandle, int playbackRate)
{
	if (msx_Initialized == 0) {
		return -1;
	}
	if (msx_FindSampleHandleIndex(sampleHandle) < 0) {
		return -1;
	}
	(*(void (__stdcall**) (int, int)) 0x6623d4)(sampleHandle, playbackRate);
	return -1;
}
