#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/msx_dig_driver.h"
typedef void(__stdcall* MSX_SET_PREFERENCE_FN)(int, int);
extern MSX_SET_PREFERENCE_FN imp_AIL_set_preference;

int msx_FindFreeSampleSlot(int*);
__declspec(dllimport) int __stdcall AIL_allocate_sample_handle(int);

/* ADDRESS: GOLDTL 0x0042a4a0 */
int msx_GetSampleHandleLimit(int* out_limit)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_CountActiveWaveDrivers() != 0 || msx_SampleHandleLimit != 0) {
			*out_limit = msx_SampleHandleLimit;
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLD 0x0042bb40 */
/* ADDRESS: GOLDTL 0x0042a4d0 */
/* ADDRESS: GOLDDETL 0x00424e30 */
/* ADDRESS: GOLDDE 0x0042bb40 */
int msx_SetSampleHandleLimit(int handle_limit)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_CountActiveWaveDrivers() <= 1) {
			msx_SampleHandleLimit = handle_limit;
			imp_AIL_set_preference(1, handle_limit);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLD 0x0042bb80 */
/* ADDRESS: GOLDTL 0x0042a510 */
/* ADDRESS: GOLDDETL 0x00424e70 */
/* ADDRESS: GOLDDE 0x0042bb80 */
int msx_AllocateSampleHandle(int* wave_driver, int* out_handle)
{
	int result = 0;
	int driver_index;
	int sample_slot_index;

	if (msx_Initialized != 0 && (driver_index = msx_FindWaveDriverIndex((int) wave_driver)) >= 0 &&
		(sample_slot_index = msx_FindFreeSampleSlot(wave_driver)) >= 0 &&
		(*out_handle = AIL_allocate_sample_handle(((MSX_DIG_DRIVER*) wave_driver)->driver_handle)) != 0) {
		((MSX_DIG_DRIVER*) wave_driver)->active_handle_count++;
		msx_SampleHandles[driver_index][sample_slot_index] = *out_handle;
	}
	else {
		result = -1;
	}
	return result;
}
