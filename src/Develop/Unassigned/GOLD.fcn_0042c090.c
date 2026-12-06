#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/Msx/msx_handle_ops.h"
typedef void (__stdcall *AIL_SET_STREAM_LOOP_COUNT_FN)(int, int);

/* ADDRESS: GOLD 0x0042c090 */
int msx_SetStreamLoopCountChecked(int streamHandle, int loopCount)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			(*(AIL_SET_STREAM_LOOP_COUNT_FN *)0x5eb334)(streamHandle, loopCount);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
