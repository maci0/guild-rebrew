#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) int __stdcall AIL_active_sample_count(int);

/* ADDRESS: GOLDTL 0x0042a660 */
int msx_GetActiveSampleCount(int* input, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindWaveDriverIndex((int) input) >= 0) {
			*out = AIL_active_sample_count(*input);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}
