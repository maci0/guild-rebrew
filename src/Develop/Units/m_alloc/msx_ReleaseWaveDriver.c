#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
__declspec(dllimport) unsigned int __stdcall AIL_waveOutClose(int);


/* ADDRESS: GOLDTL 0x0042a2d0 */
/* ADDRESS: GOLDDE 0x00424c60 */
int msx_ReleaseWaveDriver(int* waveDriver)
{
    int r;
    int i;

    r = 0;
    if (msx_Initialized != r && (i = msx_FindWaveDriverIndex((int) waveDriver)) >= r) {
        AIL_waveOutClose(*waveDriver);
        if (msx_SampleHandles[i] != r) {
            m_FreeTracked(msx_SampleHandles[i]);
            msx_SampleHandles[i] = r;
        }
        if (msx_StreamHandles[i] != r) {
            m_FreeTracked(msx_StreamHandles[i]);
            msx_StreamHandles[i] = r;
        }
        m_FreeTracked(waveDriver);
        msx_WaveDrivers[i] = r;
    } else {
        r = -1;
    }
    return r;
}
