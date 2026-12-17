#include "Develop/DieGildeAddOn/game/ai_supply_candidate.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/production_goods.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

extern int gm_ItemSupplierCount;

int ai_PlanGoodIngredients(char* actor, int* goodsPlan);

/* ADDRESS: GOLDTL 0x004868d0 */
/* ADDRESS: GOLDDETL 0x00475880 */
int ai_PlanGoodIngredients(char* actor, int* goodsPlan)
{
	int* ingredient_request_index_ptr;
	int off;
	int t;
	int supplier_index;
	int n;
	int w;
	int parent_plan_index;
	GOODS_PLAN_ENTRY* resource_request;
	AI_SUPPLY_CANDIDATE* supplier_candidate;
	int limit;
	int scale;
	float fl;
	float affordable_quantity;

	for (off = 0x26, ingredient_request_index_ptr = goodsPlan + 1; off < 0x2e;
		 ingredient_request_index_ptr++, off += 2) {
		if (*ingredient_request_index_ptr >= 0) {
			resource_request = &ai_ResourceRequests[*ingredient_request_index_ptr];
			resource_request->state_30 =
				resource_request->state_30 < goodsPlan[18] ? resource_request->state_30 : goodsPlan[18];
			resource_request->flags |= 2;
			if (!(resource_request->goods_id == 0x1c7 || resource_request->goods_id == 0x1c4 ||
				  resource_request->goods_id == 0x1c5 || resource_request->goods_id == 0x1c6 ||
				  resource_request->goods_id == 0x2af || resource_request->goods_id == 0x2b0 ||
				  resource_request->goods_id == 0x1c1 || resource_request->goods_id == 0x1c2 ||
				  resource_request->goods_id == 0x1c3 || resource_request->goods_id == 0x225 ||
				  resource_request->goods_id == 0x226 || resource_request->goods_id == 0x227 ||
				  resource_request->goods_id == 0x293 || resource_request->goods_id == 0x294 ||
				  resource_request->goods_id == 0x295)) {
				goto L_else;
			}
			parent_plan_index = resource_request->parent_index;
			t = ai_ProductionGoodsPlans[parent_plan_index].amount;
			n = ai_ProductionGoodsPlans[parent_plan_index].stock;
			scale = ai_ProductionGoodsPlans[parent_plan_index].capacity;
			if ((t + n) * 4 < scale) {
				t = resource_request->stock + resource_request->allocated;
				if (t < ((unsigned short*) g_item_def_table)[goodsPlan[0] + (off + goodsPlan[0] * 0x40)] * 4) {
					resource_request->flags |= 0x10;
				}
			}
			continue;
		L_else:
			if (resource_request->parent_index != -1) {
				parent_plan_index = resource_request->parent_index;
				ai_ProductionGoodsPlans[parent_plan_index].plan_index =
					ai_ProductionGoodsPlans[parent_plan_index].plan_index < goodsPlan[18]
						? ai_ProductionGoodsPlans[parent_plan_index].plan_index
						: goodsPlan[18];
				ai_ProductionGoodsPlans[parent_plan_index].flags |= 2;
				t = ai_ProductionGoodsPlans[parent_plan_index].amount;
				n = ai_ProductionGoodsPlans[parent_plan_index].stock;
				scale = ai_ProductionGoodsPlans[parent_plan_index].capacity;
				if ((t + n) * 4 < scale) {
					if (scale >
						*(unsigned short*) (g_item_def_table +
											ai_ProductionGoodsPlans[parent_plan_index].goods_id * 0x41 + 0x36)) {
						ai_ProductionGoodsPlans[parent_plan_index].flags |= 8;
					}
					ai_PlanGoodIngredients(actor, (int*) &ai_ProductionGoodsPlans[parent_plan_index]);
				}
			}
			else {
				t = resource_request->stock;
				if (t + resource_request->allocated <
					((unsigned short*) g_item_def_table)[goodsPlan[0] + (off + goodsPlan[0] * 0x40)] * 4) {
					gm_CollectItemSuppliers(resource_request->goods_id);
					supplier_index = 0;
					supplier_candidate = ai_SupplyCandidates;
					while (1) {
						if (supplier_index >= gm_ItemSupplierCount) {
							break;
						}
						if (supplier_candidate->entity == *(char**) (actor + 0x16c)) {
							goto next_rec;
						}
						if (gm_GetBuildingTypeCategory((unsigned char) *supplier_candidate->entity) == 2) {
							goto next_rec;
						}
						if (supplier_candidate->holder_slot == 0) {
							goto next_rec;
						}
						limit = supplier_candidate->limit;
						w = ((unsigned short*) g_item_def_table)[goodsPlan[0] + (off + goodsPlan[0] * 0x40)];
						if (limit < w) {
							goto next_rec;
						}
						{
							resource_request->supplier = supplier_candidate->entity;
							if (*(short*) (supplier_candidate->entity + 0x27) ==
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
								w = ((unsigned short*) g_item_def_table)[goodsPlan[0] + (off + goodsPlan[0] * 0x40)];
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
						supplier_candidate++;
					}
				}
			}
		}
	}
	return 1;
}
