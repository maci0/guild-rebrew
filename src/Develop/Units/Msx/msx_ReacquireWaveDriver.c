#include "Develop/DieGildeAddOn/game/game_data.h"
int msx_FindWaveDriverIndex(int);
__declspec(dllimport) int __stdcall AIL_digital_handle_reacquire(int);
__declspec(dllimport) int __stdcall PostMessageA(int, unsigned int, int*, int);

/* ADDRESS: GOLDDETL 0x00424da0 */
/* ADDRESS: GOLD 0x0042bab0 */
/* ADDRESS: GOLDTL 0x0042a410 */
/* ADDRESS: GOLDDE 0x0042bab0 */
void msx_ReacquireWaveDriver(int* audio, int window, unsigned int message)
{
	if (msx_Initialized != 0 && message >= 0x400 && msx_FindWaveDriverIndex((int) audio) >= 0 &&
		AIL_digital_handle_reacquire(*audio) == 0) {
		PostMessageA(window, message, audio, 0);
	}
}
