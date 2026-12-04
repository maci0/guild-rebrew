#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
typedef void (__stdcall *fcn_0042bd00_f)(int);

extern int msx_Initialized;
/* ADDRESS: GOLD 0x0042bd00 */
int fcn_0042bd00(int a1)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(a1) >= 0) {
			(*(fcn_0042bd00_f *)0x5eb2fc)(a1);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
