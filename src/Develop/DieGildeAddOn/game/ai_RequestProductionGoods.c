#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/production_goods.h"
// SIZE 0x58

#include "Develop/DieGildeAddOn/game/game_data.h"
 

#include "Develop/DieGildeAddOn/game/object_instance.h"
void __cdecl cm_RequestClearLagerslot(int, int);


/* ADDRESS: GOLDTL 0x0047e220 */
/* ADDRESS: GOLDDE 0x0046d1d0 */
void __cdecl ai_RequestProductionGoods(OBJECT_INSTANCE* x)
{
	int i;

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].unk_3c == 0 && (ai_ProductionGoodsPlans[i].flags & 8) == 0)
			cm_RequestClearLagerslot(x->entity_id.s32, ai_ProductionGoodsPlans[i].goods_id);
	}
}
