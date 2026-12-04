#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef void (__stdcall* f)(int, int, int);

extern int msx_Initialized;
/* ADDRESS: GOLDTL 0x0042aad0 */
int msx_GetSamplePositionMs(int a1, int a2)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(a1) >= 0) {
			(*(f*) 0x6623f4)(a1, a2, 0);
		} else {
			result = -1;
		}
	} else {
		result = -1;
	}
	return result;
}
