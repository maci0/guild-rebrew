/* gm_CancelEntityActionQueue — tail-call the handler with the record's field. */

#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordIn32SlotTable(int);
#include "Develop/DieGildeAddOn/game/ch_queue.h"

/* ADDRESS: GOLDTL 0x004d85c0 */
/* ADDRESS: GOLDDE 0x004c52b0 */
void __cdecl gm_CancelEntityActionQueue(int* request)
{
	ENTITY_SLOT* record;

	if (request[1] == 0) {
		return;
	}
	if (request[0] == -1) {
		return;
	}
	record = gm_LookupEntityRecordIn32SlotTable(request[0]);
	if (record == 0) {
		return;
	}
	ch_CancelActionQueue((char*) record->f_184.s32);
}
