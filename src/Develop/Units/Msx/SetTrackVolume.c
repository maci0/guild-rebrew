#include "msx.h"

/* ADDRESS: GOLDTL 0x0041fbd0 */
void SetTrackVolume(const char* name, int volume)
{
	Chan_14cc460* p;

	if (msx_TrackDriver != 0) {
		EnterCriticalSection(&msx_TrackLock);
		p = FindTrackByName(name);
		if (p != 0) {
			msx_SetTrackVolume(p, volume);
		}
		LeaveCriticalSection(&msx_TrackLock);
	}
}
