#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	int goods_id;
	int f04;
	char* building;
	char* container;
	int f10;
	int f14;
	int f18;
	float unit_price;
	float unit_margin;
	int allocated_quantity;
	int building_stock;
	int building_capacity;
	int rank_index;
	int planned_quantity;
	int container_stock;
	int f3c;
} AI_THIEF_BUY_ENTRY;
/* SIZE 0x40 */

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
/* The thief planner reuses the resource request and production plan tables. */
#define ai_ThiefBuyEntries ((AI_THIEF_BUY_ENTRY*) ai_ResourceRequests)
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
void ai_CollectThiefGoodsResources(ENTITY_SLOT* actor, char* buildingPtr, int skipSell)
{
	int building;
	AI_THIEF_BUY_ENTRY ta;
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
				slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
				while (slot) {
					obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
					if (obj && *(int*) (obj + 4)) {
						season_price_or_sell_margin =
							gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c);
						base_price_or_buy_margin = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
						base_price_or_buy_margin = base_price_or_buy_margin - season_price_or_sell_margin;
						idx = 0;
						while (idx < ai_ResourceRequestCount) {
							if (ai_ThiefBuyEntries[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
								if (idx < ai_ResourceRequestCount &&
									base_price_or_buy_margin < ai_ThiefBuyEntries[idx].unit_margin) {
									goto advance_first_child_query;
								}
								break;
							}
							idx++;
						}
						if (idx >= 0x80) {
							goto advance_first_child_query;
						}
						ai_ThiefBuyEntries[idx].unit_margin = base_price_or_buy_margin;
						ai_ThiefBuyEntries[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
						ai_ThiefBuyEntries[idx].building = (char*) ent;
						ai_ThiefBuyEntries[idx].f04 = -1;
						ai_ThiefBuyEntries[idx].container = cont;
						ai_ThiefBuyEntries[idx].f10 = 0;
						ai_ThiefBuyEntries[idx].f14 = 0;
						ai_ThiefBuyEntries[idx].f18 = 0;
						ai_ThiefBuyEntries[idx].unit_price = season_price_or_sell_margin;
						ai_ThiefBuyEntries[idx].allocated_quantity = 0;
						ai_ThiefBuyEntries[idx].rank_index = 0x81;
						ai_ThiefBuyEntries[idx].f3c = 0x80;
						ai_ThiefBuyEntries[idx].building_stock =
							gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
						ai_ThiefBuyEntries[idx].building_capacity =
							gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
						ai_ThiefBuyEntries[idx].planned_quantity = 0;
						ai_ThiefBuyEntries[idx].container_stock =
							gm_GetMsgObjektField((int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (idx == ai_ResourceRequestCount) {
							ai_ResourceRequestCount++;
						}
						q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
						if (q) {
							do {
								if (q == slot) {
									break;
								}
								q = gm_NextEntityQueryMatch();
							} while (q);
						}
					}
				advance_first_child_query:
					slot = gm_NextEntityQueryMatch();
				}
				cont2 = gm_QueryEntities(ent->object_list_head.s32, 2, 0, 0x1db, 6);
				if (cont2) {
					slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont2)->children, 1, 5);
					while (slot) {
						obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (obj && *(int*) (obj + 4)) {
							base_price_or_buy_margin =
								eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
							season_price_or_sell_margin =
								gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c);
							season_price_or_sell_margin = season_price_or_sell_margin - base_price_or_buy_margin;
							idx = 0;
							while (idx < ai_ProductionGoodsCount) {
								if (ai_ThiefSellEntries[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
									if (idx < ai_ProductionGoodsCount &&
										season_price_or_sell_margin < ai_ThiefSellEntries[idx].unit_margin) {
										goto advance_second_child_query;
									}
									break;
								}
								idx++;
							}
							if (idx < ai_ProductionGoodsCount) {
								goto advance_second_child_query;
							}
							while (idx < ai_ProductionGoodsCount) {
								idx++;
							}
							if (ai_ProductionGoodsCount < 0x20) {
								ai_ThiefSellEntries[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
								ai_ThiefSellEntries[idx].f04 = -1;
								ai_ThiefSellEntries[idx].f08 = -1;
								ai_ThiefSellEntries[idx].f0c = -1;
								ai_ThiefSellEntries[idx].f10 = -1;
								ai_ThiefSellEntries[idx].unit_margin = season_price_or_sell_margin;
								ai_ThiefSellEntries[idx].building = (char*) ent;
								ai_ThiefSellEntries[idx].container = cont2;
								ai_ThiefSellEntries[idx].f44 = 0;
								ai_ThiefSellEntries[idx].f24 = 0;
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
								q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
								if (q) {
									do {
										if (q == slot) {
											break;
										}
										q = gm_NextEntityQueryMatch();
									} while (q);
								}
							}
						}
					advance_second_child_query:
						slot = gm_NextEntityQueryMatch();
					}
				}
			}
			ent = (BUILDING_RECORD*) gm_FindNextFilteredEntity();
		}
	}
	rec = (char*) lpGebaeudeINST;
	i = 0;
	while (1) {
		t = gm_GetBuildingTypeCategory(*(unsigned char*) rec);
		if (t != 2) {
			goto next_rec;
		}
		{
			int group_id = *(int*) (rec + 0x5d);
			cont = gm_QueryEntities(group_id, t, 0, 0x2a, 6);
		}
		if (!cont) {
			goto next_rec;
		}
		slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
		while (slot) {
			obj = gm_FindSlotById((unsigned char) gm_ActiveTownIndex, ((OBJECT_INSTANCE*) slot)->type.u16);
			if (obj && *(int*) (obj + 4)) {
				season_price_or_sell_margin =
					gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, gm_ActiveTownIndex) *
					(float) *(int*) (rec + 0x45) * 0.01f;
				base_price_or_buy_margin = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
				base_price_or_buy_margin = base_price_or_buy_margin - season_price_or_sell_margin;
				idx = 0;
				while (idx < ai_ResourceRequestCount) {
					if (ai_ThiefBuyEntries[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
						if (idx < ai_ResourceRequestCount &&
							base_price_or_buy_margin < ai_ThiefBuyEntries[idx].unit_margin) {
							goto advance_building_child_query;
						}
						break;
					}
					idx++;
				}
				if (idx >= 0x80) {
					goto advance_building_child_query;
				}
				ai_ThiefBuyEntries[idx].unit_margin = base_price_or_buy_margin;
				ai_ThiefBuyEntries[idx].building = rec;
				ai_ThiefBuyEntries[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
				ai_ThiefBuyEntries[idx].f04 = -1;
				ai_ThiefBuyEntries[idx].container = cont;
				ai_ThiefBuyEntries[idx].f10 = 0;
				ai_ThiefBuyEntries[idx].f14 = 0;
				ai_ThiefBuyEntries[idx].f18 = 0;
				ai_ThiefBuyEntries[idx].unit_price = season_price_or_sell_margin;
				ai_ThiefBuyEntries[idx].allocated_quantity = 0;
				ai_ThiefBuyEntries[idx].rank_index = 0x81;
				ai_ThiefBuyEntries[idx].f3c = 0;
				ai_ThiefBuyEntries[idx].building_stock =
					gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
				ai_ThiefBuyEntries[idx].building_capacity =
					gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
				ai_ThiefBuyEntries[idx].planned_quantity = 0;
				ai_ThiefBuyEntries[idx].container_stock =
					gm_GetMsgObjektField((int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
				if (idx == ai_ResourceRequestCount) {
					ai_ResourceRequestCount++;
				}
				q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
				if (q) {
					do {
						if (q == slot) {
							break;
						}
						q = gm_NextEntityQueryMatch();
					} while (q);
				}
			}
		advance_building_child_query:
			slot = gm_NextEntityQueryMatch();
		}
	next_rec:
		i += 0xa9;
		rec = (char*) lpGebaeudeINST + i;
		if (i >= 0xa900) {
			break;
		}
	}
	idx = 0;
	q = (char*) ai_ThiefBuyEntries;
	while (idx < ai_ResourceRequestCount) {
		k = ai_ProductionGoodsCount;
		for (j = 0; j < k; j++) {
			if (((AI_THIEF_BUY_ENTRY*) q)->goods_id == ai_ThiefSellEntries[j].goods_id) {
				break;
			}
		}
		if (j >= k) {
			obj = gm_FindCityItemHolder(((AI_THIEF_BUY_ENTRY*) q)->goods_id);
			if (obj) {
				base_price_or_buy_margin = eval_ObjektPreis2Credits(((AI_THIEF_BUY_ENTRY*) q)->goods_id, 100);
				season_price_or_sell_margin =
					gm_GetSeasonPrice(((AI_THIEF_BUY_ENTRY*) q)->goods_id, gm_ActiveTownIndex) -
					base_price_or_buy_margin;
				if (ai_ProductionGoodsCount < 0x20) {
					ai_ThiefSellEntries[k].goods_id = ((AI_THIEF_BUY_ENTRY*) q)->goods_id;
					ai_ThiefSellEntries[k].f04 = -1;
					ai_ThiefSellEntries[k].f08 = -1;
					ai_ThiefSellEntries[k].f0c = -1;
					ai_ThiefSellEntries[k].f10 = -1;
					ai_ThiefSellEntries[k].building = (char*) gm_MarketEntity;
					ai_ThiefSellEntries[k].container = obj;
					ai_ThiefSellEntries[k].f44 = 0;
					ai_ThiefSellEntries[k].f24 = 0;
					ai_ThiefSellEntries[k].unit_margin = season_price_or_sell_margin;
					ai_ThiefSellEntries[k].allocated_quantity = 0;
					ai_ThiefSellEntries[k].rank_index = 0x21;
					ai_ThiefSellEntries[k].f54 = 0;
					ai_ThiefSellEntries[k].building_stock =
						gm_GetMsgObjektField(building, ((AI_THIEF_BUY_ENTRY*) q)->goods_id);
					ai_ThiefSellEntries[k].building_capacity =
						gm_eval_SlotVoll(building, ((AI_THIEF_BUY_ENTRY*) q)->goods_id, 1000000);
					ai_ThiefSellEntries[k].planned_quantity = 0;
					ai_ThiefSellEntries[k].container_quantity =
						gm_eval_SlotVoll((int) obj, ((AI_THIEF_BUY_ENTRY*) q)->goods_id, 1000000);
					ai_ProductionGoodsCount++;
				}
			}
			else {
				*(int*) &((AI_THIEF_BUY_ENTRY*) q)->unit_margin = 0xc9742400u;
			}
		}
		idx++;
		q += sizeof(AI_THIEF_BUY_ENTRY);
	}
	rec = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (actor->home_building.p + 1));
	while (rec) {
		recs2 = gm_FindRecordById(*(int*) (rec + 0xac));
		if (recs2) {
			gm_CalcEntityInventoryStats((int) recs2, rb.recs);
			cnt = ai_ProductionGoodsCount;
			for (i = 0; i < rb.recs[0]; i++) {
				sid = rb.slots[i];
				if (!sid) {
					continue;
				}
				found = 0;
				q = rec + 0xd0;
				j = 0;
				while (j < 3) {
					if (*(unsigned short*) q == sid) {
						found = 1;
					}
					j++;
					q += 2;
					if (found) {
						break;
					}
				}
				if (found) {
					continue;
				}
				for (j = 0; j < cnt; j++) {
					if (ai_ThiefSellEntries[j].goods_id == (sid & 0xffff)) {
						ai_ThiefSellEntries[j].allocated_quantity += rb.vals[i];
					}
				}
				k = ai_ResourceRequestCount;
				for (j = 0; j < k; j++) {
					if (ai_ThiefBuyEntries[j].goods_id == (sid & 0xffff)) {
						ai_ThiefBuyEntries[j].allocated_quantity += rb.vals[i];
					}
				}
			}
			for (q = rec + 0xd6, obj = rec + 0xdc, j = 3; j; j--, q += 2, obj += 4) {
				if (*(unsigned short*) q) {
					for (i = 0; i < cnt; i++) {
						if (ai_ThiefSellEntries[i].goods_id == *(unsigned short*) q) {
							ai_ThiefSellEntries[i].allocated_quantity += *(int*) obj;
						}
					}
					t = ai_ResourceRequestCount;
					for (i = 0; i < t; i++) {
						if (ai_ThiefBuyEntries[i].goods_id == *(unsigned short*) q) {
							ai_ThiefBuyEntries[i].allocated_quantity += *(int*) obj;
						}
					}
				}
			}
		}
		rec = he_fn_Handlung();
	}
	cnt = ai_ResourceRequestCount;
	for (i = 0; i < cnt; i++) {
		k = ai_ProductionGoodsCount;
		for (j = 0; j < k; j++) {
			if (ai_ThiefBuyEntries[i].goods_id != ai_ThiefSellEntries[j].goods_id) {
				continue;
			}
			t = ai_ThiefBuyEntries[i].building_capacity;
			if (!(t < ai_ThiefSellEntries[j].container_quantity)) {
				t = ai_ThiefSellEntries[j].container_quantity;
			}
			ai_ThiefBuyEntries[i].planned_quantity = t;
			planned_quantity = (float) t;
			affordable_quantity = (float) (actor->ai_spending_budget / 4) / ai_ThiefBuyEntries[i].unit_price;
			if (!(planned_quantity < affordable_quantity)) {
				planned_quantity = affordable_quantity;
			}
			ai_ThiefBuyEntries[i].planned_quantity = planned_quantity;
		}
	}
	cnt = ai_ProductionGoodsCount;
	for (i = 0; i < cnt; i++) {
		t = ai_ThiefSellEntries[i].container_quantity;
		if (!(t < ai_ThiefSellEntries[i].building_stock)) {
			t = ai_ThiefSellEntries[i].building_stock;
		}
		ai_ThiefSellEntries[i].planned_quantity = t;
	}
	cnt = ai_ResourceRequestCount;
	q = (char*) ai_ThiefBuyEntries;
	for (i = 0; i < cnt; i++) {
		obj = q;
		for (j = i; j < ai_ResourceRequestCount; j++) {
			if ((float) ((AI_THIEF_BUY_ENTRY*) q)->planned_quantity * ((AI_THIEF_BUY_ENTRY*) q)->unit_margin <
				(float) ((AI_THIEF_BUY_ENTRY*) obj)->planned_quantity * ((AI_THIEF_BUY_ENTRY*) obj)->unit_margin) {
				ta = *(AI_THIEF_BUY_ENTRY*) q;
				*(AI_THIEF_BUY_ENTRY*) q = *(AI_THIEF_BUY_ENTRY*) obj;
				*(AI_THIEF_BUY_ENTRY*) obj = ta;
			}
			obj += sizeof(AI_THIEF_BUY_ENTRY);
		}
		q += sizeof(AI_THIEF_BUY_ENTRY);
	}
	cnt = ai_ProductionGoodsCount;
	q = (char*) ai_ThiefSellEntries;
	for (i = 0; i < cnt; i++) {
		obj = q;
		for (j = i; j < cnt; j++) {
			if ((float) ((AI_THIEF_SELL_ENTRY*) q)->planned_quantity * ((AI_THIEF_SELL_ENTRY*) q)->unit_margin <
				(float) ((AI_THIEF_SELL_ENTRY*) obj)->planned_quantity * ((AI_THIEF_SELL_ENTRY*) obj)->unit_margin) {
				tb = *(AI_THIEF_SELL_ENTRY*) q;
				*(AI_THIEF_SELL_ENTRY*) q = *(AI_THIEF_SELL_ENTRY*) obj;
				*(AI_THIEF_SELL_ENTRY*) obj = tb;
			}
			obj += sizeof(AI_THIEF_SELL_ENTRY);
		}
		q += sizeof(AI_THIEF_SELL_ENTRY);
	}
	cnt = ai_ProductionGoodsCount;
	for (i = 0; i < cnt; i++) {
		ai_ThiefSellEntries[i].rank_index = i;
	}
	cnt = ai_ResourceRequestCount;
	for (i = 0; i < cnt; i++) {
		ai_ThiefBuyEntries[i].rank_index = i;
	}
	return;
}
