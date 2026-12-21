/*
 * Collects the goods a building needs into the object record table
 * (g_100d0c0), prices them, and ranks them.
 */
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>
/* g_100d0c0: 0x58-byte object records. */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#pragma pack(push, 1)
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "production_goods.h"

/* Statistics block filled by gm_CalcEntityInventoryStats. */
typedef struct Stats {
	int slot_limit;
	int item_count;
	int capacities[16];
	unsigned short goods_ids[16];
	int quantities[16];
	int total_capacity;
	int total_quantity;
	int total_value;
	char* inventory;
} Stats;

/* g_868050: 0x24d-byte level records. */
typedef struct Lvl {
	unsigned char kind; /* 0x000 */
	char pad1[0x24c];
} Lvl;
#pragma pack(pop)

extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* lpGebaeudePROT;
extern float flt_7_5;

char* gm_QueryEntities(int, int, int, ...);
char* gm_NextEntityQueryMatch(void);
char* he_StartHandlungSearch(int, int, int, int, int);
char* he_fn_Handlung(void);
char* gm_FindRecordById(int);
int gm_GetMsgField(char*, char*);
int gm_eval_SlotVoll(char*, int, int);
int gm_CalcEntityInventoryStats(char*, Stats*);
int gm_GetBuildingTechEffect(char*, int, int);
void cm_RequestClearLagerslot(int, int);
void ai_CalcProductionGoodProfit(PRODUCTION_GOODS_RECORD*);

