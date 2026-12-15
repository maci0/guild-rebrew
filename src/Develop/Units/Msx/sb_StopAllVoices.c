/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void sb_StopVoice(Voice* voice, int fade_duration);

/* ADDRESS: GOLDTL 0x00423010 */
void sb_StopAllVoices(int fade_duration)
{
	int voice_index;
	int fade_start_tick;
	Voice* voice;

	if (sb_WaveDriver == 0) {
		return;
	}
	if (fade_duration == 0) {
		for (voice_index = 0; voice_index < sb_VoiceCount; voice_index++) {
			voice = &((Voice*) sb_Voices)[voice_index];
			if (voice->sample != 0 && msx_GetSampleStatus(voice->sample_handle) == 4) {
				sb_StopVoice(voice, 0);
			}
		}
		return;
	}
	fade_start_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
	sb_StopAllFadeDuration = fade_duration;
	sb_VoicesFadingOut = 1;
	for (voice_index = 0; voice_index < sb_VoiceCount; voice_index++) {
		voice = &((Voice*) sb_Voices)[voice_index];
		if (voice->sample != 0 && msx_GetSampleStatus(voice->sample_handle) == 4) {
			voice->fade_start_tick = fade_start_tick;
		}
	}
}
