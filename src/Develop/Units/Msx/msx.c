#include "msx.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int msx_GetTimerHighestDelay(void);

/* ADDRESS: GOLDDETL 0x0041cc20 */
/* ADDRESS: GOLD 0x00423930 */
/* ADDRESS: GOLDTL 0x0041fc10 */
/* ADDRESS: GOLDDE 0x00423930 */
void msx_SetTrackVolume(Chan_14cc460* track, int volume)
{
	if (msx_TrackDriver != 0 && track != 0) {
		EnterCriticalSection(&msx_TrackLock);
		track->target_volume = volume;
		if (track->fade_mode == 0 && track->active != 0) {
			track->current_volume = volume;
			if (track->handle != 0) {
				msx_SetStreamVolume(track->handle, volume);
			}
		}
		LeaveCriticalSection(&msx_TrackLock);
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
	EnterCriticalSection(&msx_TrackLock);
	track = FindTrackByName(name);
	LeaveCriticalSection(&msx_TrackLock);
	if (track == 0) {
		EnterCriticalSection(&msx_TrackLock);
		track = FindFreeTrack();
		if (track != 0) {
			memset(track, 0, sizeof(Chan_14cc460));
			strcpy(track->name, name);
		}
		LeaveCriticalSection(&msx_TrackLock);
	}
	track->is_ambient = 0;
	if (msx_StartTrackInternal(track, restart) == -1) {
		track = 0;
	}
	return track;
}

#if defined(REBREW_GOLD)
int __stdcall AIL_get_timer_highest_delay(void);
#define msx_GetTimerHighestDelay AIL_get_timer_highest_delay
#endif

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
	EnterCriticalSection(&msx_TrackLock);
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
				LeaveCriticalSection(&msx_TrackLock);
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
	LeaveCriticalSection(&msx_TrackLock);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0041d0e0 */
/* ADDRESS: GOLD 0x00423df0 */
/* ADDRESS: GOLDTL 0x00420120 */
/* ADDRESS: GOLDDE 0x00423df0 */
void msx_StopTrack(Chan_14cc460* track, int fade)
{
	if (msx_TrackDriver != 0) {
		EnterCriticalSection(&msx_TrackLock);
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
		LeaveCriticalSection(&msx_TrackLock);
	}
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
	EnterCriticalSection(&msx_TrackLock);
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
			LeaveCriticalSection(&msx_TrackLock);
			return track;
		}
	}
	LeaveCriticalSection(&msx_TrackLock);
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
		EnterCriticalSection(&msx_TrackLock);
		msx_StopTrack(track, 0);
		LeaveCriticalSection(&msx_TrackLock);
	}
}
unsigned char _dpad_14611a0[256] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char _dpad_14cb8f0[3248];
unsigned char _dpad_14cc5a0[8584];
