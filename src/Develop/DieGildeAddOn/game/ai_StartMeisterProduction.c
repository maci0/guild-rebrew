/*
 * AI master variant of the production start: probes both crafting slots,
 * tries the current goods record, then walks the building table in random
 * order looking for a producer that can start.
 */
#include <string.h>
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
typedef struct {
	char pad0[0x16c];
	int x16c;          /* +0x16c: shared building state */
	char pad170[0x1b4 - 0x170];
	int f1b4;          /* +0x1b4: selection flags */
	int pad1b8;
	unsigned short id; /* +0x1bc: current goods record id */
} Bld;
#include "Develop/DieGildeAddOn/game/entity_record.h"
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

extern int ai_ResourceCount;        /* ware count */
extern int ai_ProductionGoodsCount;        /* building count */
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
unsigned short gm_RandomMod(unsigned short);
void ai_RequestProductionGoods(int);
void ai_PlanResourceRestock(Bld*, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void ai_CancelBlockedActions(Bld*, int);
void ai_DispatchMeisterAction(Req*);
void ai_MeisterCollectTrans(Bld*);
void ai_MeisterTrade(Bld*, int);

typedef struct Master47de Master47de;

#if defined(REBREW_GOLD)
#define PRODUCTION_WORKERS_FIRST 0x770b82
#define PRODUCTION_WORKERS_END 0x7d5f82
#elif defined(REBREW_GOLDDE)
#define PRODUCTION_WORKERS_FIRST 0x79cd42
#define PRODUCTION_WORKERS_END 0x802142
#else
#define PRODUCTION_WORKERS_FIRST 0x7f4ca2
#define PRODUCTION_WORKERS_END 0x85a0a2
#endif

/* Starts the production of the current goods if any producer in the building
 * table can run it in the current town. */
/* ADDRESS: GOLDTL 0x0047ebc0 */
/* ADDRESS: GOLDDE 0x0046db70 */
void ai_StartMeisterProduction(Master47de* master)
{
	int hit;
	Bld* bld;
	volatile int craft;
	char name[0x100];
	int order[0x20];
	Req put;
	char* w;
	int i;
	int j;
	PRODUCTION_GOODS_RECORD* rec;
	int tmp;
	int can;

	bld = (Bld*) master;
	hit = 0;
	j = gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0xff);
	if (j == 0) {
		return;
	}
	craft = gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0x2a);
	if (craft == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan(bld, j, craft);
	ai_ManageMeisterWorkers(bld);
	gm_TryAutoUpgradeBuildingSlots(craft, bld, 0x4b);
	ai_RequestAusbauUpgrade(craft, bld, 0x19);
	ai_BuyStallGoods(bld);
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == (int) bld->id) {
				if (ai_ProductionGoodsPlans[i].capacity >=
						(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT
												  )[ai_ProductionGoodsPlans[i].goods_id])) +
												  0x36) &&
					ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1)) {
					tmp = ai_ProductionGoodsPlans[i].flags;
					ai_ProductionGoodsPlans[i].flags = tmp | 8;
					ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
					bld->id = ai_ProductionGoodsPlans[i].goods_id;
					hit = 1;
				}
				break;
			}
		}
		bld->f1b4 = bld->f1b4 & 0xfffffeff;
		if (hit) {
			goto done;
		}
	}
	else if (!(bld->f1b4 & 0x100)) {
		bld->id = hit;
		bld->f1b4 = bld->f1b4 | 0x100;
	}
	else if ((unsigned short) bld->id != (unsigned short) hit) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == (int) bld->id) {
				if (ai_ProductionGoodsPlans[i].capacity >=
						(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT
												  )[ai_ProductionGoodsPlans[i].goods_id])) +
												  0x36) &&
					ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1)) {
					tmp = ai_ProductionGoodsPlans[i].flags;
					ai_ProductionGoodsPlans[i].flags = tmp | 8;
					ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
					bld->id = ai_ProductionGoodsPlans[i].goods_id;
					goto done;
				}
				break;
			}
		}
	}
	if (*(unsigned char*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (bld->x16c + 0x27)]
							   .entity_state) == 6) {
		hit = hp_PickWeightedProdItem(bld->x16c);
		if (hit != 0) {
			for (i = 0, rec = ai_ProductionGoodsPlans; (int) rec < (int) ai_TradeCartList;
				 rec = (PRODUCTION_GOODS_RECORD*) ((char*) rec + 0x58), i++) {
				if (rec->goods_id != hit) {
					continue;
				}
				tmp = (int) ((Craft*) craft)->x1c;
				if (tmp < ai_ProductionGoodsPlans[i].min_1) {
					break;
				}
				tmp = (int) ((Craft*) craft)->x1d;
				if (tmp < ai_ProductionGoodsPlans[i].min_2) {
					break;
				}
				if (rec->capacity <
					(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 0x36)) {
					break;
				}
				j = gm_FindCityItemHolder(rec->goods_id);
				if (j == 0) {
					break;
				}
				if (gm_eval_SlotVoll(j, rec->goods_id, 1000000) >=
					(*(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 0x36) +
					 ai_ProductionGoodsPlans[i].stock)) {
					can = ai_CanProduceGood(bld, rec, 1);
					if (can) {
						tmp = rec->flags;
						rec->flags = tmp | 8;
						ai_PlanGoodIngredients(bld, rec);
						bld->id = rec->goods_id;
						sprintf(
							name,
							"Produktion von %s starten, da Humanplayer es so will.",
							(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 1
						);
						goto done;
					}
					if (ai_CanProduceGood(bld, rec, 0)) {
						ai_PlanGoodIngredients(bld, rec);
						bld->id = rec->goods_id;
						sprintf(
							name,
							"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
							(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 1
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
		j = gm_RandomMod(0x20) & 0xffff;
		hit = order[i];
		order[i] = order[j];
		order[j] = hit;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x20) || (ai_ProductionGoodsPlans[order[i]].flags & 0x200)) {
			continue;
		}
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].kind == 0x17 ||
			 ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].kind == 0x25) &&
			ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			continue;
		}
		if ((int) ((Craft*) craft)->x1c < ai_ProductionGoodsPlans[order[i]].min_1) {
			continue;
		}
		if ((int) ((Craft*) craft)->x1d < ai_ProductionGoodsPlans[order[i]].min_2) {
			continue;
		}
		if (ai_ProductionGoodsPlans[order[i]].capacity <
			(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT
									  )[ai_ProductionGoodsPlans[order[i]].goods_id])) +
									  0x36)) {
			continue;
		}
		hit = gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id);
		if (hit == 0) {
			continue;
		}
		if (gm_eval_SlotVoll(hit, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) <
			(*(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT
								 )[ai_ProductionGoodsPlans[order[i]].goods_id])) +
								 0x36) +
			 ai_ProductionGoodsPlans[order[i]].stock)) {
			continue;
		}
		if (ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[order[i]], 1)) {
			ai_ProductionGoodsPlans[order[i]].flags = ai_ProductionGoodsPlans[order[i]].flags | 8;
			ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[order[i]]);
			bld->id = ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(
				name,
				"Produktion von %s starten",
				(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id])) + 1
			);
			goto done;
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x20) || (ai_ProductionGoodsPlans[order[i]].flags & 0x200)) {
			continue;
		}
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].kind == 0x17 ||
			 ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].kind == 0x25) &&
			ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			continue;
		}
		if ((int) ((Craft*) craft)->x1c < ai_ProductionGoodsPlans[order[i]].min_1) {
			continue;
		}
		if ((int) ((Craft*) craft)->x1d < ai_ProductionGoodsPlans[order[i]].min_2) {
			continue;
		}
		if (ai_ProductionGoodsPlans[order[i]].capacity <
			(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT
									  )[ai_ProductionGoodsPlans[order[i]].goods_id])) +
									  0x36)) {
			continue;
		}
		hit = gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id);
		if (hit == 0) {
			continue;
		}
		if (gm_eval_SlotVoll(hit, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) <
			(*(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT
								 )[ai_ProductionGoodsPlans[order[i]].goods_id])) +
								 0x36) +
			 ai_ProductionGoodsPlans[order[i]].stock)) {
			continue;
		}
		if (!ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[order[i]], 0)) {
			continue;
		}
		ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[order[i]]);
		bld->id = ai_ProductionGoodsPlans[order[i]].goods_id;
		sprintf(
			name,
			"Produktion von %s starten obwohl Rohstoffe fehlen",
			(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id])) + 1
		);
		goto done;
	}
	bld->id = 0;
