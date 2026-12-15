#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef void(__stdcall* MSX_STOP_SAMPLE_FN)(int);
extern MSX_STOP_SAMPLE_FN imp_AIL_stop_sample;

/* ADDRESS: GOLDTL 0x0042a820 */
int msx_StopSample(int key)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(key) >= 0) {
			imp_AIL_stop_sample(key);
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
