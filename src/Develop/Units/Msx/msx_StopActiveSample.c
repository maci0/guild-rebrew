#include "Develop/Units/Msx/msx.h"


/* ADDRESS: GOLDTL 0x004257f0 */
void msx_StopActiveSample(void)
{
	if (sbs_ActivePreviewSample != 0) {
		msx_StopSample((int) sbs_ActivePreviewSample);
	}
}
