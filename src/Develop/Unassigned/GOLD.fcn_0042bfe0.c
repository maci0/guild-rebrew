#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/Msx/msx_handle_ops.h"
typedef void (__stdcall *AIL_START_STREAM_FN)(int);

/* ADDRESS: GOLD 0x0042bfe0 */
int msx_StartStreamChecked(int streamHandle)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			(*(AIL_START_STREAM_FN *) 0x5eb344)(streamHandle);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
