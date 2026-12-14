#include "Develop/DieGildeAddOn/game/building_record.h"
extern float flt_1_0;


/* hp_GetProdSettingFloat38: p=hp_FindProdSetting(*(int*)(a+1)); return p ? *(float*)(p+0x38) : *(float*)0x6628a0. */

int hp_FindProdSetting(int);

/* ADDRESS: GOLDTL 0x005b1eb0 */
/* ADDRESS: GOLDDE 0x005968b0 */
float hp_GetProdSellPriceFactor(BUILDING_RECORD* a)
{
	int p;
	p = hp_FindProdSetting(a->entity_id.s32);
	if (p != 0) {
		return *(float*) (p + 0x38);
	}
	return flt_1_0;
}
