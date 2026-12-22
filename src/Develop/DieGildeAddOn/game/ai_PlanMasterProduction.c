#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#include "production_goods.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
extern LightState ai_MeisterDebugState;
int gm_QueryEntities(int, int, int, int, int);
void ai_CollectBuildingGoodsPlan(int, int, int);
void ai_TryHireWorker(int);
void gm_TryAutoUpgradeBuildingSlots(int, int, int);
void ai_RequestAusbauUpgrade(int, int, int);
void ai_BuyStallGoods(int);
void ai_FlagWorkerTrainingNeeded(int);
void gm_UpdateWorkerArrival(int);
int ai_CanProduceGood(int, void*, int);
void ai_PlanGoodIngredients(int, void*);
int gm_RandomMod(unsigned short);
int hp_PickWeightedProdItem(int);
int gm_FindCityItemHolder(int);
int gm_eval_SlotVoll(int, int, int);
int sprintf(char*, const char*, ...);
void ai_RequestProductionGoods(int);
void ai_PlanResourceRestock(int, int);
void ai_CancelBlockedActions(int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void ai_MeisterCollectTrans(int);
void ai_MeisterTrade(int, int);
void ai_DispatchMeisterAction(void*);

typedef struct Master47de Master47de;

/* The meister debug block as this function uses it (0xb00 bytes at ai_MeisterDebugState). */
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

#define MEISTER_DEBUG (*(MEISTER_DEBUG_BLOCK*) &ai_MeisterDebugState)
#define PROT(id) (((OBJECT_PROTOTYPE*) lpObjektePROT)[id])

/* ADDRESS: GOLDTL 0x00483480 */
/* ADDRESS: GOLDDETL 0x00472430 */
/* ADDRESS: GOLDDE 0x00483fc0 */
void ai_PlanMasterProduction(Master47de* master)
{
	ENTITY_SLOT* e;
	OBJECT_INSTANCE* rec0;
	OBJECT_INSTANCE* rec1;
	int i;
	int j;
	int r;
	int t;
	int found;
	int gate;
	int res;
	struct ARG {
		int action_type;
		void* master_entity;
		PRODUCTION_GOODS_RECORD* goods_plan;
		void* rec;
		int zero;
		int plan_task_count;
		int available_slot_count;
		int dispatch_round;
		int assigned_slot_count;
	} arg;
	int order[0x20];
	char msg[0x100];

	e = (ENTITY_SLOT*) master;
	found = 0;
	rec0 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (e->home_building.p + 0x5d), 2, 6, 0, 0xff);
	if (rec0 == 0) {
		return;
	}
	rec1 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (e->home_building.p + 0x5d), 2, 6, 0, 0x2a);
	if (rec1 == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan((int) e, (int) rec0, (int) rec1);
	ai_TryHireWorker((int) e);
	gm_TryAutoUpgradeBuildingSlots((int) rec1, (int) e, 0x4b);
	ai_RequestAusbauUpgrade((int) rec1, (int) e, 0x19);
	ai_BuyStallGoods((int) e);
	ai_FlagWorkerTrainingNeeded((int) e);
	ai_SendAction0x8f((char*) e);
	gm_UpdateWorkerArrival((int) e);
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == e->f_1bc) {
				if (ai_ProductionGoodsPlans[i].capacity >= PROT(ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood((int) e, &ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((int) e, &ai_ProductionGoodsPlans[i]);
					e->f_1bc = (unsigned short) ai_ProductionGoodsPlans[i].goods_id;
					found = 1;
				}
				break;
			}
		}
		e->f_1b4.u32 &= ~0x100;
	}
	else if ((e->f_1b4.u32 & 0x100) == 0) {
		e->f_1bc = 0;
		e->f_1b4.u32 |= 0x100;
	}
	else if (e->f_1bc != 0) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == e->f_1bc) {
				if (ai_ProductionGoodsPlans[i].capacity >= PROT(ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood((int) e, &ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((int) e, &ai_ProductionGoodsPlans[i]);
					e->f_1bc = (unsigned short) ai_ProductionGoodsPlans[i].goods_id;
					found = 1;
				}
				break;
			}
		}
	}
	if (found) {
		goto tail;
	}
	if (gm_EntitySlotTable[*(unsigned short*) (e->home_building.p + 0x27) * 0x21c + 2] == 6) {
		gate = hp_PickWeightedProdItem(e->home_building.s32);
		if (gate != 0) {
			for (i = 0; i < 0x20; i++) {
				if (ai_ProductionGoodsPlans[i].goods_id == gate) {
					if (rec1->f_1c.u8[0] >= ai_ProductionGoodsPlans[i].min_1 &&
						rec1->f_1c.u8[1] >= ai_ProductionGoodsPlans[i].min_2 &&
						ai_ProductionGoodsPlans[i].capacity >= PROT(ai_ProductionGoodsPlans[i].goods_id).value_036 &&
						(res = gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id)) != 0 &&
						gm_eval_SlotVoll(res, ai_ProductionGoodsPlans[i].goods_id, 1000000) >=
							PROT(ai_ProductionGoodsPlans[i].goods_id).value_036 + ai_ProductionGoodsPlans[i].stock) {
						if (ai_CanProduceGood((int) e, &ai_ProductionGoodsPlans[i], 1) == 0) {
							if (ai_CanProduceGood((int) e, &ai_ProductionGoodsPlans[i], 0) != 0) {
								ai_PlanGoodIngredients((int) e, &ai_ProductionGoodsPlans[i]);
								e->f_1bc = (unsigned short) ai_ProductionGoodsPlans[i].goods_id;
								sprintf(
									msg,
									"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
									(char*) &PROT(ai_ProductionGoodsPlans[i].goods_id) + 1
								);
								goto tail;
							}
						}
						else {
							ai_ProductionGoodsPlans[i].flags |= 8;
							ai_PlanGoodIngredients((int) e, &ai_ProductionGoodsPlans[i]);
							e->f_1bc = (unsigned short) ai_ProductionGoodsPlans[i].goods_id;
							sprintf(
								msg,
								"Produktion von %s starten, da Humanplayer es so will.",
								(char*) &PROT(ai_ProductionGoodsPlans[i].goods_id) + 1
							);
							goto tail;
						}
					}
					break;
				}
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
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x400) != 0) {
			continue;
		}
		if ((PROT(ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x17 ||
			 PROT(ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x25) &&
			ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			continue;
		}
		if (rec1->f_1c.u8[0] >= ai_ProductionGoodsPlans[order[i]].min_1 &&
			rec1->f_1c.u8[1] >= ai_ProductionGoodsPlans[order[i]].min_2 &&
			ai_ProductionGoodsPlans[order[i]].capacity >=
				PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 &&
			(res = gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id)) != 0 &&
			gm_eval_SlotVoll(res, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) >=
				PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 + ai_ProductionGoodsPlans[order[i]].stock &&
			ai_CanProduceGood((int) e, &ai_ProductionGoodsPlans[order[i]], 1) != 0) {
			ai_ProductionGoodsPlans[order[i]].flags |= 8;
			ai_PlanGoodIngredients((int) e, &ai_ProductionGoodsPlans[order[i]]);
			e->f_1bc = (unsigned short) ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(
				msg,
				"Produktion von %s starten",
				(char*) &PROT(ai_ProductionGoodsPlans[order[i]].goods_id) + 1
			);
			goto tail;
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x400) != 0) {
			continue;
		}
		if ((PROT(ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x17 ||
			 PROT(ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x25) &&
			ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			continue;
		}
		if (rec1->f_1c.u8[0] >= ai_ProductionGoodsPlans[order[i]].min_1 &&
			rec1->f_1c.u8[1] >= ai_ProductionGoodsPlans[order[i]].min_2 &&
			ai_ProductionGoodsPlans[order[i]].capacity >=
				PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 &&
			(res = gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id)) != 0 &&
			gm_eval_SlotVoll(res, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) >=
				PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 + ai_ProductionGoodsPlans[order[i]].stock &&
			ai_CanProduceGood((int) e, &ai_ProductionGoodsPlans[order[i]], 0) != 0) {
			ai_PlanGoodIngredients((int) e, &ai_ProductionGoodsPlans[order[i]]);
			e->f_1bc = (unsigned short) ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(
				msg,
				"Produktion von %s starten obwohl Rohstoffe fehlen",
				(char*) &PROT(ai_ProductionGoodsPlans[order[i]].goods_id) + 1
			);
			goto tail;
		}
	}
	e->f_1bc = 0;
