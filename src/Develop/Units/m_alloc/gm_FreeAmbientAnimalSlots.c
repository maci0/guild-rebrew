#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/Units/m_alloc/m_alloc.h"


/* ADDRESS: GOLDDE 0x004a9ca0 */
void __cdecl gm_FreeAmbientAnimalSlots(void)
{
	if (gm_AmbientAnimals != 0) {
		m_FreeTracked(gm_AmbientAnimals);
		gm_AmbientAnimals = 0;
	}
}
