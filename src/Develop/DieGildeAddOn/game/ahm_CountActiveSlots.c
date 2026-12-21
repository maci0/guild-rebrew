#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x004d8c60 */
/* ADDRESS: GOLDDE 0x004eaa90 */
int ahm_CountActiveSlots(ENTITY_SLOT* entity)
{
	char* q;
	int i;
	int count;

	if (ahm_CheckFlag(entity) == 0) {
		return 0;
	}
	count = 0;
	q = *(char**) (entity->home_building.p + 0x65);
	for (i = 0; i < 6; i++) {
		if (*(int*) (q + 0xc + i * 8) != 0) {
			count++;
		}
	}
	return count;
}
