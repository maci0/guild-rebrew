#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) void __stdcall AIL_set_sample_volume(int, int);
__declspec(dllimport) int __stdcall AIL_set_sample_pan(int, int);
__declspec(dllimport) int __stdcall AIL_set_sample_loop_count(int, int);
__declspec(dllimport) int __stdcall AIL_sample_status(int);
__declspec(dllimport) void __stdcall AIL_set_sample_playback_rate(int, int);
__declspec(dllimport) int __stdcall AIL_sample_playback_rate(int);
__declspec(dllimport) int __stdcall AIL_sample_volume(int);
__declspec(dllimport) int __stdcall AIL_sample_pan(int);
__declspec(dllimport) int __stdcall AIL_sample_loop_count(int);
__declspec(dllimport) void __stdcall AIL_sample_ms_position(int, int, int);
__declspec(dllimport) int __stdcall AIL_sample_position(int);
__declspec(dllimport) int __stdcall AIL_set_sample_ms_position(int, int);
__declspec(dllimport) int __stdcall AIL_register_EOS_callback(int, int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a8b0 */
int msx_SetSamplePlaybackRate(int sampleHandle, int playbackRate)
{
	if (msx_Initialized == 0) {
		return -1;
	}
	if (msx_FindSampleHandleIndex(sampleHandle) < 0) {
		return -1;
	}
	AIL_set_sample_playback_rate(sampleHandle, playbackRate);
	return -1;
}
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a8e0 */
int msx_GetSamplePlaybackRate(int sampleHandle, int* out)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*out = AIL_sample_playback_rate(sampleHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
#endif

/* ADDRESS: GOLDTL 0x0042a920 */
/* ADDRESS: GOLDDETL 0x004250b0 */
/* ADDRESS: GOLD 0x0042bdc0 */
/* ADDRESS: GOLDDE 0x0042bdc0 */
int msx_SetSampleVolume(int sampleHandle, int volume)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_volume(sampleHandle, volume);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a960 */
int msx_GetSampleVolume(int key, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(key) >= 0) {
			*out = AIL_sample_volume(key);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}
#endif

/* ADDRESS: GOLDTL 0x0042a9a0 */
/* ADDRESS: GOLDDETL 0x004250f0 */
/* ADDRESS: GOLD 0x0042be00 */
/* ADDRESS: GOLDDE 0x0042be00 */
int msx_SetSamplePan(int sampleHandle, int pan)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_pan(sampleHandle, pan);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042a9e0 */
int msx_GetSamplePan(int sampleHandle, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*out = AIL_sample_pan(sampleHandle);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}
#endif

/* ADDRESS: GOLDTL 0x0042aa20 */
/* ADDRESS: GOLDDETL 0x00425130 */
/* ADDRESS: GOLD 0x0042be40 */
/* ADDRESS: GOLDDE 0x0042be40 */
int msx_SetSampleLoopCount(int sampleHandle, int loopCount)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_loop_count(sampleHandle, loopCount);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042aa60 */
int msx_GetSampleLoopCount(int sampleHandle, int* output)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*output = AIL_sample_loop_count(sampleHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
#endif

/* ADDRESS: GOLDTL 0x0042aaa0 */
/* ADDRESS: GOLD 0x0042be80 */
/* ADDRESS: GOLDDETL 0x00425170 */
/* ADDRESS: GOLDDE 0x0042be80 */
int msx_GetSampleStatus(int sampleHandle)
{
	int r = -1;

	if (msx_Initialized != 0 && msx_FindSampleHandleIndex(sampleHandle) >= 0) {
		r = AIL_sample_status(sampleHandle);
	}
	return r;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042aad0 */
int msx_GetSamplePositionMs(int sampleHandle, int outPositionMs)
{
	int callResult = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_sample_ms_position(sampleHandle, outPositionMs, 0);
		}
		else {
			callResult = -1;
		}
	}
	else {
		callResult = -1;
	}
	return callResult;
}
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042ab10 */
int msx_GetSamplePosition(int sampleHandle, int* out)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*out = AIL_sample_position(sampleHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042ab50 */
int msx_SetSampleMsPosition(int sampleHandle, int msPos)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_set_sample_ms_position(sampleHandle, msPos);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0042ab90 */
int msx_RegisterSampleEosCallback(int sampleHandle, int callback)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_register_EOS_callback(sampleHandle, callback);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
#endif
