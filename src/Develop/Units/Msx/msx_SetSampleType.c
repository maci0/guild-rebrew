#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef void(__stdcall* f)(int, int, int);
extern f imp_AIL_set_sample_type;

/* ADDRESS: GOLDTL 0x0042a620 */
int msx_SetSampleType(int sampleHandle, int format, int flags)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			imp_AIL_set_sample_type(sampleHandle, format, flags);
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
