#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDDE 0x004206b0 */
int sbs_IsReady(void)
{
    return sb_WaveDriver != 0;
}

