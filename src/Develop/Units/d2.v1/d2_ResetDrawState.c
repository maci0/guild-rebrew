#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"


/* ADDRESS: GOLDTL 0x0047cdf0 */
/* ADDRESS: GOLDDE 0x0046bdc0 */
void __cdecl d2_ResetDrawState(void)
{
	d2_DrawDepthIndex = 0;
	d2_ResetQuadDeviceState();
}
