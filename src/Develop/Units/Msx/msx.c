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
int msx_CurAmbientMasterVolume = 127;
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
MSX_TRACK_CHANNEL msx_trackCache[10] = {0};

char msx_rootPath[256];
MSX_TRACK_CHANNEL msx_DummyTrack;
CRITICAL_SECTION msx_cs;

int sfx_CloseAllStreams(void);
int sfx_GetDelayPeak(void);

/* ADDRESS: GOLD 0x00423770 */
/* ADDRESS: GOLDTL 0x0041fa10 */
/* ADDRESS: GOLDDETL 0x0041ca60 */
/* ADDRESS: GOLDDE 0x00423770 */
void msx_ThreadFunc(void* unused)
{
	LARGE_INTEGER counter;

	while (msx_ThreadStopFlag == 0) {
		if (!QueryPerformanceCounter(&counter)) {
			msx_Exit();
		}
		else if (counter.QuadPart - msx_LastThreadUpdateTick.QuadPart > msx_PerfCounterFreq / 20) {
			msx_LastThreadUpdateTick.QuadPart = counter.QuadPart;
			EnterCriticalSection(&msx_cs);
			msx_PositionTracker();
			LeaveCriticalSection(&msx_cs);
		}
		Sleep(0x17);
	}
	DeleteCriticalSection(&msx_cs);
}

