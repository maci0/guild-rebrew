#include "Develop/DieGildeAddOn/command/cm_production_order_cmd.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/net/nt_connection.h"
double eval_ObjektPreis2Credits(uint, int);
int gm_EntityAccumulate(void*);

OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
int gm_eval_SlotVoll(char*, int, int);

/* ADDRESS: GOLD 0x004c78c0 */
/* ADDRESS: GOLDTL 0x004c8460 */
/* ADDRESS: GOLDDETL 0x004b5c40 */
/* ADDRESS: GOLDDE 0x004c78c0 */
int cm_ExProdObjekt(int msg, char* result)
{
	CM_PRODUCTION_ORDER_CMD* packet;
	int quantity;
	int loop_count;
	ushort* obj_entry;
	char* recipe;
	int production_cap;
	ushort* material_iter;
	long production_value;
	ENTITY_TABLE_ENTRY* player_entry;
	OBJECT_INSTANCE* lager;
	char* recipe_def;
	short* owner;
	char* recipe_shift;
	uint recipe_idx;

	packet = (CM_PRODUCTION_ORDER_CMD*) msg;
	if (nt_ClientSocket != -1) {
		gm_NextEntityId = packet->next_entity_id;
	}
	quantity = cm_ResolveSpecialEntityId((char*) msg, packet->building_id);
	packet->building_id = quantity;
	quantity = gm_ResolveEntityById((void**) 0, (void**) &lager, (void**) 0, quantity);
	if (quantity == 0) {
		return 1;
	}
	if ((lager->type.s16 != 0x2a) && (lager->type.s16 != 0x116)) {
		return 1;
	}
	owner = gm_ResolveParentEntity((short*) lager);
	if (owner == (short*) 0) {
		return 1;
	}
	recipe_idx = packet->item_id;
	quantity = packet->amount;
	recipe_shift = g_item_def_table + (recipe_idx << 6);
	recipe_def = recipe_shift + recipe_idx;
	material_iter = (ushort*) (recipe_def + 0x26);
	for (loop_count = 0; loop_count < 4; loop_count++) {
		if (material_iter[4] != 0) {
			obj_entry = (ushort*) gm_QueryEntities(lager->children, 1, 0, (uint) material_iter[4]);
			if (obj_entry != (ushort*) 0) {
				recipe = (char*) gm_GetMsgField((int) lager, (int) obj_entry);
				if (quantity >= (int) recipe / (int) (uint) *material_iter) {
					recipe = (char*) gm_GetMsgField((int) lager, (int) obj_entry);
					quantity = (int) recipe / (int) (uint) *material_iter;
				}
			}
			else {
				quantity = 0;
			}
		}
		material_iter = material_iter + 1;
	}
	recipe = recipe_def;
	production_cap =
		gm_eval_SlotVoll((char*) lager, (uint) packet->item_id, (uint) * (ushort*) (recipe_def + 0x36) * quantity);
	production_cap = production_cap / (int) (uint) * (ushort*) (recipe + 0x36);
	if (quantity >= production_cap) {
		quantity = production_cap;
	}
	if (quantity == 0) {
		if (result != (char*) 0) {
			result[1] = '\b';
		}
		return 1;
	}
	production_cap = 0;
	material_iter = (ushort*) (recipe_def + 0x2e);
	for (; production_cap < 4; production_cap++, material_iter++) {
		if (*material_iter != 0) {
			obj_entry = (ushort*) gm_QueryEntities(lager->children, 1, 0, (uint) *material_iter);
			if (obj_entry == (ushort*) 0) {
				if (result != (char*) 0) {
					result[1] = '\b';
				}
				return 1;
			}
			*(uint*) (obj_entry + 7) = *(int*) (obj_entry + 7) - (uint) material_iter[-4] * quantity;
			recipe = gm_FindSlotById(gm_ActiveTownIndex, *material_iter);
			if (recipe != (char*) 0) {
				*(uint*) (recipe + 0x14) = *(int*) (recipe + 0x14) + (uint) * (ushort*) (recipe_def + 0x36) * quantity;
			}
			if (*(int*) (obj_entry + 7) == 0) {
				gm_RemoveObjectByType((char**) (((short*) lager) + 10), *material_iter);
			}
		}
	}
	material_iter = (ushort*) gm_QueryEntities(lager->children, 1, 0, (uint) packet->item_id);
	recipe = recipe_def;
	if (material_iter != (ushort*) 0) {
		*(uint*) (material_iter + 7) = *(int*) (material_iter + 7) + (uint) * (ushort*) (recipe_def + 0x36) * quantity;
	}
	else {
		material_iter = (ushort*) gm_AllocObjekt(
			lager->entity_id.s32,
			(uint) packet->item_id,
			(uint) * (ushort*) (recipe_def + 0x36) * quantity
		);
		if (material_iter == (ushort*) 0) {
			if (result != (char*) 0) {
				result[1] = '\x06';
			}
			return 1;
		}
		if (lager->type.s16 == 0x2a) {
			*(int*) (material_iter + 7) = *(int*) (material_iter + 7) + 1;
		}
		if (((*recipe == '\x17') || (*recipe == '%')) && ((lager->type.s16 == 0x2a || (lager->type.s16 == 0x116))) &&
			(((char) owner[1] == '\x06' || ((char) owner[1] == '\a')))) {
			*(int*) (material_iter + 0xe) = 4;
		}
	}
	production_value = (eval_ObjektPreis2Credits((uint) packet->item_id, 100) * quantity);
	production_cap = gm_EntityAccumulate(lager);
	if (production_cap != 0) {
		*(int*) (production_cap + 0x4d) = *(int*) (production_cap + 0x4d) + (int) production_value;
	}
	recipe = gm_FindSlotById(gm_ActiveTownIndex, packet->item_id);
	if (recipe != (char*) 0) {
		*(uint*) (recipe + 0x10) = *(int*) (recipe + 0x10) + (uint) * (ushort*) (recipe_def + 0x36) * quantity;
	}
	player_entry = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) owner);
	if (player_entry != 0) {
		player_entry->f_24 = player_entry->f_24 + (int) production_value;
	}
	if ((result != (char*) 0) && ((*result = '\x01', packet->building_id != -1))) {
		result[1] = '\x03';
		*(ushort**) (result + 6) = material_iter;
	}
	return 0;
}
