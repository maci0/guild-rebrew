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
/* ADDRESS: GOLDDE 0x004b4760 */
int cm_ChkClientSellObjekt(CM_SELL_OBJEKT_CMD* request)
{
	int v12;
	int v13;
	int v14;
	int id;
	int obj;
	int field;
	unsigned short type;
	char* record;

	if (request->source_owner_id != -1) {
		id = cm_ResolveSpecialEntityId((int) request, request->source_owner_id);
		request->source_owner_id = id;
		if (gm_ResolveEntityById((void**) &v13, (void**) &record, (void**) &v12, id) == 0) {
			return 1;
		}
		if (v13 != 0) {
			field = ((BUILDING_RECORD*) v13)->object_list_head.s32;
		}
		else if (record != 0) {
			field = (int) ((OBJECT_INSTANCE*) record)->children;
		}
		else {
			field = ((ENTITY_SLOT*) v12)->linked_list_head;
		}
		obj = gm_QueryEntities(field, 1, 0, request->item_id);
		if (obj == 0) {
			return 1;
		}
		if (((OBJECT_INSTANCE*) obj)->quantity < request->amount) {
			return 1;
		}
	}
	if (request->target_owner_id != -1) {
		id = cm_ResolveSpecialEntityId((int) request, request->target_owner_id);
		request->target_owner_id = id;
		if (gm_ResolveEntityById((void**) &v14, (void**) &record, (void**) &v12, id) == 0) {
			return 1;
		}
		if (v14 != 0) {
			if (((BUILDING_RECORD*) v14)->slot_index.u16 != 0xffff) {
				obj = ((BUILDING_RECORD*) v14)->slot_index.u16 * 0x21c + (int) &gm_EntitySlotTable;
			}
			else {
				obj = 0;
			}
		}
		else if (record != 0) {
			type = ((OBJECT_INSTANCE*) record)->type.u16;
			if ((type == 0x2a || type == 0x116 || type == 0x1dd) &&
				gm_eval_SlotVoll(record, request->item_id, request->amount) < request->amount) {
				return 1;
			}
			obj = (int) gm_ResolveParentEntity((short*) record);
		}
		else {
			if (gm_CheckInventoryCapacity((char*) v12, request->item_id, request->amount) < request->amount) {
				return 1;
			}
			obj = v12;
		}
		if (request->flags != 0 && obj != 0) {
			if (((int (*)(int, unsigned char)) gm_QueryEntitySum)(
					((ENTITY_SLOT*) obj)->linked_list_head,
					request->market_id.c
				) < request->amount * request->flags) {
				return 1;
			}
		}
	}
	return 0;
}
