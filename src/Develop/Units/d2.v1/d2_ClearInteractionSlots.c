#include "Develop/Units/d3/d3_object_view_gold.h"

/* ADDRESS: GOLD 0x0052e1c0 */
void d2_ClearInteractionSlots(void)
{
	char* slot;
	char* record;

	slot = (char*) 0x760640;
	do {
		record = *(char**) slot;
		if (record) {
			((D3_OBJECT_VIEW_GOLD*) record)->pick_mask = 0;
		}
		*(char**) slot = 0;
		slot += 0xc8;
	} while ((int) slot < 0x761f40);
}
