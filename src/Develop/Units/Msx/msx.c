#include "msx.h"

#include "Develop/Units/m_alloc/m_alloc.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

extern volatile int gm_GameTicks;

/* Fade of the master volume: the last scale, start, target (-1: none), duration in ms. */
float msx_MasterFadeScale = 1.0f;
float msx_MasterFadeStart = -1.0f;
float msx_MasterFadeTarget = -1.0f;
unsigned int msx_MasterFadeDuration = 5000;
int msx_MasterVolume = 127;
int msx_AmbientVolume = 127;
int msx_TrackFadeDuration = 10000;

__int64 msx_PerfCounterFreq = 0;
char msx_TrackLogBuffer[256] = {0};
char msx_VolumeLogBuffer[256] = {0};
int msx_MasterFadeStartTime = 0;
/* An 8-byte counter on a 4-byte boundary: all four clients place msx_LastThreadUpdateTick so, which neither
 * __int64 nor LARGE_INTEGER gives with the default packing. The original type is not known. */
#pragma pack(push, 4)
typedef struct MSX_COUNTER {
	__int64 QuadPart;
} MSX_COUNTER;
#pragma pack(pop)
MSX_COUNTER msx_LastThreadUpdateTick = {0};
int msx_LastReportedDelayPeak = 0;
int msx_ThreadStopFlag = 0;
int msx_TrackDriver = 0;
int msx_AmbientDriver = 0;
Chan_14cc460 msx_Tracks[10] = {0};

char msx_TrackPath[256];
Chan_14cc460 msx_NullTrack;
CRITICAL_SECTION msx_CritSec;

void msx_CloseAllStreams(void);
#if defined(REBREW_GOLD)
int __stdcall AIL_get_timer_highest_delay(void);
#define msx_GetTimerHighestDelay AIL_get_timer_highest_delay
#else
int msx_GetTimerHighestDelay(void);
#endif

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
		else if (counter.QuadPart - msx_LastThreadUpdateTick.QuadPart > msx_PerfCounterFreq / 20) {
			msx_LastThreadUpdateTick.QuadPart = counter.QuadPart;
			EnterCriticalSection(&msx_CritSec);
			msx_UpdateTracks();
			LeaveCriticalSection(&msx_CritSec);
		}
		Sleep(0x17);
	}
	DeleteCriticalSection(&msx_CritSec);
}

