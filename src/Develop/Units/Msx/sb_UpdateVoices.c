#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_bank_sample_slot.h"
#include "Develop/client_types.h"
extern char* sb_Voices;

extern void msx_SetSampleVolume(int sampleHandle, int volume);
extern void sb_StopVoice(void* voice_state, int fade);
extern void sb_StartVoice(void* voice_state, int fadeIn, int loopLimit);

typedef SOUND_VOICE VOICE_FADE_STATE;

/* ADDRESS: GOLDTL 0x00422150 */
/* ADDRESS: GOLDDETL 0x0041f010 */
/* ADDRESS: GOLD 0x00425d20 */
/* ADDRESS: GOLDDE 0x00425d20 */
void sb_UpdateVoices(void)
{
	int current_tick;
	VOICE_FADE_STATE* voice_state;
	int voice_index;
	unsigned int value;

	if (sb_WaveDriver == 0) {
		return;
	}
	if (sb_VoicesFadingOut == 0) {
		if (sb_SampleFadeDuration == 0) {
			return;
		}
		current_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
		voice_index = 0;
		if (sb_VoiceCount <= 0) {
			return;
		}
		do {
			voice_state = &((VOICE_FADE_STATE*) sb_Voices)[voice_index];
			if (voice_state->sample != 0) {
				if (voice_state->playback_flags & 0x10) {
					((SB_BANK_SAMPLE_SLOT*) voice_state->sample)->last_play_tick = current_tick;
					voice_state->last_start_tick = current_tick;
				}
				if (msx_GetSampleStatus(voice_state->sample_handle) == 4) {
					if (voice_state->playback_flags & 3) {
						if ((unsigned int) (current_tick - voice_state->fade_start_tick) <
							(unsigned int) sb_SampleFadeDuration) {
							if (voice_state->playback_flags & 1) {
								msx_SetSampleVolume(
									voice_state->sample_handle,
									((float) (unsigned int) (current_tick - voice_state->fade_start_tick) /
									 (unsigned int) sb_SampleFadeDuration * (unsigned int) voice_state->vol)
								);
							}
							else {
								msx_SetSampleVolume(
									voice_state->sample_handle,
									((float) (unsigned int) (voice_state->fade_start_tick - current_tick +
															 sb_SampleFadeDuration) /
									 (unsigned int) sb_SampleFadeDuration * (unsigned int) voice_state->vol)
								);
							}
						}
						else if (voice_state->playback_flags & 2) {
							msx_EndSample(voice_state->sample_handle);
							value = voice_state->playback_flags | 8;
							*(volatile int*) &voice_state->playback_flags = value;
							voice_state->fade_start_tick = 0;
							voice_state->playback_flags = voice_state->playback_flags & ~3;
						}
						else {
							msx_SetSampleVolume(voice_state->sample_handle, voice_state->vol);
							voice_state->playback_flags = voice_state->playback_flags & ~3;
							voice_state->fade_start_tick = 0;
						}
					}
				}
				else if (
					voice_state->repeat_interval != 0 && voice_state->loop_count != 1 &&
					(voice_state->playback_flags & 0xe) == 0
				) {
					if (voice_state->repeat_start_tick != 0) {
						if ((unsigned int) (voice_state->repeat_start_tick + voice_state->repeat_interval) <
							(unsigned int) (gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks)) {
							if (voice_state->loop_count != 0) {
								voice_state->loop_count--;
							}
							sb_StartVoice(voice_state, 0, voice_state->repeat_interval);
						}
					}
					else {
						voice_state->repeat_start_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
					}
				}
				else if (voice_state->callback != 0) {
					voice_state->callback(voice_state);
					voice_state->callback = 0;
				}
			}
			voice_index++;
		} while (voice_index < sb_VoiceCount);
	}
	else {
		current_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
		voice_index = 0;
		value = 1;
		if (sb_VoiceCount > 0) {
			do {
				voice_state = &((VOICE_FADE_STATE*) sb_Voices)[voice_index];
				if (voice_state->sample != 0 && msx_GetSampleStatus(voice_state->sample_handle) == 4) {
					value = 0;
					current_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
					if ((unsigned int) (current_tick - voice_state->fade_start_tick) <
						(unsigned int) sb_StopAllFadeDuration) {
						msx_SetSampleVolume(
							voice_state->sample_handle,
							((float) (unsigned int) (current_tick - voice_state->fade_start_tick) /
							 (unsigned int) sb_StopAllFadeDuration * (unsigned int) voice_state->vol)
						);
					}
					else {
						sb_StopVoice(voice_state, 0);
					}
				}
				voice_index++;
			} while (voice_index < sb_VoiceCount);
		}
		sb_VoicesFadingOut = value == 0 ? 1 : 0;
	}
}
