#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) void __stdcall AIL_set_sample_volume(int, int);
__declspec(dllimport) int __stdcall AIL_set_sample_pan(int, int);
__declspec(dllimport) int __stdcall AIL_set_sample_loop_count(int, int);


int msx_FindSampleHandleIndex(int);

/* ADDRESS: GOLDDE 0x004250b0 */
int msx_SetSampleVolume(int sampleHandle, int volume)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_volume(sampleHandle, volume);
		} else {
			result = -1;
		}
	} else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDDE 0x004250f0 */
int msx_SetSamplePan(int sampleHandle, int pan)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_pan(sampleHandle, pan);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDDE 0x00425130 */
int msx_SetSampleLoopCount(int a1, int a2)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(a1) >= 0) {
			AIL_set_sample_loop_count(a1, a2);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
