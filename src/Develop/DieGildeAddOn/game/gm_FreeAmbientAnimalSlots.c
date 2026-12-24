/* clang-format off */
#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004bbd50 */
/* ADDRESS: GOLDDETL 0x004a9ca0 */
/* ADDRESS: GOLD 0x004bb840 */
/* ADDRESS: GOLDDE 0x004bb840 */
void gm_FreeAmbientAnimalSlots(void)
{
	if (gm_AmbientAnimals != 0) {
		m_FreeTracked(gm_AmbientAnimals);
		gm_AmbientAnimals = 0;
	}
}
