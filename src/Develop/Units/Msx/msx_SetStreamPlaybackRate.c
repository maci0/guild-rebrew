#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef int(__stdcall* f)(int, int);

/* ADDRESS: GOLDTL 0x0042add0 */
int msx_SetStreamPlaybackRate(int streamHandle, int rate)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			(*(f*) 0x00662414)(streamHandle, rate);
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
