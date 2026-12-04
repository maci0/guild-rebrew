


#include "../../DieGildeAddOn/game/he_tables.h"

extern Rec7dc6e0 he_EntityMarkerSlots[64];

void __cdecl d3_FreeEventGfxSlot(Rec7dc6e0*);

/* ADDRESS: GOLDDE 0x0052d200 */
void __cdecl d3_ReleaseSceneSlotById(int k)
{
	int i;

	for (i = 0; i < 0x40; i++) {
		if (he_EntityMarkerSlots[i].c == k) {
			d3_FreeEventGfxSlot(&he_EntityMarkerSlots[i]);
		}
	}
}
