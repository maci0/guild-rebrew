#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/Msx/msx_handle_ops.h"
typedef void (__stdcall *AIL_SET_STREAM_VOLUME_FN)(int, int);

/* ADDRESS: GOLD 0x0042c050 */
int msx_SetStreamVolumeChecked(int streamHandle, int volume)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(streamHandle) >= 0) {
			(*(AIL_SET_STREAM_VOLUME_FN *)0x5eb33c)(streamHandle, volume);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
