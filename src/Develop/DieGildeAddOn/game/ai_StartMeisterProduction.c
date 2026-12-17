/*
 * AI master variant of the production start: probes both crafting slots,
 * tries the current goods record, then walks the building table in random
 * order looking for a producer that can start.
 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <stdio.h>
#include <string.h>
/* clang-format on */
typedef struct {
	char pad0[0x16c];
	int x16c; /* +0x16c: shared building state */
	char pad170[0x1b4 - 0x170];
	int f1b4; /* +0x1b4: selection flags */
	int pad1b8;
	unsigned short id; /* +0x1bc: current goods record id */
} Bld;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/production_goods.h"
/* clang-format on */

typedef struct {
	char pad0[0x1c];
	unsigned char x1c;
	unsigned char x1d;
} Craft;

typedef struct {
	int kind;  /* +0x00: request kind */
	int bld;   /* +0x04: owning building */
	int rec;   /* +0x08: building record */
	int craft; /* +0x0c: crafting slot */
	int x10;   /* +0x10 */
	int flags; /* +0x14: flagged record count */
	int count; /* +0x18: scanned record count */
	int x1c;   /* +0x1c */
	int x20;   /* +0x20 */
} Req;         /* 0x24 */

extern char* lpObjektePROT; /* +0x41 stride goods records: type byte, name */

extern int ai_ResourceCount;        /* ware count */
extern int ai_ProductionGoodsCount; /* building count */
extern LightState ai_MeisterDebugState;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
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
/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
void ai_CancelBlockedActions(Bld*, int);
void ai_DispatchMeisterAction(Req*);
void ai_MeisterCollectTrans(Bld*);
void ai_MeisterTrade(Bld*, int);

typedef struct Master47de Master47de;

extern char gm_SlotTableKindView[];
#define PRODUCTION_WORKERS_FIRST ((int) gm_SlotTableKindView)
#define PRODUCTION_WORKERS_END ((int) (gm_SlotTableKindView + 0x65400))

/* Starts the production of the current goods if any producer in the building
 * table can run it in the current town. */
