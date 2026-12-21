typedef void(__stdcall* MSX_RELEASE_SAMPLE_HANDLE_FN)(int);
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/msx_dig_driver.h"
extern MSX_RELEASE_SAMPLE_HANDLE_FN imp_AIL_release_sample_handle;

/* ADDRESS: GOLDDETL 0x00424f30 */
/* ADDRESS: GOLD 0x0042bc40 */
/* ADDRESS: GOLDTL 0x0042a6a0 */
/* ADDRESS: GOLDDE 0x0042bc40 */
int msx_ReleaseSampleHandle(int sample_handle)
{
	int release_result = 0;
	int driver_index;
	int sample_index;

	if (msx_Initialized != 0 && (driver_index = msx_FindSampleDriverIndex(sample_handle)) >= 0 &&
		(sample_index = msx_FindSampleHandleIndex(sample_handle)) >= 0) {
		imp_AIL_release_sample_handle(sample_handle);
		msx_SampleHandles[driver_index][sample_index] = release_result;
		((MSX_DIG_DRIVER*) msx_WaveDrivers[driver_index])->active_handle_count--;
	}
	else {
		release_result = -1;
	}
	return release_result;
}
