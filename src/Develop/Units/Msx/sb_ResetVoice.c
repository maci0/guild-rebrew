#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDTL 0x004224f0 */
void sb_ResetVoice(int* voice)
{
	SOUND_VOICE* voiceState;
	if (sb_WaveDriver != 0 && voice != 0) {
		voiceState = (SOUND_VOICE*) voice;
		msx_StopSample(voiceState->sample_handle);
		voiceState->last_start_tick = 0;
		voiceState->vol = 0x7f;
		voiceState->pan = 0x3f;
	}
}
