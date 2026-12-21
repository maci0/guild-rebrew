#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDTL 0x004bbd20 */
/* ADDRESS: GOLDDETL 0x004a9c70 */
/* ADDRESS: GOLDDE 0x004bb810 */
void gm_AllocAmbientAnimals(void)
{
	void* p;

	p = m_alloc(0x2480, "anm:animals");
	gm_AmbientAnimals = p;
	gm_ActiveAmbientAnimalCount = 0;
	((AMBIENT_ANIMAL_SLOT*) p)->objekt = 0;
}
