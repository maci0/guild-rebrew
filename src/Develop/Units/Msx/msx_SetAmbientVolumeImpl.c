#include "Develop/Units/Msx/msx.h"

void msx_SetAmbientVolumeImpl(int lautstaerke)
{
    if (msx_AmbientDriver) {
        EnterCriticalSection(&msx_TrackLock);
        msx_SetMasterVolume((int *)msx_AmbientDriver, lautstaerke);
        *(int*) msx_AmbientVolume = lautstaerke;
        LeaveCriticalSection(&msx_TrackLock);
    }
}
