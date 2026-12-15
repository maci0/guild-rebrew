#include "Develop/Units/Msx/msx.h"

extern volatile int gm_GameTicks;

/* ADDRESS: GOLDDE 0x00420580 */
/* ADDRESS: GOLD 0x00427290 */
/* ADDRESS: GOLDTL 0x004237f0 */
void sb_StopVoice(int* voice, int fade)
{
	if (sb_WaveDriver != 0 && voice != 0) {
		if (fade != 0) {
			voice[5] |= 2;
			voice[4] = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
			return;
		}
		msx_EndSample(voice[0]);
		voice[5] |= 8;
	}
}
