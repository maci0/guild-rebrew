#include "Develop/Units/Msx/msx.h"

extern volatile int gm_GameTicks;

/* ADDRESS: GOLDDE 0x00420580 */
/* ADDRESS: GOLD 0x00427290 */
/* ADDRESS: GOLDTL 0x004237f0 */
void sb_StopVoice(int* p, int fade)
{
	if (sb_WaveDriver != 0 && p != 0) {
		if (fade != 0) {
			p[5] |= 2;
			p[4] = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
			return;
		}
		msx_EndSample(p[0]);
		p[5] |= 8;
	}
}
