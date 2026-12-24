/* clang-format off */
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
/* d2_ClearRoutePointSlot -- release the entry's handle and clear the pair. */

/* ADDRESS: GOLDTL 0x004bfc70 */
/* ADDRESS: GOLDDETL 0x004ad7f0 */
/* ADDRESS: GOLDDE 0x004bf410 */
void d2_ClearRoutePointSlot(int index)
{
	d2_DestroyElement(d2_RadioSlots[index].id);
	d2_RadioSlots[index].id = -1;
	d2_RadioSlots[index].b = 0;
}
