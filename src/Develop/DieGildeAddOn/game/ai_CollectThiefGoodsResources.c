#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	int goods_id;
	int f04;
	int f08;
	int f0c;
	int f10;
	char* building;
	char* container;
	int f1c;
	int f20;
	int f24;
	int f28;
	int f2c;
	int f30;
	float unit_margin;
	int allocated_quantity;
	int building_stock;
	int building_capacity;
	int f44;
	int rank_index;
	int planned_quantity;
	int container_quantity;
	int f54;
} AI_THIEF_SELL_ENTRY;
/* SIZE 0x58 */

extern unsigned char* lpGebaeudeINST;
/* The thief planner reuses the production plan table. */
#define ai_ThiefSellEntries ((AI_THIEF_SELL_ENTRY*) ai_ProductionGoodsPlans)

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/production_goods.h"

char* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
char* gm_FindNextFilteredEntity(void);
char* gm_NextEntityQueryMatch(void);
char* gm_QueryEntities(int container, int arg_count, ...);
char* gm_FindSlotById(int a, int b);
int gm_GetBuildingTypeCategory(int a);
float gm_GetSeasonPrice(int id, unsigned char a);
float eval_ObjektPreis2Credits(int id, int a);
int gm_GetMsgObjektField(int a, int b);
int gm_eval_SlotVoll(int a, int b, int c);
char* gm_FindCityItemHolder(int id);
char* he_StartHandlungSearch(int a, int b, int c, int d, int e);
char* he_fn_Handlung(void);
char* gm_FindRecordById(int id);
void gm_CalcEntityInventoryStats(int a, int* out);

