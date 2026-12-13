#include "Develop/DieGildeAddOn/game/entity_record.h"
/*
 * Production start for one building: probes the two crafting slots, resolves
 * the production goods record, then walks the building table in a random
 * order looking for a producer that can start.
 */
#include <string.h>
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
typedef struct {
	char pad0[0x16c];
	int x16c;          /* +0x16c: shared building state */
	char pad170[0x1b4 - 0x170];
	int f1b4;          /* +0x1b4: selection flags */
	int pad1b8;
	unsigned short id; /* +0x1bc: current goods record id */
} Bld;
#include "Develop/DieGildeAddOn/game/production_goods.h"


typedef struct {
	char pad0[0x1c];
	unsigned char x1c;
	unsigned char x1d;
} Craft;

typedef struct {
	int kind;          /* +0x00: request kind */
	int bld;           /* +0x04: owning building */
	int rec;           /* +0x08: building record */
	int craft;         /* +0x0c: crafting slot */
	int x10;           /* +0x10 */
	int flags;         /* +0x14: flagged record count */
	int count;         /* +0x18: scanned record count */
	int x1c;           /* +0x1c */
	int x20;           /* +0x20 */
} Req; /* 0x24 */

extern char* lpObjektePROT;  /* +0x41 stride goods records: type byte, name */

extern int ai_ProductionGoodsCount;       /* building count */
extern int ai_MeisterDebugState;
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern int ai_MeisterDebugProdCount;
extern char ai_TrackedGoodPlanCounts[];
extern char ai_TrackedMeisterGoodsPlans[];
extern char ai_MeisterDebugProdRecords[];
extern char ai_TrackedGoodPlanEntries[];

