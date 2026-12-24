#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/client_types.h"
/*
 * Production start for one building: probes the two crafting slots, resolves
 * the production goods record, then walks the building table in a random
 * order looking for a producer that can start.
 */
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>
typedef struct {
	char pad0[0x16c];
	int building_context; /* +0x16c: shared building state */
	char pad170[0x1b4 - 0x170];
	int production_flags; /* +0x1b4: selection flags */
	int pad1b8;
	unsigned short selected_goods_id; /* +0x1bc: current goods record id */
} Bld;
#include "Develop/DieGildeAddOn/game/production_goods.h"

typedef struct {
	char pad0[0x1c];
	unsigned char craft_value_1;
	unsigned char craft_value_2;
} Craft;

typedef struct {
	int request_kind;          /* +0x00: request kind */
	int master_building;       /* +0x04: owning building */
	int goods_plan;            /* +0x08: building record */
	int craft_slot;            /* +0x0c: crafting slot */
	int x10;                   /* +0x10 */
	int flagged_plan_count;    /* +0x14: flagged record count */
	int eligible_worker_count; /* +0x18: scanned record count */
	int x1c;                   /* +0x1c */
	int x20;                   /* +0x20 */
} Req;                         /* 0x24 */

/* The 0xb00-byte debug block behind ai_MeisterDebugState. */
typedef struct {
	int owner;                             /* +0x000 */
	char pad4[0x10];                       /* +0x004 */
	int helper_count;                      /* +0x014 */
	int tracked_count;                     /* +0x018 */
	int dispatched_count;                  /* +0x01c */
	int entry_counts[8];                   /* +0x020 */
	PRODUCTION_GOODS_RECORD tracked[4];    /* +0x040 */
	PRODUCTION_GOODS_RECORD dispatched[4]; /* +0x1a0 */
	GOODS_PLAN_ENTRY entries[32];          /* +0x300 */
} MEISTER_DEBUG_BLOCK;

