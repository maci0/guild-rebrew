#include "Develop/Units/Msx/msx.h"

void msx_SetSampleLoopCount(int sampleHandle, int loopCount);

/* ADDRESS: GOLDDETL 0x00420680 */
/* ADDRESS: GOLD 0x00427390 */
/* ADDRESS: GOLDTL 0x004238f0 */
/* ADDRESS: GOLDDE 0x00427390 */
void sb_SetVoiceLoopCount(int* voice, int loopCount)
{
	SOUND_VOICE* voiceState;
	if (*(int*) ((char*) &sb_WaveDriver) == 0) {
		return;
	}
	if (voice == 0) {
		return;
	}
	voiceState = (SOUND_VOICE*) voice;
	voiceState->loop_count = loopCount;
	msx_SetSampleLoopCount(voiceState->sample_handle, loopCount);
}
