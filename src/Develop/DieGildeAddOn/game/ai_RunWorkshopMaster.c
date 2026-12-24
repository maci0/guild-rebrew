/* clang-format off */
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
#pragma intrinsic(memcpy)

/* Entity record handed to the production planner (fields used here only). */
typedef struct {
	char pad0[0x16c];
	int root; /* +0x16c, production building object */
	char pad170[0x44];
	int flags; /* +0x1b4 */
	char pad1b8[4];
	unsigned short item; /* +0x1bc */
} AI_MASTER_ENTITY;

/* SIZE 0x58, production entry */
/* clang-format off */
#include "production_goods.h"
/* clang-format on */

/* SIZE 0x40, resource entry */
typedef struct {
	int id; /* +0x00 */
	char pad04[0x34];
	int flags; /* +0x38 */
} Res483f20;

/* Start request handed to ai_DispatchMeisterAction. */
typedef struct {
	int kind;    /* +0x00 */
	int ent;     /* +0x04 */
	int entry;   /* +0x08 */
	void* stock; /* +0x0c */
	int unk_10;  /* +0x10 */
	int jobs;    /* +0x14, starts to spread the workers over */
	int workers; /* +0x18, free workers */
	int done;    /* +0x1c */
	int used;    /* +0x20 */
} AI_MEISTER_PLAN;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

/* clang-format off */
extern char* lpObjektePROT; /* entity type table, entry stride 0x41 */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern int ai_TrackedGoodPlanCounts[];

