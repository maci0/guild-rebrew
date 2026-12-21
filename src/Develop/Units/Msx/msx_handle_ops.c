#include "Develop/Units/Msx/msx_handle_ops.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/msx_dig_driver.h"
__declspec(dllimport) void __stdcall AIL_init_sample(int);
__declspec(dllimport) void __stdcall AIL_end_sample(int);
__declspec(dllimport) void __stdcall AIL_set_sample_volume(int, int);
__declspec(dllimport) void __stdcall AIL_set_sample_pan(int, int);
__declspec(dllimport) void __stdcall AIL_set_sample_loop_count(int, int);
__declspec(dllimport) void __stdcall AIL_start_stream(int);
__declspec(dllimport) void __stdcall AIL_pause_stream(int, int);
__declspec(dllimport) void __stdcall AIL_set_stream_volume(int, int);
__declspec(dllimport) void __stdcall AIL_set_stream_loop_count(int, int);
__declspec(dllimport) void __stdcall AIL_set_stream_ms_position(int, int);
__declspec(dllimport) void __stdcall AIL_stream_ms_position(int, int, int);

/* ADDRESS: GOLD 0x0042bd00 */
/* ADDRESS: GOLDDE 0x0042bd00 */
int msx_InitSampleChecked(int sampleHandle)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			AIL_init_sample(sampleHandle);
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
/* ADDRESS: GOLDDE 0x0042bd90 */
int msx_EndSampleChecked(int sampleHandle)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			AIL_end_sample(sampleHandle);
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
/* ADDRESS: GOLDDE 0x0042bdc0 */
int msx_SetSampleVolumeChecked(int sampleHandle, int volume)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			AIL_set_sample_volume(sampleHandle, volume);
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
/* ADDRESS: GOLDDE 0x0042be00 */
int msx_SetSamplePanChecked(int sampleHandle, int pan)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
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

/* ADDRESS: GOLD 0x0042be40 */
/* ADDRESS: GOLDDE 0x0042be40 */
int msx_SetSampleLoopCountChecked(int sampleHandle, int loopCount)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			AIL_set_sample_loop_count(sampleHandle, loopCount);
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
/* ADDRESS: GOLDDE 0x0042bfe0 */
int msx_StartStreamChecked(int streamHandle)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			AIL_start_stream(streamHandle);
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
/* ADDRESS: GOLDDE 0x0042c010 */
int msx_PauseStreamChecked(int streamHandle, int paused)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			AIL_pause_stream(streamHandle, paused);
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
/* ADDRESS: GOLDDE 0x0042c050 */
int msx_SetStreamVolumeChecked(int streamHandle, int volume)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_volume(streamHandle, volume);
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
/* ADDRESS: GOLDDE 0x0042c090 */
int msx_SetStreamLoopCountChecked(int streamHandle, int loopCount)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_loop_count(streamHandle, loopCount);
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
/* ADDRESS: GOLDDE 0x0042c0d0 */
int msx_SetStreamPosition(int streamHandle, int positionMs)
{
	int result;

	result = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_ms_position(streamHandle, positionMs);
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
/* ADDRESS: GOLDDE 0x0042c180 */
int msx_GetStreamPosition(int streamHandle, int outPositionMs)
{
	int result;

	result = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			AIL_stream_ms_position(streamHandle, outPositionMs, result);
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
/* ADDRESS: GOLDDE 0x0042c280 */
int msx_FindSampleIndex(int sample_handle)
{
	int driver_index;
	int slot_index;

	for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
		 driver_index++) {
		if (msx_WaveDrivers[driver_index] != 0) {
			for (slot_index = 0; slot_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
				 slot_index++) {
				if (msx_SampleHandles[driver_index][slot_index] == sample_handle) {
					return slot_index;
				}
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLD 0x0042c2c0 */
/* ADDRESS: GOLDDE 0x0042c2c0 */
int msx_FindRegisteredStreamIndex(int stream_handle)
{
	int driver_index;
	int slot_index;

	for (driver_index = 0; driver_index < (int) (sizeof(msx_WaveDrivers) / sizeof(msx_WaveDrivers[0]));
		 driver_index++) {
		if (msx_WaveDrivers[driver_index] != 0) {
			for (slot_index = 0; slot_index < ((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->sample_handle_limit;
				 slot_index++) {
				if (msx_StreamHandles[driver_index][slot_index] == stream_handle) {
					return slot_index;
				}
			}
		}
	}
	return -1;
}
