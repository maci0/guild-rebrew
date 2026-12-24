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
	union {
		int s32;
		unsigned char u8[4];
	} f_1c; /* +0x1c: the two requirement levels */
} Craft;

typedef struct {
	int kind;                     /* +0x00: request kind */
	Bld* bld;                     /* +0x04: owning building */
	PRODUCTION_GOODS_RECORD* rec; /* +0x08: goods plan record */
	Craft* craft;                 /* +0x0c: crafting slot */
	int x10;                      /* +0x10 */
	int flags;                    /* +0x14: flagged record count */
	int count;                    /* +0x18: scanned record count */
	int x1c;                      /* +0x1c */
	int x20;                      /* +0x20 */
} Req;                            /* 0x24 */

/* The 0xb00-byte debug block behind ai_MeisterDebugState. */
typedef struct {
	int owner;                             /* 0x000 */
	char pad4[0x10];                       /* 0x004 */
	int helper_count;                      /* 0x014 */
	int tracked_count;                     /* 0x018 */
	int dispatched_count;                  /* 0x01c */
	int entry_counts[8];                   /* 0x020 */
	PRODUCTION_GOODS_RECORD tracked[4];    /* 0x040 */
	PRODUCTION_GOODS_RECORD dispatched[4]; /* 0x1a0 */
	GOODS_PLAN_ENTRY entries[32];          /* 0x300 */
} MEISTER_DEBUG_BLOCK;

extern LightState ai_MeisterDebugState;
#define MEISTER_DEBUG (*(MEISTER_DEBUG_BLOCK*) &ai_MeisterDebugState)
#define PROT(id) (((OBJECT_PROTOTYPE*) lpObjektePROT)[id])
#define SLOTS ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)
/* clang-format off */
extern char* lpObjektePROT; /* +0x41 stride goods records: type byte, name */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif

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

/* Starts the production of the current goods if any producer in the building
 * table can run it in the current town. */
