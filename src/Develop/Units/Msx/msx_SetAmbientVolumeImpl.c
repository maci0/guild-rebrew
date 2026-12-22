#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLD 0x00423a50 */
/* ADDRESS: GOLDDE 0x00423a50 */
void msx_SetAmbientVolume(int lautstaerke)
{
	if (msx_AmbientDriver) {
		EnterCriticalSection(&msx_TrackLock);
		msx_SetMasterVolume((int*) msx_AmbientDriver, lautstaerke);
		msx_AmbientVolume = lautstaerke;
		LeaveCriticalSection(&msx_TrackLock);
	}
}