int gm_QueryEntities(int, int, int, int, int);
void ai_CollectBuildingGoodsPlan(Bld*, int, int);
void ai_ManageMeisterWorkers(Bld*);
void gm_TryAutoUpgradeBuildingSlots(int, Bld*, int);
void ai_RequestAusbauUpgrade(int, Bld*, int);
void ai_BuyStallGoods(Bld*);
int ai_CanProduceGood(Bld*, PRODUCTION_GOODS_RECORD*, int);
void ai_PlanGoodIngredients(Bld*, PRODUCTION_GOODS_RECORD*);
int hp_PickWeightedProdItem(int);
int gm_FindCityItemHolder(int);
int gm_eval_SlotVoll(int, int, int);
int gm_RandomMod(unsigned short);
void ai_RequestProductionGoods(int);
void ai_PlanResourceRestock(Bld*, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void ai_CancelBlockedActions(Bld*, int);
void ai_DispatchMeisterAction(Req*);
void ai_MeisterCollectTrans(Bld*);
void ai_MeisterTrade(Bld*, int);


#if defined(REBREW_GOLD)
#define ENTITY_SCAN_BEGIN 0x770b82
#define ENTITY_SCAN_END 0x7d5f82
#elif defined(REBREW_GOLDDE)
#define ENTITY_SCAN_BEGIN 0x79cd42
#define ENTITY_SCAN_END 0x802142
#else
#define ENTITY_SCAN_BEGIN 0x7f4ca2
#define ENTITY_SCAN_END 0x85a0a2
#endif

typedef struct Master47de Master47de;

/* Starts the production of the current goods if any producer in the building
 * table can run it in the current town. */
/* ADDRESS: GOLDTL 0x0047e270 */
/* ADDRESS: GOLDDE 0x0046d220 */
void ai_UpdateMeisterBuilding(Master47de* master)
{
	Bld* bld;
	char name[0x100];
	int order[0x20];
	Req put;
	int craft;
	int i;
	int j;
	int prod;
	int hit;
	int k;
	int r;
	int n;
	PRODUCTION_GOODS_RECORD* rec;
	char* goods;

	bld = (Bld*) master;
	prod = gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0xff);
	if (!prod) {
		return;
	}
	craft = gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0x2a);
	if (!craft) {
		return;
	}
	ai_CollectBuildingGoodsPlan(bld, prod, craft);
	ai_ManageMeisterWorkers(bld);
	gm_TryAutoUpgradeBuildingSlots(craft, bld, 0x4b);
	ai_RequestAusbauUpgrade(craft, bld, 0x19);
	ai_BuyStallGoods(bld);
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		hit = 0;
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if ((ai_ProductionGoodsPlans)[i].goods_id != (int) bld->id) {
				continue;
			}
			if ((ai_ProductionGoodsPlans)[i].capacity >=
					(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[i].goods_id].value_036 &&
				ai_CanProduceGood(bld, &(ai_ProductionGoodsPlans)[i], 1)) {
				(ai_ProductionGoodsPlans)[i].flags |= 8;
				ai_PlanGoodIngredients(bld, &(ai_ProductionGoodsPlans)[i]);
				bld->id = (ai_ProductionGoodsPlans)[i].goods_id;
				hit = 1;
			}
			break;
		}
		bld->f1b4 = bld->f1b4 & 0xfffffeff;
		if (hit) {
			goto done;
		}
	}
	else if (!(bld->f1b4 & 0x100)) {
		bld->f1b4 |= 0x100;
		bld->id = 0;
	}
	else if (bld->id != 0) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if ((ai_ProductionGoodsPlans)[i].goods_id != (int) bld->id) {
				continue;
			}
			if ((ai_ProductionGoodsPlans)[i].capacity >=
					(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[i].goods_id].value_036 &&
				ai_CanProduceGood(bld, &(ai_ProductionGoodsPlans)[i], 1)) {
				(ai_ProductionGoodsPlans)[i].flags |= 8;
				ai_PlanGoodIngredients(bld, &(ai_ProductionGoodsPlans)[i]);
				bld->id = (ai_ProductionGoodsPlans)[i].goods_id;
				goto done;
			}
			break;
		}
	}
	if (*(unsigned char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (bld->x16c + 0x27)] == 6) {
		n = hp_PickWeightedProdItem(bld->x16c);
		if (n != 0) {
			for (i = 0; &(ai_ProductionGoodsPlans)[i] < &(ai_ProductionGoodsPlans)[0x20]; i++) {
				if ((ai_ProductionGoodsPlans)[i].goods_id != n) {
					continue;
				}
				if ((int) ((Craft*) craft)->x1c < (ai_ProductionGoodsPlans)[i].min_1) {
					break;
				}
				if ((int) ((Craft*) craft)->x1d < (ai_ProductionGoodsPlans)[i].min_2) {
					break;
				}
				if ((ai_ProductionGoodsPlans)[i].capacity <
					(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[i].goods_id].value_036) {
					break;
				}
				n = gm_FindCityItemHolder((ai_ProductionGoodsPlans)[i].goods_id);
				if (n == 0) {
					break;
				}
				if (gm_eval_SlotVoll(n, (ai_ProductionGoodsPlans)[i].goods_id, 1000000) >=
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[i].goods_id].value_036 +
					 (ai_ProductionGoodsPlans)[i].stock)) {
					if (!ai_CanProduceGood(bld, &(ai_ProductionGoodsPlans)[i], 1)) {
						if (ai_CanProduceGood(bld, &(ai_ProductionGoodsPlans)[i], 0)) {
							ai_PlanGoodIngredients(bld, &(ai_ProductionGoodsPlans)[i]);
							bld->id = (ai_ProductionGoodsPlans)[i].goods_id;
							sprintf(
								name,
								"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
								((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[i].goods_id]) +
									1
							);
							goto done;
						}
					}
					else {
						(ai_ProductionGoodsPlans)[i].flags |= 8;
						ai_PlanGoodIngredients(bld, &(ai_ProductionGoodsPlans)[i]);
						bld->id = (ai_ProductionGoodsPlans)[i].goods_id;
						sprintf(
							name,
							"Produktion von %s starten, da Humanplayer es so will.",
							((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[i].goods_id]) + 1
						);
						goto done;
					}
				}
				break;
			}
		}
	}
	for (i = 0; i < 0x20; i++) {
		order[i] = i;
	}
	for (i = 0; i < 0x20; i++) {
		r = gm_RandomMod(0x20) & 0xffff;
		j = order[i];
		order[i] = order[r];
		order[r] = j;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[order[i]].goods_id].kind == 0x17 ||
			 ((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[order[i]].goods_id].kind == 0x25) &&
			(ai_ProductionGoodsPlans)[order[i]].stock >= 5) {
			continue;
		}
		if ((int) ((Craft*) craft)->x1c < (ai_ProductionGoodsPlans)[order[i]].min_1) {
			continue;
		}
		if ((int) ((Craft*) craft)->x1d < (ai_ProductionGoodsPlans)[order[i]].min_2) {
			continue;
		}
		if ((ai_ProductionGoodsPlans)[order[i]].capacity <
			(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[order[i]].goods_id].value_036) {
			continue;
		}
		n = gm_FindCityItemHolder((ai_ProductionGoodsPlans)[order[i]].goods_id);
		if (n == 0) {
			continue;
		}
		if (gm_eval_SlotVoll(n, (ai_ProductionGoodsPlans)[order[i]].goods_id, 1000000) <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[order[i]].goods_id].value_036 +
			 (ai_ProductionGoodsPlans)[order[i]].stock)) {
			continue;
		}
		if (!ai_CanProduceGood(bld, &(ai_ProductionGoodsPlans)[order[i]], 1)) {
			continue;
		}
		(ai_ProductionGoodsPlans)[order[i]].flags |= 8;
		ai_PlanGoodIngredients(bld, &(ai_ProductionGoodsPlans)[order[i]]);
		bld->id = (ai_ProductionGoodsPlans)[order[i]].goods_id;
		sprintf(
			name,
			"Produktion von %s starten",
			((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[order[i]].goods_id]) + 1
		);
		goto done;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[order[i]].goods_id].kind == 0x17 ||
			 ((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[order[i]].goods_id].kind == 0x25) &&
			(ai_ProductionGoodsPlans)[order[i]].stock >= 5) {
			continue;
		}
		if ((int) ((Craft*) craft)->x1c < (ai_ProductionGoodsPlans)[order[i]].min_1) {
			continue;
		}
		if ((int) ((Craft*) craft)->x1d < (ai_ProductionGoodsPlans)[order[i]].min_2) {
			continue;
		}
		if ((ai_ProductionGoodsPlans)[order[i]].capacity <
			(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[order[i]].goods_id].value_036) {
			continue;
		}
		n = gm_FindCityItemHolder((ai_ProductionGoodsPlans)[order[i]].goods_id);
		if (n == 0) {
			continue;
		}
		if (gm_eval_SlotVoll(n, (ai_ProductionGoodsPlans)[order[i]].goods_id, 1000000) <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[order[i]].goods_id].value_036 +
			 (ai_ProductionGoodsPlans)[order[i]].stock)) {
			continue;
		}
		if (!ai_CanProduceGood(bld, &(ai_ProductionGoodsPlans)[order[i]], 0)) {
			continue;
		}
		ai_PlanGoodIngredients(bld, &(ai_ProductionGoodsPlans)[order[i]]);
		bld->id = (ai_ProductionGoodsPlans)[order[i]].goods_id;
		sprintf(
			name,
			"Produktion von %s starten obwohl Rohstoffe fehlen",
			((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(ai_ProductionGoodsPlans)[order[i]].goods_id]) + 1
		);
		goto done;
	}
	bld->id = 0;
