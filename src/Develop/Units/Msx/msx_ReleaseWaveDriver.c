#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/msx_dig_driver.h"
#include "Develop/Units/m_alloc/m_alloc.h"
__declspec(dllimport) unsigned int __stdcall AIL_waveOutClose(int);

/* ADDRESS: GOLD 0x0042b970 */
/* ADDRESS: GOLDTL 0x0042a2d0 */
/* ADDRESS: GOLDDETL 0x00424c60 */
/* ADDRESS: GOLDDE 0x0042b970 */
int msx_ReleaseWaveDriver(int* wave_driver)
{
	int release_result;
	int driver_index;

	release_result = 0;
	if (msx_Initialized != release_result &&
		(driver_index = msx_FindWaveDriverIndex((int) wave_driver)) >= release_result) {
		AIL_waveOutClose(((MSX_DIG_DRIVER*) wave_driver)->driver_handle);
		if (msx_SampleHandles[driver_index] != release_result) {
			m_FreeTracked(msx_SampleHandles[driver_index]);
			msx_SampleHandles[driver_index] = (int*) release_result;
		}
		if (msx_StreamHandles[driver_index] != release_result) {
			m_FreeTracked(msx_StreamHandles[driver_index]);
			msx_StreamHandles[driver_index] = (int*) release_result;
		}
		m_FreeTracked(wave_driver);
		msx_WaveDrivers[driver_index] = (int*) release_result;
	}
	else {
		release_result = -1;
	}
	return release_result;
}
