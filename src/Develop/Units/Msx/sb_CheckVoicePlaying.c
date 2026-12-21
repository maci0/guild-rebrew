#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDDETL 0x00420210 */
/* ADDRESS: GOLD 0x00426f20 */
/* ADDRESS: GOLDTL 0x00423460 */
/* ADDRESS: GOLDDE 0x00426f20 */
int sb_CheckVoicePlaying(int* voice)
{
	SOUND_VOICE* voice_state;
	int playing_result;

	playing_result = 0;
	voice_state = (SOUND_VOICE*) voice;
	if (sb_WaveDriver == 0) {
		return 1;
	}
	if (voice_state != 0 && voice_state->sample_handle != 0 && msx_GetSampleStatus(voice_state->sample_handle) == 4) {
		playing_result = -1;
	}
	return playing_result;
}
