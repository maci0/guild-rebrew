#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) void __stdcall AIL_set_sample_volume(int, int);
__declspec(dllimport) int __stdcall AIL_set_sample_pan(int, int);
__declspec(dllimport) int __stdcall AIL_set_sample_loop_count(int, int);
typedef int(__stdcall* fn_int_int)(int);
typedef int(__stdcall* fn_int_int2)(int, int);
typedef void(__stdcall* fn_void_int_int)(int, int);
typedef void(__stdcall* fn_void_int_int_int)(int, int, int);
typedef int(__stdcall* MSX_SAMPLE_STATUS_FN)(int);
extern MSX_SAMPLE_STATUS_FN imp_AIL_sample_status;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0042a8b0 */
int msx_SetSamplePlaybackRate(int sampleHandle, int playbackRate)
{
	if (msx_Initialized == 0) {
		return -1;
	}
	if (msx_FindSampleHandleIndex(sampleHandle) < 0) {
		return -1;
	}
	(*(void(__stdcall**)(int, int)) 0x6623d4)(sampleHandle, playbackRate);
	return -1;
}
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0042a8e0 */
int msx_GetSamplePlaybackRate(int sampleHandle, int* out)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*out = (*(fn_int_int*) 0x6623d8)(sampleHandle);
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

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0042a920 */
/* ADDRESS: GOLDDE 0x004250b0 */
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
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0042a960 */
int msx_GetSampleVolume(int key, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(key) >= 0) {
			*out = (*(fn_int_int*) 0x6623e0)(key);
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

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0042a9a0 */
/* ADDRESS: GOLDDE 0x004250f0 */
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
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0042a9e0 */
int msx_GetSamplePan(int sampleHandle, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*out = (*(fn_int_int*) 0x006623e8)(sampleHandle);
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

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0042aa20 */
/* ADDRESS: GOLDDE 0x00425130 */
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
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0042aa60 */
int msx_GetSampleLoopCount(int sampleHandle, int* output)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*output = (*(fn_int_int*) 0x006623f0)(sampleHandle);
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

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0042aaa0 */
/* ADDRESS: GOLD 0x0042be80 */
/* ADDRESS: GOLDDE 0x00425170 */
int msx_GetSampleStatus(int sampleHandle)
{
	int r = -1;

	if (msx_Initialized != 0 && msx_FindSampleHandleIndex(sampleHandle) >= 0) {
		r = imp_AIL_sample_status(sampleHandle);
	}
	return r;
}
#else
int msx_GetSampleStatus(int sampleHandle)
{
	int r = -1;

	if (msx_Initialized != 0 && msx_FindSampleHandleIndex(sampleHandle) >= 0) {
		r = imp_AIL_sample_status(sampleHandle);
	}
	return r;
}
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0042aad0 */
int msx_GetSamplePositionMs(int sampleHandle, int outPositionMs)
{
	int callResult = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			(*(fn_void_int_int_int*) 0x6623f4)(sampleHandle, outPositionMs, 0);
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

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0042ab10 */
int msx_GetSamplePosition(int sampleHandle, int* out)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			*out = (*(fn_int_int*) 0x006623f8)(sampleHandle);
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

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0042ab50 */
int msx_SetSampleMsPosition(int sampleHandle, int msPos)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			(*(fn_int_int2*) 0x006623fc)(sampleHandle, msPos);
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

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0042ab90 */
int msx_RegisterSampleEosCallback(int sampleHandle, int callback)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			(*(fn_int_int2*) 0x00662400)(sampleHandle, callback);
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
