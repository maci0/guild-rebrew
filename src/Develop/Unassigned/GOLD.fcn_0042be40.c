#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/Msx/msx_handle_ops.h"
typedef void (__stdcall *AIL_SET_SAMPLE_LOOP_COUNT_FN)(int, int);

/* ADDRESS: GOLD 0x0042be40 */
int msx_SetSampleLoopCountChecked(int sampleHandle, int loopCount)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			(*(AIL_SET_SAMPLE_LOOP_COUNT_FN *)0x5eb354)(sampleHandle, loopCount);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
