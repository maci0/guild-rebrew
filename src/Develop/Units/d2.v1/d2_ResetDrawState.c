#include "Develop/DieGildeAddOn/game/game_data.h"

void d2_ResetQuadDeviceState(void);


/* ADDRESS: GOLDTL 0x0047cdf0 */
/* ADDRESS: GOLDDE 0x0046bdc0 */
void d2_ResetDrawState(void)
{
	d2_DrawDepthIndex = 0;
	d2_ResetQuadDeviceState();
}