/* ADDRESS: GOLDTL 0x004849b0 */
/* ADDRESS: GOLDDETL 0x00473960 */
/* ADDRESS: GOLDDE 0x004854f0 */
void ai_CollectBuildingGoodsPlan(ENTITY_SLOT* entity, OBJECT_INSTANCE* prod, char* craft)
{
	Stats st;
	PRODUCTION_GOODS_RECORD tmp;
	char* goodsSlot;
	char* action;
	char* actor;
	int i;
	int j;
	int k;
	int found;
	unsigned short id;
	unsigned char kind;

	ai_ProductionGoodsCount = 0;
	goodsSlot = gm_QueryEntities(prod->children, 1, 5);
	while (goodsSlot != 0) {
		if (((OBJECT_INSTANCE*) goodsSlot)->quantity > 1 && ai_ProductionGoodsCount < 0x20) {
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].goods_id = ((OBJECT_INSTANCE*) goodsSlot)->type.u16;
			for (j = 0; j < 4; j++) {
				ai_ProductionGoodsPlans[ai_ProductionGoodsCount].building_indices[j] = -1;
			}
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_1 = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_2 = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].value = -1.0e10f;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].amount = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].stock = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].capacity = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].unk_44 = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].plan_index = 0x21;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].flags = 0;
			ai_ProductionGoodsCount++;
		}
		goodsSlot = gm_NextEntityQueryMatch();
	}

	ai_ResourceRequestCount = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		for (j = 0; j < 4; j++) {
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].ingredient_ids[j] != 0) {
				for (k = 0; k < ai_ResourceRequestCount; k++) {
					if (ai_ResourceRequests[k].goods_id ==
						((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].ingredient_ids[j]) {
						ai_ProductionGoodsPlans[i].building_indices[j] = k;
						break;
					}
				}
				if (ai_ProductionGoodsPlans[i].building_indices[j] == -1) {
					if (ai_ResourceRequestCount >= 0x80) {
						return;
					}
					ai_ResourceRequests[ai_ResourceRequestCount].goods_id =
						((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].ingredient_ids[j];
					ai_ResourceRequests[ai_ResourceRequestCount].parent_index = -1;
					ai_ResourceRequests[ai_ResourceRequestCount].supplier = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].unk_10 = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].requested = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].unk_18 = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].price = -1.0e10f;
					ai_ResourceRequests[ai_ResourceRequestCount].allocated = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].stock = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].state_30 = 0x21;
					ai_ResourceRequests[ai_ResourceRequestCount].flags = 0;
					ai_ProductionGoodsPlans[i].building_indices[j] = ai_ResourceRequestCount;
					ai_ResourceRequestCount++;
				}
			}
		}
	}

	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 0xe || kind == 8 || kind == 0x20) {
		for (i = 0; i < ai_ResourceRequestCount; i++) {
			if (ai_ResourceRequests[i].goods_id == 0x1c7 || ai_ResourceRequests[i].goods_id == 0x1c4 ||
				ai_ResourceRequests[i].goods_id == 0x1c5 || ai_ResourceRequests[i].goods_id == 0x1c6 ||
				ai_ResourceRequests[i].goods_id == 0x2af || ai_ResourceRequests[i].goods_id == 0x2b0) {
				ai_ResourceRequests[i].flags |= 0x24;
				for (k = 0; k < ai_ProductionGoodsCount; k++) {
					if (ai_ProductionGoodsPlans[k].goods_id == ai_ResourceRequests[i].goods_id) {
						ai_ProductionGoodsPlans[k].flags |= 0x24;
						break;
					}
				}
				if (k < ai_ProductionGoodsCount) {
					goto next_resource;
				}
				if (k >= ai_ProductionGoodsCount) {
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].goods_id = ai_ResourceRequests[i].goods_id;
					for (j = 0; j < 4; j++) {
						ai_ProductionGoodsPlans[ai_ProductionGoodsCount].building_indices[j] = -1;
					}
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_1 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_2 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].value = -1.0e10f;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].amount = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].stock = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].capacity = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].unk_44 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].plan_index = 0x21;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].flags = 0x24;
					ai_ProductionGoodsCount = ai_ProductionGoodsCount + 1;
					goto next_resource;
				}
			}
			if (ai_ResourceRequests[i].goods_id == 0x1c1 || ai_ResourceRequests[i].goods_id == 0x1c2 ||
				ai_ResourceRequests[i].goods_id == 0x1c3) {
				ai_ResourceRequests[i].flags |= 0x204;
				for (k = 0; k < ai_ProductionGoodsCount; k++) {
					if (ai_ProductionGoodsPlans[k].goods_id == ai_ResourceRequests[i].goods_id) {
						ai_ProductionGoodsPlans[k].flags |= 0x204;
						break;
					}
				}
				if (k >= ai_ProductionGoodsCount) {
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].goods_id = ai_ResourceRequests[i].goods_id;
					for (j = 0; j < 4; j++) {
						ai_ProductionGoodsPlans[ai_ProductionGoodsCount].building_indices[j] = -1;
					}
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_1 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_2 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].value = -1.0e10f;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].amount = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].stock = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].capacity = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].unk_44 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].plan_index = 0x21;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].flags = 0x204;
					ai_ProductionGoodsCount = ai_ProductionGoodsCount + 1;
				next_resource:;
				}
			}
		}
	}

	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 0x1d || kind == 0x1f) {
		for (i = 0; i < ai_ResourceRequestCount; i++) {
			if (ai_ResourceRequests[i].goods_id == 0x225 || ai_ResourceRequests[i].goods_id == 0x226 ||
				ai_ResourceRequests[i].goods_id == 0x227 || ai_ResourceRequests[i].goods_id == 0x293 ||
				ai_ResourceRequests[i].goods_id == 0x294 || ai_ResourceRequests[i].goods_id == 0x295) {
				ai_ResourceRequests[i].flags |= 0x404;
				for (k = 0; k < ai_ProductionGoodsCount; k++) {
					if (ai_ProductionGoodsPlans[k].goods_id == ai_ResourceRequests[i].goods_id) {
						ai_ProductionGoodsPlans[k].flags |= 0x404;
						break;
					}
				}
				if (k >= ai_ProductionGoodsCount) {
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].goods_id = ai_ResourceRequests[i].goods_id;
					for (j = 0; j < 4; j++) {
						ai_ProductionGoodsPlans[ai_ProductionGoodsCount].building_indices[j] = -1;
					}
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_1 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_2 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].value = -1.0e10f;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].amount = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].stock = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].capacity = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].unk_44 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].plan_index = 0x21;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].flags = 0x404;
					ai_ProductionGoodsCount = ai_ProductionGoodsCount + 1;
				}
			}
		}
	}

	for (i = 0; i < ai_ResourceRequestCount; i++) {
		for (k = 0; k < ai_ProductionGoodsCount; k++) {
			if (ai_ResourceRequests[i].goods_id == ai_ProductionGoodsPlans[k].goods_id) {
				ai_ResourceRequests[i].parent_index = k;
				break;
			}
		}
	}

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		goodsSlot = gm_QueryEntities(((OBJECT_INSTANCE*) craft)->children, 1, 0, ai_ProductionGoodsPlans[i].goods_id);
		if (goodsSlot == 0) {
			ai_ProductionGoodsPlans[i].stock = 0;
		}
		else {
			ai_ProductionGoodsPlans[i].stock = gm_GetMsgField(craft, goodsSlot);
		}
		ai_ProductionGoodsPlans[i].capacity = gm_eval_SlotVoll(craft, ai_ProductionGoodsPlans[i].goods_id, 0xf4240);
	}

	for (i = 0; i < ai_ResourceRequestCount; i++) {
		goodsSlot = gm_QueryEntities(((OBJECT_INSTANCE*) craft)->children, 1, 0, ai_ResourceRequests[i].goods_id);
		if (goodsSlot == 0) {
			ai_ResourceRequests[i].stock = 0;
		}
		else {
			ai_ResourceRequests[i].stock = gm_GetMsgField(craft, goodsSlot);
			if (ai_ResourceRequests[i].stock == 0) {
				cm_RequestClearLagerslot(((OBJECT_INSTANCE*) craft)->entity_id.s32, ai_ResourceRequests[i].goods_id);
			}
		}
		ai_ResourceRequests[i].capacity = gm_eval_SlotVoll(craft, ai_ResourceRequests[i].goods_id, 0xf4240);
	}

	for (action = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (entity->home_building.p + 1)); action != 0;
		 action = he_fn_Handlung()) {
		actor = gm_FindRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (actor == 0) {
			continue;
		}
		gm_CalcEntityInventoryStats(actor, &st);
		for (i = 0; i < st.slot_limit; i++) {
			id = st.goods_ids[i];
			if (id == 0) {
				continue;
			}
			found = 0;
			for (j = 0; found == 0 && j < 3; j++) {
				if (((unsigned short*) (action + 0xd0))[j] == id) {
					found = 1;
				}
			}
			if (found != 0) {
				continue;
			}
			for (j = 0; j < ai_ProductionGoodsCount; j++) {
				if (id == ai_ProductionGoodsPlans[j].goods_id) {
					ai_ProductionGoodsPlans[j].amount += st.quantities[i];
				}
			}
			for (j = 0; j < ai_ResourceRequestCount; j++) {
				if (id == ai_ResourceRequests[j].goods_id) {
					ai_ResourceRequests[j].allocated += st.quantities[i];
				}
			}
		}
		for (j = 0; j < 3; j++) {
			if (((unsigned short*) (action + 0xd6))[j] != 0) {
				for (i = 0; i < ai_ProductionGoodsCount; i++) {
					if (((unsigned short*) (action + 0xd6))[j] == ai_ProductionGoodsPlans[i].goods_id) {
						ai_ProductionGoodsPlans[i].amount += ((int*) (action + 0xdc))[j];
					}
				}
				for (i = 0; i < ai_ResourceRequestCount; i++) {
					if (((unsigned short*) (action + 0xd6))[j] == ai_ResourceRequests[i].goods_id) {
						ai_ResourceRequests[i].allocated += ((int*) (action + 0xdc))[j];
					}
				}
			}
		}
	}

	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 8 || kind == 0xe) {
		for (action = he_StartHandlungSearch(2, 0, 0x14, 3, *(int*) (entity->home_building.p + 1)); action != 0;
			 action = he_fn_Handlung()) {
			for (i = 0; i < ai_ResourceRequestCount; i++) {
				if (ai_ResourceRequests[i].goods_id != (int) *(unsigned short*) (action + 0xae)) {
					continue;
				}
				ai_ResourceRequests[i].allocated =
					(((float) gm_GetBuildingTechEffect(entity->home_building.p, 0xb, 1) * 0.01f + 1.0f) * flt_7_5 +
					 (float) ai_ResourceRequests[i].allocated);
			}
		}
	}

	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 8) {
		for (action = he_StartHandlungSearch(2, 0, 0x15, 3, *(int*) (entity->home_building.p + 1)); action != 0;
			 action = he_fn_Handlung()) {
			for (i = 0; i < ai_ResourceRequestCount; i++) {
				if (ai_ResourceRequests[i].goods_id != (int) *(unsigned short*) (action + 0xae)) {
					continue;
				}
				ai_ResourceRequests[i].allocated =
					(((float) gm_GetBuildingTechEffect(entity->home_building.p, 0xb, 1) * 0.01f + 1.0f) * flt_7_5 +
					 (float) ai_ResourceRequests[i].allocated);
			}
		}
	}

	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 0x1d || kind == 0x1f) {
		for (action = he_StartHandlungSearch(2, 0, 0x8c, 3, *(int*) (entity->home_building.p + 1)); action != 0;
			 action = he_fn_Handlung()) {
			for (i = 0; i < ai_ResourceRequestCount; i++) {
				if (ai_ResourceRequests[i].goods_id != (int) ((HE_ACTION_RECORD*) action)->f_ac.u16) {
					continue;
				}
				ai_ResourceRequests[i].allocated =
					(((float) gm_GetBuildingTechEffect(entity->home_building.p, 0xb, 1) * 0.01f + 1.0f) * flt_7_5 +
					 (float) ai_ResourceRequests[i].allocated);
			}
		}
	}

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		ai_CalcProductionGoodProfit(&ai_ProductionGoodsPlans[i]);
	}

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		for (j = i; j < ai_ProductionGoodsCount; j++) {
			if (ai_ProductionGoodsPlans[i].slope < ai_ProductionGoodsPlans[j].slope) {
				tmp = ai_ProductionGoodsPlans[i];
				ai_ProductionGoodsPlans[i] = ai_ProductionGoodsPlans[j];
				ai_ProductionGoodsPlans[j] = tmp;
			}
		}
	}

	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if (ai_ResourceRequests[i].parent_index != -1) {
			for (j = 0; j < ai_ProductionGoodsCount; j++) {
				if (ai_ResourceRequests[i].goods_id == ai_ProductionGoodsPlans[j].goods_id) {
					ai_ResourceRequests[i].flags |= 0x40;
					ai_ProductionGoodsPlans[j].flags |= 0x40;
					ai_ResourceRequests[i].parent_index = j;
				}
			}
		}
	}

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		ai_ProductionGoodsPlans[i].plan_index = i;
	}
}
unsigned char _dpad_100af80[320];
unsigned char _dpad_100b0c0[8192];
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_100d0c0[2884];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_100d0c4[48];
unsigned char _dpad_100d0f8[20];
unsigned char _dpad_100d114[2732];
#endif
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_100d0c4[48];
unsigned char _dpad_100d0f8[20];
unsigned char _dpad_100d114[2732];
#endif
