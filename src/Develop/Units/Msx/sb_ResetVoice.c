#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDTL 0x004224f0 */
void sb_ResetVoice(int* voice)
{
	SOUND_VOICE* voice_state;
	if (sb_WaveDriver != 0 && voice != 0) {
		voice_state = (SOUND_VOICE*) voice;
		msx_StopSample(voice_state->sample_handle);
		voice_state->last_start_tick = 0;
		voice_state->vol = 0x7f;
		voice_state->pan = 0x3f;
	}
}
