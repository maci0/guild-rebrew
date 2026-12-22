#include "Develop/DieGildeAddOn/command/cm_sell_objekt_cmd.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
int gm_QueryEntities(int, int, int, int);
int gm_eval_SlotVoll(char*, int, int);

/* ADDRESS: GOLDTL 0x004c6f70 */
/* ADDRESS: GOLD 0x004c63e0 */
/* ADDRESS: GOLDDETL 0x004b4760 */
/* ADDRESS: GOLDDE 0x004c63e0 */
int cm_ChkClientSellObjekt(CM_SELL_OBJEKT_CMD* request)
{
	int owner_slot;
	int source_building;
	int target_building;
	int resolved_owner_id;
	int item_or_target_slot;
	int* source_inventory_head_ptr;
	unsigned short target_object_type;
	char* owner_object;

	if (request->source_owner_id != -1) {
		resolved_owner_id = cm_ResolveSpecialEntityId((char*) request, request->source_owner_id);
		request->source_owner_id = resolved_owner_id;
		if (gm_ResolveEntityById(
				(void**) &source_building,
				(void**) &owner_object,
				(void**) &owner_slot,
				resolved_owner_id
			) == 0) {
			return 1;
		}
		if (source_building != 0) {
			source_inventory_head_ptr = &((BUILDING_RECORD*) source_building)->object_list_head.s32;
		}
		else if (owner_object != 0) {
			source_inventory_head_ptr = &((OBJECT_INSTANCE*) owner_object)->children;
		}
		else {
			source_inventory_head_ptr = &((ENTITY_SLOT*) owner_slot)->linked_list_head;
		}
		item_or_target_slot = gm_QueryEntities(*source_inventory_head_ptr, 1, 0, request->item_id);
		if (item_or_target_slot == 0) {
			return 1;
		}
		if (((OBJECT_INSTANCE*) item_or_target_slot)->quantity < request->amount) {
			return 1;
		}
	}
	if (request->target_owner_id != -1) {
		resolved_owner_id = cm_ResolveSpecialEntityId((char*) request, request->target_owner_id);
		request->target_owner_id = resolved_owner_id;
		if (gm_ResolveEntityById(
				(void**) &target_building,
				(void**) &owner_object,
				(void**) &owner_slot,
				resolved_owner_id
			) == 0) {
			return 1;
		}
		if (target_building != 0) {
			if (((BUILDING_RECORD*) target_building)->slot_index.u16 != 0xffff) {
				item_or_target_slot =
					((BUILDING_RECORD*) target_building)->slot_index.u16 * 0x21c + (int) &gm_EntitySlotTable;
			}
			else {
				item_or_target_slot = 0;
			}
		}
		else if (owner_object != 0) {
			target_object_type = ((OBJECT_INSTANCE*) owner_object)->type.u16;
			if ((target_object_type == 0x2a || target_object_type == 0x116 || target_object_type == 0x1dd) &&
				gm_eval_SlotVoll(owner_object, request->item_id, request->amount) < request->amount) {
				return 1;
			}
			item_or_target_slot = (int) gm_ResolveParentEntity((short*) owner_object);
		}
		else {
			if (gm_CheckInventoryCapacity((char*) owner_slot, request->item_id, request->amount) < request->amount) {
				return 1;
			}
			item_or_target_slot = owner_slot;
		}
		if (request->flags != 0 && item_or_target_slot != 0) {
			if (((int (*)(int, unsigned char)) gm_QueryEntitySum)(
					((ENTITY_SLOT*) item_or_target_slot)->linked_list_head,
					request->market_id.c
				) < request->amount * request->flags) {
				return 1;
			}
		}
	}
	return 0;
}
