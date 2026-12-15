/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void msx_InitSample(int h);

/* ADDRESS: GOLDDE 0x0041f830 */
/* ADDRESS: GOLD 0x00426540 */
/* ADDRESS: GOLDTL 0x004229b0 */
Voice* sb_AllocVoice(void)
{
	Voice* best;
	int i;

	best = 0;
	if (sb_WaveDriver == 0) {
		return &sb_DummyVoice;
	}
	if (((Voice*) sb_Voices) != 0) {
		for (i = 0; i < sb_VoiceCount; i++) {
			if (msx_GetSampleStatus(((Voice*) sb_Voices)[i].sample_handle) != 4 &&
				(((Voice*) sb_Voices)[i].playback_flags & 0x10) == 0) {
				best = &((Voice*) sb_Voices)[i++];
				break;
			}
		}
		if (best != 0) {
			for (; i < sb_VoiceCount; i++) {
				if (((Voice*) sb_Voices)[i].last_start_tick < best->last_start_tick &&
					msx_GetSampleStatus(((Voice*) sb_Voices)[i].sample_handle) != 4 &&
					(((Voice*) sb_Voices)[i].playback_flags & 0x10) == 0) {
					best = &((Voice*) sb_Voices)[i];
				}
			}
			msx_InitSample(best->sample_handle);
			best->playback_flags = 0;
			best->repeat_interval = 0;
			best->loop_count = 1;
		}
	}
	return best;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_6b7d7c[268];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_6b7d8c[252];
#endif
