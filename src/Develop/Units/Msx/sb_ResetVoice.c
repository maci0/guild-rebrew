#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDTL 0x004224f0 */
void sb_ResetVoice(int* voice)
{
	if (sb_WaveDriver != 0 && voice != 0) {
		msx_StopSample(voice[0]);
		voice[2] = 0;
		voice[9] = 0x7f;
		voice[10] = 0x3f;
	}
}
