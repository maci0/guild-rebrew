/* clang-format off */
#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
/* clang-format on */

extern int gm_ActiveAmbientAnimalCount;
extern volatile int gm_GameTicks;

/* ADDRESS: GOLD 0x004bbb00 */
/* ADDRESS: GOLDTL 0x004bc010 */
/* ADDRESS: GOLDDETL 0x004a9f60 */
/* ADDRESS: GOLDDE 0x004bbb00 */
AMBIENT_ANIMAL_SLOT* gm_AllocAmbientAnimalSlot(void)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (gm_AmbientAnimals[i].objekt == 0) {
			break;
		}
	}
	if (i == 32) {
		return 0;
	}
	gm_ActiveAmbientAnimalCount++;
	gm_AmbientAnimals[i].created_tick = gm_GameTicks;
	return &gm_AmbientAnimals[i];
}
