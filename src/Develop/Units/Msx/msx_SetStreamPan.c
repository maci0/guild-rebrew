#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef int(__stdcall* f)(int, int);

/* ADDRESS: GOLDTL 0x0042ae50 */
int msx_SetStreamPan(int streamHandle, int pan)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			(*(f*) 0x0066241c)(streamHandle, pan);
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