/* ADDRESS: GOLD 0x00423830 */
/* ADDRESS: GOLDTL 0x0041fad0 */
/* ADDRESS: GOLDDETL 0x0041cb20 */
/* ADDRESS: GOLDDE 0x00423830 */
int msx_Init(int channels, int bits_per_sample, int sample_rate)
{
	DWORD thread_id;

	memset(&msx_DummyTrack, 0, sizeof(msx_DummyTrack));
	InitializeCriticalSection(&msx_cs);
	if (sfx_OpenDigOutput(&msx_TrackDriver, channels, bits_per_sample, sample_rate) != 0 ||
		sfx_OpenDigOutput(&msx_AmbientDriver, channels, bits_per_sample, sample_rate) != 0) {
		return -1;
	}
	if (!QueryPerformanceFrequency((LARGE_INTEGER*) &msx_PerfCounterFreq)) {
		sfx_CloseDigOutput((int*) msx_TrackDriver);
		msx_TrackDriver = 0;
		return -1;
	}
	if (CreateThread(0, 0, (LPTHREAD_START_ROUTINE) msx_ThreadFunc, 0, 0, &thread_id) == 0) {
		sfx_CloseDigOutput((int*) msx_TrackDriver);
		msx_TrackDriver = 0;
		return -1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0041cbd0 */
/* ADDRESS: GOLD 0x004238e0 */
/* ADDRESS: GOLDTL 0x0041fb80 */
/* ADDRESS: GOLDDE 0x004238e0 */
void msx_Exit(void)
{
	msx_ThreadStopFlag = 1;
	if (msx_TrackDriver != 0) {
		sfx_CloseAllStreams();
		sfx_CloseDigOutput((int*) msx_TrackDriver);
		msx_TrackDriver = 0;
	}
	if (msx_AmbientDriver != 0) {
		sfx_CloseDigOutput((int*) msx_AmbientDriver);
		msx_AmbientDriver = 0;
	}
}

/* ADDRESS: GOLDTL 0x0041fbd0 */
void SetTrackVolume(const char* name, int volume)
{
	MSX_TRACK_CHANNEL* track;

	if (msx_TrackDriver != 0) {
		EnterCriticalSection(&msx_cs);
		track = msx_FindTrack(name);
		if (track != 0) {
			msx_SetTrackVolumeByHandle(track, volume);
		}
		LeaveCriticalSection(&msx_cs);
	}
}

/* ADDRESS: GOLDDETL 0x0041cc20 */
/* ADDRESS: GOLD 0x00423930 */
/* ADDRESS: GOLDTL 0x0041fc10 */
/* ADDRESS: GOLDDE 0x00423930 */
void msx_SetTrackVolumeByHandle(MSX_TRACK_CHANNEL* track, int volume)
{
	if (msx_TrackDriver != 0 && track != 0) {
		EnterCriticalSection(&msx_cs);
		track->target_volume = volume;
		if (track->fade_mode == 0 && track->active != 0) {
			track->current_volume = volume;
			if (track->handle != 0) {
				sfx_SetStreamVolume(track->handle, volume);
			}
		}
		LeaveCriticalSection(&msx_cs);
	}
}

/* ADDRESS: GOLDDETL 0x0041cc90 */
/* ADDRESS: GOLD 0x004239a0 */
/* ADDRESS: GOLDTL 0x0041fc80 */
/* ADDRESS: GOLDDE 0x004239a0 */
void msx_SetMasterVolume(int vol)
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
	EnterCriticalSection(&msx_cs);
	sfx_SetMasterVolume((int*) msx_TrackDriver, (int) (vol * msx_MasterFadeScale));
	LeaveCriticalSection(&msx_cs);
	msx_MasterVolume = vol;
	sprintf(msx_VolumeLogBuffer, "Fademodifier is %f, Mastervolume is %d", msx_MasterFadeScale, vol);
}

/* ADDRESS: GOLDDETL 0x0041cd40 */
/* ADDRESS: GOLDTL 0x0041fd30 */
/* ADDRESS: GOLD 0x00423a50 */
/* ADDRESS: GOLDDE 0x00423a50 */
void msx_SetAmbientMasterVolume(void* ambientVolume)
{
	if (msx_AmbientDriver != 0) {
		EnterCriticalSection(&msx_cs);
		sfx_SetMasterVolume((int*) msx_AmbientDriver, (int) ambientVolume);
		msx_CurAmbientMasterVolume = (int) ambientVolume;
		LeaveCriticalSection(&msx_cs);
	}
}

/* ADDRESS: GOLDDETL 0x0041cd80 */
/* ADDRESS: GOLD 0x00423a90 */
/* ADDRESS: GOLDTL 0x0041fd70 */
/* ADDRESS: GOLDDE 0x00423a90 */
MSX_TRACK_CHANNEL* msx_PlayTrackByName(const char* name, int restart)
{
	MSX_TRACK_CHANNEL* track;

	if (msx_TrackDriver == 0) {
		return &msx_DummyTrack;
	}
	EnterCriticalSection(&msx_cs);
	track = msx_FindTrack(name);
	LeaveCriticalSection(&msx_cs);
	if (track == 0) {
		EnterCriticalSection(&msx_cs);
		track = FindFreeTrack();
		if (track != 0) {
			memset(track, 0, sizeof(MSX_TRACK_CHANNEL));
			strcpy(track->name, name);
		}
		LeaveCriticalSection(&msx_cs);
	}
	track->is_ambient = 0;
	if (msx_PlayTrackByHandle(track, restart) == -1) {
		track = 0;
	}
	return track;
}
/* ADDRESS: GOLDDETL 0x0041ce20 */
/* ADDRESS: GOLD 0x00423b30 */
/* ADDRESS: GOLDTL 0x0041fe10 */
/* ADDRESS: GOLDDE 0x00423b30 */
int msx_PlayTrackByHandle(MSX_TRACK_CHANNEL* track, int restart)
{
	char path[0x100];
	int open_result;
	MSX_TRACK_CHANNEL* active_track;

	if (((int*) msx_TrackDriver) == 0 || ((int*) msx_AmbientDriver) == 0) {
		return 0;
	}
	EnterCriticalSection(&msx_cs);
	if (msx_LastReportedDelayPeak != 0) {
		sprintf(msx_TrackLogBuffer, "Reporting last delaypeak: %d", sfx_GetDelayPeak());
	}
	else {
		msx_LastReportedDelayPeak = sfx_GetDelayPeak();
	}
	if (track->active == 0) {
		strcpy(path, msx_rootPath);
		strcat(path, track->name);
		if (track->handle == 0) {
			if (track->is_ambient != 0) {
				open_result = sfx_OpenStream(((int*) msx_AmbientDriver), (int) path, &track->handle);
			}
			else {
				open_result = sfx_OpenStream(((int*) msx_TrackDriver), (int) path, &track->handle) == -1;
			}
			if (open_result != 0) {
				LeaveCriticalSection(&msx_cs);
				return -1;
			}
		}
		if (track->length_ms == 0) {
			sfx_GetStreamMsLength(track->handle, (int) &track->length_ms);
			track->target_volume = 0x7f;
		}
		if ((track->is_ambient == 0 && track->length_ms - track->position_ms < 10000) || track->position_ms == 0) {
			track->position_ms = 0;
			track->current_volume = track->target_volume;
			track->fade_mode = 0;
			sfx_SetStreamVolume(track->handle, 0);
			sfx_StartStream(track->handle);
			sfx_PauseStream(track->handle, 1);
			sfx_SetStreamMsPosition(track->handle, 0);
			sfx_SetStreamVolume(track->handle, track->target_volume);
			track->fade_start_ms = 0;
		}
		else {
			sfx_PauseStream(track->handle, 1);
			sfx_SetStreamVolume(track->handle, 0);
			sfx_SetStreamMsPosition(track->handle, track->position_ms);
			if (track->is_ambient == 0) {
				track->current_volume = 0;
				track->fade_start_volume = 0;
				track->fade_mode = 1;
				track->fade_start_ms = track->position_ms;
			}
		}
		if (restart != 0) {
			sfx_SetStreamLoopCount(track->handle, 0);
		}
		else {
			sfx_SetStreamLoopCount(track->handle, 1);
		}
		active_track = msx_FindActiveTrack();
		if (track->is_ambient == 0 && active_track != 0) {
			sprintf(msx_TrackLogBuffer, "Queuing Track %s after Track %s !", track->name, active_track->name);
			active_track->next = track;
			track->queued = 1;
			msx_FadeTrack(active_track, 2);
		}
		else {
			sprintf(msx_TrackLogBuffer, "Starting Track %s !", track->name);
			track->queued = 0;
			sfx_PauseStream(track->handle, 0);
			track->active = 1;
		}
	}
	else if (track->fade_mode == 2) {
		msx_FadeTrack(track, 1);
	}
	LeaveCriticalSection(&msx_cs);
	return 0;
}

/* ADDRESS: GOLDTL 0x004200d0 */
void StopTrackByName(const char* name, int fade)
{
	MSX_TRACK_CHANNEL* track;

	if (msx_TrackDriver != 0) {
		EnterCriticalSection(&msx_cs);
		track = msx_FindTrack(name);
		LeaveCriticalSection(&msx_cs);
		if (track != 0) {
			msx_StopTrackByHandle(track, fade);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0041d0e0 */
/* ADDRESS: GOLD 0x00423df0 */
/* ADDRESS: GOLDTL 0x00420120 */
/* ADDRESS: GOLDDE 0x00423df0 */
void msx_StopTrackByHandle(MSX_TRACK_CHANNEL* track, int fade)
{
	if (msx_TrackDriver != 0) {
		EnterCriticalSection(&msx_cs);
		if (track->active != 0) {
			if (fade != 0) {
				msx_FadeTrack(track, 2);
			}
			else {
				sfx_PauseStream(track->handle, 1);
				sfx_CloseStream(track->handle);
				track->handle = 0;
				track->active = 0;
			}
		}
		LeaveCriticalSection(&msx_cs);
	}
}

/* Guarded MSX channel lookup under the global lock: returns 1 when the handle is idle (state 4) or
 * the subsystem is not initialised. Native function spans 0x004201a0..0x004201f4 (85 bytes);
 * inventory rows 0x4201a0 (15) and 0x4201af (70) are one function split at the jne target. */
/* ADDRESS: GOLDTL 0x004201a0 */
int msx_IsStreamIdle(void* track)
{
	int stream_handle;

	if (msx_TrackDriver == 0) {
		return 1;
	}
	EnterCriticalSection(&msx_cs);
	stream_handle = ((MSX_TRACK_CHANNEL*) track)->handle;
	if (stream_handle != 0) {
		if (sfx_GetStreamStatus(stream_handle) == 4) {
			LeaveCriticalSection(&msx_cs);
			return 1;
		}
	}
	LeaveCriticalSection(&msx_cs);
	return 0;
}

/* ADDRESS: GOLDTL 0x00420200 */
/* ADDRESS: GOLDDETL 0x0041d160 */
/* ADDRESS: GOLD 0x00423e70 */
/* ADDRESS: GOLDDE 0x00423e70 */
void msx_SetFadeMsTime(int duration_ms)
{
	msx_TrackFadeDuration = duration_ms;
}

/* ADDRESS: GOLDDETL 0x0041d170 */
/* ADDRESS: GOLD 0x00423e80 */
/* ADDRESS: GOLDTL 0x00420210 */
/* ADDRESS: GOLDDE 0x00423e80 */
void msx_PositionTracker(void)
{
	int track_index;
	MSX_TRACK_CHANNEL* track;
	unsigned int target_volume;
	int fade_duration;
	unsigned int fade_volume;
	unsigned int master_fade_elapsed;

	if (msx_TrackDriver != 0) {
		for (track_index = 0; track_index < 10; track_index++) {
			track = &msx_trackCache[track_index];
			if (track->active == 0) {
				continue;
			}
			if (track->handle == 0) {
				track->active = 0;
				if (track->next != 0) {
					if (track->next->handle != 0) {
						sfx_PauseStream(track->next->handle, 0);
						track->next->active = 1;
					}
					track->next->queued = 0;
					track->next = 0;
				}
				continue;
			}
			sfx_GetStreamMsPosition(track->handle, &track->position_ms);
			if (track->is_ambient != 0) {
				continue;
			}
			if (sfx_GetStreamStatus(track->handle) != 4 && sfx_GetStreamStatus(track->handle) != 0x10) {
				track->active = 0;
				track->fade_mode = 0;
				sfx_CloseStream(track->handle);
				track->handle = 0;
				if (track->next != 0 && track->next->handle != 0) {
					sfx_PauseStream(track->next->handle, 0);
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
				sfx_SetStreamVolume(track->handle, track->current_volume);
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
						sfx_SetStreamVolume(track->handle, fade_volume);
					}
					else {
						track->fade_mode = 0;
						track->current_volume = 0;
						sfx_SetStreamVolume(track->handle, 0);
						sfx_CloseStream(track->handle);
						track->handle = 0;
						track->active = 0;
						if (track->next != 0) {
							sfx_PauseStream(track->next->handle, 0);
							track->next->active = 1;
							track->next->queued = 0;
							track->next = 0;
						}
					}
				}
				else {
					track->fade_mode = fade_volume;
					track->current_volume = fade_volume;
					sfx_SetStreamVolume(track->handle, fade_volume);
					sfx_CloseStream(track->handle);
					track->handle = 0;
					track->active = 0;
					if (track->next != 0) {
						sfx_PauseStream(track->next->handle, 0);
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
			msx_SetMasterVolume(msx_MasterVolume);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0041d490 */
/* ADDRESS: GOLD 0x004241a0 */
/* ADDRESS: GOLDTL 0x00420530 */
/* ADDRESS: GOLDDE 0x004241a0 */
void msx_Fade(float targetScale, int duration)
{
	if (msx_TrackDriver == 0 || targetScale < 0.0f || targetScale > 1.0f) {
		return;
	}
	EnterCriticalSection(&msx_cs);
	if (duration == 0) {
		msx_MasterFadeScale = targetScale;
		msx_SetMasterVolume(msx_MasterVolume);
		LeaveCriticalSection(&msx_cs);
		return;
	}
	msx_MasterFadeDuration = duration;
	msx_MasterFadeTarget = targetScale;
	msx_MasterFadeStart = msx_MasterFadeScale;
	msx_MasterFadeStartTime = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
	LeaveCriticalSection(&msx_cs);
}

/* ADDRESS: GOLDDETL 0x0041d540 */
/* ADDRESS: GOLD 0x00424250 */
/* ADDRESS: GOLDTL 0x004205e0 */
/* ADDRESS: GOLDDE 0x00424250 */
MSX_TRACK_CHANNEL* msx_FindTrack(const char* name)
{
	int track_index;

	for (track_index = 0; track_index < 10; track_index++) {
		if (strcmp(msx_trackCache[track_index].name, name) == 0) {
			return &msx_trackCache[track_index];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0041d5b0 */
/* ADDRESS: GOLD 0x004242c0 */
/* ADDRESS: GOLDTL 0x00420650 */
/* ADDRESS: GOLDDE 0x004242c0 */
MSX_TRACK_CHANNEL* msx_FindActiveTrack(void)
{
	int track_index;

	for (track_index = 0; track_index < 10; track_index++) {
		if (msx_trackCache[track_index].is_ambient == 0 && msx_trackCache[track_index].active != 0) {
			return &msx_trackCache[track_index];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0041d5f0 */
/* ADDRESS: GOLD 0x00424300 */
/* ADDRESS: GOLDTL 0x00420690 */
/* ADDRESS: GOLDDE 0x00424300 */
MSX_TRACK_CHANNEL* FindFreeTrack(void)
{
	int track_index;

	for (track_index = 0; track_index < 10; track_index++) {
		if (msx_trackCache[track_index].active == 0 && msx_trackCache[track_index].handle == 0 &&
			msx_trackCache[track_index].position_ms == 0) {
			return &msx_trackCache[track_index];
		}
	}
	for (track_index = 0; track_index < 10; track_index++) {
		if (msx_trackCache[track_index].active == 0 && msx_trackCache[track_index].handle == 0) {
			return &msx_trackCache[track_index];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0041d660 */
/* ADDRESS: GOLD 0x00424370 */
/* ADDRESS: GOLDTL 0x00420700 */
/* ADDRESS: GOLDDE 0x00424370 */
void msx_FadeTrack(MSX_TRACK_CHANNEL* track, int mode)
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
	sfx_GetStreamMsPosition(track->handle, &track->position_ms);
	track->fade_start_ms = track->position_ms;
	track->fade_start_volume = track->current_volume;
	track->fade_mode = mode;
}

/* ADDRESS: GOLDDETL 0x0041d6c0 */
/* ADDRESS: GOLD 0x004243d0 */
/* ADDRESS: GOLDTL 0x00420760 */
/* ADDRESS: GOLDDE 0x004243d0 */
void msx_SetRootPath(const char* path)
{
	strcpy(msx_rootPath, path);
}

/* ADDRESS: GOLDDETL 0x0041d6e0 */
/* ADDRESS: GOLD 0x004243f0 */
/* ADDRESS: GOLDTL 0x00420780 */
/* ADDRESS: GOLDDE 0x004243f0 */
MSX_TRACK_CHANNEL* msx_PlayAmbient(const char* name, int volume)
{
	MSX_TRACK_CHANNEL* track;

	if (msx_AmbientDriver == 0) {
		return &msx_DummyTrack;
	}
	EnterCriticalSection(&msx_cs);
	track = msx_FindTrack(name);
	if (track == 0) {
		track = FindFreeTrack();
		if (track != 0) {
			memset(track, 0, sizeof(MSX_TRACK_CHANNEL));
			strcpy(track->name, name);
		}
	}
	if (track != 0) {
		track->is_ambient = 1;
		if (track->handle != 0) {
			sfx_CloseStream(track->handle);
			track->handle = 0;
		}
		if (msx_PlayTrackByHandle(track, 1) == 0) {
			msx_SetTrackVolumeByHandle(track, volume);
			LeaveCriticalSection(&msx_cs);
			return track;
		}
	}
	LeaveCriticalSection(&msx_cs);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0041d7a0 */
/* ADDRESS: GOLD 0x004244b0 */
/* ADDRESS: GOLDTL 0x00420840 */
/* ADDRESS: GOLDDE 0x004244b0 */
void msx_StopAmbient(MSX_TRACK_CHANNEL* track)
{
	if (msx_AmbientDriver != 0) {
		if (track->is_ambient == 0) {
			_assert("hTrack->bAmbient", "D:\\develop\\units\\Msx\\msx.c", 0x2e5);
		}
		EnterCriticalSection(&msx_cs);
		msx_StopTrackByHandle(track, 0);
		LeaveCriticalSection(&msx_cs);
	}
}
