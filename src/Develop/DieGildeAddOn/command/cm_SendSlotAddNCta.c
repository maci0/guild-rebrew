

// cm_SendSlotAddNCta — x[0]=0x6154436e; x[1]=*(int*)(a+1); cm_RequestSlot170Command(&x).
// The GOLDTL twin at 0x4f0900 differs by one constant byte (0x...64), so it
// lives in GOLDTL.cm_SendSlotAddNCta.c.

#include "Develop/DieGildeAddOn/game/building_record.h"
int __cdecl cm_RequestSlot170Command(int*);

/* ADDRESS: GOLDDE 0x004dcc40 */
void __cdecl cm_SendSlotAddNCta(BUILDING_RECORD* a)
{
	int x[2];
	x[0] = 0x6154436e;
	x[1] = a->entity_id.s32;
	cm_RequestSlot170Command(x);
}

