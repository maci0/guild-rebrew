#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDDETL 0x0041cd40 */
/* ADDRESS: GOLDTL 0x0041fd30 */
void msx_SetAmbientVolume(void* ambientVolume)
{
	if (msx_AmbientDriver != 0) {
		EnterCriticalSection(&msx_TrackLock);
		msx_SetMasterVolume((int*) msx_AmbientDriver, (int) ambientVolume);
		msx_AmbientVolume = (int) ambientVolume;
		LeaveCriticalSection(&msx_TrackLock);
	}
}
