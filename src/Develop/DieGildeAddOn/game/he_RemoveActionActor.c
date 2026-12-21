/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
/* ADDRESS: GOLDDETL 0x00512270 */
/* ADDRESS: GOLDDE 0x00524160 */
void he_RemoveActionActor(int slot_idx, char* action)
{
	ENTITY_SLOT* rec;
	int i;

	rec = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slot_idx]);
	for (i = 0; i < 8; i++) {
		if (*(int*) (action + 0x8c + i * 4) == rec->entity_id.s32) {
			*(int*) (action + 0x8c + i * 4) = -1;
			return;
		}
	}
}
