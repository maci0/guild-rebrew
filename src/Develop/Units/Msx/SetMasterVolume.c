#include <stdio.h>
#include <windows.h>
#include "Develop/Units/Msx/msx.h"

extern char g_6b7090[];

/* ADDRESS: GOLDDE 0x0041cc90 */
void __cdecl SetMasterVolume(int vol)
{
	if (msx_TrackDriver == 0) {
		return;
	}
	if (msx_MasterFadeScale < 0.0f) {
		msx_MasterFadeScale = 0.0f;
	} else if (msx_MasterFadeScale > 1.0f) {
		msx_MasterFadeScale = 1.0f;
	}
	EnterCriticalSection(&msx_TrackLock);
	msx_SetMasterVolume(msx_TrackDriver, (int) (vol * msx_MasterFadeScale));
	LeaveCriticalSection(&msx_TrackLock);
	msx_MasterVolume = vol;
	sprintf(g_6b7090, "Fademodifier is %f, Mastervolume is %d", msx_MasterFadeScale, vol);
}
