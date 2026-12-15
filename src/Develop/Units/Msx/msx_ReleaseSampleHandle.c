typedef void(__stdcall* MSX_RELEASE_SAMPLE_HANDLE_FN)(int);
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
extern MSX_RELEASE_SAMPLE_HANDLE_FN imp_AIL_release_sample_handle;

/* ADDRESS: GOLDDE 0x00424f30 */
/* ADDRESS: GOLD 0x0042bc40 */
/* ADDRESS: GOLDTL 0x0042a6a0 */
int msx_ReleaseSampleHandle(int handle)
{
	int r = 0;
	int i;
	int j;

	if (msx_Initialized != 0 && (i = msx_FindSampleDriverIndex(handle)) >= 0 &&
		(j = msx_FindSampleHandleIndex(handle)) >= 0) {
		imp_AIL_release_sample_handle(handle);
		msx_SampleHandles[i][j] = r;
		msx_WaveDrivers[i][5]--;
	}
	else {
		r = -1;
	}
	return r;
}
