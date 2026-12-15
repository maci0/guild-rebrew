#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDTL 0x00422140 */
void msx_SetSampleFadeDuration(int value)
{
	sb_SampleFadeDuration = value;
}
