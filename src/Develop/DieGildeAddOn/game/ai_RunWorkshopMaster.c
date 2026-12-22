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
	int kind;  /* +0x00 */
	int ent;   /* +0x04 */
	int entry; /* +0x08 */
} AI_MEISTER_PLAN;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

extern char g_100b0c4[]; /* resource entry table, stride 0x40 */
extern char g_100b0e8[];
extern LightState ai_MeisterDebugState; /* owner production building */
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
int wsprintfA(char*, char*, ...);

#define type_entry(id) (((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(id)]))
#define slot_at(id) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(id)])

#if defined(REBREW_GOLD)
#define WORKSHOP_GOODS_END ((int) ai_TradeCartList)
#define WORKSHOP_FMT_PRIMARY ((int) "Produktion von %s starten, da Humanplayer es so will.")
#define WORKSHOP_FMT_FALLBACK ((int) "Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will")
#define WORKSHOP_FMT_RANDOM_PRIMARY 0x5ff000
#define WORKSHOP_FMT_RANDOM_FALLBACK ((int) "Produktion von %s starten obwohl Rohstoffe fehlen")
#define WORKSHOP_GOODS_SNAPSHOT 0xf895e0
#define WORKSHOP_RESOURCE_SNAPSHOT 0xf898a0
#define WORKSHOP_RESOURCE_BASE 0xf86a40
#define WORKSHOP_DISPATCH_SNAPSHOT 0xf89740
#elif defined(REBREW_GOLDDETL)
#define WORKSHOP_GOODS_END ((int) ai_TradeCartList)
#define WORKSHOP_FMT_PRIMARY ((int) "Produktion von %s starten, da Humanplayer es so will.")
#define WORKSHOP_FMT_FALLBACK ((int) "Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will")
#define WORKSHOP_FMT_RANDOM_PRIMARY ((int) "Produktion von %s starten")
#define WORKSHOP_FMT_RANDOM_FALLBACK ((int) "Produktion von %s starten obwohl Rohstoffe fehlen")
#define WORKSHOP_GOODS_SNAPSHOT 0xfb57a0
#define WORKSHOP_RESOURCE_SNAPSHOT 0xfb5a60
#define WORKSHOP_RESOURCE_BASE 0xfb2c00
#define WORKSHOP_DISPATCH_SNAPSHOT 0xfb5900
#else
#define WORKSHOP_GOODS_END ((int) ai_TradeCartList)
#define WORKSHOP_FMT_PRIMARY ((int) "Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will")
#define WORKSHOP_FMT_FALLBACK ((int) "Produktion von %s starten, da Humanplayer es so will.")
#define WORKSHOP_FMT_RANDOM_PRIMARY ((int) "Produktion von %s starten")
#define WORKSHOP_FMT_RANDOM_FALLBACK ((int) "Produktion von %s starten obwohl Rohstoffe fehlen")
#define WORKSHOP_GOODS_SNAPSHOT 0x100dc60
#define WORKSHOP_RESOURCE_SNAPSHOT 0x100df20
#define WORKSHOP_RESOURCE_BASE 0x100b0c0
#define WORKSHOP_DISPATCH_SNAPSHOT 0x100ddc0
#endif

/* Runs the start preconditions and returns ai_CanProduceGood's answer. */
__inline static int can_start(AI_MASTER_ENTITY* e, OBJECT_INSTANCE* rec, PRODUCTION_GOODS_RECORD* p, int human)
{
	char* type;
	void* obj;
	int amount;

	if ((p->flags & 0x400) != 0) {
		return 0;
	}
	type = type_entry(p->goods_id);
	if ((*type == 0x17 || *type == 0x25) && p->stock >= 5) {
		return 0;
	}
	if (rec->f_1c.u8[0] < p->min_1) {
		return 0;
	}
	if (rec->f_1c.u8[1] < p->min_2) {
		return 0;
	}
	if (((OBJECT_PROTOTYPE*) type)->value_036 > p->capacity) {
		return 0;
	}
	obj = gm_FindCityItemHolder(p->goods_id);
	if (obj == 0) {
		return 0;
	}
	amount = gm_eval_SlotVoll(obj, p->goods_id, 1000000);
	if (amount < ((OBJECT_PROTOTYPE*) type_entry(p->goods_id))->value_036 + p->stock) {
		return 0;
	}
	return ai_CanProduceGood(e, p, human);
}

