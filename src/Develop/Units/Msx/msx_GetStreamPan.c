#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef int(__stdcall* f)(int);
extern f imp_AIL_stream_pan;

/* ADDRESS: GOLDTL 0x0042afc0 */
int msx_GetStreamPan(int streamHandle, int* outPan)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			*outPan = imp_AIL_stream_pan(streamHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
