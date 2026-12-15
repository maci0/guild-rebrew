#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) int __stdcall AIL_register_stream_callback(int, int);

/* ADDRESS: GOLDTL 0x0042b0c0 */
int msx_RegisterStreamCallback(int streamHandle, int callback)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_register_stream_callback(streamHandle, callback);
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
