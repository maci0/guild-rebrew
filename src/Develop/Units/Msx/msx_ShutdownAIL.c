void msx_CloseAllStreams(void);
void msx_ReleaseAllWaveSamples(void);
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) void __stdcall AIL_shutdown(void);
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x00424a40 */
/* ADDRESS: GOLD 0x0042b750 */
/* ADDRESS: GOLDTL 0x0042a0b0 */
/* ADDRESS: GOLDDE 0x0042b750 */
int msx_ShutdownAIL(void)
{
	int r = 0;

	if (msx_Initialized != 0) {
		msx_CloseAllStreams();
		msx_ReleaseAllWaveSamples();
		msx_CloseAllWaveDrivers();
		AIL_shutdown();
		msx_Initialized = r;
	}
	else {
		r = -1;
	}
	return r;
}
