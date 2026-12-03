#include "Develop/DieGildeAddOn/game/building_record.h"
extern char flt_1_0[];


/* hp_GetProdSettingFloat38: p=hp_FindProdSetting(*(int*)(a+1)); return p ? *(float*)(p+0x38) : *(float*)0x6628a0. */

int __cdecl hp_FindProdSetting(int);

/* ADDRESS: GOLDDE 0x005968b0 */
float __cdecl hp_GetProdSellPriceFactor(BUILDING_RECORD* a)
{
	int p;
	p = hp_FindProdSetting(a->entity_id.s32);
	if (p != 0) {
		return *(float*) (p + 0x38);
	}
	return *(float*) &flt_1_0;
}