done:
	ai_RequestProductionGoods(craft);
	ai_PlanResourceRestock(bld, craft);
	if (ai_ProductionGoodsCount > 0) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			rec = (PRODUCTION_GOODS_RECORD*) ((char*) ai_ProductionGoodsPlans + i * 0x58);
			if (rec->flags & 8) {
				for (j = 0; j < 4; j++) {
					if (ai_ResourceRequests[rec->building_indices[j]].stock <
						(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) +
												  0x26 + j * 2)) {
						rec->flags = rec->flags & 0xfffffff7;
					}
				}
			}
		}
	}
	if (ai_ProductionGoodsCount > 0) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			rec = (PRODUCTION_GOODS_RECORD*) ((char*) ai_ProductionGoodsPlans + i * 0x58);
			j = rec->flags;
			if ((j & 0x20) || (j & 0x200)) {
				rec->flags = j & 0xfffffff7;
			}
		}
	}
	if (ai_ResourceCount > 0) {
		for (i = 0; i < ai_ResourceCount; i++) {
			j = ai_ResourceRequests[i].flags;
			if (((j & 0x20) || (j & 0x200)) && (j & 0x10) && ai_ResourceRequests[i].parent_index >= 0) {
				rec = (PRODUCTION_GOODS_RECORD*) ((char*) ai_ProductionGoodsPlans +
												  ai_ResourceRequests[i].parent_index * 0x58);
				rec->flags |= 0x10;
			}
		}
	}
	if (ai_MeisterDebugState == bld->x16c && ai_TrackedGoodPlanCount < 4) {
		for (i = 0; i < ai_ProductionGoodsCount && ai_TrackedGoodPlanCount < 4; i++) {
			rec = (PRODUCTION_GOODS_RECORD*) ((char*) ai_ProductionGoodsPlans + i * 0x58);
			memcpy(ai_TrackedMeisterGoodsPlans + ai_TrackedGoodPlanCount * 0x58, rec, 0x58);
			for (j = 0; j < 4; j++) {
				if (rec->building_indices[j] >= 0) {

					memcpy(
						ai_TrackedGoodPlanEntries + (*(int*) (ai_TrackedGoodPlanCounts + ai_TrackedGoodPlanCount * 4) +
													 ai_TrackedGoodPlanCount * 4) *
														0x40,
						&ai_ResourceRequests[rec->building_indices[j]],
						0x40
					);
					(*(int*) (ai_TrackedGoodPlanCounts + ai_TrackedGoodPlanCount * 4))++;
				}
			}
			ai_TrackedGoodPlanCount = ai_TrackedGoodPlanCount + 1;
		}
	}
	ai_CancelBlockedActions(bld, 4);
	put.count = 0;
	for (w = (char*) PRODUCTION_WORKERS_FIRST; (int) w < PRODUCTION_WORKERS_END; w += 0x21c) {
		if (*(unsigned char*) (w + 6) <= 0) {
			continue;
		}
		if (*(short*) (w - 2) == -1) {
			continue;
		}
		if (*(unsigned char*) w == 0xa) {
			continue;
		}
		if (*(int*) (w + 0x16a) != bld->x16c) {
			continue;
		}
		if (*(unsigned char*) (w + 0x163) == 0) {
			continue;
		}
		if (*(int*) (w + 0x182) == 0) {
			continue;
		}
		if (*(int*) (*(int*) (w + 0x182) + 0x2c) != *(int*) (*(int*) (w + 0x16a) + 1)) {
			continue;
		}
		if (*(int*) (w + 0x17a) != 0) {
			if (*(unsigned char*) (*(int*) (w + 0x17a)) == 0x14) {
				continue;
			}
			if (*(unsigned char*) (*(int*) (w + 0x17a)) == 0x15) {
				continue;
			}
		}
		((void (*)(int, int, int, int)) he_AssignActionSlot)(bld->x16c, 0, *(unsigned short*) (w - 2), 0);
		put.count = put.count + 1;
	}
	if (ai_MeisterDebugState == bld->x16c) {
		ai_MeisterHelperCount = put.count;
	}
	put.flags = 0;
	if (ai_ProductionGoodsCount > 0) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			rec = (PRODUCTION_GOODS_RECORD*) ((char*) ai_ProductionGoodsPlans + i * 0x58);
			if (rec->flags & 8) {
				put.flags = put.flags + 1;
			}
			if (rec->flags & 0x10) {
				put.flags = put.flags + 1;
			}
		}
	}
	if (put.flags >= put.count) {
		put.flags = put.count;
	}
	if (put.count == 0 || put.flags == 0) {
		ai_MeisterCollectTrans(bld);
		ai_MeisterTrade(bld, craft);
		return;
	}
	put.bld = (int) bld;
	put.craft = craft;
	put.x10 = 0;
	put.x20 = 0;
	put.x1c = 0;
	if (ai_ProductionGoodsCount > 0) {
		i = 0;
		for (; i < ai_ProductionGoodsCount; i++) {
			j = *(int*) ((char*) ai_ProductionGoodsPlans + i * 0x58 + 0x54);
			if (j & 0x10) {
				if (j & 0x20) {
					put.kind = 0x14;
					put.rec = (int) ((char*) ai_ProductionGoodsPlans + i * 0x58);
					ai_DispatchMeisterAction(&put);
				}
				else if (j & 0x200) {
					put.kind = 0x15;
					put.rec = (int) ((char*) ai_ProductionGoodsPlans + i * 0x58);
					ai_DispatchMeisterAction(&put);
				}
				else {
					continue;
				}
			}
			else if (j & 8) {
				put.kind = 4;
				put.rec = (int) ((char*) ai_ProductionGoodsPlans + i * 0x58);
				ai_DispatchMeisterAction(&put);
			}
			else {
				continue;
			}
			if (ai_MeisterDebugState == bld->x16c && ai_MeisterDebugProdCount < 4) {
				memcpy(ai_MeisterDebugProdRecords + ai_MeisterDebugProdCount * 0x58, (void*) put.rec, 0x58);
				ai_MeisterDebugProdCount++;
			}
		}
	}
	ai_MeisterCollectTrans(bld);
	ai_MeisterTrade(bld, craft);
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_930600[452112];
#endif
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_90e0a0[592752];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_99e0a4[2924];
#endif
