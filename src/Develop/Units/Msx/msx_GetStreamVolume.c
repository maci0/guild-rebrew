#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef int(__stdcall* f)(int);
extern f imp_AIL_stream_volume;

/* ADDRESS: GOLDTL 0x0042af80 */
int msx_GetStreamVolume(int streamHandle, int* outVolume)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			*outVolume = imp_AIL_stream_volume(streamHandle);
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
