#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_dummy_EINGANG[];
extern char str_empty[];

/* ADDRESS: GOLDTL 0x0057f9a0 */
/* ADDRESS: GOLDDETL 0x00565740 */
/* ADDRESS: GOLDDE 0x00577110 */
/* ADDRESS: GOLD 0x005773d0 */
void cm_SendPlayerReturnToBuilding(int unused)
{
	char* cursor;
	char* rec;
	int idx;
	ENTITY_SLOT* slot;
	int posX;
	int posY;

	if (unused != 0) {
		return;
	}
	idx = 0;
	cursor = gm_EntitySlotTable + 0x16c;
	for (;;) {
		rec = *(char**) cursor;
		if (rec != 0 && *(unsigned short*) (rec + 0x27) == gm_LocalPlayerSlot) {
			break;
		}
		cursor += sizeof(ENTITY_RECORD);
		idx++;
		if ((int) cursor >= (int) (gm_EntitySlotTable + 0x6556c)) {
			return;
		}
	}
	slot = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[idx];
	if (slot == 0) {
		return;
	}
	if (he_GetEntityReturnTarget((char*) slot, &posX, &posY)) {
		cm_RequestChrMoveToUniverse(slot->entity_id.s32, posX, posY, str_dummy_EINGANG);
		cm_RequestChrWalkToDummy(slot->entity_id.s32, posX, posY, str_empty);
	}
}
