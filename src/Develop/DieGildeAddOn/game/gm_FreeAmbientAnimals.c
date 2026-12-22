/* gm_FreeAmbientAnimalSlots -- if([0x6f0738]) { m_FreeTracked(h); [0x6f0738]=0; }. */

#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"

int m_FreeTracked(int);

/* ADDRESS: GOLDDE 0x004bb840 */
void gm_FreeAmbientAnimalSlots(void)
{
	int h;
	h = (int) gm_AmbientAnimals;
	if (h != 0) {
		m_FreeTracked(h);
		gm_AmbientAnimals = 0;
	}
}
