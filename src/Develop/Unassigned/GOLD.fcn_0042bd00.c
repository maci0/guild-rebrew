#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
typedef void (__stdcall *AIL_INIT_SAMPLE_FN)(int);

/* ADDRESS: GOLD 0x0042bd00 */
int msx_InitSampleGold(int sampleHandle)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			(*(AIL_INIT_SAMPLE_FN *)0x5eb2fc)(sampleHandle);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
