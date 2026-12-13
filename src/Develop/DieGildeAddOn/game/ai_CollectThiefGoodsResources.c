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
	register int zero;
	register int prod;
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
	unsigned short id;
	int idx;
	int found;
	int t;
	float f0;
	float f1;
	float f2;
	float fa;
	float fb;

	zero = 0;
	building = (int) buildingPtr;
	pa = (AI_THIEF_BUY_ENTRY*) ADDR_100B0C0;
	pb = (AI_THIEF_SELL_ENTRY*) ADDR_100D0C0;
	ai_ProductionGoodsCount = zero;
	ai_ResourceCount = zero;
	if (skipSell == zero) {
		ent = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, zero, 0x47);
		while (ent != (BUILDING_RECORD*) zero) {
			cont = gm_QueryEntities(ent->f_5d.s32, 2, zero, 0x1db, 6);
			if (cont) {
				slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
				while (slot) {
					obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
					if (obj && *(int*) (obj + 4)) {
						f1 = gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c);
						f0 = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
						f0 = f0 - f1;
						idx = 0;
						if (zero < ai_ResourceCount) {
							while (idx < ai_ResourceCount) {
								if (pa[idx].id == ((OBJECT_INSTANCE*) slot)->type.u16) {
									if (idx < ai_ResourceCount && f0 < pa[idx].f20) {
										goto label_485b77;
									}
									break;
								}
								idx++;
							}
							if (0x80 <= idx) {
								goto label_485b77;
							}
						}
						pa[idx].f20 = f0;
						pa[idx].id = ((OBJECT_INSTANCE*) slot)->type.u16;
						pa[idx].ent = (char*) ent;
						pa[idx].f04 = -1;
						pa[idx].obj = cont;
						pa[idx].f10 = zero;
						pa[idx].f14 = zero;
						pa[idx].f18 = zero;
						pa[idx].f1c = f1;
						pa[idx].f24 = zero;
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
				cont = gm_QueryEntities(ent->f_5d.s32, 2, zero, 0x1db, 6);
				if (cont) {
					slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
					while (slot) {
						obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (obj && *(int*) (obj + 4)) {
							f0 = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
							f1 = gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c);
							f1 = f1 - f0;
							idx = 0;
							if (zero < ai_ProductionGoodsCount) {
								while (idx < ai_ProductionGoodsCount) {
									if (pb[idx].id == ((OBJECT_INSTANCE*) slot)->type.u16) {
										if (idx < ai_ProductionGoodsCount && f1 < pb[idx].f34) {
											goto label_485d61;
										}
										break;
									}
									idx++;
								}
							}
							if (ai_ProductionGoodsCount < 0x20) {
								pb[idx].id = ((OBJECT_INSTANCE*) slot)->type.u16;
								pb[idx].f04 = -1;
								pb[idx].f08 = -1;
								pb[idx].f0c = -1;
								pb[idx].f10 = -1;
								pb[idx].f34 = f1;
								pb[idx].ent = (char*) ent;
								pb[idx].obj = cont;
								pb[idx].f44 = 0;
								pb[idx].f24 = 0;
								pb[idx].f38 = 0;
								pb[idx].f48 = 0x21;
								pb[idx].f54 = 0x100;
								pb[idx].f3c = gm_GetMsgObjektField(building, ((OBJECT_INSTANCE*) slot)->type.u16);
								pb[idx].f40 = gm_eval_SlotVoll(building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
								pb[idx].f4c = 0;
								pb[idx].f50 =
									gm_eval_SlotVoll((int) cont, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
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
	for (i = zero, rec = (char*) lpGebaeudeINST + i; i < 0xa900; i += 0xa9, rec = (char*) lpGebaeudeINST + i) {
		rec = (char*) lpGebaeudeINST + i;
		t = gm_GetBuildingTypeCategory(*(unsigned char*) rec);
		if (t != 2) {
			continue;
		}
		cont = gm_QueryEntities(*(int*) (rec + 0x5d), t, zero, 0x2a, 6);
		if (!cont) {
			continue;
		}
		slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5);
		while (slot) {
			obj = gm_FindSlotById(gm_ActiveTownIndex, ((OBJECT_INSTANCE*) slot)->type.u16);
			if (obj && *(int*) (obj + 4)) {
				f1 = gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, gm_ActiveTownIndex) *
					 (float) *(int*) (rec + 0x45) * 0.01f;
				f0 = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
				f0 = f0 - f1;
				idx = 0;
				if (zero < ai_ResourceCount) {
					while (idx < ai_ResourceCount) {
						if (pa[idx].id == ((OBJECT_INSTANCE*) slot)->type.u16) {
							if (idx < ai_ResourceCount && f0 < pa[idx].f20) {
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
				pa[idx].id = ((OBJECT_INSTANCE*) slot)->type.u16;
				pa[idx].f04 = -1;
				pa[idx].obj = cont;
				pa[idx].f10 = zero;
				pa[idx].f14 = zero;
				pa[idx].f18 = zero;
				pa[idx].f1c = f1;
				pa[idx].f24 = zero;
				pa[idx].f30 = 0x81;
				pa[idx].f3c = zero;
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
	}
	for (idx = 0; idx < ai_ResourceCount; idx++) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (pa[idx].id == pb[i].id) {
				break;
			}
		}
		if (i < ai_ProductionGoodsCount) {
			continue;
		}
		obj = gm_FindCityItemHolder(pa[idx].id);
		if (obj) {
			f0 = eval_ObjektPreis2Credits(pa[idx].id, 100);
			fa = gm_GetSeasonPrice(pa[idx].id, gm_ActiveTownIndex);
			fa = fa - f0;
			if (ai_ProductionGoodsCount < 0x20) {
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
				pb[i].f34 = fa;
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
	rec = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (actor->home_building.p + 1));
	while (rec) {
		recs2 = gm_FindRecordById(*(int*) (rec + 0xac));
		if (recs2) {
			gm_CalcEntityInventoryStats((int) recs2, rb.recs);
			prod = ai_ProductionGoodsCount;
			for (i = 0; i < rb.recs[0]; i++) {
				id = rb.slots[i];
				if (!id) {
					continue;
				}
				found = 0;
				j = 0;
				q = rec + 0xd0;
				while (!found && j < 3) {
					if (*(unsigned short*) q == id) {
						found = 1;
					}
					j++;
					q += 2;
				}
				if (found) {
					continue;
				}
				j = prod;
				if (zero < j) {
					q = (char*) pb;
					do {
						if (*(int*) q == (id & 0xffff)) {
							*(int*) (q + 0x38) += rb.vals[i];
						}
						q += 0x58;
					} while (--j);
				}
				j = ai_ResourceCount;
				if (0 < j) {
					q = (char*) pa;
					do {
						if (*(int*) q == (id & 0xffff)) {
							*(int*) (q + 0x24) += rb.vals[i];
						}
						q += 0x40;
					} while (--j);
				}
			}
			obj = rec + 0xdc;
			q = rec + 0xd6;
			j = 3;
			do {
				if (*(unsigned short*) q) {
					k = *(int*) obj;
					idx = prod;
					if (zero < idx) {
						recs2 = (char*) pb;
						do {
							if (*(int*) recs2 == *(unsigned short*) q) {
								*(int*) (recs2 + 0x38) += k;
							}
							recs2 += 0x58;
						} while (--idx);
					}
					idx = ai_ResourceCount;
					if (0 < idx) {
						recs2 = (char*) pa;
						do {
							if (*(int*) recs2 == *(unsigned short*) q) {
								*(int*) (recs2 + 0x24) += k;
							}
							recs2 += 0x40;
						} while (--idx);
					}
				}
				q += 2;
				obj += 4;
			} while (--j);
		}
		rec = he_fn_Handlung();
	}
	i = ai_ResourceCount;
	q = (char*) pa;
	if (0 < i) {
		do {
			j = ai_ProductionGoodsCount;
			if (0 < j) {
				rec = (char*) pb;
				do {
					if (((AI_THIEF_BUY_ENTRY*) q)->id == ((AI_THIEF_SELL_ENTRY*) rec)->id) {
						k = ((AI_THIEF_BUY_ENTRY*) q)->f2c < ((AI_THIEF_SELL_ENTRY*) rec)->f50
								? ((AI_THIEF_BUY_ENTRY*) q)->f2c
								: ((AI_THIEF_SELL_ENTRY*) rec)->f50;
						((AI_THIEF_BUY_ENTRY*) q)->f34 = k;
						fa = (float) k;
						fb = (float) (actor->f_1b8 / 4) / ((AI_THIEF_BUY_ENTRY*) q)->f1c;
						if (!(fa < fb)) {
							fa = fb;
						}
						((AI_THIEF_BUY_ENTRY*) q)->f34 = fa;
					}
					rec += 0x58;
				} while (--j);
			}
			q += 0x40;
		} while (--i);
	}
	i = ai_ProductionGoodsCount;
	if (0 < i) {
		q = (char*) pb;
		do {
			t = ((AI_THIEF_SELL_ENTRY*) q)->f50 < ((AI_THIEF_SELL_ENTRY*) q)->f3c ? ((AI_THIEF_SELL_ENTRY*) q)->f50
																				  : ((AI_THIEF_SELL_ENTRY*) q)->f3c;
			((AI_THIEF_SELL_ENTRY*) q)->f4c = t;
			q += 0x58;
			i--;
		} while (i);
	}
	for (i = 0; i < ai_ResourceCount; i++) {
		j = i;
		t = ai_ResourceCount - i;
		do {
			if ((float) pa[i].f34 * pa[i].f20 < (float) pa[j].f34 * pa[j].f20) {
				ta = pa[i];
				pa[i] = pa[j];
				pa[j] = ta;
			}
			j++;
		} while (--t);
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		j = i;
		t = ai_ProductionGoodsCount - i;
		do {
			if ((float) pb[i].f4c * pb[i].f34 < (float) pb[j].f4c * pb[j].f34) {
				tb = pb[i];
				pb[i] = pb[j];
				pb[j] = tb;
			}
			j++;
		} while (--t);
	}
	t = ai_ProductionGoodsCount;
	q = (char*) pb + 0x48;
	for (i = 0; i < t; i++) {
		*(int*) q = i;
		q += 0x58;
	}
	t = ai_ResourceCount;
	q = (char*) pa + 0x30;
	for (i = 0; i < t; i++) {
		*(int*) q = i;
		q += 0x40;
	}
	return;
}
