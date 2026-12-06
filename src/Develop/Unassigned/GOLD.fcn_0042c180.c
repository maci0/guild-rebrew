#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/Msx/msx_handle_ops.h"
typedef void (__stdcall *F)(int, int, int);

/* ADDRESS: GOLD 0x0042c180 */
int msx_GetStreamPosition(int a1, int a2)
{
	int r;

	r = 0;
	if (msx_Initialized != 0) {
		if (msx_FindRegisteredStreamIndex(a1) >= 0) {
			(*(F *)0x5eb2e8)(a1, a2, r);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
