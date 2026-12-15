/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void sb_StopVoice(Voice* voice, int fade);

/* ADDRESS: GOLDTL 0x00423010 */
void sb_StopAllVoices(int fade)
{
	int i;
	int fadeStartTick;
	Voice* voice;

	if (sb_WaveDriver == 0) {
		return;
	}
	if (fade == 0) {
		for (i = 0; i < sb_VoiceCount; i++) {
			voice = &((Voice*) sb_Voices)[i];
			if (voice->sample != 0 && msx_GetSampleStatus(voice->sample_handle) == 4) {
				sb_StopVoice(voice, 0);
			}
		}
		return;
	}
	fadeStartTick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
	sb_StopAllFadeDuration = fade;
	sb_VoicesFadingOut = 1;
	for (i = 0; i < sb_VoiceCount; i++) {
		voice = &((Voice*) sb_Voices)[i];
		if (voice->sample != 0 && msx_GetSampleStatus(voice->sample_handle) == 4) {
			voice->fade_start_tick = fadeStartTick;
		}
	}
}