tail:
	ai_RequestProductionGoods((int) rec1);
	ai_PlanResourceRestock((int) e, (int) rec1);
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
	if (MEISTER_DEBUG.owner == e->home_building.s32) {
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
	ai_CancelBlockedActions((int) e, 4);
	arg.available_slot_count = 0;
	for (i = 0; i < 768; i++) {
		if (*(unsigned char*) &gm_EntitySlotTable[i * 0x21c + 8] > 0 &&
			*(unsigned short*) &gm_EntitySlotTable[i * 0x21c] != 0xffff && gm_EntitySlotTable[i * 0x21c + 2] != 0xa &&
			*(int*) &gm_EntitySlotTable[i * 0x21c + 0x16c] == e->home_building.s32 &&
			gm_EntitySlotTable[i * 0x21c + 0x165] != 0 && *(int*) &gm_EntitySlotTable[i * 0x21c + 0x184] != 0 &&
			*(int*) (*(int*) &gm_EntitySlotTable[i * 0x21c + 0x184] + 0x2c) ==
				*(int*) (*(int*) &gm_EntitySlotTable[i * 0x21c + 0x16c] + 1) &&
			(*(char**) &gm_EntitySlotTable[i * 0x21c + 0x17c] == 0 ||
			 **(char**) &gm_EntitySlotTable[i * 0x21c + 0x17c] == 4)) {
			((void (*)(int, int, int, int)) he_AssignActionSlot)(
				e->home_building.s32,
				0,
				*(unsigned short*) &gm_EntitySlotTable[i * 0x21c],
				0
			);
			arg.available_slot_count++;
		}
	}
	if (MEISTER_DEBUG.owner == e->home_building.s32) {
		MEISTER_DEBUG.helper_count = arg.available_slot_count;
	}
	ai_StartGrabpflege((char*) e);
	arg.plan_task_count = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			arg.plan_task_count++;
		}
		if ((ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			arg.plan_task_count++;
		}
	}
	if (arg.plan_task_count >= arg.available_slot_count) {
		arg.plan_task_count = arg.available_slot_count;
	}
	if (arg.available_slot_count == 0 || arg.plan_task_count == 0) {
		ai_MeisterCollectTrans((int) e);
		ai_MeisterTrade((int) e, (int) rec1);
		return;
	}
	arg.master_entity = e;
	arg.rec = rec1;
	arg.zero = 0;
	arg.assigned_slot_count = 0;
	arg.dispatch_round = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			if ((ai_ProductionGoodsPlans[i].flags & 0x400) != 0) {
				arg.action_type = 0x8c;
				arg.goods_plan = &ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction(&arg);
				if (MEISTER_DEBUG.owner == e->home_building.s32 && MEISTER_DEBUG.dispatched_count < 4) {
					MEISTER_DEBUG.dispatched[MEISTER_DEBUG.dispatched_count] = *arg.goods_plan;
					MEISTER_DEBUG.dispatched_count++;
				}
			}
		}
		else if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			arg.action_type = 4;
			arg.goods_plan = &ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction(&arg);
			if (MEISTER_DEBUG.owner == e->home_building.s32 && MEISTER_DEBUG.dispatched_count < 4) {
				MEISTER_DEBUG.dispatched[MEISTER_DEBUG.dispatched_count] = *arg.goods_plan;
				MEISTER_DEBUG.dispatched_count++;
			}
		}
	}
	ai_MeisterCollectTrans((int) e);
	ai_MeisterTrade((int) e, (int) rec1);
}
