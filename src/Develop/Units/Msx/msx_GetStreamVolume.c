#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef int (__stdcall* f)(int);

int __cdecl msx_GetStreamVolume(int a1, int* out)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(a1) >= 0) {
			*out = (*(f*) 0x00662430)(a1);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
