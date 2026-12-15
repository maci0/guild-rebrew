#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
extern char* sb_Voices;

extern void msx_SetSampleVolume(int sampleHandle, int volume);
extern void sb_StopVoice(void* voiceState, int fade);
extern void sb_StartVoice(void* voiceState, int fadeIn, int loopLimit);

typedef SOUND_VOICE VOICE_FADE_STATE;

/* ADDRESS: GOLDTL 0x00422150 */
/* ADDRESS: GOLDDE 0x0041f010 */
/* ADDRESS: GOLD 0x00425d20 */
void sb_UpdateVoices(void)
{
	int now;
	VOICE_FADE_STATE* voiceState;
	int i;
	unsigned int value;
	int dt;

	if (sb_WaveDriver == 0) {
		return;
	}
	if (sb_VoicesFadingOut == 0) {
		if (sb_SampleFadeDuration == 0) {
			return;
		}
		now = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
		i = 0;
		if (sb_VoiceCount <= 0) {
			return;
		}
		do {
			voiceState = (VOICE_FADE_STATE*) (sb_Voices + i * 0x30);
			if (voiceState->sample != 0) {
				if (voiceState->playback_flags & 0x10) {
					*(int*) (voiceState->sample + 0x3c) = now;
					voiceState->last_start_tick = now;
				}
				if (msx_GetSampleStatus(voiceState->sample_handle) == 4) {
					if (voiceState->playback_flags & 3) {
						if ((unsigned int) (now - voiceState->fade_start_tick) < (unsigned int) sb_SampleFadeDuration) {
							if (voiceState->playback_flags & 1) {
								msx_SetSampleVolume(
									voiceState->sample_handle,
									((float) (unsigned int) (now - voiceState->fade_start_tick) /
									 (unsigned int) sb_SampleFadeDuration * (unsigned int) voiceState->vol)
								);
							}
							else {
								msx_SetSampleVolume(
									voiceState->sample_handle,
									((float) (unsigned int) (voiceState->fade_start_tick - now +
															 sb_SampleFadeDuration) /
									 (unsigned int) sb_SampleFadeDuration * (unsigned int) voiceState->vol)
								);
							}
						}
						else if (voiceState->playback_flags & 2) {
							msx_EndSample(voiceState->sample_handle);
							value = voiceState->playback_flags | 8;
							*(volatile int*) &voiceState->playback_flags = value;
							voiceState->fade_start_tick = 0;
							voiceState->playback_flags = voiceState->playback_flags & ~3;
						}
						else {
							msx_SetSampleVolume(voiceState->sample_handle, voiceState->vol);
							voiceState->playback_flags = voiceState->playback_flags & ~3;
							voiceState->fade_start_tick = 0;
						}
					}
				}
				else if (
					voiceState->repeat_interval != 0 && voiceState->loop_count != 1 &&
					(voiceState->playback_flags & 0xe) == 0
				) {
					if (voiceState->repeat_start_tick != 0) {
						if ((unsigned int) (voiceState->repeat_start_tick + voiceState->repeat_interval) <
							(unsigned int) (gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks)) {
							if (voiceState->loop_count != 0) {
								voiceState->loop_count--;
							}
							sb_StartVoice(voiceState, 0, voiceState->repeat_interval);
						}
					}
					else {
						voiceState->repeat_start_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
					}
				}
				else if (voiceState->callback != 0) {
					voiceState->callback(voiceState);
					voiceState->callback = 0;
				}
			}
			i++;
		} while (i < sb_VoiceCount);
	}
	else {
		now = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
		i = 0;
		value = 1;
		if (sb_VoiceCount > 0) {
			do {
				voiceState = (VOICE_FADE_STATE*) (sb_Voices + i * 0x30);
				if (voiceState->sample != 0 && msx_GetSampleStatus(voiceState->sample_handle) == 4) {
					value = 0;
					now = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
					if ((unsigned int) (now - voiceState->fade_start_tick) < (unsigned int) sb_StopAllFadeDuration) {
						msx_SetSampleVolume(
							voiceState->sample_handle,
							((float) (unsigned int) (now - voiceState->fade_start_tick) /
							 (unsigned int) sb_StopAllFadeDuration * (unsigned int) voiceState->vol)
						);
					}
					else {
						sb_StopVoice(voiceState, 0);
					}
				}
				i++;
			} while (i < sb_VoiceCount);
		}
		sb_VoicesFadingOut = value == 0 ? 1 : 0;
	}
}
