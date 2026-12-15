#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) void __stdcall AIL_stop_sample(int);

/* ADDRESS: GOLDTL 0x0042a820 */
int msx_StopSample(int key)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(key) >= 0) {
			AIL_stop_sample(key);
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
