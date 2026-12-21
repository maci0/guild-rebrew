/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void msx_InitSample(int sample_handle);

/* ADDRESS: GOLDDETL 0x0041f830 */
/* ADDRESS: GOLD 0x00426540 */
/* ADDRESS: GOLDTL 0x004229b0 */
/* ADDRESS: GOLDDE 0x00426540 */
Voice* sb_AllocVoice(void)
{
	Voice* oldest_available_voice;
	int voice_index;

	oldest_available_voice = 0;
	if (sb_WaveDriver == 0) {
		return &sb_DummyVoice;
	}
	if (((Voice*) sb_Voices) != 0) {
		for (voice_index = 0; voice_index < sb_VoiceCount; voice_index++) {
			if (msx_GetSampleStatus(((Voice*) sb_Voices)[voice_index].sample_handle) != 4 &&
				(((Voice*) sb_Voices)[voice_index].playback_flags & 0x10) == 0) {
				oldest_available_voice = &((Voice*) sb_Voices)[voice_index++];
				break;
			}
		}
		if (oldest_available_voice != 0) {
			for (; voice_index < sb_VoiceCount; voice_index++) {
				if (((Voice*) sb_Voices)[voice_index].last_start_tick < oldest_available_voice->last_start_tick &&
					msx_GetSampleStatus(((Voice*) sb_Voices)[voice_index].sample_handle) != 4 &&
					(((Voice*) sb_Voices)[voice_index].playback_flags & 0x10) == 0) {
					oldest_available_voice = &((Voice*) sb_Voices)[voice_index];
				}
			}
			msx_InitSample(oldest_available_voice->sample_handle);
			oldest_available_voice->playback_flags = 0;
			oldest_available_voice->repeat_interval = 0;
			oldest_available_voice->loop_count = 1;
		}
	}
	return oldest_available_voice;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_6b7d7c[268];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_6b7d8c[252];
#endif
