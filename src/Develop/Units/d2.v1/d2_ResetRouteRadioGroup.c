/* clang-format off */
#include "Develop/Units/d2.v1/d2_route_state.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004abee0 */
/* ADDRESS: GOLDDE 0x004bdac0 */
void d2_ResetRouteRadioGroup(void)
{
	if (*&d2_RouteRadioGroupId != -1) {
		d2_ClearRadioGroup(*&d2_RouteRadioGroupId);
	}
	*&d2_RouteRadioGroupId = -1;
}
