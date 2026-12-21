#include "Develop/Units/Msx/msx.h"

#include <stdio.h>
#include <windows.h>

/* ADDRESS: GOLDDETL 0x0041cc90 */
/* ADDRESS: GOLD 0x004239a0 */
/* ADDRESS: GOLDTL 0x0041fc80 */
/* ADDRESS: GOLDDE 0x004239a0 */
void SetMasterVolume(int vol)
{
	if (msx_TrackDriver == 0) {
		return;
	}
	if (msx_MasterFadeScale < 0.0f) {
		msx_MasterFadeScale = 0.0f;
	}
	else if (msx_MasterFadeScale > 1.0f) {
		msx_MasterFadeScale = 1.0f;
	}
	EnterCriticalSection(&msx_TrackLock);
	msx_SetMasterVolume(msx_TrackDriver, (int) (vol * msx_MasterFadeScale));
	LeaveCriticalSection(&msx_TrackLock);
	msx_MasterVolume = vol;
	sprintf(msx_VolumeLogBuffer, "Fademodifier is %f, Mastervolume is %d", msx_MasterFadeScale, vol);
}
