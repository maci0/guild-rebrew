#include "msx.h"

extern volatile int gm_GameTicks;

int msx_SetStreamVolume(int h, int v);

#if defined(REBREW_GOLD)
/* Gold uses independently bound stream wrappers and its native fade-duration global. */
#include "msx_handle_ops.h"
#define msx_PauseStream msx_PauseStreamChecked
#define msx_SetStreamVolume msx_SetStreamVolumeChecked
#endif

/* ADDRESS: GOLDDE 0x0041d170 */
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
					track->next->b105 = 0;
					track->next = 0;
				}
				continue;
			}
			msx_GetStreamMsPosition(track->handle, &track->f10c);
			if (track->bAmbient != 0) {
				continue;
			}
			if (msx_GetStreamStatus(track->handle) != 4 && msx_GetStreamStatus(track->handle) != 0x10) {
				track->active = 0;
				track->f114 = 0;
				msx_CloseStream(track->handle);
				track->handle = 0;
				if (track->next != 0 && track->next->handle != 0) {
					msx_PauseStream(track->next->handle, 0);
					track->next->active = 1;
					track->next->b105 = 0;
					track->next = 0;
				}
			}
			if (track->f114 == 1) {
				if (track->f10c < track->f110) {
					track->f10c = track->f110;
				}
				if (track->f120 != 0) {
					fade_duration = track->f120 * msx_TrackFadeDuration / track->f118;
				}
				else {
					fade_duration = msx_TrackFadeDuration;
				}
				if (fade_duration != 0 && fade_duration > track->f10c - track->f110) {
					track->f11c = (track->f10c - track->f110) * track->f118 / fade_duration;
					if (abs(track->f118 - track->f11c) < 2) {
						track->f114 = 0;
						track->f11c = track->f118;
					}
				}
				else {
					track->f114 = 0;
					track->f11c = track->f118;
				}
				msx_SetStreamVolume(track->handle, track->f11c);
			}
			else if (track->f114 == 2) {
				if (track->f10c < track->f110) {
					track->f10c = track->f110;
				}
				fade_duration = track->f120 * msx_TrackFadeDuration / track->f118;
				fade_volume = 0;
				if (fade_duration != 0 && fade_duration > track->f10c - track->f110) {
					fade_volume = (track->f110 - track->f10c + fade_duration) * track->f118 / fade_duration;
					track->f11c = fade_volume;
					if (fade_volume > 2) {
						msx_SetStreamVolume(track->handle, fade_volume);
					}
					else {
						track->f114 = 0;
						track->f11c = 0;
						msx_SetStreamVolume(track->handle, 0);
						msx_CloseStream(track->handle);
						track->handle = 0;
						track->active = 0;
						if (track->next != 0) {
							msx_PauseStream(track->next->handle, 0);
							track->next->active = 1;
							track->next->b105 = 0;
							track->next = 0;
						}
					}
				}
				else {
					track->f114 = fade_volume;
					track->f11c = fade_volume;
					msx_SetStreamVolume(track->handle, fade_volume);
					msx_CloseStream(track->handle);
					track->handle = 0;
					track->active = 0;
					if (track->next != 0) {
						msx_PauseStream(track->next->handle, 0);
						track->next->active = 1;
						track->next->b105 = 0;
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
