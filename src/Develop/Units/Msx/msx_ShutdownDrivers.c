#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void msx_CloseAllStreams(void);

/* ADDRESS: GOLDDETL 0x0041cbd0 */
/* ADDRESS: GOLD 0x004238e0 */
/* ADDRESS: GOLDTL 0x0041fb80 */
/* ADDRESS: GOLDDE 0x004238e0 */
void msx_ShutdownDrivers(void)
{
	msx_ThreadStopFlag = 1;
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
