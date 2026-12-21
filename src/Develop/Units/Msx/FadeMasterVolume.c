#include "Develop/Units/Msx/msx.h"

#include <windows.h>

extern volatile int gm_GameTicks;

/* ADDRESS: GOLDDETL 0x0041d490 */
/* ADDRESS: GOLD 0x004241a0 */
/* ADDRESS: GOLDTL 0x00420530 */
/* ADDRESS: GOLDDE 0x004241a0 */
void FadeMasterVolume(float targetScale, int duration)
{
	if (msx_TrackDriver == 0 || targetScale < 0.0f || targetScale > 1.0f) {
		return;
	}
	EnterCriticalSection(&msx_TrackLock);
	if (duration == 0) {
		msx_MasterFadeScale = targetScale;
		SetMasterVolume(msx_MasterVolume);
		LeaveCriticalSection(&msx_TrackLock);
		return;
	}
	msx_MasterFadeDuration = duration;
	msx_MasterFadeTarget = targetScale;
	msx_MasterFadeStart = msx_MasterFadeScale;
	msx_MasterFadeStartTime = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
	LeaveCriticalSection(&msx_TrackLock);
}
