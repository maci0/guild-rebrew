/* clang-format off */
#include "Develop/Units/d2.v1/d2_route_state.h"
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int d2_CreateRadioGroup(int n, ...);

/* ADDRESS: GOLDTL 0x004be380 */
/* ADDRESS: GOLDDETL 0x004abf00 */
/* ADDRESS: GOLDDE 0x004bdae0 */
void d2_BuildRadioGroupFromSlots(void)
{
	int i;

	for (i = 0; i < 8; i++) {
		if (d2_RadioSlots[i].id != -1) {
			if (d2_RouteRadioGroupId == -1) {
				d2_RouteRadioGroupId = d2_CreateRadioGroup(1, d2_RadioSlots[i].id);
			}
			else {
				d2_AddToRadioGroup(d2_RouteRadioGroupId, d2_RadioSlots[i].id);
			}
		}
	}
}
