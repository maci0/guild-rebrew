#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_bank_sample_slot.h"

void sb_StartVoice(int*, int, int);

/* ADDRESS: GOLDDETL 0x00420300 */
/* ADDRESS: GOLD 0x00427010 */
/* ADDRESS: GOLDTL 0x00423550 */
/* ADDRESS: GOLDDE 0x00427010 */
void sb_ResumeOrStartVoice(int* voice)
{
	SOUND_VOICE* voiceState;
	voiceState = (SOUND_VOICE*) voice;
	if (sb_WaveDriver != 0 && voiceState->sample_handle != 0) {
		if (((SB_BANK_SAMPLE_SLOT*) voiceState->sample)->loaded_payload == 0) {
			sb_StartVoice(voice, 0, 0);
			return;
		}
		msx_ResumeSample(voiceState->sample_handle);
	}
}
