extern char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
void gm_SameEntityId(void);
void* gv_FindSlotEntryFiltered(
	void* predicate_context,
	void* building_record,
	void* slot_cursor,
	void* predicate,
	int kind
);

/* ADDRESS: GOLD 0x004f25d0 */
/* ADDRESS: GOLDDE 0x004f25d0 */
int gv_FindGraveyardWorkerSlot(void* predicate_context, void** out_slot, void** out_val)
{
	char* slot;
	void* res;
	int i;

	*out_slot = 0;
	*out_val = 0;
	slot = lpGebaeudeINST;
	for (i = 0; i < 0x100; i++, slot += 0xa9) {
		if (*(unsigned char*) slot == 0) {
			continue;
		}
		if (lpGebaeudePROT[0x24d * *(unsigned char*) slot] == 0x1d) {
			res = gv_FindSlotEntryFiltered(predicate_context, slot, 0, (void*) gm_SameEntityId, 0xff);
			if (res != 0) {
				*out_slot = slot;
				*out_val = res;
				return 1;
			}
		}
	}
	return 0;
}
