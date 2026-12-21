#include "he_tables.h"

extern Rec7dc6e0 he_EntityMarkerSlots[64];

void d3_SetObjectVisible(int, int);

/* ADDRESS: GOLDDETL 0x0052d230 */
/* ADDRESS: GOLDDE 0x0053ec10 */
void he_SetGfxInfoEnabledByKey(int k, int v)
{
	int i;

	for (i = 0; i < 0x40; i++) {
		if (he_EntityMarkerSlots[i].c == k) {
			d3_SetObjectVisible(he_EntityMarkerSlots[i].d, v);
		}
	}
}
