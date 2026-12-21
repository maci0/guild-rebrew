/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
/* clang-format on */

extern int gm_ActiveAmbientAnimalCount;

void ch_DestroyCharacter(char*);

/* ADDRESS: GOLD 0x004bbb50 */
/* ADDRESS: GOLDTL 0x004bc060 */
/* ADDRESS: GOLDDETL 0x004a9fb0 */
/* ADDRESS: GOLDDE 0x004bbb50 */
void gm_DestroyAmbientAnimal(AMBIENT_ANIMAL_SLOT* s)
{
	ch_DestroyCharacter(s->objekt);
	memset(s, 0, sizeof(*s));
	gm_ActiveAmbientAnimalCount--;
}
