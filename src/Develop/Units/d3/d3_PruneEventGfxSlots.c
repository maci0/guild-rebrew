extern unsigned char io_OptShowGebInfo;



#include "../../DieGildeAddOn/game/he_tables.h"

extern Rec7dc6e0 he_EntityMarkerSlots[64];

void __cdecl d3_FreeEventGfxSlot(Rec7dc6e0*);

/* ADDRESS: GOLDDE 0x0052d1c0 */
void __cdecl d3_PruneEventGfxSlots(void)
{
	int i;

	for (i = 0; i < 0x40; i++) {
		if (he_EntityMarkerSlots[i].b != 0 && (*(int*) (he_EntityMarkerSlots[i].b + 4) != he_EntityMarkerSlots[i].a || io_OptShowGebInfo == 0)) {
			d3_FreeEventGfxSlot(&he_EntityMarkerSlots[i]);
		}
	}
}
