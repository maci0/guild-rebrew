#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/Msx/msx_handle_ops.h"
typedef void (__stdcall *AIL_SET_SAMPLE_PAN_FN)(int, int);

/* ADDRESS: GOLD 0x0042be00 */
int msx_SetSamplePanChecked(int sampleHandle, int pan)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(sampleHandle) >= 0) {
			(*(AIL_SET_SAMPLE_PAN_FN *)0x5eb350)(sampleHandle, pan);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
