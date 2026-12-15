#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDDE 0x00420210 */
/* ADDRESS: GOLD 0x00426f20 */
/* ADDRESS: GOLDTL 0x00423460 */
int sb_CheckVoicePlaying(int* voice)
{
	SOUND_VOICE* voiceState;
	int status;

	status = 0;
	voiceState = (SOUND_VOICE*) voice;
	if (sb_WaveDriver == 0) {
		return 1;
	}
	if (voiceState != 0 && voiceState->sample_handle != 0 && msx_GetSampleStatus(voiceState->sample_handle) == 4) {
		status = -1;
	}
	return status;
}
