#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <windows.h>

extern int msx_ThreadStopFlag;
extern __int64 msx_LastThreadUpdateTick;
extern __int64 msx_PerfCounterFreq;
#include <string.h>

#include "Develop/client_types.h"
void __cdecl msx_RunTrackThread(void* arg);

/* ADDRESS: GOLD 0x00423770 */
/* ADDRESS: GOLDTL 0x0041fa10 */
/* ADDRESS: GOLDDE 0x0041ca60 */
void __cdecl msx_RunTrackThread(void* arg)
{
	LARGE_INTEGER now;

	while (msx_ThreadStopFlag == 0) {
		if (!QueryPerformanceCounter(&now)) {
			msx_ShutdownDrivers();
		} else if (now.QuadPart - msx_LastThreadUpdateTick > msx_PerfCounterFreq / 20) {
			msx_LastThreadUpdateTick = now.QuadPart;
			EnterCriticalSection(&msx_TrackLock);
			msx_UpdateTracks();
			LeaveCriticalSection(&msx_TrackLock);
		}
		Sleep(0x17);
	}
	DeleteCriticalSection(&msx_TrackLock);
}

/* ADDRESS: GOLD 0x00423830 */
/* ADDRESS: GOLDTL 0x0041fad0 */
/* ADDRESS: GOLDDE 0x0041cb20 */
int __cdecl msx_InitDrivers(int a, int b, int c)
{
	DWORD tid;

	memset(((char*)&msx_NullTrack), 0, sizeof(char[0x128]));
	InitializeCriticalSection(&msx_TrackLock);
	if (msx_OpenDigOutput(&msx_TrackDriver, a, b, c) != 0 || msx_OpenDigOutput(&msx_AmbientDriver, a, b, c) != 0) {
		return -1;
	}
	if (!QueryPerformanceFrequency(&(*(LARGE_INTEGER*)&msx_PerfCounterFreq))) {
		msx_ReleaseWaveDriver((int*) msx_TrackDriver);
		msx_TrackDriver = 0;
		return -1;
	}
	if (CreateThread(0, 0, (LPTHREAD_START_ROUTINE) msx_RunTrackThread, 0, 0, &tid) == 0) {
		msx_ReleaseWaveDriver((int*) msx_TrackDriver);
		msx_TrackDriver = 0;
		return -1;
	}
	return 0;
}
