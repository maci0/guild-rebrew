#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"

#include <string.h>
#include <windows.h>
void msx_RunTrackThread(void* arg);

/* ADDRESS: GOLD 0x00423770 */
/* ADDRESS: GOLDTL 0x0041fa10 */
/* ADDRESS: GOLDDETL 0x0041ca60 */
/* ADDRESS: GOLDDE 0x00423770 */
void msx_RunTrackThread(void* arg)
{
	LARGE_INTEGER counter;

	while (msx_ThreadStopFlag == 0) {
		if (!QueryPerformanceCounter(&counter)) {
			msx_ShutdownDrivers();
		}
		else if (counter.QuadPart - msx_LastThreadUpdateTick > msx_PerfCounterFreq / 20) {
			msx_LastThreadUpdateTick = counter.QuadPart;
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
/* ADDRESS: GOLDDETL 0x0041cb20 */
/* ADDRESS: GOLDDE 0x00423830 */
int msx_InitDrivers(int channels, int bits_per_sample, int sample_rate)
{
	DWORD thread_id;

	memset(((char*) &msx_NullTrack), 0, sizeof(char[0x128]));
	InitializeCriticalSection(&msx_TrackLock);
	if (msx_OpenDigOutput(&msx_TrackDriver, channels, bits_per_sample, sample_rate) != 0 ||
		msx_OpenDigOutput(&msx_AmbientDriver, channels, bits_per_sample, sample_rate) != 0) {
		return -1;
	}
	if (!QueryPerformanceFrequency(&(*(LARGE_INTEGER*) &msx_PerfCounterFreq))) {
		msx_ReleaseWaveDriver((int*) msx_TrackDriver);
		msx_TrackDriver = 0;
		return -1;
	}
	if (CreateThread(0, 0, (LPTHREAD_START_ROUTINE) msx_RunTrackThread, 0, 0, &thread_id) == 0) {
		msx_ReleaseWaveDriver((int*) msx_TrackDriver);
		msx_TrackDriver = 0;
		return -1;
	}
	return 0;
}
