#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
typedef void (__stdcall *F)(int, int);

extern int msx_Initialized;
/* ADDRESS: GOLD 0x0042be40 */
int fcn_0042be40(int a1, int a2)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(a1) >= 0) {
			(*(F *)0x5eb354)(a1, a2);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