void* gm_QueryEntities(int, int, int, int, int);
void ai_CollectBuildingGoodsPlan(AI_MASTER_ENTITY*, void*, void*);
void ai_ManageMeisterWorkers(AI_MASTER_ENTITY*);
void gm_TryAutoUpgradeBuildingSlots(void*, AI_MASTER_ENTITY*, int);
void ai_RequestAusbauUpgrade(void*, AI_MASTER_ENTITY*, int);
void ai_BuyStallGoods(AI_MASTER_ENTITY*);
int ai_CanProduceGood(AI_MASTER_ENTITY*, PRODUCTION_GOODS_RECORD*, int);
void ai_PlanGoodIngredients(AI_MASTER_ENTITY*, PRODUCTION_GOODS_RECORD*);
int hp_PickWeightedProdItem(int);
void* gm_FindCityItemHolder(int);
int gm_eval_SlotVoll(void*, int, int);
int gm_RandomMod(int);
void ai_RequestProductionGoods(void*);
void ai_PlanResourceRestock(AI_MASTER_ENTITY*, void*);
void ai_CancelBlockedActions(AI_MASTER_ENTITY*, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
void ai_MeisterCollectTrans(AI_MASTER_ENTITY*);
void ai_MeisterTrade(AI_MASTER_ENTITY*, void*);
void ai_DispatchMeisterAction(AI_MEISTER_PLAN*);
int sprintf(char*, const char*, ...);
extern char ai_TrackedGoodPlanEntries[];

#define type_entry(id) (((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(id)]))
#define PROTO(id) (((OBJECT_PROTOTYPE*) lpObjektePROT)[(id)])
#define ENTITY(id) (((ENTITY_RECORD*) gm_EntitySlotTable)[(id)])

/* Checks the workshop levels, the capacity and the room for one more batch. */
__inline static int can_store(OBJECT_INSTANCE* stk, int n)
{
	void* holder;

	if (stk->f_1c.u8[0] < ai_ProductionGoodsPlans[n].min_1) {
		return 0;
	}
	if (stk->f_1c.u8[1] < ai_ProductionGoodsPlans[n].min_2) {
		return 0;
	}
	if (ai_ProductionGoodsPlans[n].capacity < PROTO(ai_ProductionGoodsPlans[n].goods_id).value_036) {
		return 0;
	}
	holder = gm_FindCityItemHolder(ai_ProductionGoodsPlans[n].goods_id);
	if (holder == 0) {
		return 0;
	}
	if (gm_eval_SlotVoll(holder, ai_ProductionGoodsPlans[n].goods_id, 1000000) <
		PROTO(ai_ProductionGoodsPlans[n].goods_id).value_036 + ai_ProductionGoodsPlans[n].stock) {
		return 0;
	}
	return 1;
}

/* Runs the start preconditions and returns ai_CanProduceGood's answer. */
__inline static int can_start(AI_MASTER_ENTITY* e, OBJECT_INSTANCE* stk, int n, int stock_only)
{
	void* holder;

	if ((ai_ProductionGoodsPlans[n].flags & 0x400) != 0) {
		return 0;
	}
	if ((PROTO(ai_ProductionGoodsPlans[n].goods_id).kind == 0x17 ||
		 PROTO(ai_ProductionGoodsPlans[n].goods_id).kind == 0x25) &&
		ai_ProductionGoodsPlans[n].stock >= 5) {
		return 0;
	}
	if (stk->f_1c.u8[0] < ai_ProductionGoodsPlans[n].min_1) {
		return 0;
	}
	if (stk->f_1c.u8[1] < ai_ProductionGoodsPlans[n].min_2) {
		return 0;
	}
	if (ai_ProductionGoodsPlans[n].capacity < PROTO(ai_ProductionGoodsPlans[n].goods_id).value_036) {
		return 0;
	}
	holder = gm_FindCityItemHolder(ai_ProductionGoodsPlans[n].goods_id);
	if (holder == 0) {
		return 0;
	}
	if (gm_eval_SlotVoll(holder, ai_ProductionGoodsPlans[n].goods_id, 1000000) <
		PROTO(ai_ProductionGoodsPlans[n].goods_id).value_036 + ai_ProductionGoodsPlans[n].stock) {
		return 0;
	}
	return ai_CanProduceGood(e, &ai_ProductionGoodsPlans[n], stock_only);
}

typedef struct Master47de Master47de;

/* ADDRESS: GOLDTL 0x00483f20 */
/* ADDRESS: GOLDDETL 0x00472ed0 */
/* ADDRESS: GOLDDE 0x00484a60 */
void ai_RunWorkshopMaster(Master47de* master)
{
	AI_MASTER_ENTITY* e;
	OBJECT_INSTANCE* rec;
	OBJECT_INSTANCE* stk;
	int i;
	int k;
	int r;
	int t;
	int found;
	int id;
	AI_MEISTER_PLAN plan;
	int order[0x20];
	char msg[0x100];

	e = (AI_MASTER_ENTITY*) master;
	rec = gm_QueryEntities(*(int*) ((char*) e->root + 0x5d), 2, 6, 0, 0xff);
	if (rec == 0) {
		return;
	}
	stk = gm_QueryEntities(*(int*) ((char*) e->root + 0x5d), 2, 6, 0, 0x2a);
	if (stk == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan(e, rec, stk);
	ai_ManageMeisterWorkers(e);
	gm_TryAutoUpgradeBuildingSlots(stk, e, 0x4b);
	ai_RequestAusbauUpgrade(stk, e, 0x19);
	ai_BuyStallGoods(e);

	found = 0;
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == e->item) {
				if (ai_ProductionGoodsPlans[i].capacity >= PROTO(ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood(e, &ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients(e, &ai_ProductionGoodsPlans[i]);
					e->item = ai_ProductionGoodsPlans[i].goods_id;
					found = 1;
				}
				break;
			}
		}
		e->flags &= ~0x100;
	}
	else if ((e->flags & 0x100) == 0) {
		e->item = 0;
		e->flags |= 0x100;
	}
	else if (e->item != 0) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == e->item) {
				if (ai_ProductionGoodsPlans[i].capacity >= PROTO(ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood(e, &ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients(e, &ai_ProductionGoodsPlans[i]);
					e->item = ai_ProductionGoodsPlans[i].goods_id;
					found = 1;
				}
				break;
			}
		}
	}
	if (found) {
		goto after_start;
	}

	if (ENTITY(*(unsigned short*) ((char*) e->root + 0x27)).entity_state == 6 &&
		(id = hp_PickWeightedProdItem(e->root)) != 0) {
		for (i = 0; i < 0x20; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == id) {
				if (can_store(stk, i)) {
					if (ai_CanProduceGood(e, &ai_ProductionGoodsPlans[i], 1) == 0) {
						if (ai_CanProduceGood(e, &ai_ProductionGoodsPlans[i], 0) != 0) {
							ai_PlanGoodIngredients(e, &ai_ProductionGoodsPlans[i]);
							e->item = ai_ProductionGoodsPlans[i].goods_id;
							sprintf(
								msg,
								"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
								type_entry(ai_ProductionGoodsPlans[i].goods_id) + 1
							);
							goto after_start;
						}
					}
					else {
						ai_ProductionGoodsPlans[i].flags |= 8;
						ai_PlanGoodIngredients(e, &ai_ProductionGoodsPlans[i]);
						e->item = ai_ProductionGoodsPlans[i].goods_id;
						sprintf(
							msg,
							"Produktion von %s starten, da Humanplayer es so will.",
							type_entry(ai_ProductionGoodsPlans[i].goods_id) + 1
						);
						goto after_start;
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
		r = (unsigned short) gm_RandomMod(0x20);
		t = order[i];
		order[i] = order[r];
		order[r] = t;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (can_start(e, stk, order[i], 1) != 0) {
			ai_ProductionGoodsPlans[order[i]].flags |= 8;
			ai_PlanGoodIngredients(e, &ai_ProductionGoodsPlans[order[i]]);
			e->item = ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(msg, "Produktion von %s starten", type_entry(ai_ProductionGoodsPlans[order[i]].goods_id) + 1);
			goto after_start;
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (can_start(e, stk, order[i], 0) != 0) {
			ai_PlanGoodIngredients(e, &ai_ProductionGoodsPlans[order[i]]);
			e->item = ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(
				msg,
				"Produktion von %s starten obwohl Rohstoffe fehlen",
				type_entry(ai_ProductionGoodsPlans[order[i]].goods_id) + 1
			);
			goto after_start;
		}
	}
	e->item = 0;

after_start:
	ai_RequestProductionGoods(stk);
	ai_PlanResourceRestock(e, stk);

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			for (k = 0; k < 4; k++) {
				if (ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[k]].stock <
					PROTO(ai_ProductionGoodsPlans[i].goods_id).ingredient_amounts[k]) {
					ai_ProductionGoodsPlans[i].flags &= ~8;
				}
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 0x400) != 0) {
			ai_ProductionGoodsPlans[i].flags &= ~8;
		}
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if ((ai_ResourceRequests[i].flags & 0x400) != 0 && (ai_ResourceRequests[i].flags & 0x10) != 0 &&
			ai_ResourceRequests[i].parent_index >= 0) {
			ai_ProductionGoodsPlans[ai_ResourceRequests[i].parent_index].flags |= 0x10;
		}
	}

	if (ai_MeisterDebugState.owner == (char*) e->root) {
		for (i = 0; ai_MeisterDebugState.tracked_count < 4 && i < ai_ProductionGoodsCount; i++) {
			*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.tracked[ai_MeisterDebugState.tracked_count] =
				ai_ProductionGoodsPlans[i];
			for (k = 0; k < 4; k++) {
				if (ai_ProductionGoodsPlans[i].building_indices[k] >= 0) {
					ai_MeisterDebugState.entries
						[ai_MeisterDebugState.entry_counts[ai_MeisterDebugState.tracked_count] +
						 ai_MeisterDebugState.tracked_count * 4] =
						ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[k]];
					ai_MeisterDebugState.entry_counts[ai_MeisterDebugState.tracked_count]++;
				}
			}
			ai_MeisterDebugState.tracked_count++;
		}
	}

	ai_CancelBlockedActions(e, 4);

	plan.workers = 0;
	for (i = 0; i < 0x300; i++) {
		if ((unsigned char) ENTITY(i).health > 0 && ENTITY(i).entity_index != 0xffff && ENTITY(i).entity_state != 0xa &&
			ENTITY(i).home_building_ptr == (char*) e->root && ENTITY(i).role_flags[0] != 0 &&
			*(char**) &ENTITY(i).unk_17c[8] != 0 &&
			*(int*) (*(char**) &ENTITY(i).unk_17c[8] + 0x2c) == *(int*) (ENTITY(i).home_building_ptr + 1) &&
			(*(char**) &ENTITY(i).unk_17c[0] == 0 || **(char**) &ENTITY(i).unk_17c[0] == 4)) {
			he_AssignActionSlot((struct BUILDING_RECORD*) e->root, 0, ENTITY(i).entity_index, 0);
			plan.workers++;
		}
	}
	if (ai_MeisterDebugState.owner == (char*) e->root) {
		ai_MeisterDebugState.helper_count = plan.workers;
	}

	plan.jobs = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			plan.jobs++;
		}
		if ((ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			plan.jobs++;
		}
	}
	if (plan.jobs >= plan.workers) {
		plan.jobs = plan.workers;
	}
	if (plan.workers != 0 && plan.jobs != 0) {
		plan.ent = (int) e;
		plan.stock = stk;
		plan.unk_10 = 0;
		plan.used = 0;
		plan.done = 0;
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if ((ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
				if ((ai_ProductionGoodsPlans[i].flags & 0x400) != 0) {
					plan.kind = 0x8c;
					plan.entry = (int) &ai_ProductionGoodsPlans[i];
					ai_DispatchMeisterAction(&plan);
					if (ai_MeisterDebugState.owner == (char*) e->root && ai_MeisterDebugState.dispatched_count < 4) {
						*(
							 PRODUCTION_GOODS_RECORD*
						) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] =
							*(PRODUCTION_GOODS_RECORD*) plan.entry;
						ai_MeisterDebugState.dispatched_count++;
					}
				}
			}
			else if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
				plan.kind = 4;
				plan.entry = (int) &ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction(&plan);
				if (ai_MeisterDebugState.owner == (char*) e->root && ai_MeisterDebugState.dispatched_count < 4) {
					*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] =
						*(PRODUCTION_GOODS_RECORD*) plan.entry;
					ai_MeisterDebugState.dispatched_count++;
				}
			}
		}
		ai_MeisterCollectTrans(e);
		ai_MeisterTrade(e, stk);
		return;
	}
	ai_MeisterCollectTrans(e);
	ai_MeisterTrade(e, stk);
}
