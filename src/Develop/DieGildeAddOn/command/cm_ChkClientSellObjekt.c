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

	if (request->f_14 != -1) {
		id = cm_ResolveSpecialEntityId((char*) request, request->f_14);
		request->f_14 = id;
		if (gm_ResolveEntityById((void**) &v13, (void**) &record, (void**) &v12, id) == 0) {
			return 1;
		}
		if (v13 != 0) {
			field = ((BUILDING_RECORD*) v13)->f_5d.s32;
		}
		else if (record != 0) {
			field = (int) ((OBJECT_INSTANCE*) record)->children;
		}
		else {
			field = ((ENTITY_SLOT*) v12)->linked_list_head;
		}
		obj = gm_QueryEntities(field, 1, 0, request->f_18);
		if (obj == 0) {
			return 1;
		}
		if (((OBJECT_INSTANCE*) obj)->f_e < request->f_1f) {
			return 1;
		}
	}
	if (request->f_10 != -1) {
		id = cm_ResolveSpecialEntityId((char*) request, request->f_10);
		request->f_10 = id;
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
				gm_eval_SlotVoll(record, request->f_18, request->f_1f) < request->f_1f) {
				return 1;
			}
			obj = (int) gm_ResolveParentEntity((short*) record);
		}
		else {
			if (gm_CheckInventoryCapacity((char*) v12, request->f_18, request->f_1f) < request->f_1f) {
				return 1;
			}
			obj = v12;
		}
		if (request->f_23 != 0 && obj != 0) {
			if (((int (*)(int, unsigned char)) gm_QueryEntitySum)(((ENTITY_SLOT*) obj)->linked_list_head, request->f_1e.c) <
				request->f_1f * request->f_23) {
				return 1;
			}
		}
	}
	return 0;
}