/* ADDRESS: GOLD 0x0047f6f0 */
/* ADDRESS: GOLDTL 0x0047ebc0 */
/* ADDRESS: GOLDDETL 0x0046db70 */
/* ADDRESS: GOLDDE 0x0047f700 */
void ai_StartMeisterProduction(Master47de* master)
{
	Bld* bld;
	int prod;
	Craft* craft;
	int i;
	int j;
	int r;
	int t;
	int found;
	int gate;
	int res;
	Req put;
	int order[0x20];
	char name[0x100];

	bld = (Bld*) master;
	found = 0;
	prod = gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0xff);
	if (prod == 0) {
		return;
	}
	craft = (Craft*) gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0x2a);
	if (craft == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan(bld, prod, (int) craft);
	ai_ManageMeisterWorkers(bld);
	gm_TryAutoUpgradeBuildingSlots((int) craft, bld, 0x4b);
	ai_RequestAusbauUpgrade((int) craft, bld, 0x19);
	ai_BuyStallGoods(bld);
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == bld->id) {
				if (ai_ProductionGoodsPlans[i].capacity >= PROT(ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
					bld->id = (unsigned short) ai_ProductionGoodsPlans[i].goods_id;
					found = 1;
				}
				break;
			}
		}
		bld->f1b4 &= ~0x100;
	}
	else if ((bld->f1b4 & 0x100) == 0) {
		bld->id = 0;
		bld->f1b4 |= 0x100;
	}
	else if (bld->id != 0) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == bld->id) {
				if (ai_ProductionGoodsPlans[i].capacity >= PROT(ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
					bld->id = (unsigned short) ai_ProductionGoodsPlans[i].goods_id;
					found = 1;
				}
				break;
			}
		}
	}
	if (found) {
		goto done;
	}
	if (gm_EntitySlotTable[*(unsigned short*) (bld->x16c + 0x27) * 0x21c + 2] == 6) {
		gate = hp_PickWeightedProdItem(bld->x16c);
		if (gate != 0) {
			for (i = 0; i < 0x20; i++) {
				if (ai_ProductionGoodsPlans[i].goods_id == gate) {
					if (craft->f_1c.u8[0] >= ai_ProductionGoodsPlans[i].min_1 &&
						craft->f_1c.u8[1] >= ai_ProductionGoodsPlans[i].min_2 &&
						ai_ProductionGoodsPlans[i].capacity >= PROT(ai_ProductionGoodsPlans[i].goods_id).value_036 &&
						(res = gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id)) != 0 &&
						gm_eval_SlotVoll(res, ai_ProductionGoodsPlans[i].goods_id, 1000000) >=
							PROT(ai_ProductionGoodsPlans[i].goods_id).value_036 + ai_ProductionGoodsPlans[i].stock) {
						if (ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1) == 0) {
							if (ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 0) != 0) {
								ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
								bld->id = (unsigned short) ai_ProductionGoodsPlans[i].goods_id;
								sprintf(
									name,
									"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
									(char*) &PROT(ai_ProductionGoodsPlans[i].goods_id) + 1
								);
								found = 1;
							}
						}
						else {
							ai_ProductionGoodsPlans[i].flags |= 8;
							ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
							bld->id = (unsigned short) ai_ProductionGoodsPlans[i].goods_id;
							sprintf(
								name,
								"Produktion von %s starten, da Humanplayer es so will.",
								(char*) &PROT(ai_ProductionGoodsPlans[i].goods_id) + 1
							);
							found = 1;
						}
					}
					break;
				}
			}
		}
	}
	if (found) {
		goto done;
	}
	for (i = 0; i < 0x20; i++) {
		order[i] = i;
	}
	for (i = 0; i < 0x20; i++) {
		r = (unsigned short) gm_RandomMod(0x20);
		t = order[i];
		order[i] = order[r];
		order[r] = t;
	}
	for (i = 0; i < ai_ProductionGoodsCount;) {                      /* ready goods */
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x20) != 0 || /* 1f */
			(ai_ProductionGoodsPlans[order[i]].flags & 0x200) != 0) {
			i++;
			continue;
		}
		if ((PROT(ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x17 ||
			 PROT(ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x25) &&
			ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			i++;
			continue;
		}
		{
			{
				if (/* 1c */ craft->f_1c.u8[0] >= ai_ProductionGoodsPlans[order[i]].min_1 &&
					craft->f_1c.u8[1] >= ai_ProductionGoodsPlans[order[i]].min_2 &&
					ai_ProductionGoodsPlans[order[i]].capacity >=
						PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 &&
					(res = gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id)) != 0 &&
					gm_eval_SlotVoll(res, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) >=
						PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 +
							ai_ProductionGoodsPlans[order[i]].stock &&
					ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[order[i]], 1) != 0) {
					ai_ProductionGoodsPlans[order[i]].flags |= 8;
					ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[order[i]]);
					bld->id = (unsigned short) ai_ProductionGoodsPlans[order[i]].goods_id;
					sprintf(
						name,
						"Produktion von %s starten",
						(char*) &PROT(ai_ProductionGoodsPlans[order[i]].goods_id) + 1
					);
					goto done; /* ready */
				}
			}
		}
		i++;
	}
	for (i = 0; i < ai_ProductionGoodsCount;) { /* goods lacking resources */
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x20) != 0) {
			i++;
			continue;
		}
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x200) != 0) {
			i++; /* 2a */
			continue;
		}
		if ((PROT(ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x17 ||
			 PROT(ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x25) &&
			ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			i++; /* 2b */
			continue;
		}
		{
			{
				if (/* 2c */ craft->f_1c.u8[0] >= ai_ProductionGoodsPlans[order[i]].min_1 &&
					craft->f_1c.u8[1] >= ai_ProductionGoodsPlans[order[i]].min_2 &&
					ai_ProductionGoodsPlans[order[i]].capacity >=
						PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 &&
					(res = gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id)) != 0 &&
					gm_eval_SlotVoll(res, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) >=
						PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 +
							ai_ProductionGoodsPlans[order[i]].stock &&
					ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[order[i]], 0) != 0) {
					ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[order[i]]);
					bld->id = (unsigned short) ai_ProductionGoodsPlans[order[i]].goods_id;
					sprintf(
						name,
						"Produktion von %s starten obwohl Rohstoffe fehlen",
						(char*) &PROT(ai_ProductionGoodsPlans[order[i]].goods_id) + 1
					);
					goto done; /* lacking */
				}
			}
		}
	next2:
		i++;
	}
	bld->id = 0;
