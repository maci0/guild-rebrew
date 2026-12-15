#include "Develop/Units/Msx/msx.h"
/* ADDRESS: GOLDTL 0x00423590 */
void sb_SetVoiceCallback(int voice, int callback)
{
	SOUND_VOICE* voiceState;
	if (sb_WaveDriver != 0 && voice != 0) {
		voiceState = (SOUND_VOICE*) voice;
		voiceState->callback = (void (*)(void*)) callback;
	}
}
