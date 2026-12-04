#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"


/* ADDRESS: GOLDDE 0x004abee0 */
void __cdecl d2_ResetRouteRadioGroup(void)
{
	if (*&d2_RouteRadioGroupId != -1) {
		d2_ClearRadioGroup(*&d2_RouteRadioGroupId);
	}
	*&d2_RouteRadioGroupId = -1;
}
