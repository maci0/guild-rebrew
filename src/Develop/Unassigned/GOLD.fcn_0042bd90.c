#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
typedef void (__stdcall *fcn_0042bd90_f)(int);

extern int msx_Initialized;
/* ADDRESS: GOLD 0x0042bd90 */
int fcn_0042bd90(int a1)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(a1) >= 0) {
			(*(fcn_0042bd90_f *)0x5eb2f0)(a1);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
