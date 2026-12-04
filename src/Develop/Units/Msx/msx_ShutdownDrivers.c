#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int g_6b71a0;
void __cdecl msx_CloseAllStreams(void);

/* ADDRESS: GOLDDE 0x0041cbd0 */
/* ADDRESS: GOLD 0x004238e0 */
void __cdecl msx_ShutdownDrivers(void)
{
	g_6b71a0 = 1;
	if (msx_TrackDriver != 0) {
		msx_CloseAllStreams();
		msx_ReleaseWaveDriver((int*) msx_TrackDriver);
		msx_TrackDriver = 0;
	}
	if (msx_AmbientDriver != 0) {
		msx_ReleaseWaveDriver((int*) msx_AmbientDriver);
		msx_AmbientDriver = 0;
	}
}
