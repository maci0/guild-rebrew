#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) void __stdcall AIL_set_digital_master_volume(int, int);

/* ADDRESS: GOLDDETL 0x00424a70 */
/* ADDRESS: GOLD 0x0042b780 */
/* ADDRESS: GOLDTL 0x0042a0e0 */
/* ADDRESS: GOLDDE 0x0042b780 */
int msx_SetMasterVolume(int* audio, int value)
{
	int result = 0;

	if (msx_FindWaveDriverIndex((int) audio) >= 0 && value >= 0 && value <= 0x7f) {
		AIL_set_digital_master_volume(*audio, value);
	}
	else {
		result = -1;
	}
	return result;
}
