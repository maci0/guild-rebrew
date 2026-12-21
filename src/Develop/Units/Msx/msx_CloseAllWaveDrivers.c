#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDETL 0x00424ce0 */
/* ADDRESS: GOLD 0x0042b9f0 */
/* ADDRESS: GOLDTL 0x0042a350 */
/* ADDRESS: GOLDDE 0x0042b9f0 */
int msx_CloseAllWaveDrivers(void)
{
	int r = 0;
	int a;

	if (msx_Initialized != 0) {
		for (a = (int) msx_WaveDrivers; a < (int) (msx_WaveDrivers + 16); a += 4) {
			if (*(int*) a != 0 && msx_ReleaseWaveDriver((int*) *(int*) a) == -1) {
				r = -1;
			}
		}
	}
	else {
		r = -1;
	}
	return r;
}
