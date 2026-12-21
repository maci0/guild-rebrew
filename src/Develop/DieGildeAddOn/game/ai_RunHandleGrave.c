#include "Develop/DieGildeAddOn/game/spiel.h"

void gv_RequestRentGrave(int actor_id, int x, int slotType, int duration, int price);
void gv_SendMoveSlotEntry(int actor_id, int dstWorktype, int x, int srcWorktype, int srcSlotIndex, int cost);

/* ADDRESS: GOLD 0x00490b80 */
/* ADDRESS: GOLDTL 0x00490130 */
/* ADDRESS: GOLDDETL 0x0047f000 */
/* ADDRESS: GOLDDE 0x00490b90 */
int ai_RunHandleGrave(int actor_id, char* action_request, char* related_request)
{
	int target_entity;

	gm_ResolveEntityById((void**) (&target_entity), 0, 0, *(int*) (action_request + 0xc));
	if (!target_entity) {
		return 0;
	}
	if (*(int*) (action_request + 0x10) == 4) {
		gv_RequestRentGrave(actor_id, target_entity, *(int*) (action_request + 4), 10, *(int*) (action_request + 8));
		return 0x3e;
	}
	if (*(int*) (action_request + 0x10) == 5) {
		gv_SendMoveSlotEntry(
			actor_id,
			*(int*) (action_request + 4),
			target_entity,
			*(int*) (related_request + 4),
			*(int*) (related_request + 0x10),
			*(int*) (action_request + 8)
		);
		return 0x3e;
	}
	return 0;
}
