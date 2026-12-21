/* clang-format off */
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDDE 0x004bf410 */
void d2_ClearRouteMarkerSlot(int index)
{
	d2_DestroyGuiElement(d2_RadioSlots[index].id);
	d2_RadioSlots[index].id = -1;
	d2_RadioSlots[index].b = 0;
}
