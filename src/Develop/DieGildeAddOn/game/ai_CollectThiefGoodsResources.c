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
	int id;
	int idx;
	int found;
	int t;
	float f0;
	float f1;
	float f2;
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
					id = ((OBJECT_INSTANCE*) slot)->type.u16;
					obj = gm_FindSlotById(ent->f_65.s32, id);
					if (obj && *(int*) (obj + 4)) {
						f1 = gm_GetSeasonPrice(id, ent->f_65.c);
						f0 = eval_ObjektPreis2Credits(id, 100);
						f0 = f0 - f1;
						idx = 0;
						while (idx < ai_ResourceCount) {
							if (pa[idx].id == id) {
								if (f0 < pa[idx].f20) {
									goto label_485b77;
								}
								break;
							}
							idx++;
						}
						if (0x80 <= idx) {
							goto label_485b77;
						}
						pa[idx].f20 = f0;
						pa[idx].id = id;
						pa[idx].f04 = -1;
						pa[idx].ent = (char*) ent;
						pa[idx].obj = cont;
						pa[idx].f10 = 0;
						pa[idx].f14 = 0;
						pa[idx].f18 = 0;
						pa[idx].f1c = f1;
						pa[idx].f24 = 0;
						pa[idx].f28 = gm_GetMsgObjektField(building, id);
						pa[idx].f2c = gm_eval_SlotVoll(building, id, 1000000);
						pa[idx].f30 = 0x81;
						pa[idx].f34 = 0;
						pa[idx].f38 = gm_GetMsgObjektField((int) cont, id);
						pa[idx].f3c = 0x80;
						if (idx == ai_ResourceCount) {
							ai_ResourceCount++;
						}
						q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
						if (q) {
							while (q != slot) {
								q = gm_NextEntityQueryMatch();
								if (!q) {
									break;
								}
							}
						}
					}
				label_485b77:
					slot = gm_NextEntityQueryMatch();
				}
				cont = gm_QueryEntities(ent->f_5d.s32, 2, 0, 0x1db, 6);
				if (cont) {
					slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
					while (slot) {
						id = ((OBJECT_INSTANCE*) slot)->type.u16;
						obj = gm_FindSlotById(ent->f_65.s32, id);
						if (obj && *(int*) (obj + 4)) {
							f0 = eval_ObjektPreis2Credits(id, 100);
							f1 = gm_GetSeasonPrice(id, ent->f_65.c);
							f1 = f1 - f0;
							idx = 0;
							if (1 <= ai_ProductionGoodsCount) {
								while (idx < ai_ProductionGoodsCount) {
									if (pb[idx].id == id) {
										if (f1 < pb[idx].f34) {
											goto label_485d61;
										}
										break;
									}
									idx++;
								}
							}
							if (ai_ProductionGoodsCount <= 0x1f) {
								pb[idx].id = id;
								pb[idx].f04 = -1;
								pb[idx].f08 = -1;
								pb[idx].f0c = -1;
								pb[idx].f10 = -1;
								pb[idx].ent = (char*) ent;
								pb[idx].obj = cont;
								pb[idx].f34 = f1;
								pb[idx].f24 = 0;
								pb[idx].f38 = 0;
								pb[idx].f3c = gm_GetMsgObjektField(building, id);
								pb[idx].f40 = gm_eval_SlotVoll(building, id, 1000000);
								pb[idx].f44 = 0;
								pb[idx].f48 = 0x21;
								pb[idx].f4c = 0;
								pb[idx].f50 = gm_eval_SlotVoll((int) cont, id, 1000000);
								pb[idx].f54 = 0x100;
								if (idx == ai_ProductionGoodsCount) {
									ai_ProductionGoodsCount++;
								}
								q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
								if (q) {
									while (q != slot) {
										q = gm_NextEntityQueryMatch();
										if (!q) {
											break;
										}
									}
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
	for (i = 0; i < 0xa900; i += 0xa9) {
		rec = (char*) lpGebaeudeINST + i;
		t = *(unsigned char*) rec;
		if (gm_GetBuildingTypeCategory(t) != 2) {
			continue;
		}
		{
			int objList = *(int*) (rec + 0x5d);
			cont = gm_QueryEntities(objList, 2, 0, 0x2a, 6);
		}
		if (!cont) {
			continue;
		}
		slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
		while (slot) {
			id = ((OBJECT_INSTANCE*) slot)->type.u16;
			obj = gm_FindSlotById(gm_ActiveTownIndex, id);
			if (obj && *(int*) (obj + 4)) {
				f1 = gm_GetSeasonPrice(id, gm_ActiveTownIndex) * (float) *(int*) (rec + 0x45) * 0.01f;
				f0 = eval_ObjektPreis2Credits(id, 100);
				f0 = f0 - f1;
				idx = 0;
				if (1 <= ai_ResourceCount) {
					while (idx < ai_ResourceCount) {
						if (pa[idx].id == id) {
							if (f0 < pa[idx].f20) {
								goto label_485f7e;
							}
							break;
						}
						idx++;
					}
					if (0x80 <= idx) {
						goto label_485f7e;
					}
				}
				pa[idx].f20 = f0;
				pa[idx].ent = rec;
				pa[idx].id = id;
				pa[idx].f04 = -1;
				pa[idx].obj = cont;
				pa[idx].f10 = 0;
				pa[idx].f14 = 0;
				pa[idx].f18 = 0;
				pa[idx].f1c = f1;
				pa[idx].f24 = 0;
				pa[idx].f30 = 0x81;
				pa[idx].f3c = 0;
				pa[idx].f28 = gm_GetMsgObjektField(building, id);
				pa[idx].f2c = gm_eval_SlotVoll(building, id, 1000000);
				pa[idx].f34 = 0;
				pa[idx].f38 = gm_GetMsgObjektField((int) cont, id);
				if (idx == ai_ResourceCount) {
					ai_ResourceCount++;
				}
				q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
				if (q) {
					while (q != slot) {
						q = gm_NextEntityQueryMatch();
						if (!q) {
							break;
						}
					}
				}
			}
		label_485f7e:
			slot = gm_NextEntityQueryMatch();
		}
	}
	idx = 0;
	while (idx < ai_ResourceCount) {
		found = 0;
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (pa[idx].id == pb[i].id) {
				found = 1;
				break;
			}
		}
		if (!found) {
			obj = gm_FindCityItemHolder(pa[idx].id);
			if (obj) {
				f0 = eval_ObjektPreis2Credits(pa[idx].id, 100);
				if (ai_ProductionGoodsCount <= 0x1f) {
					i = ai_ProductionGoodsCount;
					pb[i].id = pa[idx].id;
					pb[i].f04 = -1;
					pb[i].f08 = -1;
					pb[i].f0c = -1;
					pb[i].f10 = -1;
					pb[i].ent = (char*) gm_MarketEntity;
					pb[i].obj = obj;
					pb[i].f44 = 0;
					pb[i].f24 = 0;
					pb[i].f34 = gm_GetSeasonPrice(pa[idx].id, gm_ActiveTownIndex);
					pb[i].f34 = pb[i].f34 - f0;
					pb[i].f38 = 0;
					pb[i].f48 = 0x21;
					pb[i].f54 = 0;
					pb[i].f3c = gm_GetMsgObjektField(building, pa[idx].id);
					pb[i].f40 = gm_eval_SlotVoll(building, pa[idx].id, 1000000);
					pb[i].f4c = 0;
					pb[i].f50 = gm_eval_SlotVoll((int) obj, pa[idx].id, 1000000);
					ai_ProductionGoodsCount++;
				}
			}
			else {
				*(int*) &pa[idx].f20 = 0xc9742400u;
			}
		}
		idx++;
	}
	rec = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (actor->home_building.p + 1));
	while (rec) {
		recs2 = gm_FindRecordById(*(int*) (rec + 0xac));
		if (recs2) {
			gm_CalcEntityInventoryStats((int) recs2, rb.recs);
			for (i = 0; i < rb.recs[0]; i++) {
				if (!rb.slots[i]) {
					continue;
				}
				found = 0;
				for (j = 0; !found && j < 3; j++) {
					if (*(unsigned short*) (rec + 0xd0 + j * 2) == rb.slots[i]) {
						found = 1;
					}
				}
				if (found) {
					continue;
				}
				for (j = 0; j < ai_ProductionGoodsCount; j++) {
					if (pb[j].id == (rb.slots[i] & 0xffff)) {
						pb[j].f38 += rb.vals[i];
					}
				}
				for (j = 0; j < ai_ResourceCount; j++) {
					if (pa[j].id == (rb.slots[i] & 0xffff)) {
						pa[j].f24 += rb.vals[i];
					}
				}
			}
			for (j = 0; j < 3; j++) {
				if (!*(unsigned short*) (rec + 0xd6 + j * 2)) {
					continue;
				}
				id = *(unsigned short*) (rec + 0xd6 + j * 2);
				k = *(int*) (rec + 0xdc + j * 4);
				for (i = 0; i < ai_ProductionGoodsCount; i++) {
					if (pb[i].id == id) {
						pb[i].f38 += k;
					}
				}
				for (i = 0; i < ai_ResourceCount; i++) {
					if (pa[i].id == id) {
						pa[i].f24 += k;
					}
				}
			}
		}
		rec = he_fn_Handlung();
	}
	for (i = 0; i < ai_ResourceCount; i++) {
		for (j = 0; j < ai_ProductionGoodsCount; j++) {
			if (pa[i].id != pb[j].id) {
				continue;
			}
			t = pa[i].f2c;
			if (pb[j].f50 < t) {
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
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		t = pb[i].f3c;
		if (pb[i].f50 < t) {
			t = pb[i].f50;
		}
		pb[i].f4c = t;
	}
	for (i = 0; i < ai_ResourceCount; i++) {
		for (j = i; j < ai_ResourceCount; j++) {
			if ((float) pa[i].f34 * pa[i].f20 < (float) pa[j].f34 * pa[j].f20) {
				ta = pa[i];
				pa[i] = pa[j];
				pa[j] = ta;
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		for (j = i; j < ai_ProductionGoodsCount; j++) {
			if ((float) pb[i].f4c * pb[i].f34 < (float) pb[j].f4c * pb[j].f34) {
				tb = pb[i];
				pb[i] = pb[j];
				pb[j] = tb;
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		pb[i].f48 = i;
	}
	for (i = 0; i < ai_ResourceCount; i++) {
		pa[i].f30 = i;
	}
	return;
}