done:
	ai_RequestProductionGoods(craft);
	ai_PlanResourceRestock(bld, craft);
	if (ai_MeisterDebugState == bld->x16c) {
		i = 0;
		rec = &(ai_ProductionGoodsPlans)[0];
		while (*(volatile int*) &ai_TrackedGoodPlanCount < 4) {
			if (i >= ai_ProductionGoodsCount) {
				break;
			}
			((PRODUCTION_GOODS_RECORD*) ai_TrackedMeisterGoodsPlans)[*(volatile int*) &ai_TrackedGoodPlanCount] = *rec;
			for (k = 0; k < 4; k++) {
				if (rec->building_indices[k] >= 0) {
					memcpy(
						ai_TrackedGoodPlanEntries +
							(*(int*) (ai_TrackedGoodPlanCounts + *(volatile int*) &ai_TrackedGoodPlanCount * 4) +
							 *(volatile int*) &ai_TrackedGoodPlanCount * 4) *
								0x40,
						&ai_ResourceRequests[rec->building_indices[k]],
						0x40
					);
					(*(int*) (ai_TrackedGoodPlanCounts + *(volatile int*) &ai_TrackedGoodPlanCount * 4))++;
				}
			}
			*(volatile int*) &ai_TrackedGoodPlanCount = *(volatile int*) &ai_TrackedGoodPlanCount + 1;
			i = i + 1;
			rec = rec + 1;
		}
	}
	ai_CancelBlockedActions(bld, 4);
	put.count = 0;
	goods = (char*) gm_EntitySlotTable;
	do {
		if (*(unsigned char*) (goods + 6) <= 0) {
			goods += (int) sizeof(ENTITY_RECORD);
			continue;
		}
		if (*(unsigned short*) (goods - 2) == 0xffff) {
			goods += (int) sizeof(ENTITY_RECORD);
			continue;
		}
		if (*(unsigned char*) goods == 0xa) {
			goods += (int) sizeof(ENTITY_RECORD);
			continue;
		}
		if (*(int*) (goods + 0x16a) != bld->x16c) {
			goods += (int) sizeof(ENTITY_RECORD);
			continue;
		}
		if (*(unsigned char*) (goods + 0x163) == 0) {
			goods += (int) sizeof(ENTITY_RECORD);
			continue;
		}
		if (*(int*) (goods + 0x182) == 0) {
			goods += (int) sizeof(ENTITY_RECORD);
			continue;
		}
		if (*(int*) (*(int*) (goods + 0x182) + 0x2c) != *(int*) (*(int*) (goods + 0x16a) + 1)) {
			goods += (int) sizeof(ENTITY_RECORD);
			continue;
		}
		((void (*)(int, int, int, int)) he_AssignActionSlot)(bld->x16c, 0, *(unsigned short*) (goods - 2), 0);
		put.count = put.count + 1;
		goods += (int) sizeof(ENTITY_RECORD);
	} while (goods < (char*) ENTITY_SCAN_END);
	if (ai_MeisterDebugState == bld->x16c) {
		ai_MeisterHelperCount = put.count;
	}
	n = 0;
	if (ai_ProductionGoodsCount > 0) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			rec = &(ai_ProductionGoodsPlans)[i];
			if (rec->flags & 8) {
				n = n + 1;
			}
			if (rec->flags & 0x10) {
				n = n + 1;
			}
		}
	}
	put.flags = n;
	if (n >= put.count) {
		n = put.count;
		put.flags = n;
	}
	if (put.count == 0 || n == 0) {
		ai_MeisterCollectTrans(bld);
		ai_MeisterTrade(bld, craft);
		return;
	}
	put.bld = (int) bld;
	put.craft = craft;
	put.x10 = 0;
	put.x1c = 0;
	put.x20 = 0;
	for (i = 0; i < *(volatile int*) &ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans)[i].flags & 8) {
			put.kind = 4;
			put.rec = (int) &(ai_ProductionGoodsPlans)[i];
			ai_DispatchMeisterAction(&put);
			if (ai_MeisterDebugState == bld->x16c && ai_MeisterDebugProdCount < 4) {
				((PRODUCTION_GOODS_RECORD*) ai_MeisterDebugProdRecords)[ai_MeisterDebugProdCount] =
					*(PRODUCTION_GOODS_RECORD*) put.rec;
				ai_MeisterDebugProdCount++;
			}
		}
	}
	ai_MeisterCollectTrans(bld);
	ai_MeisterTrade(bld, craft);
}
unsigned char _dpad_100dc40[736];
