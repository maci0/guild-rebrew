/* clang-format off */
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004bf3b0 */
/* ADDRESS: GOLDDE 0x004bf3b0 */
void d2_UpdateAllRoutePointImages(void)
{
	D2_RADIO_SLOT* slot;
	for (slot = d2_RadioSlots; (int) slot < (int) (d2_RadioSlots + 8); slot++) {
		if (slot->id != -1) {
			d2_UpdateRoutePointImage(slot);
		}
	}
}
