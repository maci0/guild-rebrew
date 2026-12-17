#include "msx.h"

extern volatile int gm_GameTicks;

int msx_SetStreamVolume(int h, int v);

#if defined(REBREW_GOLD)
/* Gold uses independently bound stream wrappers and its native fade-duration global. */
#include "msx_handle_ops.h"
#define msx_PauseStream msx_PauseStreamChecked
#define msx_SetStreamVolume msx_SetStreamVolumeChecked
#endif

/* ADDRESS: GOLDDETL 0x0041d170 */
/* ADDRESS: GOLD 0x00423e80 */
/* ADDRESS: GOLDTL 0x00420210 */
void msx_UpdateTracks(void)
{
	int track_index;
	Chan_14cc460* track;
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
				fade_duration = track->fade_start_volume * msx_TrackFadeDuration / track->target_volume;
				fade_volume = 0;
				if (fade_duration != 0 && fade_duration > track->position_ms - track->fade_start_ms) {
					fade_volume = (track->fade_start_ms - track->position_ms + fade_duration) * track->target_volume /
								  fade_duration;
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