extern LightState ai_MeisterDebugState;
#define MEISTER_DEBUG (*(MEISTER_DEBUG_BLOCK*) &ai_MeisterDebugState)
extern char* lpObjektePROT; /* +0x41 stride goods records: type byte, name */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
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
int gm_RandomMod(unsigned short);
void ai_RequestProductionGoods(int);
void ai_PlanResourceRestock(Bld*, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void ai_CancelBlockedActions(Bld*, int);
void ai_DispatchMeisterAction(Req*);
void ai_MeisterCollectTrans(Bld*);
void ai_MeisterTrade(Bld*, int);

#define SLOTS ((ENTITY_SLOT*) gm_EntitySlotTable)

typedef struct Master47de Master47de;

/* Starts the production of the current goods if any producer in the building
 * table can run it in the current town. */
/* ADDRESS: GOLDTL 0x0047e270 */
/* ADDRESS: GOLDDETL 0x0046d220 */
/* ADDRESS: GOLDDE 0x0047edb0 */
void ai_UpdateMeisterBuilding(Master47de* master)
{
	Bld* bld;
	char name[0x100];
	int order[0x20];
	int craft;
	int i;
	int j;
	int prod;
	Req put;
	int n;
	int r;

	bld = (Bld*) master;
	prod = gm_QueryEntities(*(int*) (bld->building_context + 0x5d), 2, 6, 0, 0xff);
	if (!prod) {
		return;
	}
	craft = gm_QueryEntities(*(int*) (bld->building_context + 0x5d), 2, 6, 0, 0x2a);
	if (!craft) {
		return;
	}
	ai_CollectBuildingGoodsPlan(bld, prod, craft);
	ai_ManageMeisterWorkers(bld);
	gm_TryAutoUpgradeBuildingSlots(craft, bld, 0x4b);
	ai_RequestAusbauUpgrade(craft, bld, 0x19);
	ai_BuyStallGoods(bld);
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		n = 0;
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id != (int) bld->selected_goods_id) {
				continue;
			}
			if (ai_ProductionGoodsPlans[i].capacity >=
					(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036 &&
				ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1)) {
				ai_ProductionGoodsPlans[i].flags |= 8;
				ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
				bld->selected_goods_id = ai_ProductionGoodsPlans[i].goods_id;
				n = 1;
			}
			break;
		}
		bld->production_flags &= ~0x100;
		if (n) {
			goto done;
		}
	}
	else if (!(bld->production_flags & 0x100)) {
		bld->production_flags |= 0x100;
		bld->selected_goods_id = 0;
	}
	else if (bld->selected_goods_id) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id != (int) bld->selected_goods_id) {
				continue;
			}
			if (ai_ProductionGoodsPlans[i].capacity >=
					(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036 &&
				ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1)) {
				ai_ProductionGoodsPlans[i].flags |= 8;
				ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
				bld->selected_goods_id = ai_ProductionGoodsPlans[i].goods_id;
				goto done;
			}
			break;
		}
	}
	if (*(unsigned char*) (((char*) &((ENTITY_RECORD_VIEW*)
										  gm_EntitySlotTable)[*(unsigned short*) (bld->building_context + 0x27)]) +
						   2) == 6) {
		n = hp_PickWeightedProdItem(bld->building_context);
		if (n) {
			for (i = 0; i < 0x20; i++) {
				if (ai_ProductionGoodsPlans[i].goods_id != n) {
					continue;
				}
				if ((int) ((Craft*) craft)->craft_value_1 < ai_ProductionGoodsPlans[i].min_1) {
					break;
				}
				if ((int) ((Craft*) craft)->craft_value_2 < ai_ProductionGoodsPlans[i].min_2) {
					break;
				}
				if (ai_ProductionGoodsPlans[i].capacity <
					(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036) {
					break;
				}
				n = gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id);
				if (n == 0) {
					break;
				}
				if (gm_eval_SlotVoll(n, ai_ProductionGoodsPlans[i].goods_id, 1000000) >=
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036 +
					 ai_ProductionGoodsPlans[i].stock)) {
					if (!ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1)) {
						if (ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 0)) {
							ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
							bld->selected_goods_id = ai_ProductionGoodsPlans[i].goods_id;
							sprintf(
								name,
								"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
								((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]) + 1
							);
							goto done;
						}
					}
					else {
						ai_ProductionGoodsPlans[i].flags |= 8;
						ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
						bld->selected_goods_id = ai_ProductionGoodsPlans[i].goods_id;
						sprintf(
							name,
							"Produktion von %s starten, da Humanplayer es so will.",
							((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]) + 1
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
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].kind == 0x17 ||
			 ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].kind == 0x25) &&
			ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			continue;
		}
		if ((int) ((Craft*) craft)->craft_value_1 < ai_ProductionGoodsPlans[order[i]].min_1) {
			continue;
		}
		if ((int) ((Craft*) craft)->craft_value_2 < ai_ProductionGoodsPlans[order[i]].min_2) {
			continue;
		}
		if (ai_ProductionGoodsPlans[order[i]].capacity <
			(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].value_036) {
			continue;
		}
		n = gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id);
		if (n == 0) {
			continue;
		}
		if (gm_eval_SlotVoll(n, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].value_036 +
			 ai_ProductionGoodsPlans[order[i]].stock)) {
			continue;
		}
		if (!ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[order[i]], 1)) {
			continue;
		}
		ai_ProductionGoodsPlans[order[i]].flags |= 8;
		ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[order[i]]);
		bld->selected_goods_id = ai_ProductionGoodsPlans[order[i]].goods_id;
		sprintf(
			name,
			"Produktion von %s starten",
			((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]) + 1
		);
		goto done;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].kind == 0x17 ||
			 ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].kind == 0x25) &&
			ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			continue;
		}
		if ((int) ((Craft*) craft)->craft_value_1 < ai_ProductionGoodsPlans[order[i]].min_1) {
			continue;
		}
		if ((int) ((Craft*) craft)->craft_value_2 < ai_ProductionGoodsPlans[order[i]].min_2) {
			continue;
		}
		if (ai_ProductionGoodsPlans[order[i]].capacity <
			(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].value_036) {
			continue;
		}
		n = gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id);
		if (n == 0) {
			continue;
		}
		if (gm_eval_SlotVoll(n, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id].value_036 +
			 ai_ProductionGoodsPlans[order[i]].stock)) {
			continue;
		}
		if (!ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[order[i]], 0)) {
			continue;
		}
		ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[order[i]]);
		bld->selected_goods_id = ai_ProductionGoodsPlans[order[i]].goods_id;
		sprintf(
			name,
			"Produktion von %s starten obwohl Rohstoffe fehlen",
			((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]) + 1
		);
		goto done;
	}
	bld->selected_goods_id = 0;
