#include "Develop/Units/Msx/msx.h"


int sbs_IsSamplePlaying(void)
{
	int r;

	r = 0;
	if ((int) sbs_ActivePreviewSample != 0) {
		if (msx_GetSampleStatus((int) sbs_ActivePreviewSample) == 4) {
			r = 1;
		}
	}
	return r;
}
