#include "Develop/Units/Msx/msx.h"


/* ADDRESS: GOLD 0x00423a50 */
void msx_SetAmbientVolumeImpl(int lautstaerke)
{
    if (msx_AmbientDriver) {
        EnterCriticalSection(&msx_TrackLock);
        msx_SetMasterVolume((int *)msx_AmbientDriver, lautstaerke);
        /* The volume slot has no named storage owner yet. */
        *(int *)0x5f74bc = lautstaerke;
        LeaveCriticalSection(&msx_TrackLock);
    }
}
