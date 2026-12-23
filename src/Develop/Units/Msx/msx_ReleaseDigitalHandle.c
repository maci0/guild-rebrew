#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) int __stdcall AIL_digital_handle_release(int);

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x00424d20 */
/* ADDRESS: GOLD 0x0042ba30 */
/* ADDRESS: GOLDTL 0x0042a390 */
/* ADDRESS: GOLDDE 0x0042ba30 */
int msx_ReleaseDigitalHandle(int* audio)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindWaveDriverIndex((int) audio) >= 0) {
			if (AIL_digital_handle_release(*audio) == 0) {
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
