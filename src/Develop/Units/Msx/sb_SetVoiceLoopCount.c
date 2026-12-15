#include "Develop/Units/Msx/msx.h"

void msx_SetSampleLoopCount(int sampleHandle, int loopCount);

/* ADDRESS: GOLDDE 0x00420680 */
/* ADDRESS: GOLD 0x00427390 */
/* ADDRESS: GOLDTL 0x004238f0 */
void sb_SetVoiceLoopCount(int* voice, int loopCount)
{
	if (*(int*) ((char*) &sb_WaveDriver) == 0) {
		return;
	}
	if (voice == 0) {
		return;
	}
	*(int*) ((char*) voice + 0xc) = loopCount;
	msx_SetSampleLoopCount(*voice, loopCount);
}