/* ADDRESS: GOLD 0x00423830 */
/* ADDRESS: GOLDTL 0x0041fad0 */
/* ADDRESS: GOLDDETL 0x0041cb20 */
/* ADDRESS: GOLDDE 0x00423830 */
int msx_InitDrivers(int channels, int bits_per_sample, int sample_rate)
{
	DWORD thread_id;

	memset(((char*) &msx_NullTrack), 0, sizeof(char[0x128]));
	InitializeCriticalSection(&msx_CritSec);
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

/* ADDRESS: GOLDDETL 0x0041cbd0 */
/* ADDRESS: GOLD 0x004238e0 */
/* ADDRESS: GOLDTL 0x0041fb80 */
/* ADDRESS: GOLDDE 0x004238e0 */
void msx_ShutdownDrivers(void)
{
	msx_ThreadStopFlag = 1;
	if (msx_TrackDriver != 0) {
		msx_CloseAllStreams();
		msx_ReleaseWaveDriver((int*) msx_TrackDriver);
		msx_TrackDriver = 0;
	}
	if (msx_AmbientDriver != 0) {
		msx_ReleaseWaveDriver((int*) msx_AmbientDriver);
		msx_AmbientDriver = 0;
	}
}

/* ADDRESS: GOLDTL 0x0041fbd0 */
void SetTrackVolume(const char* name, int volume)
{
	Chan_14cc460* p;

	if (msx_TrackDriver != 0) {
		EnterCriticalSection(&msx_CritSec);
		p = FindTrackByName(name);
		if (p != 0) {
			msx_SetTrackVolume(p, volume);
		}
		LeaveCriticalSection(&msx_CritSec);
	}
}

/* ADDRESS: GOLDDETL 0x0041cc20 */
/* ADDRESS: GOLD 0x00423930 */
/* ADDRESS: GOLDTL 0x0041fc10 */
/* ADDRESS: GOLDDE 0x00423930 */
void msx_SetTrackVolume(Chan_14cc460* track, int volume)
{
	if (msx_TrackDriver != 0 && track != 0) {
		EnterCriticalSection(&msx_CritSec);
		track->target_volume = volume;
		if (track->fade_mode == 0 && track->active != 0) {
			track->current_volume = volume;
			if (track->handle != 0) {
				msx_SetStreamVolume(track->handle, volume);
			}
		}
		LeaveCriticalSection(&msx_CritSec);
	}
}

/* ADDRESS: GOLDDETL 0x0041cc90 */
/* ADDRESS: GOLD 0x004239a0 */
/* ADDRESS: GOLDTL 0x0041fc80 */
/* ADDRESS: GOLDDE 0x004239a0 */
void SetMasterVolume(int vol)
{
	if (msx_TrackDriver == 0) {
		return;
	}
	if (msx_MasterFadeScale < 0.0f) {
		msx_MasterFadeScale = 0.0f;
	}
	else if (msx_MasterFadeScale > 1.0f) {
		msx_MasterFadeScale = 1.0f;
	}
	EnterCriticalSection(&msx_CritSec);
	msx_SetMasterVolume((int*) msx_TrackDriver, (int) (vol * msx_MasterFadeScale));
	LeaveCriticalSection(&msx_CritSec);
	msx_MasterVolume = vol;
	sprintf(msx_VolumeLogBuffer, "Fademodifier is %f, Mastervolume is %d", msx_MasterFadeScale, vol);
}

/* ADDRESS: GOLDDETL 0x0041cd40 */
/* ADDRESS: GOLDTL 0x0041fd30 */
/* ADDRESS: GOLD 0x00423a50 */
/* ADDRESS: GOLDDE 0x00423a50 */
void msx_SetAmbientVolume(void* ambientVolume)
{
	if (msx_AmbientDriver != 0) {
		EnterCriticalSection(&msx_CritSec);
		msx_SetMasterVolume((int*) msx_AmbientDriver, (int) ambientVolume);
		msx_AmbientVolume = (int) ambientVolume;
		LeaveCriticalSection(&msx_CritSec);
	}
}

/* ADDRESS: GOLDDETL 0x0041cd80 */
/* ADDRESS: GOLD 0x00423a90 */
/* ADDRESS: GOLDTL 0x0041fd70 */
/* ADDRESS: GOLDDE 0x00423a90 */
Chan_14cc460* msx_StartTrack(const char* name, int restart)
{
	Chan_14cc460* track;

	if (msx_TrackDriver == 0) {
		return &msx_NullTrack;
	}
	EnterCriticalSection(&msx_CritSec);
	track = FindTrackByName(name);
	LeaveCriticalSection(&msx_CritSec);
	if (track == 0) {
		EnterCriticalSection(&msx_CritSec);
		track = FindFreeTrack();
		if (track != 0) {
			memset(track, 0, sizeof(Chan_14cc460));
			strcpy(track->name, name);
		}
		LeaveCriticalSection(&msx_CritSec);
	}
	track->is_ambient = 0;
	if (msx_StartTrackInternal(track, restart) == -1) {
		track = 0;
	}
	return track;
}
/* ADDRESS: GOLDDETL 0x0041ce20 */
/* ADDRESS: GOLD 0x00423b30 */
/* ADDRESS: GOLDTL 0x0041fe10 */
/* ADDRESS: GOLDDE 0x00423b30 */
int msx_StartTrackInternal(Chan_14cc460* track, int restart)
{
	char path[0x100];
	int open_result;
	Chan_14cc460* active_track;

	if (((int*) msx_TrackDriver) == 0 || ((int*) msx_AmbientDriver) == 0) {
		return 0;
	}
	EnterCriticalSection(&msx_CritSec);
	if (msx_LastReportedDelayPeak != 0) {
		sprintf(msx_TrackLogBuffer, "Reporting last delaypeak: %d", msx_GetTimerHighestDelay());
	}
	else {
		msx_LastReportedDelayPeak = msx_GetTimerHighestDelay();
	}
	if (track->active == 0) {
		strcpy(path, msx_TrackPath);
		strcat(path, track->name);
		if (track->handle == 0) {
			if (track->is_ambient != 0) {
				open_result = msx_OpenStream(((int*) msx_AmbientDriver), (int) path, &track->handle);
			}
			else {
				open_result = msx_OpenStream(((int*) msx_TrackDriver), (int) path, &track->handle) == -1;
			}
			if (open_result != 0) {
				LeaveCriticalSection(&msx_CritSec);
				return -1;
			}
		}
		if (track->length_ms == 0) {
			msx_GetStreamLengthMs(track->handle, (int) &track->length_ms);
			track->target_volume = 0x7f;
		}
		if ((track->is_ambient == 0 && track->length_ms - track->position_ms < 10000) || track->position_ms == 0) {
			track->position_ms = 0;
			track->current_volume = track->target_volume;
			track->fade_mode = 0;
			msx_SetStreamVolume(track->handle, 0);
			msx_StartStream(track->handle);
			msx_PauseStream(track->handle, 1);
			msx_SetStreamMsPosition(track->handle, 0);
			msx_SetStreamVolume(track->handle, track->target_volume);
			track->fade_start_ms = 0;
		}
		else {
			msx_PauseStream(track->handle, 1);
			msx_SetStreamVolume(track->handle, 0);
			msx_SetStreamMsPosition(track->handle, track->position_ms);
			if (track->is_ambient == 0) {
				track->current_volume = 0;
				track->fade_start_volume = 0;
				track->fade_mode = 1;
				track->fade_start_ms = track->position_ms;
			}
		}
		if (restart != 0) {
			msx_SetStreamLoopCount(track->handle, 0);
		}
		else {
			msx_SetStreamLoopCount(track->handle, 1);
		}
		active_track = msx_FindActiveTrack();
		if (track->is_ambient == 0 && active_track != 0) {
			sprintf(msx_TrackLogBuffer, "Queuing Track %s after Track %s !", track->name, active_track->name);
			active_track->next = track;
			track->queued = 1;
			msx_StartTrackFade(active_track, 2);
		}
		else {
			sprintf(msx_TrackLogBuffer, "Starting Track %s !", track->name);
			track->queued = 0;
			msx_PauseStream(track->handle, 0);
			track->active = 1;
		}
	}
	else if (track->fade_mode == 2) {
		msx_StartTrackFade(track, 1);
	}
	LeaveCriticalSection(&msx_CritSec);
	return 0;
}

/* ADDRESS: GOLDTL 0x004200d0 */
void StopTrackByName(const char* name, int fade)
{
	Chan_14cc460* track;

	if (msx_TrackDriver != 0) {
		EnterCriticalSection(&msx_CritSec);
		track = FindTrackByName(name);
		LeaveCriticalSection(&msx_CritSec);
		if (track != 0) {
			msx_StopTrack(track, fade);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0041d0e0 */
/* ADDRESS: GOLD 0x00423df0 */
/* ADDRESS: GOLDTL 0x00420120 */
/* ADDRESS: GOLDDE 0x00423df0 */
void msx_StopTrack(Chan_14cc460* track, int fade)
{
	if (msx_TrackDriver != 0) {
		EnterCriticalSection(&msx_CritSec);
		if (track->active != 0) {
			if (fade != 0) {
				msx_StartTrackFade(track, 2);
			}
			else {
				msx_PauseStream(track->handle, 1);
				msx_CloseStream(track->handle);
				track->handle = 0;
				track->active = 0;
			}
		}
		LeaveCriticalSection(&msx_CritSec);
	}
}

/* Guarded MSX channel lookup under the global lock: returns 1 when the handle
 * is idle (state 4), and also 1 when the subsystem is not initialised.
 * Native function spans 0x004201a0..0x004201f4 (85 bytes); inventory rows
 * 0x4201a0 (15) and 0x4201af (70) are one function split at the jne target. */
/* ADDRESS: GOLDTL 0x004201a0 */
int msx_IsStreamIdle(void* track)
{
	int stream_handle;

	if (msx_TrackDriver == 0) {
		return 1;
	}
	EnterCriticalSection(&msx_CritSec);
	stream_handle = ((Chan_14cc460*) track)->handle;
	if (stream_handle != 0) {
		if (msx_GetStreamStatus(stream_handle) == 4) {
			LeaveCriticalSection(&msx_CritSec);
			return 1;
		}
	}
	LeaveCriticalSection(&msx_CritSec);
	return 0;
}

/* ADDRESS: GOLDTL 0x00420200 */
/* ADDRESS: GOLDDETL 0x0041d160 */
/* ADDRESS: GOLD 0x00423e70 */
/* ADDRESS: GOLDDE 0x00423e70 */
void msx_SetFadeDuration(int duration_ms)
{
	msx_TrackFadeDuration = duration_ms;
}

/* ADDRESS: GOLDDETL 0x0041d170 */
/* ADDRESS: GOLD 0x00423e80 */
/* ADDRESS: GOLDTL 0x00420210 */
/* ADDRESS: GOLDDE 0x00423e80 */
void msx_UpdateTracks(void)
{
	int track_index;
	Chan_14cc460* track;
	unsigned int target_volume;
	int fade_duration;
	unsigned int fade_volume;
	unsigned int master_fade_elapsed;

	if (msx_TrackDriver != 0) {
		for (track_index = 0; track_index < 10; track_index++) {
			track = &msx_Tracks[track_index];
			if (track->active == 0) {
				continue;
			}
			if (track->handle == 0) {
				track->active = 0;
				if (track->next != 0) {
					if (track->next->handle != 0) {
						msx_PauseStream(track->next->handle, 0);
						track->next->active = 1;
					}
					track->next->queued = 0;
					track->next = 0;
				}
				continue;
			}
			msx_GetStreamMsPosition(track->handle, &track->position_ms);
			if (track->is_ambient != 0) {
				continue;
			}
			if (msx_GetStreamStatus(track->handle) != 4 && msx_GetStreamStatus(track->handle) != 0x10) {
				track->active = 0;
				track->fade_mode = 0;
				msx_CloseStream(track->handle);
				track->handle = 0;
				if (track->next != 0 && track->next->handle != 0) {
					msx_PauseStream(track->next->handle, 0);
					track->next->active = 1;
					track->next->queued = 0;
					track->next = 0;
				}
			}
			if (track->fade_mode == 1) {
				if (track->position_ms < track->fade_start_ms) {
					track->position_ms = track->fade_start_ms;
				}
				if (track->fade_start_volume != 0) {
					fade_duration = track->fade_start_volume * msx_TrackFadeDuration / track->target_volume;
				}
				else {
					fade_duration = msx_TrackFadeDuration;
				}
				if (fade_duration != 0 && fade_duration > track->position_ms - track->fade_start_ms) {
					track->current_volume =
						(track->position_ms - track->fade_start_ms) * track->target_volume / fade_duration;
					if (abs(track->target_volume - track->current_volume) < 2) {
						track->fade_mode = 0;
						track->current_volume = track->target_volume;
					}
				}
				else {
					track->fade_mode = 0;
					track->current_volume = track->target_volume;
				}
				msx_SetStreamVolume(track->handle, track->current_volume);
			}
			else if (track->fade_mode == 2) {
				if (track->position_ms < track->fade_start_ms) {
					track->position_ms = track->fade_start_ms;
				}
				target_volume = track->target_volume;
				fade_duration = track->fade_start_volume * msx_TrackFadeDuration / target_volume;
				fade_volume = 0;
				if (fade_duration != 0 && fade_duration > track->position_ms - track->fade_start_ms) {
					fade_volume =
						(track->fade_start_ms - track->position_ms + fade_duration) * target_volume / fade_duration;
					track->current_volume = fade_volume;
					if (fade_volume > 2) {
						msx_SetStreamVolume(track->handle, fade_volume);
					}
					else {
						track->fade_mode = 0;
						track->current_volume = 0;
						msx_SetStreamVolume(track->handle, 0);
						msx_CloseStream(track->handle);
						track->handle = 0;
						track->active = 0;
						if (track->next != 0) {
							msx_PauseStream(track->next->handle, 0);
							track->next->active = 1;
							track->next->queued = 0;
							track->next = 0;
						}
					}
				}
				else {
					track->fade_mode = fade_volume;
					track->current_volume = fade_volume;
					msx_SetStreamVolume(track->handle, fade_volume);
					msx_CloseStream(track->handle);
					track->handle = 0;
					track->active = 0;
					if (track->next != 0) {
						msx_PauseStream(track->next->handle, 0);
						track->next->active = 1;
						track->next->queued = 0;
						track->next = 0;
					}
				}
			}
		}
		if (msx_MasterFadeTarget >= 0.0f) {
			master_fade_elapsed = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
			master_fade_elapsed -= msx_MasterFadeStartTime;
			if (master_fade_elapsed < msx_MasterFadeDuration) {
				msx_MasterFadeScale = (msx_MasterFadeTarget - msx_MasterFadeStart) / (float) msx_MasterFadeDuration *
										  (float) master_fade_elapsed +
									  msx_MasterFadeStart;
			}
			else {
				msx_MasterFadeScale = msx_MasterFadeTarget;
				msx_MasterFadeTarget = -1.0f;
			}
			SetMasterVolume(msx_MasterVolume);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0041d490 */
/* ADDRESS: GOLD 0x004241a0 */
/* ADDRESS: GOLDTL 0x00420530 */
/* ADDRESS: GOLDDE 0x004241a0 */
void FadeMasterVolume(float targetScale, int duration)
{
	if (msx_TrackDriver == 0 || targetScale < 0.0f || targetScale > 1.0f) {
		return;
	}
	EnterCriticalSection(&msx_CritSec);
	if (duration == 0) {
		msx_MasterFadeScale = targetScale;
		SetMasterVolume(msx_MasterVolume);
		LeaveCriticalSection(&msx_CritSec);
		return;
	}
	msx_MasterFadeDuration = duration;
	msx_MasterFadeTarget = targetScale;
	msx_MasterFadeStart = msx_MasterFadeScale;
	msx_MasterFadeStartTime = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
	LeaveCriticalSection(&msx_CritSec);
}

/* ADDRESS: GOLDDETL 0x0041d540 */
/* ADDRESS: GOLD 0x00424250 */
/* ADDRESS: GOLDTL 0x004205e0 */
/* ADDRESS: GOLDDE 0x00424250 */
Chan_14cc460* FindTrackByName(const char* name)
{
	int track_index;

	for (track_index = 0; track_index < 10; track_index++) {
		if (strcmp(msx_Tracks[track_index].name, name) == 0) {
			return &msx_Tracks[track_index];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0041d5b0 */
/* ADDRESS: GOLD 0x004242c0 */
/* ADDRESS: GOLDTL 0x00420650 */
/* ADDRESS: GOLDDE 0x004242c0 */
Chan_14cc460* msx_FindActiveTrack(void)
{
	int track_index;

	for (track_index = 0; track_index < 10; track_index++) {
		if (msx_Tracks[track_index].is_ambient == 0 && msx_Tracks[track_index].active != 0) {
			return &msx_Tracks[track_index];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0041d5f0 */
/* ADDRESS: GOLD 0x00424300 */
/* ADDRESS: GOLDTL 0x00420690 */
/* ADDRESS: GOLDDE 0x00424300 */
Chan_14cc460* FindFreeTrack(void)
{
	int track_index;

	for (track_index = 0; track_index < 10; track_index++) {
		if (msx_Tracks[track_index].active == 0 && msx_Tracks[track_index].handle == 0 &&
			msx_Tracks[track_index].position_ms == 0) {
			return &msx_Tracks[track_index];
		}
	}
	for (track_index = 0; track_index < 10; track_index++) {
		if (msx_Tracks[track_index].active == 0 && msx_Tracks[track_index].handle == 0) {
			return &msx_Tracks[track_index];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0041d660 */
/* ADDRESS: GOLD 0x00424370 */
/* ADDRESS: GOLDTL 0x00420700 */
/* ADDRESS: GOLDDE 0x00424370 */
void msx_StartTrackFade(Chan_14cc460* track, int mode)
{
	if (track == 0) {
		return;
	}
	if (track->active == 0) {
		return;
	}
	if (mode == 0) {
		return;
	}
	msx_GetStreamMsPosition(track->handle, &track->position_ms);
	track->fade_start_ms = track->position_ms;
	track->fade_start_volume = track->current_volume;
	track->fade_mode = mode;
}

/* ADDRESS: GOLDDETL 0x0041d6c0 */
/* ADDRESS: GOLD 0x004243d0 */
/* ADDRESS: GOLDTL 0x00420760 */
/* ADDRESS: GOLDDE 0x004243d0 */
void SetTrackPath(const char* path)
{
	strcpy(msx_TrackPath, path);
}

/* ADDRESS: GOLDDETL 0x0041d6e0 */
/* ADDRESS: GOLD 0x004243f0 */
/* ADDRESS: GOLDTL 0x00420780 */
/* ADDRESS: GOLDDE 0x004243f0 */
Chan_14cc460* msx_StartAmbientTrack(const char* name, int volume)
{
	Chan_14cc460* track;

	if (msx_AmbientDriver == 0) {
		return &msx_NullTrack;
	}
	EnterCriticalSection(&msx_CritSec);
	track = FindTrackByName(name);
	if (track == 0) {
		track = FindFreeTrack();
		if (track != 0) {
			memset(track, 0, sizeof(Chan_14cc460));
			strcpy(track->name, name);
		}
	}
	if (track != 0) {
		track->is_ambient = 1;
		if (track->handle != 0) {
			msx_CloseStream(track->handle);
			track->handle = 0;
		}
		if (msx_StartTrackInternal(track, 1) == 0) {
			msx_SetTrackVolume(track, volume);
			LeaveCriticalSection(&msx_CritSec);
			return track;
		}
	}
	LeaveCriticalSection(&msx_CritSec);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0041d7a0 */
/* ADDRESS: GOLD 0x004244b0 */
/* ADDRESS: GOLDTL 0x00420840 */
/* ADDRESS: GOLDDE 0x004244b0 */
void msx_StopAmbientTrack(Chan_14cc460* track)
{
	if (msx_AmbientDriver != 0) {
		if (track->is_ambient == 0) {
			_assert("hTrack->bAmbient", "D:\\develop\\units\\Msx\\msx.c", 0x2e5);
		}
		EnterCriticalSection(&msx_CritSec);
		msx_StopTrack(track, 0);
		LeaveCriticalSection(&msx_CritSec);
	}
}
