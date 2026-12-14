#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	int id;
	int f04;
	char* ent;
	char* obj;
	int f10;
	int f14;
	int f18;
	float f1c;
	float f20;
	int f24;
	int f28;
	int f2c;
	int f30;
	int f34;
	int f38;
	int f3c;
} AI_THIEF_BUY_ENTRY;
/* SIZE 0x40 */

typedef struct {
	int id;
	int f04;
	int f08;
	int f0c;
	int f10;
	char* ent;
	char* obj;
	int f1c;
	int f20;
	int f24;
	int f28;
	int f2c;
	int f30;
	float f34;
	int f38;
	int f3c;
	int f40;
	int f44;
	int f48;
	int f4c;
	int f50;
	int f54;
} AI_THIEF_SELL_ENTRY;
/* SIZE 0x58 */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char* lpGebaeudeINST;
extern char* gm_MarketEntity;

char* gm_StartFilteredEntitySearch(int a, int b, int c);
char* gm_FindNextFilteredEntity(void);
char* gm_NextEntityQueryMatch(void);
char* gm_QueryEntities(int container, int a, ...);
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

#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x474920: paired native operands (D18) */
#define ADDR_100B0C0 0xfb2c00
#define ADDR_100D0C0 0xfb4c00
#else
#define ADDR_100B0C0 0x100b0c0
#define ADDR_100D0C0 0x100d0c0
#endif
/* ADDRESS: GOLDTL 0x00485970 */
/* ADDRESS: GOLDDE 0x00474920 */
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
	float f0;
	float f1;
	float fa;
	float fb;

	building = (int) buildingPtr;
	pa = (AI_THIEF_BUY_ENTRY*) ADDR_100B0C0;
	pb = (AI_THIEF_SELL_ENTRY*) ADDR_100D0C0;
	ai_ProductionGoodsCount = 0;
	ai_ResourceCount = 0;
	if (!skipSell) {
		ent = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x47);
		while (ent) {
			cont = gm_QueryEntities(ent->f_5d.s32, 2, 0, 0x1db, 6);
			if (cont) {
				slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
				while (slot) {
					obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
					if (obj && *(int*) (obj + 4)) {
						f1 = gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c);
						f0 = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
						f0 = f0 - f1;
						idx = 0;
						while (idx < ai_ResourceCount) {
							if (pa[idx].id == ((OBJECT_INSTANCE*) slot)->type.u16) {
								if (idx < ai_ResourceCount && f0 < pa[idx].f20) {
									goto label_485b77;
								}
								break;
							}
							idx++;
						}
						if (idx >= 0x80) {
							goto label_485b77;
						}
						pa[idx].f20 = f0;
						pa[idx].id = ((OBJECT_INSTANCE*) slot)->type.u16;
						pa[idx].ent = (char*) ent;
						pa[idx].f04 = -1;
						pa[idx].obj = cont;
						pa[idx].f10 = 0;
						pa[idx].f14 = 0;
						pa[idx].f18 = 0;
						pa[idx].f1c = f1;
						pa[idx].f24 = 0;
						pa[idx].f30 = 0x81;
						pa[idx].f3c = 0x80;
						pa[idx].f28 = gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
						pa[idx].f2c = gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
						pa[idx].f34 = 0;
						pa[idx].f38 = gm_GetMsgObjektField((int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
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
				label_485b77:
					slot = gm_NextEntityQueryMatch();
				}
				cont2 = gm_QueryEntities(ent->f_5d.s32, 2, 0, 0x1db, 6);
				if (cont2) {
					slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont2)->children, 1, 5);
					while (slot) {
						obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (obj && *(int*) (obj + 4)) {
							f0 = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
							f1 = gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c);
							f1 = f1 - f0;
							idx = 0;
							while (idx < ai_ProductionGoodsCount) {
								if (pb[idx].id == ((OBJECT_INSTANCE*) slot)->type.u16) {
									if (idx < ai_ProductionGoodsCount && f1 < pb[idx].f34) {
										goto label_485d61;
									}
									break;
								}
								idx++;
							}
							if (idx < ai_ProductionGoodsCount) {
								goto label_485d61;
							}
							while (idx < ai_ProductionGoodsCount) {
								idx++;
							}
							if (ai_ProductionGoodsCount < 0x20) {
								pb[idx].id = ((OBJECT_INSTANCE*) slot)->type.u16;
								pb[idx].f04 = -1;
								pb[idx].f08 = -1;
								pb[idx].f0c = -1;
								pb[idx].f10 = -1;
								pb[idx].f34 = f1;
								pb[idx].ent = (char*) ent;
								pb[idx].obj = cont2;
								pb[idx].f44 = 0;
								pb[idx].f24 = 0;
								pb[idx].f38 = 0;
								pb[idx].f48 = 0x21;
								pb[idx].f54 = 0x100;
								pb[idx].f3c = gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
								pb[idx].f40 = gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
								pb[idx].f4c = 0;
								pb[idx].f50 =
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
					label_485d61:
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
				f1 = gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, gm_ActiveTownIndex) *
					 (float) *(int*) (rec + 0x45) * 0.01f;
				f0 = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
				f0 = f0 - f1;
				idx = 0;
				while (idx < ai_ResourceCount) {
					if (pa[idx].id == ((OBJECT_INSTANCE*) slot)->type.u16) {
						if (idx < ai_ResourceCount && f0 < pa[idx].f20) {
							goto label_485f7e;
						}
						break;
					}
					idx++;
				}
				if (idx >= 0x80) {
					goto label_485f7e;
				}
				pa[idx].f20 = f0;
				pa[idx].ent = rec;
				pa[idx].id = ((OBJECT_INSTANCE*) slot)->type.u16;
				pa[idx].f04 = -1;
				pa[idx].obj = cont;
				pa[idx].f10 = 0;
				pa[idx].f14 = 0;
				pa[idx].f18 = 0;
				pa[idx].f1c = f1;
				pa[idx].f24 = 0;
				pa[idx].f30 = 0x81;
				pa[idx].f3c = 0;
				pa[idx].f28 = gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
				pa[idx].f2c = gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
				pa[idx].f34 = 0;
				pa[idx].f38 = gm_GetMsgObjektField((int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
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
		label_485f7e:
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
			if (((AI_THIEF_BUY_ENTRY*) q)->id == pb[j].id) {
				break;
			}
		}
		if (j >= k) {
			obj = gm_FindCityItemHolder(((AI_THIEF_BUY_ENTRY*) q)->id);
			if (obj) {
				f0 = eval_ObjektPreis2Credits(((AI_THIEF_BUY_ENTRY*) q)->id, 100);
				f1 = gm_GetSeasonPrice(((AI_THIEF_BUY_ENTRY*) q)->id, gm_ActiveTownIndex) - f0;
				if (ai_ProductionGoodsCount < 0x20) {
					pb[k].id = ((AI_THIEF_BUY_ENTRY*) q)->id;
					pb[k].f04 = -1;
					pb[k].f08 = -1;
					pb[k].f0c = -1;
					pb[k].f10 = -1;
					pb[k].ent = (char*) gm_MarketEntity;
					pb[k].obj = obj;
					pb[k].f44 = 0;
					pb[k].f24 = 0;
					pb[k].f34 = f1;
					pb[k].f38 = 0;
					pb[k].f48 = 0x21;
					pb[k].f54 = 0;
					pb[k].f3c = gm_GetMsgObjektField(building, ((AI_THIEF_BUY_ENTRY*) q)->id);
					pb[k].f40 = gm_eval_SlotVoll(building, ((AI_THIEF_BUY_ENTRY*) q)->id, 1000000);
					pb[k].f4c = 0;
					pb[k].f50 = gm_eval_SlotVoll((int) obj, ((AI_THIEF_BUY_ENTRY*) q)->id, 1000000);
					ai_ProductionGoodsCount++;
				}
			}
			else {
				*(int*) &((AI_THIEF_BUY_ENTRY*) q)->f20 = 0xc9742400u;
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
					if (pb[j].id == (sid & 0xffff)) {
						pb[j].f38 += rb.vals[i];
					}
				}
				k = ai_ResourceCount;
				for (j = 0; j < k; j++) {
					if (pa[j].id == (sid & 0xffff)) {
						pa[j].f24 += rb.vals[i];
					}
				}
			}
			for (q = rec + 0xd6, obj = rec + 0xdc, j = 3; j; j--, q += 2, obj += 4) {
				if (*(unsigned short*) q) {
					for (i = 0; i < cnt; i++) {
						if (pb[i].id == *(unsigned short*) q) {
							pb[i].f38 += *(int*) obj;
						}
					}
					t = ai_ResourceCount;
					for (i = 0; i < t; i++) {
						if (pa[i].id == *(unsigned short*) q) {
							pa[i].f24 += *(int*) obj;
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
			if (pa[i].id != pb[j].id) {
				continue;
			}
			t = pa[i].f2c;
			if (!(t < pb[j].f50)) {
				t = pb[j].f50;
			}
			pa[i].f34 = t;
			fa = (float) t;
			fb = (float) (actor->f_1b8 / 4) / pa[i].f1c;
			if (!(fa < fb)) {
				fa = fb;
			}
			pa[i].f34 = fa;
		}
	}
	cnt = ai_ProductionGoodsCount;
	for (i = 0; i < cnt; i++) {
		t = pb[i].f50;
		if (!(t < pb[i].f3c)) {
			t = pb[i].f3c;
		}
		pb[i].f4c = t;
	}
	cnt = ai_ResourceCount;
	q = (char*) pa;
	for (i = 0; i < cnt; i++) {
		obj = q;
		for (j = i; j < ai_ResourceCount; j++) {
			if ((float) ((AI_THIEF_BUY_ENTRY*) q)->f34 * ((AI_THIEF_BUY_ENTRY*) q)->f20 <
				(float) ((AI_THIEF_BUY_ENTRY*) obj)->f34 * ((AI_THIEF_BUY_ENTRY*) obj)->f20) {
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
			if ((float) ((AI_THIEF_SELL_ENTRY*) q)->f4c * ((AI_THIEF_SELL_ENTRY*) q)->f34 <
				(float) ((AI_THIEF_SELL_ENTRY*) obj)->f4c * ((AI_THIEF_SELL_ENTRY*) obj)->f34) {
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
		pb[i].f48 = i;
	}
	cnt = ai_ResourceCount;
	for (i = 0; i < cnt; i++) {
		pa[i].f30 = i;
	}
	return;
}
