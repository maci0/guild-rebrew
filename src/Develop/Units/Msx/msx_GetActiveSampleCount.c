#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef int(__stdcall* f)(int);
extern f imp_AIL_active_sample_count;

/* ADDRESS: GOLDTL 0x0042a660 */
int msx_GetActiveSampleCount(int* input, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindWaveDriverIndex((int) input) >= 0) {
			*out = imp_AIL_active_sample_count(*input);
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
