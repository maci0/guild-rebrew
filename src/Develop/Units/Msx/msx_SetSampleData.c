#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) int __stdcall AIL_set_named_sample_file(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x00424ee0 */
/* ADDRESS: GOLD 0x0042bbf0 */
/* ADDRESS: GOLDTL 0x0042a5d0 */
/* ADDRESS: GOLDDE 0x0042bbf0 */
int msx_SetSampleData(int sampleHandle, int fileExt, int data, int size)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			if (AIL_set_named_sample_file(sampleHandle, fileExt, data, size, 0) == 0) {
				r = -1;
			}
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
