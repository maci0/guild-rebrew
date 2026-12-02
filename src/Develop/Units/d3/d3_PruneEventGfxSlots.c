extern unsigned char g_7766bb;



#include "../../DieGildeAddOn/game/he_tables.h"

extern Rec7dc6e0 g_7dc6e0[64];

void __cdecl d3_FreeEventGfxSlot(Rec7dc6e0*);

/* ADDRESS: GOLDDE 0x0052d1c0 */
void __cdecl d3_PruneEventGfxSlots(void)
{
	int i;

	for (i = 0; i < 0x40; i++) {
		if (g_7dc6e0[i].b != 0 && (*(int*) (g_7dc6e0[i].b + 4) != g_7dc6e0[i].a || g_7766bb == 0)) {
			d3_FreeEventGfxSlot(&g_7dc6e0[i]);
		}
	}
}
