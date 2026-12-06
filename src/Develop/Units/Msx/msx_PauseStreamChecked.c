#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/Msx/msx_handle_ops.h"
typedef void (__stdcall *AIL_PAUSE_STREAM_FN)(int, int);

/* ADDRESS: GOLD 0x0042c010 */
int msx_PauseStreamChecked(int streamHandle, int paused)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			(*(AIL_PAUSE_STREAM_FN *)0x5eb338)(streamHandle, paused);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
