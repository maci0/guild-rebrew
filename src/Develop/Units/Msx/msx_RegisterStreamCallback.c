#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef int(__stdcall* f)(int, int);
extern f imp_AIL_register_stream_callback;

/* ADDRESS: GOLDTL 0x0042b0c0 */
int msx_RegisterStreamCallback(int streamHandle, int callback)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			imp_AIL_register_stream_callback(streamHandle, callback);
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
