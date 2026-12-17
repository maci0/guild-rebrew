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

#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char* lpGebaeudeINST;
extern char* gm_MarketEntity;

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

#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x474920: paired native operands (D18) */
#define ADDR_100B0C0 0xfb2c00
#define ADDR_100D0C0 0xfb4c00
#else
#define ADDR_100B0C0 0x100b0c0
#define ADDR_100D0C0 0x100d0c0
#endif
/* ADDRESS: GOLDTL 0x00485970 */
/* ADDRESS: GOLDDETL 0x00474920 */
void ai_CollectThiefGoodsResources(ENTITY_SLOT* actor, char* buildingPtr, int skipSell)
{
	int building;
	AI_THIEF_BUY_ENTRY* pa;
	AI_THIEF_SELL_ENTRY* pb;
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
	pa = (AI_THIEF_BUY_ENTRY*) ADDR_100B0C0;
	pb = (AI_THIEF_SELL_ENTRY*) ADDR_100D0C0;
	ai_ProductionGoodsCount = 0;
	ai_ResourceCount = 0;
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
						while (idx < ai_ResourceCount) {
							if (pa[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
								if (idx < ai_ResourceCount && base_price_or_buy_margin < pa[idx].unit_margin) {
									goto advance_first_child_query;
								}
								break;
							}
							idx++;
						}
						if (idx >= 0x80) {
							goto advance_first_child_query;
						}
						pa[idx].unit_margin = base_price_or_buy_margin;
						pa[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
						pa[idx].building = (char*) ent;
						pa[idx].f04 = -1;
						pa[idx].container = cont;
						pa[idx].f10 = 0;
						pa[idx].f14 = 0;
						pa[idx].f18 = 0;
						pa[idx].unit_price = season_price_or_sell_margin;
						pa[idx].allocated_quantity = 0;
						pa[idx].rank_index = 0x81;
						pa[idx].f3c = 0x80;
						pa[idx].building_stock = gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
						pa[idx].building_capacity =
							gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
						pa[idx].planned_quantity = 0;
						pa[idx].container_stock = gm_GetMsgObjektField((int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (idx == ai_ResourceCount) {
							ai_ResourceCount++;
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
								if (pb[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
									if (idx < ai_ProductionGoodsCount &&
										season_price_or_sell_margin < pb[idx].unit_margin) {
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
								pb[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
								pb[idx].f04 = -1;
								pb[idx].f08 = -1;
								pb[idx].f0c = -1;
								pb[idx].f10 = -1;
								pb[idx].unit_margin = season_price_or_sell_margin;
								pb[idx].building = (char*) ent;
								pb[idx].container = cont2;
								pb[idx].f44 = 0;
								pb[idx].f24 = 0;
								pb[idx].allocated_quantity = 0;
								pb[idx].rank_index = 0x21;
								pb[idx].f54 = 0x100;
								pb[idx].building_stock =
									gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
								pb[idx].building_capacity =
									gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
								pb[idx].planned_quantity = 0;
								pb[idx].container_quantity =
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
				while (idx < ai_ResourceCount) {
					if (pa[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
						if (idx < ai_ResourceCount && base_price_or_buy_margin < pa[idx].unit_margin) {
							goto advance_building_child_query;
						}
						break;
					}
					idx++;
				}
				if (idx >= 0x80) {
					goto advance_building_child_query;
				}
				pa[idx].unit_margin = base_price_or_buy_margin;
				pa[idx].building = rec;
				pa[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
				pa[idx].f04 = -1;
				pa[idx].container = cont;
				pa[idx].f10 = 0;
				pa[idx].f14 = 0;
				pa[idx].f18 = 0;
				pa[idx].unit_price = season_price_or_sell_margin;
				pa[idx].allocated_quantity = 0;
				pa[idx].rank_index = 0x81;
				pa[idx].f3c = 0;
				pa[idx].building_stock = gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
				pa[idx].building_capacity = gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
				pa[idx].planned_quantity = 0;
				pa[idx].container_stock = gm_GetMsgObjektField((int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
				if (idx == ai_ResourceCount) {
					ai_ResourceCount++;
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
	q = (char*) pa;
	while (idx < ai_ResourceCount) {
		k = ai_ProductionGoodsCount;
		for (j = 0; j < k; j++) {
			if (((AI_THIEF_BUY_ENTRY*) q)->goods_id == pb[j].goods_id) {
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
					pb[k].goods_id = ((AI_THIEF_BUY_ENTRY*) q)->goods_id;
					pb[k].f04 = -1;
					pb[k].f08 = -1;
					pb[k].f0c = -1;
					pb[k].f10 = -1;
					pb[k].building = (char*) gm_MarketEntity;
					pb[k].container = obj;
					pb[k].f44 = 0;
					pb[k].f24 = 0;
					pb[k].unit_margin = season_price_or_sell_margin;
					pb[k].allocated_quantity = 0;
					pb[k].rank_index = 0x21;
					pb[k].f54 = 0;
					pb[k].building_stock = gm_GetMsgObjektField(building, ((AI_THIEF_BUY_ENTRY*) q)->goods_id);
					pb[k].building_capacity = gm_eval_SlotVoll(building, ((AI_THIEF_BUY_ENTRY*) q)->goods_id, 1000000);
					pb[k].planned_quantity = 0;
					pb[k].container_quantity =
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
					if (pb[j].goods_id == (sid & 0xffff)) {
						pb[j].allocated_quantity += rb.vals[i];
					}
				}
				k = ai_ResourceCount;
				for (j = 0; j < k; j++) {
					if (pa[j].goods_id == (sid & 0xffff)) {
						pa[j].allocated_quantity += rb.vals[i];
					}
				}
			}
			for (q = rec + 0xd6, obj = rec + 0xdc, j = 3; j; j--, q += 2, obj += 4) {
				if (*(unsigned short*) q) {
					for (i = 0; i < cnt; i++) {
						if (pb[i].goods_id == *(unsigned short*) q) {
							pb[i].allocated_quantity += *(int*) obj;
						}
					}
					t = ai_ResourceCount;
					for (i = 0; i < t; i++) {
						if (pa[i].goods_id == *(unsigned short*) q) {
							pa[i].allocated_quantity += *(int*) obj;
						}
					}
				}
			}
		}
		rec = he_fn_Handlung();
	}
	cnt = ai_ResourceCount;
	for (i = 0; i < cnt; i++) {
		k = ai_ProductionGoodsCount;
		for (j = 0; j < k; j++) {
			if (pa[i].goods_id != pb[j].goods_id) {
				continue;
			}
			t = pa[i].building_capacity;
			if (!(t < pb[j].container_quantity)) {
				t = pb[j].container_quantity;
			}
			pa[i].planned_quantity = t;
			planned_quantity = (float) t;
			affordable_quantity = (float) (actor->ai_spending_budget / 4) / pa[i].unit_price;
			if (!(planned_quantity < affordable_quantity)) {
				planned_quantity = affordable_quantity;
			}
			pa[i].planned_quantity = planned_quantity;
		}
	}
	cnt = ai_ProductionGoodsCount;
	for (i = 0; i < cnt; i++) {
		t = pb[i].container_quantity;
		if (!(t < pb[i].building_stock)) {
			t = pb[i].building_stock;
		}
		pb[i].planned_quantity = t;
	}
	cnt = ai_ResourceCount;
	q = (char*) pa;
	for (i = 0; i < cnt; i++) {
		obj = q;
		for (j = i; j < ai_ResourceCount; j++) {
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
	q = (char*) pb;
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
		pb[i].rank_index = i;
	}
	cnt = ai_ResourceCount;
	for (i = 0; i < cnt; i++) {
		pa[i].rank_index = i;
	}
	return;
}