done:
	ai_RequestProductionGoods(craft);
	ai_PlanResourceRestock(bld, craft);
	if (MEISTER_DEBUG.owner == bld->building_context) {
		for (i = 0; MEISTER_DEBUG.tracked_count < 4 && i < ai_ProductionGoodsCount; i++) {
			MEISTER_DEBUG.tracked[MEISTER_DEBUG.tracked_count] = ai_ProductionGoodsPlans[i];
			for (j = 0; j < 4; j++) {
				if (ai_ProductionGoodsPlans[i].building_indices[j] >= 0) {
					MEISTER_DEBUG.entries
						[MEISTER_DEBUG.entry_counts[MEISTER_DEBUG.tracked_count] + MEISTER_DEBUG.tracked_count * 4] =
						ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]];
					MEISTER_DEBUG.entry_counts[MEISTER_DEBUG.tracked_count]++;
				}
			}
			MEISTER_DEBUG.tracked_count++;
		}
	}
	ai_CancelBlockedActions(bld, 4);
	put.eligible_worker_count = 0;
	for (i = 0; i < 768; i++) {
		if (SLOTS[i].health.u8 > 0 && SLOTS[i].entity_index.u16 != 0xffff && SLOTS[i].entity_state.u8 != 0xa &&
			SLOTS[i].home_building.s32 == bld->building_context && SLOTS[i].role_id.u8 != 0 &&
			SLOTS[i].character_instance.s32 != 0 &&
			*(int*) (SLOTS[i].character_instance.s32 + 0x2c) == *(int*) (SLOTS[i].home_building.s32 + 1)) {
			((void (*)(int, int, int, int))
				 he_AssignActionSlot)(bld->building_context, 0, SLOTS[i].entity_index.u16, 0);
			put.eligible_worker_count++;
		}
	}
	if (MEISTER_DEBUG.owner == bld->building_context) {
		MEISTER_DEBUG.helper_count = put.eligible_worker_count;
	}
	put.flagged_plan_count = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].flags & 8) {
			put.flagged_plan_count++;
		}
		if (ai_ProductionGoodsPlans[i].flags & 0x10) {
			put.flagged_plan_count++;
		}
	}
	if (put.flagged_plan_count >= put.eligible_worker_count) {
		put.flagged_plan_count = put.eligible_worker_count;
	}
	if (put.eligible_worker_count == 0 || put.flagged_plan_count == 0) {
		ai_MeisterCollectTrans(bld);
		ai_MeisterTrade(bld, craft);
		return;
	}
	put.master_building = (int) bld;
	put.craft_slot = craft;
	put.x10 = 0;
	put.x20 = 0;
	put.x1c = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].flags & 8) {
			put.request_kind = 4;
			put.goods_plan = (int) &ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction(&put);
			if (MEISTER_DEBUG.owner == bld->building_context && MEISTER_DEBUG.dispatched_count < 4) {
				MEISTER_DEBUG.dispatched[MEISTER_DEBUG.dispatched_count] = *(PRODUCTION_GOODS_RECORD*) put.goods_plan;
				MEISTER_DEBUG.dispatched_count++;
			}
		}
	}
	ai_MeisterCollectTrans(bld);
	ai_MeisterTrade(bld, craft);
}
unsigned char _dpad_100dc40[736];