/* ADDRESS: GOLDTL 0x00485970 */
/* ADDRESS: GOLDDETL 0x00474920 */
/* ADDRESS: GOLDDE 0x004864b0 */
void ai_CollectThiefGoodsResources(void* actorArg, char* buildingPtr, int skipSell)
{
	ENTITY_SLOT* actor = (ENTITY_SLOT*) actorArg;
	int building;
	GOODS_PLAN_ENTRY ta;
	AI_THIEF_SELL_ENTRY tb;
	BUILDING_RECORD* ent;
	char* cont;
	char* cont2;
	char* slot;
	char* q;
	char* obj;
	char* rec;
	char* recs2;
	struct {
		int recs[18];
		unsigned short slots[16];
		int vals[20];
	} rb;
	int i;
	int j;
	int k;
	int idx;
	int found;
	int t;
	int cnt;
	unsigned short sid;
	float base_price_or_buy_margin;
	float season_price_or_sell_margin;
	float planned_quantity;
	float affordable_quantity;

	building = (int) buildingPtr;
	ai_ProductionGoodsCount = 0;
	ai_ResourceRequestCount = 0;
	if (!skipSell) {
		ent = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x47);
		while (ent) {
			cont = gm_QueryEntities(ent->object_list_head.s32, 2, 0, 0x1db, 6);
			if (cont) {
				for (slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5); slot;
					 slot = gm_NextEntityQueryMatch()) {
					obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
					if (obj && *(int*) (obj + 4)) {
						season_price_or_sell_margin =
							gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c);
						base_price_or_buy_margin = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100) -
												   season_price_or_sell_margin;
						for (idx = 0; idx < ai_ResourceRequestCount; idx++) {
							if (ai_ResourceRequests[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
								break;
							}
						}
						if (idx < ai_ResourceRequestCount &&
							base_price_or_buy_margin < ai_ResourceRequests[idx].margin) {
							continue;
						}
						if (idx >= 0x80) {
							continue;
						}
						ai_ResourceRequests[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
						ai_ResourceRequests[idx].parent_index = -1;
						ai_ResourceRequests[idx].supplier = (char*) ent;
						ai_ResourceRequests[idx].container = cont;
						ai_ResourceRequests[idx].unk_10 = 0;
						ai_ResourceRequests[idx].requested = 0;
						ai_ResourceRequests[idx].unk_18 = 0;
						ai_ResourceRequests[idx].price = season_price_or_sell_margin;
						ai_ResourceRequests[idx].margin = base_price_or_buy_margin;
						ai_ResourceRequests[idx].allocated = 0;
						ai_ResourceRequests[idx].state_30 = 0x81;
						ai_ResourceRequests[idx].flags = 0x80;
						ai_ResourceRequests[idx].stock =
							gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
						ai_ResourceRequests[idx].capacity =
							gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
						ai_ResourceRequests[idx].unk_34 = 0;
						ai_ResourceRequests[idx].unk_38 =
							gm_GetMsgObjektField((int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (idx == ai_ResourceRequestCount) {
							ai_ResourceRequestCount++;
						}
						for (q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5); q && q != slot;
							 q = gm_NextEntityQueryMatch()) {
						}
					}
				}
				cont2 = gm_QueryEntities(ent->object_list_head.s32, 2, 0, 0x1db, 6);
				if (cont2) {
					for (slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont2)->children, 1, 5); slot;
						 slot = gm_NextEntityQueryMatch()) {
						obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (obj && *(int*) (obj + 4)) {
							base_price_or_buy_margin =
								eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
							season_price_or_sell_margin =
								gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c) -
								base_price_or_buy_margin;
							for (idx = 0; idx < ai_ProductionGoodsCount; idx++) {
								if (ai_ThiefSellEntries[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
									break;
								}
							}
							if (idx < ai_ProductionGoodsCount &&
								season_price_or_sell_margin < ai_ThiefSellEntries[idx].unit_margin) {
								continue;
							}
							if (ai_ProductionGoodsCount < 0x20) {
								ai_ThiefSellEntries[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
								for (j = 0; j < 4; j++) {
									ai_ProductionGoodsPlans[idx].building_indices[j] = -1;
								}
								ai_ThiefSellEntries[idx].building = (char*) ent;
								ai_ThiefSellEntries[idx].container = cont2;
								ai_ThiefSellEntries[idx].f44 = 0;
								ai_ThiefSellEntries[idx].f24 = 0;
								ai_ThiefSellEntries[idx].unit_margin = season_price_or_sell_margin;
								ai_ThiefSellEntries[idx].allocated_quantity = 0;
								ai_ThiefSellEntries[idx].rank_index = 0x21;
								ai_ThiefSellEntries[idx].f54 = 0x100;
								ai_ThiefSellEntries[idx].building_stock =
									gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
								ai_ThiefSellEntries[idx].building_capacity =
									gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
								ai_ThiefSellEntries[idx].planned_quantity = 0;
								ai_ThiefSellEntries[idx].container_quantity =
									gm_eval_SlotVoll((int) cont2, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
								if (idx == ai_ProductionGoodsCount) {
									ai_ProductionGoodsCount++;
								}
								for (q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5); q && q != slot;
									 q = gm_NextEntityQueryMatch()) {
								}
							}
						}
					}
				}
			}
			ent = (BUILDING_RECORD*) gm_FindNextFilteredEntity();
		}
	}
	for (i = 0, ent = (BUILDING_RECORD*) lpGebaeudeINST; i < 0x100;
		 i++, ent = (BUILDING_RECORD*) (lpGebaeudeINST + i * 0xa9)) {
		if (gm_GetBuildingTypeCategory(ent->type.u8) != 2) {
			continue;
		}
		cont = gm_QueryEntities(ent->object_list_head.s32, 2, 0, 0x2a, 6);
		if (!cont) {
			continue;
		}
		for (slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5); slot;
			 slot = gm_NextEntityQueryMatch()) {
			obj = gm_FindSlotById((unsigned char) gm_ActiveTownIndex, ((OBJECT_INSTANCE*) slot)->type.u16);
			if (obj && *(int*) (obj + 4)) {
				season_price_or_sell_margin =
					gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, gm_ActiveTownIndex) *
					(float) ent->goods_price_percent * 0.01f;
				base_price_or_buy_margin =
					eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100) - season_price_or_sell_margin;
				for (idx = 0; idx < ai_ResourceRequestCount; idx++) {
					if (ai_ResourceRequests[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
						break;
					}
				}
				if (idx < ai_ResourceRequestCount && base_price_or_buy_margin < ai_ResourceRequests[idx].margin) {
					continue;
				}
				if (idx >= 0x80) {
					continue;
				}
				ai_ResourceRequests[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
				ai_ResourceRequests[idx].parent_index = -1;
				ai_ResourceRequests[idx].supplier = (char*) ent;
				ai_ResourceRequests[idx].container = cont;
				ai_ResourceRequests[idx].unk_10 = 0;
				ai_ResourceRequests[idx].requested = 0;
				ai_ResourceRequests[idx].unk_18 = 0;
				ai_ResourceRequests[idx].price = season_price_or_sell_margin;
				ai_ResourceRequests[idx].margin = base_price_or_buy_margin;
				ai_ResourceRequests[idx].allocated = 0;
				ai_ResourceRequests[idx].state_30 = 0x81;
				ai_ResourceRequests[idx].flags = 0;
				ai_ResourceRequests[idx].stock = gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
				ai_ResourceRequests[idx].capacity =
					gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
				ai_ResourceRequests[idx].unk_34 = 0;
				ai_ResourceRequests[idx].unk_38 = gm_GetMsgObjektField((int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
				if (idx == ai_ResourceRequestCount) {
					ai_ResourceRequestCount++;
				}
				for (q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5); q && q != slot;
					 q = gm_NextEntityQueryMatch()) {
				}
			}
		}
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		for (j = 0; j < ai_ProductionGoodsCount; j++) {
			if (ai_ResourceRequests[i].goods_id == ai_ThiefSellEntries[j].goods_id) {
				break;
			}
		}
		if (j < ai_ProductionGoodsCount) {
			continue;
		}
		obj = gm_FindCityItemHolder(ai_ResourceRequests[i].goods_id);
		if (obj) {
			base_price_or_buy_margin = eval_ObjektPreis2Credits(ai_ResourceRequests[i].goods_id, 100);
			season_price_or_sell_margin =
				gm_GetSeasonPrice(ai_ResourceRequests[i].goods_id, gm_ActiveTownIndex) - base_price_or_buy_margin;
			if (ai_ProductionGoodsCount < 0x20) {
				ai_ThiefSellEntries[ai_ProductionGoodsCount].goods_id = ai_ResourceRequests[i].goods_id;
				for (j = 0; j < 4; j++) {
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].building_indices[j] = -1;
				}
				ai_ThiefSellEntries[ai_ProductionGoodsCount].building = gm_MarketEntity;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].container = obj;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].f44 = 0;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].f24 = 0;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].unit_margin = season_price_or_sell_margin;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].allocated_quantity = 0;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].rank_index = 0x21;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].f54 = 0;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].building_stock =
					gm_GetMsgObjektField(building, ai_ResourceRequests[i].goods_id);
				ai_ThiefSellEntries[ai_ProductionGoodsCount].building_capacity =
					gm_eval_SlotVoll(building, ai_ResourceRequests[i].goods_id, 1000000);
				ai_ThiefSellEntries[ai_ProductionGoodsCount].planned_quantity = 0;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].container_quantity =
					gm_eval_SlotVoll((int) obj, ai_ResourceRequests[i].goods_id, 1000000);
				ai_ProductionGoodsCount++;
			}
		}
		else {
			ai_ResourceRequests[i].margin = -1000000.0f;
		}
	}
	rec = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (actor->home_building.p + 1));
	while (rec) {
		recs2 = gm_FindRecordById(*(int*) (rec + 0xac));
		if (recs2) {
			gm_CalcEntityInventoryStats((int) recs2, rb.recs);
			for (k = 0; k < rb.recs[0]; k++) {
				sid = rb.slots[k];
				if (sid == 0) {
					continue;
				}
				found = 0;
				for (j = 0; found == 0 && j < 3; j++) {
					if (((unsigned short*) (rec + 0xd0))[j] == sid) {
						found = 1;
					}
				}
				if (found == 0) {
					for (i = 0; i < ai_ProductionGoodsCount; i++) {
						if (sid == ai_ThiefSellEntries[i].goods_id) {
							ai_ThiefSellEntries[i].allocated_quantity += rb.vals[k];
						}
					}
					for (i = 0; i < ai_ResourceRequestCount; i++) {
						if (sid == ai_ResourceRequests[i].goods_id) {
							ai_ResourceRequests[i].allocated += rb.vals[k];
						}
					}
				}
			}
			for (j = 0; j < 3; j++) {
				if (((unsigned short*) (rec + 0xd6))[j] != 0) {
					for (i = 0; i < ai_ProductionGoodsCount; i++) {
						if (((unsigned short*) (rec + 0xd6))[j] == ai_ThiefSellEntries[i].goods_id) {
							ai_ThiefSellEntries[i].allocated_quantity += ((int*) (rec + 0xdc))[j];
						}
					}
					for (i = 0; i < ai_ResourceRequestCount; i++) {
						if (((unsigned short*) (rec + 0xd6))[j] == ai_ResourceRequests[i].goods_id) {
							ai_ResourceRequests[i].allocated += ((int*) (rec + 0xdc))[j];
						}
					}
				}
			}
		}
		rec = he_fn_Handlung();
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		for (j = 0; j < ai_ProductionGoodsCount; j++) {
			if (ai_ResourceRequests[i].goods_id == ai_ThiefSellEntries[j].goods_id) {
				ai_ResourceRequests[i].unk_34 =
					ai_ResourceRequests[i].capacity < ai_ThiefSellEntries[j].container_quantity
						? ai_ResourceRequests[i].capacity
						: ai_ThiefSellEntries[j].container_quantity;
				ai_ResourceRequests[i].unk_34 =
					ai_ResourceRequests[i].unk_34 < actor->ai_spending_budget / 4 / ai_ResourceRequests[i].price
						? ai_ResourceRequests[i].unk_34
						: actor->ai_spending_budget / 4 / ai_ResourceRequests[i].price;
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		ai_ThiefSellEntries[i].planned_quantity =
			ai_ThiefSellEntries[i].container_quantity < ai_ThiefSellEntries[i].building_stock
				? ai_ThiefSellEntries[i].container_quantity
				: ai_ThiefSellEntries[i].building_stock;
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		for (j = i; j < ai_ResourceRequestCount; j++) {
			if (ai_ResourceRequests[i].unk_34 * ai_ResourceRequests[i].margin <
				ai_ResourceRequests[j].unk_34 * ai_ResourceRequests[j].margin) {
				ta = ai_ResourceRequests[i];
				ai_ResourceRequests[i] = ai_ResourceRequests[j];
				ai_ResourceRequests[j] = ta;
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		for (j = i; j < ai_ProductionGoodsCount; j++) {
			if (ai_ThiefSellEntries[i].planned_quantity * ai_ThiefSellEntries[i].unit_margin <
				ai_ThiefSellEntries[j].planned_quantity * ai_ThiefSellEntries[j].unit_margin) {
				tb = ai_ThiefSellEntries[i];
				ai_ThiefSellEntries[i] = ai_ThiefSellEntries[j];
				ai_ThiefSellEntries[j] = tb;
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		ai_ThiefSellEntries[i].rank_index = i;
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		ai_ResourceRequests[i].state_30 = i;
	}
	return;
}
