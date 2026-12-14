#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLD 0x004bb810 */
void anm_InitAnimalArray(void)
{
	void* p;
	p = m_alloc(0x2480, "anm:animals");
	gm_AmbientAnimals = p;
	gm_ActiveAmbientAnimalCount = 0;
	*(int*) p = 0;
}
