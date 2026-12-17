/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0047cdf0 */
/* ADDRESS: GOLDDETL 0x0046bdc0 */
void d2_ResetDrawState(void)
{
	d2_DrawDepthIndex = 0;
	d2_ResetQuadDeviceState();
}
