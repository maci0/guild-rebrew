#include "msx.h"

/* ADDRESS: GOLDTL 0x004200d0 */
void StopTrackByName(const char* name, int fade)
{
	Chan_14cc460* track;

	if (msx_TrackDriver != 0) {
		EnterCriticalSection(&msx_TrackLock);
		track = FindTrackByName(name);
		LeaveCriticalSection(&msx_TrackLock);
		if (track != 0) {
			msx_StopTrack(track, fade);
		}
	}
}
