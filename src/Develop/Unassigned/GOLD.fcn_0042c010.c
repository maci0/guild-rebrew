#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
typedef void (__stdcall *F)(int, int);

extern int msx_Initialized;
/* ADDRESS: GOLD 0x0042c010 */
int fcn_0042c010(int a1, int a2)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (fcn_0042c2c0(a1) >= 0) {
			(*(F *)0x5eb338)(a1, a2);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