__inline static void start_production(AI_MASTER_ENTITY* e, PRODUCTION_GOODS_RECORD* p, char* fmt, char* msg)
{
	p->flags |= 8;
	ai_PlanGoodIngredients(e, p);
	e->item = p->goods_id;
	if (fmt != 0) {
		wsprintfA(msg, fmt, type_entry(p->goods_id) + 1);
	}
}

typedef struct Master47de Master47de;

/* ADDRESS: GOLDTL 0x00483f20 */
/* ADDRESS: GOLDDETL 0x00472ed0 */
/* ADDRESS: GOLDDE 0x00484a60 */
void ai_RunWorkshopMaster(Master47de* master)
{
	AI_MASTER_ENTITY* e;
	PRODUCTION_GOODS_RECORD* prod;
	PRODUCTION_GOODS_RECORD* scan;
	Res483f20* res;
	AI_MEISTER_PLAN plan;
	char* slot;
	char* p;
	void* rec;
	void* stk;
	int order[0x26];
	char msg[0x100];
	int found;
	int i;
	int k;
	int r;
	int t;
	int n;
	int id;

	found = 0;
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

	if (gm_GameTimeHour == 8 || gm_GameTimeHour == 0xd) {
		if ((e->flags & 0x100) == 0) {
			e->item = (unsigned short) found;
			e->flags |= 0x100;
			goto next_phase;
		}
		if (e->item != 0) {
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				if (ai_ProductionGoodsPlans[i].goods_id == e->item) {
					if (ai_ProductionGoodsPlans[i].capacity >=
							((OBJECT_PROTOTYPE*) type_entry(ai_ProductionGoodsPlans[i].goods_id))->value_036 &&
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
		goto next_phase;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].goods_id == e->item) {
			if (ai_ProductionGoodsPlans[i].capacity >=
					((OBJECT_PROTOTYPE*) type_entry(ai_ProductionGoodsPlans[i].goods_id))->value_036 &&
				ai_CanProduceGood(e, &ai_ProductionGoodsPlans[i], 1) != 0) {
				ai_ProductionGoodsPlans[i].flags |= 8;
				ai_PlanGoodIngredients(e, &ai_ProductionGoodsPlans[i]);
				e->item = ai_ProductionGoodsPlans[i].goods_id;
				found = 1;
			}
			break;
		}
	}
	*(unsigned short*) ((char*) &e->flags + 1) &= 0xfe;
	if (found) {
		goto after_start;
	}

next_phase:
	slot = slot_at(*(unsigned short*) ((char*) e->root + 0x27));
	if (slot[2] == 6 && (id = hp_PickWeightedProdItem(e->root)) != 0) {
		i = 0;
		scan = ai_ProductionGoodsPlans;
		do {
			if (scan->goods_id == id) {
				void* obj;
				int amt;

				prod = &ai_ProductionGoodsPlans[i];
				if (((OBJECT_INSTANCE*) stk)->f_1c.u8[0] >= prod->min_1 &&
					((OBJECT_INSTANCE*) stk)->f_1c.u8[1] >= prod->min_2 &&
					prod->capacity >= ((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->value_036) {
					obj = gm_FindCityItemHolder(prod->goods_id);
					if (obj != 0) {
						amt = gm_eval_SlotVoll(obj, prod->goods_id, 1000000);
						if (amt >= ((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->value_036 + prod->stock) {
							if (ai_CanProduceGood(e, prod, 1) == 0) {
								if (ai_CanProduceGood(e, prod, 0) != 0) {
									ai_PlanGoodIngredients(e, prod);
									e->item = prod->goods_id;
									wsprintfA(msg, (char*) WORKSHOP_FMT_PRIMARY, type_entry(prod->goods_id) + 1);
									goto after_start;
								}
							}
							else {
								start_production(e, prod, (char*) WORKSHOP_FMT_FALLBACK, msg);
								goto after_start;
							}
						}
					}
				}
				break;
			}
			scan = (PRODUCTION_GOODS_RECORD*) ((char*) scan + 0x58);
			i++;
		} while ((int) scan < (int) WORKSHOP_GOODS_END);
	}

	for (i = 0; i < 0x20; i++) {
		order[6 + i] = i;
	}
	for (i = 0; i < 0x20; i++) {
		r = gm_RandomMod(0x20) & 0xffff;
		t = order[6 + i];
		order[6 + i] = order[6 + r];
		order[6 + r] = t;
	}
	for (found = 0; found < ai_ProductionGoodsCount; found++) {
		prod = &ai_ProductionGoodsPlans[order[6 + found]];
		if ((prod->flags & 0x400) != 0) {
			continue;
		}
		if (*type_entry(prod->goods_id) == 0x17) {
			if (prod->stock >= 5) {
				continue;
			}
		}
		if (*type_entry(prod->goods_id) == 0x25 && prod->stock >= 5) {
			continue;
		}
		if (((OBJECT_INSTANCE*) stk)->f_1c.u8[0] < prod->min_1) {
			continue;
		}
		if (((OBJECT_INSTANCE*) stk)->f_1c.u8[1] < prod->min_2) {
			continue;
		}
		if (prod->capacity < ((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->value_036) {
			continue;
		}
		if ((rec = gm_FindCityItemHolder(prod->goods_id)) == 0) {
			continue;
		}
		if (gm_eval_SlotVoll(rec, prod->goods_id, 1000000) <
			((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->value_036 + prod->stock) {
			continue;
		}
		if (ai_CanProduceGood(e, prod, 1) != 0) {
			start_production(e, &ai_ProductionGoodsPlans[order[6 + found]], (char*) WORKSHOP_FMT_RANDOM_PRIMARY, msg);
			goto after_start;
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		prod = &ai_ProductionGoodsPlans[order[6 + i]];
		if ((prod->flags & 0x400) != 0) {
			continue;
		}
		if (*type_entry(prod->goods_id) == 0x17) {
			if (prod->stock >= 5) {
				continue;
			}
		}
		if (*type_entry(prod->goods_id) == 0x25 && prod->stock >= 5) {
			continue;
		}
		if (((OBJECT_INSTANCE*) stk)->f_1c.u8[0] < prod->min_1) {
			continue;
		}
		if (((OBJECT_INSTANCE*) stk)->f_1c.u8[1] < prod->min_2) {
			continue;
		}
		if (prod->capacity < ((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->value_036) {
			continue;
		}
		if ((rec = gm_FindCityItemHolder(prod->goods_id)) == 0) {
			continue;
		}
		if (gm_eval_SlotVoll(rec, prod->goods_id, 1000000) <
			((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->value_036 + prod->stock) {
			continue;
		}
		if (ai_CanProduceGood(e, prod, 0) != 0) {
			ai_PlanGoodIngredients(e, &ai_ProductionGoodsPlans[order[6 + i]]);
			e->item = ai_ProductionGoodsPlans[order[6 + i]].goods_id;
			wsprintfA(
				msg,
				(char*) WORKSHOP_FMT_RANDOM_FALLBACK,
				type_entry(ai_ProductionGoodsPlans[order[6 + i]].goods_id) + 1
			);
			goto after_start;
		}
	}
	e->item = 0;

after_start:
	ai_RequestProductionGoods(stk);
	ai_PlanResourceRestock(e, stk);

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		prod = &ai_ProductionGoodsPlans[i];
		if ((prod->flags & 8) != 0) {
			for (k = 0; k < 4; k++) {
				id = *(int*) ((char*) prod + 4 + k * 4);
				if (*(int*) (g_100b0e8 + id * 0x40) <
					(int) ((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->ingredient_amounts[k]) {
					prod->flags &= ~8;
				}
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		prod = &ai_ProductionGoodsPlans[i];
		if ((prod->flags & 0x400) != 0) {
			prod->flags &= ~8;
		}
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		res = (Res483f20*) ((char*) g_100b0c4 + i * 0x40);
		if ((res->flags & 0x400) != 0 && (res->flags & 0x10) != 0 && res->id >= 0) {
			ai_ProductionGoodsPlans[res->id].flags |= 0x10;
		}
	}

	if (ai_MeisterDebugState.owner == e->root) {
		for (i = 0; ai_TrackedGoodPlanCount < 4 && i < ai_ProductionGoodsCount; i++) {
			prod = &ai_ProductionGoodsPlans[i];
			memcpy((char*) WORKSHOP_GOODS_SNAPSHOT + ai_TrackedGoodPlanCount * 0x58, prod, 0x58);
			for (k = 0; k < 4; k++) {
				id = *(int*) ((char*) prod + 4 + k * 4);
				if (id >= 0) {
					memcpy(
						(char*) WORKSHOP_RESOURCE_SNAPSHOT +
							(ai_TrackedGoodPlanCounts[ai_TrackedGoodPlanCount] + ai_TrackedGoodPlanCount * 4) * 0x40,
						(char*) WORKSHOP_RESOURCE_BASE + id * 0x40,
						0x40
					);
					ai_TrackedGoodPlanCounts[ai_TrackedGoodPlanCount]++;
				}
			}
			ai_TrackedGoodPlanCount++;
		}
	}

	ai_CancelBlockedActions(e, 4);

	found = 0;
	for (slot = gm_EntitySlotTable; (ENTITY_RECORD*) slot < &((ENTITY_RECORD*) gm_EntitySlotTable)[0x300];
		 slot = (char*) ((ENTITY_RECORD*) slot + 1)) {
		if (*(unsigned char*) (slot + 8) <= 0) {
			continue;
		}
		if (*(unsigned short*) slot == 0xffff) {
			continue;
		}
		if (slot[2] == 0x0a) {
			continue;
		}
		if (*(int*) (slot + 0x16c) != e->root) {
			continue;
		}
		if (slot[0x165] == 0) {
			continue;
		}
		if (*(int*) (slot + 0x184) == 0) {
			continue;
		}
		if (*(int*) (*(int*) (slot + 0x184) + 0x2c) != *(int*) (*(int*) (slot + 0x16c) + 1)) {
			continue;
		}
		p = *(char**) (slot + 0x17c);
		if (p != 0 && *p != 4) {
			continue;
		}
		((void (*)(int, int, unsigned short, int)) he_AssignActionSlot)(e->root, 0, *(unsigned short*) slot, 0);
		found++;
	}
	if (ai_MeisterDebugState.owner == e->root) {
		ai_MeisterHelperCount = found;
	}

	n = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		prod = &ai_ProductionGoodsPlans[i];
		if ((prod->flags & 8) != 0) {
			n++;
		}
		if ((prod->flags & 0x10) != 0) {
			n++;
		}
	}
	if (n >= found) {
		n = found;
	}
	if (found == 0 || n == 0) {
		ai_MeisterCollectTrans(e);
		ai_MeisterTrade(e, stk);
		return;
	}

	plan.ent = (int) e;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		prod = &ai_ProductionGoodsPlans[i];
		if (0 != (prod->flags & 0x10)) {
			if ((prod->flags & 0x400) == 0) {
				continue;
			}
			plan.kind = 0x8c;
			plan.entry = (int) prod;
			ai_DispatchMeisterAction(&plan);
			if (ai_MeisterDebugState.owner == e->root && ai_MeisterDebugProdCount < 4) {
				memcpy((char*) WORKSHOP_DISPATCH_SNAPSHOT + ai_MeisterDebugProdCount * 0x58, (void*) plan.entry, 0x58);
				ai_MeisterDebugProdCount++;
			}
		}
		else if ((prod->flags & 8) != 0) {
			plan.kind = 4;
			plan.entry = (int) prod;
			ai_DispatchMeisterAction(&plan);
			if (e->root == ai_MeisterDebugState.owner && ai_MeisterDebugProdCount < 4) {
				memcpy((char*) WORKSHOP_DISPATCH_SNAPSHOT + ai_MeisterDebugProdCount * 0x58, (void*) plan.entry, 0x58);
				ai_MeisterDebugProdCount++;
			}
		}
		else {
			continue;
		}
	}
	ai_MeisterCollectTrans(e);
	ai_MeisterTrade(e, stk);
}
