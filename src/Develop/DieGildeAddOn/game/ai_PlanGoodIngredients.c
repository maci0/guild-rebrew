#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/goods_plan.h"

#include "Develop/DieGildeAddOn/game/ai_supply_candidate.h"


#include "Develop/DieGildeAddOn/game/production_goods.h"


extern int gm_ItemSupplierCount;

int ai_PlanGoodIngredients(char* actor, int* goodsPlan);

/* ADDRESS: GOLDTL 0x004868d0 */
/* ADDRESS: GOLDDE 0x00475880 */
int ai_PlanGoodIngredients(char* actor, int* goodsPlan)
{
	int* p;
	int off;
	int t;
	int idx;
	int n;
	int w;
	int parent;
	GOODS_PLAN_ENTRY* seg;
	AI_SUPPLY_CANDIDATE* rec;
	int limit;
	int scale;
	float fl;
	float ratio;

	for (off = 0x26, p = goodsPlan + 1; off < 0x2e; p++, off += 2) {
		if (*p >= 0) {
			seg = &ai_ResourceRequests[*p];
			seg->state_30 = seg->state_30 < goodsPlan[18] ? seg->state_30 : goodsPlan[18];
			seg->flags |= 2;
			if (!(seg->goods_id == 0x1c7 || seg->goods_id == 0x1c4 || seg->goods_id == 0x1c5 ||
				  seg->goods_id == 0x1c6 || seg->goods_id == 0x2af || seg->goods_id == 0x2b0 ||
				  seg->goods_id == 0x1c1 || seg->goods_id == 0x1c2 || seg->goods_id == 0x1c3 ||
				  seg->goods_id == 0x225 || seg->goods_id == 0x226 || seg->goods_id == 0x227 ||
				  seg->goods_id == 0x293 || seg->goods_id == 0x294 || seg->goods_id == 0x295)) {
				goto L_else;
			}
			parent = seg->parent_index;
			t = ai_ProductionGoodsPlans[parent].amount;
			n = ai_ProductionGoodsPlans[parent].stock;
			scale = ai_ProductionGoodsPlans[parent].capacity;
			if ((t + n) * 4 < scale) {
				t = seg->stock + seg->allocated;
				if (t < ((unsigned short*) g_item_def_table)[goodsPlan[0] + (off + goodsPlan[0] * 0x40)] * 4) {
					seg->flags |= 0x10;
				}
			}
			continue;
		L_else:
			if (seg->parent_index != -1) {
				parent = seg->parent_index;
				ai_ProductionGoodsPlans[parent].plan_index = ai_ProductionGoodsPlans[parent].plan_index < goodsPlan[18]
																 ? ai_ProductionGoodsPlans[parent].plan_index
																 : goodsPlan[18];
				ai_ProductionGoodsPlans[parent].flags |= 2;
				t = ai_ProductionGoodsPlans[parent].amount;
				n = ai_ProductionGoodsPlans[parent].stock;
				scale = ai_ProductionGoodsPlans[parent].capacity;
				if ((t + n) * 4 < scale) {
					if (scale > *(unsigned short*) (g_item_def_table + ai_ProductionGoodsPlans[parent].goods_id * 0x41 +
													0x36)) {
						ai_ProductionGoodsPlans[parent].flags |= 8;
					}
					ai_PlanGoodIngredients(actor, (int*) &ai_ProductionGoodsPlans[parent]);
				}
			}
			else {
				t = seg->stock;
				if (t + seg->allocated <
					((unsigned short*) g_item_def_table)[goodsPlan[0] + (off + goodsPlan[0] * 0x40)] * 4) {
					gm_CollectItemSuppliers(seg->goods_id);
					idx = 0;
					rec = ai_SupplyCandidates;
					while (1) {
						if (idx >= gm_ItemSupplierCount) {
							break;
						}
						if (rec->entity == *(char**) (actor + 0x16c)) {
							goto next_rec;
						}
						if (gm_GetBuildingTypeCategory((unsigned char) *rec->entity) == 2) {
							goto next_rec;
						}
						if (rec->holder_slot == 0) {
							goto next_rec;
						}
						limit = rec->limit;
						w = ((unsigned short*) g_item_def_table)[goodsPlan[0] + (off + goodsPlan[0] * 0x40)];
						if (limit < w) {
							goto next_rec;
						}
						{
							seg->supplier = rec->entity;
							if (*(short*) (rec->entity + 0x27) == *(short*) (*(int*) (actor + 0x16c) + 0x27)) {
								seg->requested = seg->capacity;
								goto next_rec;
							}
							else {
								scale = goodsPlan[16] >> 1;
								if (scale < 1) {
									scale = 1;
								}
								n = seg->capacity;
								w = ((unsigned short*) g_item_def_table)[goodsPlan[0] + (off + goodsPlan[0] * 0x40)];
								t = w * scale - seg->allocated - seg->stock;
								n = (n >> 1) - seg->allocated;
								if (t <= n) {
									t = n;
								}
								if (seg->capacity - seg->allocated - 1 < t) {
									t = seg->capacity - seg->allocated - 1;
								}
								ratio = (float) *(int*) (actor + 0x1b8) / seg->price;
								fl = t;
								n = (ratio < fl ? ratio : fl);
								if (limit < n) {
									n = limit;
								}
								if (n >= w) {
									seg->requested = seg->requested <= n ? n : seg->requested;
								}
							}
						}
					next_rec:
						idx++;
						rec++;
					}
				}
			}
		}
	}
	return 1;
}
