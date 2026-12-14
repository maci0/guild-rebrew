/* cm_SendSlotAddNCta -- x[0]=0x6154436e; x[1]=*(int*)(a+1); cm_RequestSlot170Command(&x). */
/* The sibling at GOLDTL 0x4f0900 is cm_SendSlotRemoveNCtd (constant */
/* 0x6454436e), in cm_SendSlotRemoveNCtd.c. */

#include "Develop/DieGildeAddOn/game/building_record.h"
int cm_RequestSlot170Command(int*);

/* ADDRESS: GOLDTL 0x004f08d0 */
/* ADDRESS: GOLD 0x004eea70 */
/* ADDRESS: GOLDDE 0x004dcc40 */
void cm_SendSlotAddNCta(BUILDING_RECORD* a)
{
	int x[2];
	x[0] = 0x6154436e;
	x[1] = a->entity_id.s32;
	cm_RequestSlot170Command(x);
}
