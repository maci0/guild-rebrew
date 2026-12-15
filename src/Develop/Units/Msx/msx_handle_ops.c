#include "Develop/Units/Msx/msx_handle_ops.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef void(__stdcall* AIL_INIT_SAMPLE_FN)(int);
typedef void(__stdcall* AIL_END_SAMPLE_FN)(int);
typedef void(__stdcall* AIL_SET_SAMPLE_VOLUME_FN)(int, int);
typedef void(__stdcall* AIL_SET_SAMPLE_PAN_FN)(int, int);
typedef void(__stdcall* AIL_SET_SAMPLE_LOOP_COUNT_FN)(int, int);
typedef void(__stdcall* AIL_START_STREAM_FN)(int);
typedef void(__stdcall* AIL_PAUSE_STREAM_FN)(int, int);
typedef void(__stdcall* AIL_SET_STREAM_VOLUME_FN)(int, int);
typedef void(__stdcall* AIL_SET_STREAM_LOOP_COUNT_FN)(int, int);
typedef void(__stdcall* AIL_SET_STREAM_POSITION_FN)(int, int);
typedef void(__stdcall* AIL_GET_STREAM_POSITION_FN)(int, int, int);

/* ADDRESS: GOLD 0x0042bd00 */
int msx_InitSampleChecked(int sampleHandle)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			(*(AIL_INIT_SAMPLE_FN*) 0x5eb2fc)(sampleHandle);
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

/* ADDRESS: GOLD 0x0042bd90 */
int msx_EndSampleChecked(int sampleHandle)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			(*(AIL_END_SAMPLE_FN*) 0x5eb2f0)(sampleHandle);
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

/* ADDRESS: GOLD 0x0042bdc0 */
int msx_SetSampleVolumeChecked(int sampleHandle, int volume)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			(*(AIL_SET_SAMPLE_VOLUME_FN*) 0x5eb358)(sampleHandle, volume);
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

/* ADDRESS: GOLD 0x0042be00 */
int msx_SetSamplePanChecked(int sampleHandle, int pan)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			(*(AIL_SET_SAMPLE_PAN_FN*) 0x5eb350)(sampleHandle, pan);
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

/* ADDRESS: GOLD 0x0042be40 */
int msx_SetSampleLoopCountChecked(int sampleHandle, int loopCount)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			(*(AIL_SET_SAMPLE_LOOP_COUNT_FN*) 0x5eb354)(sampleHandle, loopCount);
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

/* ADDRESS: GOLD 0x0042bfe0 */
int msx_StartStreamChecked(int streamHandle)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			(*(AIL_START_STREAM_FN*) 0x5eb344)(streamHandle);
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

/* ADDRESS: GOLD 0x0042c010 */
int msx_PauseStreamChecked(int streamHandle, int paused)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			(*(AIL_PAUSE_STREAM_FN*) 0x5eb338)(streamHandle, paused);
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

/* ADDRESS: GOLD 0x0042c050 */
int msx_SetStreamVolumeChecked(int streamHandle, int volume)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			(*(AIL_SET_STREAM_VOLUME_FN*) 0x5eb33c)(streamHandle, volume);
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

/* ADDRESS: GOLD 0x0042c090 */
int msx_SetStreamLoopCountChecked(int streamHandle, int loopCount)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			(*(AIL_SET_STREAM_LOOP_COUNT_FN*) 0x5eb334)(streamHandle, loopCount);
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

/* ADDRESS: GOLD 0x0042c0d0 */
int msx_SetStreamPosition(int streamHandle, int positionMs)
{
	int result;

	result = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			(*(AIL_SET_STREAM_POSITION_FN*) 0x5eb330)(streamHandle, positionMs);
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

/* ADDRESS: GOLD 0x0042c180 */
int msx_GetStreamPosition(int streamHandle, int outPositionMs)
{
	int result;

	result = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			(*(AIL_GET_STREAM_POSITION_FN*) 0x5eb2e8)(streamHandle, outPositionMs, result);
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

/* ADDRESS: GOLD 0x0042c280 */
int msx_FindSampleIndex(int key)
{
	int i;
	int j;

	for (i = 0; i < 0x10; i++) {
		if (msx_WaveDrivers[i] != 0) {
			for (j = 0; j < msx_WaveDrivers[i][6]; j++) {
				if (msx_SampleHandles[i][j] == key) {
					return j;
				}
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLD 0x0042c2c0 */
int msx_FindRegisteredStreamIndex(int streamHandle)
{
	int i;
	int j;

	for (i = 0; i < 0x10; i++) {
		if (msx_WaveDrivers[i] != 0) {
			for (j = 0; j < msx_WaveDrivers[i][6]; j++) {
				if (msx_StreamHandles[i][j] == streamHandle) {
					return j;
				}
			}
		}
	}
	return -1;
}
