#include "Develop/Units/d3/d3_object.h"
/* ADDRESS: GOLD 0x00453980 */
int __cdecl d3_ResetGeometryScratchState(void)
{
    int zero = 0;
    *(int*)0x5fcc6c = zero;
    *(int*)0x5fcc70 = zero;
    *(int*)0x633b0c = zero;
    *(int*)0x633b08 = zero;
    LightingUpdateCount = zero;
    return zero;
}
