#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"

#include "Develop/DieGildeAddOn/game/ai_supply_candidate.h"


#include "Develop/DieGildeAddOn/game/production_goods.h"

extern int gm_ItemSupplierCount;

int ai_CanProduceGood(char* bld, int* goodsPlan, int directOnly);

/* ADDRESS: GOLDTL 0x00486640 */
/* ADDRESS: GOLDDE 0x004755f0 */
int ai_CanProduceGood(char* bld, int* goodsPlan, int directOnly)
{
	int* p;
	int ingredient;
	int found;
	int idx;
	int i;
	int scale;
	int word;
	int clamp;
	int lim;
	int t;
	int sc;
	int w;
	int n;
	float fl;
	float ratio;
	AI_SUPPLY_CANDIDATE* rec;
	GOODS_PLAN_ENTRY* seg;

	ingredient = 0;
	p = goodsPlan + 1;
	do {
		if (*p < 0) {
			goto next;
		}
		seg = &ai_ResourceRequests[*p];
		word = ((OBJECT_PROTOTYPE*) lpObjektePROT)[goodsPlan[0]].ingredient_amounts[ingredient];
		if (seg->stock < word) {
			if (directOnly != 0) {
				return 0;
			}
			if (seg->capacity == 0) {
				return 0;
			}
			if (seg->allocated == 0 && seg->goods_id != 0x1c7 && seg->goods_id != 0x1c4 && seg->goods_id != 0x1c5 &&
				seg->goods_id != 0x1c6 && seg->goods_id != 0x2af && seg->goods_id != 0x2b0 && seg->goods_id != 0x1c1 &&
				seg->goods_id != 0x1c2 && seg->goods_id != 0x1c3) {
				if (seg->parent_index != -1) {
					found = ai_CanProduceGood(bld, (int*) (ai_ProductionGoodsPlans + seg->parent_index), 0);
				}
				else {
					gm_CollectItemSuppliers(seg->goods_id);
					found = 0;
					idx = 0;
					i = 0x26;
					rec = ai_SupplyCandidates;
					while (1) {
						if (idx >= gm_ItemSupplierCount) {
							goto check_found;
						}
						if (rec->entity != *(char**) (bld + 0x16c) &&
							gm_GetBuildingTypeCategory((unsigned char) *rec->entity) != 2 && rec->holder_slot != 0) {
							lim = rec->limit;
							word = ((OBJECT_PROTOTYPE*) lpObjektePROT)[goodsPlan[0]].ingredient_amounts[ingredient];
							if (lim >= word) {
								if (*(short*) (rec->entity + 0x27) == *(short*) (*(int*) (bld + 0x16c) + 0x27)) {
									found = 1;
								}
								else {
									sc = *(int*) ((char*) goodsPlan + 0x40) >> 1;
									if (sc < 1) {
										sc = 1;
									}
									w = *(unsigned short*) ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[goodsPlan[0]] +
															i);
									t = w * sc;
									t -= seg->stock;
									t -= seg->allocated;

									n = (seg->capacity >> 1) - seg->allocated;
									if (t <= n) {
										t = n;
									}
									if (seg->capacity - seg->allocated - 1 < t) {
										t = seg->capacity - seg->allocated - 1;
									}
									ratio = (float) *(int*) (bld + 0x1b8) / seg->price;
									fl = t;
									n = (ratio < fl ? ratio : fl);
									if (lim < n) {
										n = lim;
									}
									if (n >= w) {
										found = 1;
									}
								}
							}
						}
						i += 2;
						idx++;
						rec++;
						if (!found) {
							continue;
						}
						goto next;
					}
				}
			check_found:
				if (!found) {
					return 0;
				}
			}
		}
	next:
		p++;
		ingredient++;
	} while (ingredient < 4);
	return 1;
}