done:
	ai_RequestProductionGoods((int) craft);
	ai_PlanResourceRestock(bld, (int) craft);
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			for (j = 0; j < 4; j++) {
				if (ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]].stock <
					PROT(ai_ProductionGoodsPlans[i].goods_id).ingredient_amounts[j]) {
					ai_ProductionGoodsPlans[i].flags &= ~8;
				}
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if ((ai_ProductionGoodsPlans[i].flags & 0x20) != 0) {
			ai_ProductionGoodsPlans[i].flags &= ~8;
		}
		else if ((ai_ProductionGoodsPlans[i].flags & 0x200) != 0) {
			ai_ProductionGoodsPlans[i].flags &= ~8;
		}
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if (((ai_ResourceRequests[i].flags & 0x20) != 0 || (ai_ResourceRequests[i].flags & 0x200) != 0) &&
			(ai_ResourceRequests[i].flags & 0x10) != 0 && ai_ResourceRequests[i].parent_index >= 0) {
			ai_ProductionGoodsPlans[ai_ResourceRequests[i].parent_index].flags |= 0x10;
		}
	}
	if (MEISTER_DEBUG.owner == bld->x16c) {
		for (i = 0; MEISTER_DEBUG.tracked_count < 4 && i < ai_ProductionGoodsCount; i++) {
			MEISTER_DEBUG.tracked[MEISTER_DEBUG.tracked_count] = ai_ProductionGoodsPlans[i];
			for (j = 0; j < 4; j++) {
				if (ai_ProductionGoodsPlans[i].building_indices[j] >= 0) {
					MEISTER_DEBUG.entries
						[MEISTER_DEBUG.tracked_count * 4 + MEISTER_DEBUG.entry_counts[MEISTER_DEBUG.tracked_count]] =
						ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]];
					MEISTER_DEBUG.entry_counts[MEISTER_DEBUG.tracked_count]++;
				}
			}
			MEISTER_DEBUG.tracked_count++;
		}
	}
	ai_CancelBlockedActions(bld, 4);
	put.count = 0;
	for (i = 0; i < 0x300; i++) {
		if (SLOTS[i].health > 0 && SLOTS[i].entity_index != 0xffff && SLOTS[i].entity_type != 0xa &&
			(int) SLOTS[i].ptr_16c == bld->x16c && SLOTS[i].active != 0 && SLOTS[i].ptr_184 != 0 &&
			*(int*) ((char*) SLOTS[i].ptr_184 + 0x2c) == *(int*) ((char*) SLOTS[i].ptr_16c + 1) &&
			(SLOTS[i].assigned_action == 0 || (*(unsigned char*) SLOTS[i].assigned_action != 0x14 &&
											   *(unsigned char*) SLOTS[i].assigned_action != 0x15))) {
			he_AssignActionSlot((struct BUILDING_RECORD*) bld->x16c, 0, SLOTS[i].entity_index, 0);
			put.count++;
		}
	}
	if (MEISTER_DEBUG.owner == bld->x16c) {
		MEISTER_DEBUG.helper_count = put.count;
	}
	put.flags = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			put.flags++;
		}
		if ((ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			put.flags++;
		}
	}
	if (put.flags >= put.count) {
		put.flags = put.count;
	}
	if (put.count == 0 || put.flags == 0) {
		ai_MeisterCollectTrans(bld);
		ai_MeisterTrade(bld, (int) craft);
		return;
	}
	put.bld = bld;
	put.craft = craft;
	put.x10 = 0;
	put.x20 = 0;
	put.x1c = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			if ((ai_ProductionGoodsPlans[i].flags & 0x20) != 0) {
				put.kind = 0x14;
				put.rec = &ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction(&put);
				if (MEISTER_DEBUG.owner == bld->x16c && MEISTER_DEBUG.dispatched_count < 4) {
					MEISTER_DEBUG.dispatched[MEISTER_DEBUG.dispatched_count] = *put.rec;
					MEISTER_DEBUG.dispatched_count++;
				}
			}
			else if ((ai_ProductionGoodsPlans[i].flags & 0x200) != 0) {
				put.kind = 0x15;
				put.rec = &ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction(&put);
				if (MEISTER_DEBUG.owner == bld->x16c && MEISTER_DEBUG.dispatched_count < 4) {
					MEISTER_DEBUG.dispatched[MEISTER_DEBUG.dispatched_count] = *put.rec;
					MEISTER_DEBUG.dispatched_count++;
				}
			}
		}
		else if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			put.kind = 4;
			put.rec = &ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction(&put);
			if (MEISTER_DEBUG.owner == bld->x16c && MEISTER_DEBUG.dispatched_count < 4) {
				MEISTER_DEBUG.dispatched[MEISTER_DEBUG.dispatched_count] = *put.rec;
				MEISTER_DEBUG.dispatched_count++;
			}
		}
	}
	ai_MeisterCollectTrans(bld);
	ai_MeisterTrade(bld, (int) craft);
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
