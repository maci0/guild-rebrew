#include "Develop/Units/Msx/msx.h"
/* ADDRESS: GOLDTL 0x00423590 */
void sb_SetVoiceCallback(int voice_address, int callback_address)
{
	SOUND_VOICE* voice_state;
	if (sb_WaveDriver != 0 && voice_address != 0) {
		voice_state = (SOUND_VOICE*) voice_address;
		voice_state->callback = (void (*)(void*)) callback_address;
	}
}
