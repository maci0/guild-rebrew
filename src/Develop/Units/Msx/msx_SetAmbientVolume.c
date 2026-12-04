#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) void __stdcall EnterCriticalSection(int);
__declspec(dllimport) void __stdcall LeaveCriticalSection(int);
extern char msx_AmbientVolume[];



/* ADDRESS: GOLDDE 0x0041cd40 */
void __cdecl msx_SetAmbientVolume(void* a)
{
	if (*(int*) &msx_AmbientDriver != 0) {
		EnterCriticalSection((int) &msx_TrackLock);
		msx_SetMasterVolume(*(int*) &msx_AmbientDriver, (int) a);
		*(int*) &msx_AmbientVolume = (int) a;
		LeaveCriticalSection((int) &msx_TrackLock);
	}
}