/* ADDRESS: GOLDTL 0x0047ebc0 */
/* ADDRESS: GOLDDETL 0x0046db70 */
void ai_StartMeisterProduction(Master47de* master)
{
	Req put;
	int order[0x20];
	char name[0x100];
	Bld* bld;
	int prod;
	int craft;
	int found;
	int i;
	int j;
	int n;
	int val;
	PRODUCTION_GOODS_RECORD* rec;
	char* wp;
	int* fp;

	bld = (Bld*) master;
	found = 0;
	prod = gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0xff);
	if (prod == found) {
		return;
	}
	craft = gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0x2a);
	if (craft == found) {
		return;
	}
	ai_CollectBuildingGoodsPlan(bld, prod, craft);
	ai_ManageMeisterWorkers(bld);
	gm_TryAutoUpgradeBuildingSlots(craft, bld, 0x4b);
	ai_RequestAusbauUpgrade(craft, bld, 0x19);
	ai_BuyStallGoods(bld);
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id != (int) bld->id) {
				continue;
			}
			if (ai_ProductionGoodsPlans[i].capacity <
				(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*)
														  lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id])) +
										  0x36)) {
				break;
			}
			rec = &ai_ProductionGoodsPlans[i];
			if (!ai_CanProduceGood(bld, rec, 1)) {
				break;
			}
			val = ai_ProductionGoodsPlans[i].flags | 8;
			ai_ProductionGoodsPlans[i].flags = val;
			ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
			bld->id = ai_ProductionGoodsPlans[i].goods_id;
			found = 1;
			break;
		}
		bld->f1b4 = bld->f1b4 & 0xfffffeff;
		if (found) {
			goto done;
		}
	}
	else if (!(bld->f1b4 & 0x100)) {
		bld->id = (unsigned short) found;
		bld->f1b4 = bld->f1b4 | 0x100;
	}
	else if (bld->id != (unsigned short) found) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id != (int) bld->id) {
				continue;
			}
			if (ai_ProductionGoodsPlans[i].capacity <
				(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*)
														  lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id])) +
										  0x36)) {
				break;
			}
			rec = &ai_ProductionGoodsPlans[i];
			if (!ai_CanProduceGood(bld, rec, 1)) {
				break;
			}
			ai_ProductionGoodsPlans[i].flags = ai_ProductionGoodsPlans[i].flags | 8;
			ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
			bld->id = ai_ProductionGoodsPlans[i].goods_id;
			goto done;
		}
	}
	if (*(unsigned char*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (bld->x16c + 0x27)]
							   .entity_state -
						   2) == 6) {
		n = hp_PickWeightedProdItem(bld->x16c);
		if (n != 0) {
			for (rec = ai_ProductionGoodsPlans, i = 0; (int) rec < (int) (char*) ai_TradeCartList;
				 rec = (PRODUCTION_GOODS_RECORD*) ((char*) rec + 0x58), i++) {
				if (rec->goods_id != n) {
					continue;
				}
				rec = (PRODUCTION_GOODS_RECORD*) ((char*) ai_ProductionGoodsPlans + i * 0x58);
				val = (int) ((Craft*) craft)->x1c;
				if (val < ai_ProductionGoodsPlans[i].min_1) {
					break;
				}
				val = (int) ((Craft*) craft)->x1d;
				if (val < ai_ProductionGoodsPlans[i].min_2) {
					break;
				}
				if (ai_ProductionGoodsPlans[i].capacity <
					(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 0x36)) {
					break;
				}
				val = gm_FindCityItemHolder(rec->goods_id);
				if (val == 0) {
					break;
				}
				if (gm_eval_SlotVoll(val, rec->goods_id, 1000000) <
					(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 0x36) +
						ai_ProductionGoodsPlans[i].stock) {
					break;
				}
				if (ai_CanProduceGood(bld, rec, 1)) {
					ai_ProductionGoodsPlans[i].flags = ai_ProductionGoodsPlans[i].flags | 8;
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
				break;
			}
		}
	}
	for (i = 0; i < 0x20; i++) {
		order[i] = i;
	}
	for (i = 0; i < 0x20; i++) {
		n = gm_RandomMod(0x20) & 0xffff;
		val = order[i];
		order[i] = order[n];
		order[n] = val;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		rec = (PRODUCTION_GOODS_RECORD*) ((char*) ai_ProductionGoodsPlans + order[i] * 0x58);
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x20) || (ai_ProductionGoodsPlans[order[i]].flags & 0x200)) {
			continue;
		}
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id].kind == 0x17 ||
			 ((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id].kind == 0x25) &&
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
			(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 0x36)) {
			continue;
		}
		n = gm_FindCityItemHolder(rec->goods_id);
		if (n == 0) {
			continue;
		}
		val = gm_eval_SlotVoll(n, rec->goods_id, 1000000);
		if (val < (int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 0x36) +
					  ai_ProductionGoodsPlans[order[i]].stock) {
			continue;
		}
		if (!ai_CanProduceGood(bld, rec, 1)) {
			continue;
		}
		rec = &ai_ProductionGoodsPlans[order[i]];
		val = ai_ProductionGoodsPlans[order[i]].flags | 8;
		ai_ProductionGoodsPlans[order[i]].flags = val;
		ai_PlanGoodIngredients(bld, rec);
		bld->id = rec->goods_id;
		sprintf(name, "Produktion von %s starten", (((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 1);
		goto done;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		rec = (PRODUCTION_GOODS_RECORD*) ((char*) ai_ProductionGoodsPlans + order[i] * 0x58);
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x20) || (ai_ProductionGoodsPlans[order[i]].flags & 0x200)) {
			continue;
		}
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id].kind == 0x17 ||
			 ((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id].kind == 0x25) &&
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
			(int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 0x36)) {
			continue;
		}
		n = gm_FindCityItemHolder(rec->goods_id);
		if (n == 0) {
			continue;
		}
		val = gm_eval_SlotVoll(n, rec->goods_id, 1000000);
		if (val < (int) *(unsigned short*) ((((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 0x36) +
					  ai_ProductionGoodsPlans[order[i]].stock) {
			continue;
		}
		if (!ai_CanProduceGood(bld, rec, 0)) {
			continue;
		}
		rec = &ai_ProductionGoodsPlans[order[i]];
		ai_PlanGoodIngredients(bld, rec);
		bld->id = rec->goods_id;
		sprintf(
			name,
			"Produktion von %s starten obwohl Rohstoffe fehlen",
			(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[rec->goods_id])) + 1
		);
		goto done;
	}
	bld->id = 0;
done:
	ai_RequestProductionGoods(craft);
	ai_PlanResourceRestock(bld, craft);
	if (0 < ai_ProductionGoodsCount) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].flags & 8) {
				for (j = 0; j < 4; j++) {
					if (ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]].stock <
						(int) *(unsigned short*) ((((char*) &(
													  (OBJECT_PROTOTYPE*) lpObjektePROT
												  )[ai_ProductionGoodsPlans[i].goods_id])) +
												  0x26 + j * 2)) {
						ai_ProductionGoodsPlans[i].flags = ai_ProductionGoodsPlans[i].flags & 0xfffffff7;
					}
				}
			}
		}
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			val = ai_ProductionGoodsPlans[i].flags;
			if ((val & 0x20) || (val & 0x200)) {
				ai_ProductionGoodsPlans[i].flags = val & 0xfffffff7;
			}
		}
	}
	if (ai_ResourceCount > 0) {
		wp = (char*) ai_ResourceRequests + 4;
		for (i = ai_ResourceCount; i != 0; i--, wp += 0x40) {
			val = *(int*) (wp + 0x38);
			if (((val & 0x20) || (val & 0x200)) && (val & 0x10) && *(int*) wp >= 0) {
				ai_ProductionGoodsPlans[*(int*) wp].flags |= 0x10;
			}
		}
	}
	if (ai_MeisterDebugState.owner == bld->x16c && ai_TrackedGoodPlanCount < 4) {
		wp = (char*) ai_ProductionGoodsPlans + 4;
		for (i = 0; i < ai_ProductionGoodsCount; i++, wp += 0x58) {
			rec = (PRODUCTION_GOODS_RECORD*) (wp - 4);
			memcpy(ai_TrackedMeisterGoodsPlans + ai_TrackedGoodPlanCount * 0x58, rec, 0x58);
			for (j = 0; j < 4; j++) {
				if (*(int*) (wp + j * 4) >= 0) {
					n = *(int*) (ai_TrackedGoodPlanCounts + ai_TrackedGoodPlanCount * 4);
					memcpy(
						ai_TrackedGoodPlanEntries + (n + ai_TrackedGoodPlanCount * 4) * 0x40,
						&ai_ResourceRequests[*(int*) (wp + j * 4)],
						0x40
					);
					++*(int*) (ai_TrackedGoodPlanCounts + ai_TrackedGoodPlanCount * 4);
				}
			}
			++*(volatile int*) &ai_TrackedGoodPlanCount;
			if (*(volatile int*) &ai_TrackedGoodPlanCount >= 4) {
				break;
			}
		}
	}
	ai_CancelBlockedActions(bld, 4);
	put.count = 0;
	for (wp = (char*) PRODUCTION_WORKERS_FIRST; (int) wp < (int) (char*) PRODUCTION_WORKERS_END; wp += 0x21c) {
		if (*(unsigned char*) (wp + 6) <= 0) {
			continue;
		}
		if (*(short*) (wp - 2) == -1) {
			continue;
		}
		if (*(unsigned char*) wp == 0xa) {
			continue;
		}
		if (*(int*) (wp + 0x16a) != bld->x16c) {
			continue;
		}
		if (*(unsigned char*) (wp + 0x163) == 0) {
			continue;
		}
		if (*(int*) (wp + 0x182) == 0) {
			continue;
		}
		if (*(int*) (*(int*) (wp + 0x182) + 0x2c) != *(int*) (*(int*) (wp + 0x16a) + 1)) {
			continue;
		}
		if (*(int*) (wp + 0x17a) != 0) {
			if (*(unsigned char*) (*(int*) (wp + 0x17a)) == 0x14) {
				continue;
			}
			if (*(unsigned char*) (*(int*) (wp + 0x17a)) == 0x15) {
				continue;
			}
		}
		((void (*)(int, int, int, int)) he_AssignActionSlot)(bld->x16c, 0, *(unsigned short*) (wp - 2), 0);
		put.count = put.count + 1;
	}
	if (ai_MeisterDebugState.owner == bld->x16c) {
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
	if (ai_ProductionGoodsCount > 0) {
		put.bld = (int) bld;
		put.craft = craft;
		put.x10 = 0;
		put.x20 = 0;
		put.x1c = 0;
		i = 0;
		fp = (int*) ((char*) ai_ProductionGoodsPlans + 0x54);
		for (; i < ai_ProductionGoodsCount; i++, fp = (int*) ((char*) fp + 0x58)) {
			val = *fp;
			rec = (PRODUCTION_GOODS_RECORD*) ((char*) fp - 0x54);
			if (val & 0x10) {
				if (val & 0x20) {
					put.kind = 0x14;
					put.rec = (int) rec;
					ai_DispatchMeisterAction(&put);
				}
				else if (val & 0x200) {
					put.kind = 0x15;
					put.rec = (int) rec;
					ai_DispatchMeisterAction(&put);
				}
				else {
					continue;
				}
			}
			else if (val & 8) {
				put.kind = 4;
				put.rec = (int) rec;
				ai_DispatchMeisterAction(&put);
			}
			else {
				continue;
			}
			if (ai_MeisterDebugState.owner == bld->x16c && ai_MeisterDebugProdCount < 4) {
				memcpy(ai_MeisterDebugProdRecords + ai_MeisterDebugProdCount * 0x58, (void*) put.rec, 0x58);
				++ai_MeisterDebugProdCount;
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
