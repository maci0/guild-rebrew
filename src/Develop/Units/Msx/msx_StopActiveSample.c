#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDTL 0x004257f0 */
void __cdecl msx_StopActiveSample(void)
{
	if (*(void**) 0x6b7d80 != 0) {
		msx_StopSample(*(int*) 0x6b7d80);
	}
}
