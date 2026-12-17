#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDTL 0x00420200 */
/* ADDRESS: GOLDDETL 0x0041d160 */
void msx_SetFadeDuration(int duration_ms)
{
	msx_TrackFadeDuration = duration_ms;
}
