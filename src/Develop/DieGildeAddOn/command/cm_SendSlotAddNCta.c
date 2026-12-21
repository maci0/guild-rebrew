/* The sibling at GOLDTL 0x4f0900 is cm_SendSlotRemoveNCtd (constant */
/* 0x6454436e), in cm_SendSlotRemoveNCtd.c. */

#include "Develop/DieGildeAddOn/game/building_record.h"
int cm_RequestSlot170Command(int*);

/* ADDRESS: GOLDTL 0x004f08d0 */
/* ADDRESS: GOLD 0x004eea70 */
/* ADDRESS: GOLDDETL 0x004dcc40 */
/* ADDRESS: GOLDDE 0x004eea70 */
void cm_SendSlotAddNCta(BUILDING_RECORD* building)
{
	int slot_command[2];
	slot_command[0] = 0x6154436e;
	slot_command[1] = building->entity_id.s32;
	cm_RequestSlot170Command(slot_command);
}
