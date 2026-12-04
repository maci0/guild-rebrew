extern int gm_ActiveAmbientAnimalCount;
#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"


void* __cdecl m_alloc(int, void*);

/* ADDRESS: GOLDDE 0x004a9c70 */
void __cdecl gm_AllocAmbientAnimals(void)
{
	void* p;

	p = m_alloc(0x2480, "anm:animals");
	gm_AmbientAnimals = p;
	*&gm_ActiveAmbientAnimalCount = 0;
	((AMBIENT_ANIMAL_SLOT*) p)->objekt = 0;
}
