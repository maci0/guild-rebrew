#include "Develop/Units/Msx/msx.h"
#include <windows.h>

extern volatile int gm_GameTicks;
void __cdecl SetMasterVolume(int vol);

/* ADDRESS: GOLDDE 0x0041d490 */
void __cdecl FadeMasterVolume(float fade, int time)
{
	if (msx_TrackDriver == 0 || fade < 0.0f || fade > 1.0f) {
		return;
	}
	EnterCriticalSection(&msx_TrackLock);
	if (time == 0) {
		msx_MasterFadeScale = fade;
		SetMasterVolume(msx_MasterVolume);
		LeaveCriticalSection(&msx_TrackLock);
		return;
	}
	msx_MasterFadeDuration = time;
	msx_MasterFadeTarget = fade;
	msx_MasterFadeStart = msx_MasterFadeScale;
	msx_MasterFadeStartTime = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
	LeaveCriticalSection(&msx_TrackLock);
}
