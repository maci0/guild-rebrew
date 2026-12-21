#include "Develop/DieGildeAddOn/game/ai_supply_candidate.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/production_goods.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

int ai_CanProduceGood(char* building, int* goods_plan, int stock_only);

/* ADDRESS: GOLDTL 0x00486640 */
/* ADDRESS: GOLDDETL 0x004755f0 */
/* ADDRESS: GOLDDE 0x00487180 */
int ai_CanProduceGood(char* building, int* goods_plan, int stock_only)
{
	int ingredient_index;
	int found;
	int supplier_index;

	int required_amount;
	int supplier_limit;
	int requested_quantity;
	int batch_multiplier;
	int prototype_amount;
	int half_capacity_remaining;
	int available_quantity;
	float requested_quantity_float;
	float affordable_quantity;
	GOODS_PLAN_ENTRY* resource_request;

	ingredient_index = 0;
	do {
		if (goods_plan[ingredient_index + 1] < 0) {
			goto next;
		}
		resource_request = &ai_ResourceRequests[goods_plan[ingredient_index + 1]];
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
					if (!ai_CanProduceGood(
							building,
							(int*) (ai_ProductionGoodsPlans + resource_request->parent_index),
							0
						)) {
						return 0;
					}
				}
				else {
					gm_CollectItemSuppliers(resource_request->goods_id);
					found = 0;
					for (supplier_index = 0; !found && supplier_index < gm_ItemSupplierCount; supplier_index++) {
						if (ai_SupplyCandidates[supplier_index].entity != *(char**) (building + 0x16c) &&
							gm_GetBuildingTypeCategory((unsigned char) *ai_SupplyCandidates[supplier_index].entity) !=
								2 &&
							ai_SupplyCandidates[supplier_index].holder_slot != 0) {
							supplier_limit = ai_SupplyCandidates[supplier_index].limit;
							required_amount =
								((OBJECT_PROTOTYPE*) lpObjektePROT)[goods_plan[0]].ingredient_amounts[ingredient_index];
							if (supplier_limit >= required_amount) {
								if (*(short*) (ai_SupplyCandidates[supplier_index].entity + 0x27) ==
									*(short*) (*(int*) (building + 0x16c) + 0x27)) {
									found = 1;
								}
								else {
									batch_multiplier = *(int*) ((char*) goods_plan + 0x40) >> 1;
									if (batch_multiplier < 1) {
										batch_multiplier = 1;
									}
									prototype_amount = ((OBJECT_PROTOTYPE*) lpObjektePROT)[goods_plan[0]]
														   .ingredient_amounts[supplier_index];
									requested_quantity = prototype_amount * batch_multiplier;
									requested_quantity -= resource_request->allocated + resource_request->stock;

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
					}
					if (!found) {
						return 0;
					}
				}
			}
		}
	next:
		ingredient_index++;
	} while (ingredient_index < 4);
	return 1;
}
