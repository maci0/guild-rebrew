#include "Develop/DieGildeAddOn/game/ai_supply_candidate.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/production_goods.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

int ai_PlanGoodIngredients(char* actor, int* goodsPlan);

/* The 15 goods that are planned against their parent plan's stock. */
__inline static int ai_IsParentStockGood(int id)
{
	return id == 0x1c7 || id == 0x1c4 || id == 0x1c5 || id == 0x1c6 || id == 0x2af || id == 0x2b0 || id == 0x1c1 ||
		   id == 0x1c2 || id == 0x1c3 || id == 0x225 || id == 0x226 || id == 0x227 || id == 0x293 || id == 0x294 ||
		   id == 0x295;
}

/* ADDRESS: GOLDTL 0x004868d0 */
/* ADDRESS: GOLD 0x00487400 */
/* ADDRESS: GOLDDETL 0x00475880 */
/* ADDRESS: GOLDDE 0x00487410 */
int ai_PlanGoodIngredients(char* actor, int* goodsPlan)
{
	int ingredient;
	int t;
	int supplier_index;
	int n;
	int w;
	int parent_plan_index;
	GOODS_PLAN_ENTRY* resource_request;
	int scale;

	ingredient = 0;
	do {
		if (goodsPlan[1 + ingredient] >= 0) {
			resource_request = &ai_ResourceRequests[goodsPlan[1 + ingredient]];
			resource_request->state_30 =
				resource_request->state_30 < goodsPlan[18] ? resource_request->state_30 : goodsPlan[18];
			resource_request->flags |= 2;
			if (ai_IsParentStockGood(resource_request->goods_id)) {
				parent_plan_index = resource_request->parent_index;
				t = ai_ProductionGoodsPlans[parent_plan_index].stock;
				n = ai_ProductionGoodsPlans[parent_plan_index].amount;
				scale = ai_ProductionGoodsPlans[parent_plan_index].capacity;
				if ((t + n) * 4 < scale) {
					t = resource_request->stock + resource_request->allocated;
					if (t < ((OBJECT_PROTOTYPE*) g_item_def_table)[goodsPlan[0]].ingredient_amounts[ingredient] * 4) {
						resource_request->flags |= 0x10;
					}
				}
			}
			else if (resource_request->parent_index != -1) {
				ai_ProductionGoodsPlans[resource_request->parent_index].plan_index =
					ai_ProductionGoodsPlans[resource_request->parent_index].plan_index < goodsPlan[18]
						? ai_ProductionGoodsPlans[resource_request->parent_index].plan_index
						: goodsPlan[18];
				ai_ProductionGoodsPlans[resource_request->parent_index].flags |= 2;
				t = ai_ProductionGoodsPlans[resource_request->parent_index].stock;
				n = ai_ProductionGoodsPlans[resource_request->parent_index].amount;
				scale = ai_ProductionGoodsPlans[resource_request->parent_index].capacity;
				if ((t + n) * 4 < scale) {
					if (scale >
						*(unsigned short*) (g_item_def_table +
											ai_ProductionGoodsPlans[resource_request->parent_index].goods_id * 0x41 +
											0x36)) {
						ai_ProductionGoodsPlans[resource_request->parent_index].flags |= 8;
					}
					ai_PlanGoodIngredients(actor, (int*) &ai_ProductionGoodsPlans[resource_request->parent_index]);
				}
			}
			else {
				t = resource_request->stock;
				if (t + resource_request->allocated <
					((OBJECT_PROTOTYPE*) g_item_def_table)[goodsPlan[0]].ingredient_amounts[ingredient] * 4) {
					gm_CollectItemSuppliers(resource_request->goods_id);
					supplier_index = 0;
					while (1) {
						int limit;
						float fl;
						float affordable_quantity;

						if (supplier_index >= gm_ItemSupplierCount) {
							break;
						}
						if (ai_SupplyCandidates[supplier_index].entity == *(char**) (actor + 0x16c)) {
							goto next_rec;
						}
						if (gm_GetBuildingTypeCategory((unsigned char) *ai_SupplyCandidates[supplier_index].entity) ==
							2) {
							goto next_rec;
						}
						if (ai_SupplyCandidates[supplier_index].holder_slot == 0) {
							goto next_rec;
						}
						limit = ai_SupplyCandidates[supplier_index].limit;
						w = ((OBJECT_PROTOTYPE*) g_item_def_table)[goodsPlan[0]].ingredient_amounts[ingredient];
						if (limit < w) {
							goto next_rec;
						}
						{
							resource_request->supplier = ai_SupplyCandidates[supplier_index].entity;
							if (*(short*) (ai_SupplyCandidates[supplier_index].entity + 0x27) ==
								*(short*) (*(int*) (actor + 0x16c) + 0x27)) {
								resource_request->requested = resource_request->capacity;
								goto next_rec;
							}
							else {
								scale = goodsPlan[16] >> 1;
								if (scale < 1) {
									scale = 1;
								}
								n = resource_request->capacity;
								w = ((OBJECT_PROTOTYPE*) g_item_def_table)[goodsPlan[0]].ingredient_amounts[ingredient];
								t = w * scale - resource_request->allocated - resource_request->stock;
								n = (n >> 1) - resource_request->allocated;
								if (t <= n) {
									t = n;
								}
								if (resource_request->capacity - resource_request->allocated - 1 < t) {
									t = resource_request->capacity - resource_request->allocated - 1;
								}
								affordable_quantity = (float) *(int*) (actor + 0x1b8) / resource_request->price;
								fl = t;
								n = (affordable_quantity < fl ? affordable_quantity : fl);
								if (limit < n) {
									n = limit;
								}
								if (n >= w) {
									resource_request->requested =
										resource_request->requested <= n ? n : resource_request->requested;
								}
							}
						}
					next_rec:
						supplier_index++;
					}
				}
			}
		}
		ingredient++;
	} while (ingredient < 4);
	return 1;
}
