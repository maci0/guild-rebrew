#include "Develop/DieGildeAddOn/game/ai_supply_candidate.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/production_goods.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

extern int gm_ItemSupplierCount;

int ai_CanProduceGood(char* building, int* goods_plan, int stock_only);

/* ADDRESS: GOLDTL 0x00486640 */
/* ADDRESS: GOLDDETL 0x004755f0 */
int ai_CanProduceGood(char* building, int* goods_plan, int stock_only)
{
	int* request_index_ptr;
	int ingredient_index;
	int found;
	int supplier_index;
	int prototype_amount_offset;
	int required_amount;
	int supplier_limit;
	int requested_quantity;
	int batch_multiplier;
	int prototype_amount;
	int half_capacity_remaining;
	int available_quantity;
	float requested_quantity_float;
	float affordable_quantity;
	AI_SUPPLY_CANDIDATE* supplier_candidate;
	GOODS_PLAN_ENTRY* resource_request;

	ingredient_index = 0;
	request_index_ptr = goods_plan + 1;
	do {
		if (*request_index_ptr < 0) {
			goto next;
		}
		resource_request = &ai_ResourceRequests[*request_index_ptr];
		required_amount = ((OBJECT_PROTOTYPE*) lpObjektePROT)[goods_plan[0]].ingredient_amounts[ingredient_index];
		if (resource_request->stock < required_amount) {
			if (stock_only != 0) {
				return 0;
			}
			if (resource_request->capacity == 0) {
				return 0;
			}
			if (resource_request->allocated == 0 && resource_request->goods_id != 0x1c7 &&
				resource_request->goods_id != 0x1c4 && resource_request->goods_id != 0x1c5 &&
				resource_request->goods_id != 0x1c6 && resource_request->goods_id != 0x2af &&
				resource_request->goods_id != 0x2b0 && resource_request->goods_id != 0x1c1 &&
				resource_request->goods_id != 0x1c2 && resource_request->goods_id != 0x1c3) {
				if (resource_request->parent_index != -1) {
					found = ai_CanProduceGood(
						building,
						(int*) (ai_ProductionGoodsPlans + resource_request->parent_index),
						0
					);
				}
				else {
					gm_CollectItemSuppliers(resource_request->goods_id);
					found = 0;
					supplier_index = 0;
					prototype_amount_offset = 0x26;
					supplier_candidate = ai_SupplyCandidates;
					while (1) {
						if (supplier_index >= gm_ItemSupplierCount) {
							goto check_found;
						}
						if (supplier_candidate->entity != *(char**) (building + 0x16c) &&
							gm_GetBuildingTypeCategory((unsigned char) *supplier_candidate->entity) != 2 &&
							supplier_candidate->holder_slot != 0) {
							supplier_limit = supplier_candidate->limit;
							required_amount =
								((OBJECT_PROTOTYPE*) lpObjektePROT)[goods_plan[0]].ingredient_amounts[ingredient_index];
							if (supplier_limit >= required_amount) {
								if (*(short*) (supplier_candidate->entity + 0x27) ==
									*(short*) (*(int*) (building + 0x16c) + 0x27)) {
									found = 1;
								}
								else {
									batch_multiplier = *(int*) ((char*) goods_plan + 0x40) >> 1;
									if (batch_multiplier < 1) {
										batch_multiplier = 1;
									}
									prototype_amount = *(unsigned short*) ((char*) &(
																			   (OBJECT_PROTOTYPE*) lpObjektePROT
																		   )[goods_plan[0]] +
																		   prototype_amount_offset);
									requested_quantity = prototype_amount * batch_multiplier;
									requested_quantity -= resource_request->stock;
									requested_quantity -= resource_request->allocated;

									half_capacity_remaining =
										(resource_request->capacity >> 1) - resource_request->allocated;
									if (requested_quantity <= half_capacity_remaining) {
										requested_quantity = half_capacity_remaining;
									}
									if (resource_request->capacity - resource_request->allocated - 1 <
										requested_quantity) {
										requested_quantity =
											resource_request->capacity - resource_request->allocated - 1;
									}
									affordable_quantity = (float) *(int*) (building + 0x1b8) / resource_request->price;
									requested_quantity_float = requested_quantity;
									available_quantity =
										(affordable_quantity < requested_quantity_float ? affordable_quantity
																						: requested_quantity_float);
									if (supplier_limit < available_quantity) {
										available_quantity = supplier_limit;
									}
									if (available_quantity >= prototype_amount) {
										found = 1;
									}
								}
							}
						}
						prototype_amount_offset += 2;
						supplier_index++;
						supplier_candidate++;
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
		request_index_ptr++;
		ingredient_index++;
	} while (ingredient_index < 4);
	return 1;
}
