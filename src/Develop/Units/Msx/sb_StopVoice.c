#include "Develop/Units/Msx/msx.h"

extern volatile int gm_GameTicks;

/* ADDRESS: GOLDDETL 0x00420580 */
/* ADDRESS: GOLD 0x00427290 */
/* ADDRESS: GOLDTL 0x004237f0 */
/* ADDRESS: GOLDDE 0x00427290 */
void sb_StopVoice(int* voice, int fade)
{
	SOUND_VOICE* voiceState;
	if (sb_WaveDriver != 0 && voice != 0) {
		voiceState = (SOUND_VOICE*) voice;
		if (fade != 0) {
			voiceState->playback_flags |= 2;
			voiceState->fade_start_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
			return;
		}
		msx_EndSample(voiceState->sample_handle);
		voiceState->playback_flags |= 8;
	}
}
