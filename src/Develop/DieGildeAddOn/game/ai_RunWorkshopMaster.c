#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#pragma intrinsic(memcpy)

/* Entity record handed to the production planner (fields used here only). */
typedef struct {
	char pad0[0x16c];
	int root;			/* +0x16c, production building object */
	char pad170[0x44];
	int flags;			/* +0x1b4 */
	char pad1b8[4];
	unsigned short item;		/* +0x1bc */
} AI_MASTER_ENTITY;

/* SIZE 0x58, production entry */
#include "production_goods.h"


/* SIZE 0x40, resource entry */
typedef struct {
	int id;				/* +0x00 */
	char pad04[0x34];
	int flags;			/* +0x38 */
} Res483f20;

/* Start request handed to ai_DispatchMeisterAction. */
typedef struct {
	int kind;			/* +0x00 */
	int ent;			/* +0x04 */
	int entry;			/* +0x08 */
} AI_MEISTER_PLAN;

extern char* lpObjektePROT;			/* entity type table, entry stride 0x41 */
#include "Develop/DieGildeAddOn/game/entity_record.h"

extern int ai_ProductionGoodsCount;			/* production entry count */
extern char g_100b0c4[];		/* resource entry table, stride 0x40 */
extern int ai_ResourceCount;			/* resource entry count */
extern char g_100b0e8[];
extern int ai_MeisterDebugState;			/* owner production building */
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern int ai_MeisterDebugProdCount;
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
#include "Develop/DieGildeAddOn/game/he_action.h"
void ai_MeisterCollectTrans(AI_MASTER_ENTITY*);
void ai_MeisterTrade(AI_MASTER_ENTITY*, void*);
void ai_DispatchMeisterAction(AI_MEISTER_PLAN*);
int wsprintfA(char*, char*, ...);

#define type_entry(id) (((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[(id)]))
#define slot_at(id) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[(id)])

#if defined(REBREW_GOLD)
#define WORKSHOP_GOODS_END 0xf89540
#define WORKSHOP_FMT_PRIMARY 0x5ff01c
#define WORKSHOP_FMT_FALLBACK 0x5ff058
#define WORKSHOP_FMT_RANDOM_PRIMARY 0x5ff000
#define WORKSHOP_FMT_RANDOM_FALLBACK 0x5fefcc
#define WORKSHOP_GOODS_SNAPSHOT 0xf895e0
#define WORKSHOP_RESOURCE_SNAPSHOT 0xf898a0
#define WORKSHOP_RESOURCE_BASE 0xf86a40
#define WORKSHOP_DISPATCH_SNAPSHOT 0xf89740
#elif defined(REBREW_GOLDDE)
#define WORKSHOP_GOODS_END 0xfb5700
#define WORKSHOP_FMT_PRIMARY 0x6282d8
#define WORKSHOP_FMT_FALLBACK 0x628310
#define WORKSHOP_FMT_RANDOM_PRIMARY 0x6282bc
#define WORKSHOP_FMT_RANDOM_FALLBACK 0x628288
#define WORKSHOP_GOODS_SNAPSHOT 0xfb57a0
#define WORKSHOP_RESOURCE_SNAPSHOT 0xfb5a60
#define WORKSHOP_RESOURCE_BASE 0xfb2c00
#define WORKSHOP_DISPATCH_SNAPSHOT 0xfb5900
#else
#define WORKSHOP_GOODS_END 0x100dbc0
#define WORKSHOP_FMT_PRIMARY 0x67dcc0
#define WORKSHOP_FMT_FALLBACK 0x67dc88
#define WORKSHOP_FMT_RANDOM_PRIMARY 0x67dc6c
#define WORKSHOP_FMT_RANDOM_FALLBACK 0x67dc38
#define WORKSHOP_GOODS_SNAPSHOT 0x100dc60
#define WORKSHOP_RESOURCE_SNAPSHOT 0x100df20
#define WORKSHOP_RESOURCE_BASE 0x100b0c0
#define WORKSHOP_DISPATCH_SNAPSHOT 0x100ddc0
#endif

/* Runs the start preconditions and returns ai_CanProduceGood's answer. */
static __inline int can_start(AI_MASTER_ENTITY* e, OBJECT_INSTANCE* rec, PRODUCTION_GOODS_RECORD* p, int human)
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
	if (((OBJECT_PROTOTYPE *)type)->value_036 > p->capacity) {
		return 0;
	}
	obj = gm_FindCityItemHolder(p->goods_id);
	if (obj == 0) {
		return 0;
	}
	amount = gm_eval_SlotVoll(obj, p->goods_id, 1000000);
	if (amount < ((OBJECT_PROTOTYPE *)type_entry(p->goods_id))->value_036 + p->stock) {
		return 0;
	}
	return ai_CanProduceGood(e, p, human);
}

static __inline void start_production(AI_MASTER_ENTITY* e, PRODUCTION_GOODS_RECORD* p, char* fmt, char* msg)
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
/* ADDRESS: GOLDDE 0x00472ed0 */
void ai_RunWorkshopMaster(Master47de* master)
{
	AI_MASTER_ENTITY* e;
	PRODUCTION_GOODS_RECORD* prod;
	PRODUCTION_GOODS_RECORD* scan;
	Res483f20* res;
	AI_MEISTER_PLAN plan;
	char* slot;
	char* type;
	char* p;
	void* stk;
	void* rec;
	void* obj;
	int amt;
	int order[0x20];
	char msg[0x100];
	int built;
	int found;
	int i;
	int k;
	int r;
	int t;
	int n;
	int id;
	unsigned short hour;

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
	hour = gm_GameTimeHour;
	if (hour == 8 || hour == 0xd) {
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
						goto after_start;
					}
					break;
				}
			}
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
	e->flags &= ~0x100;
	if (found) {
		goto after_start;
	}

next_phase:
	if (*(char*) ((char*) gm_EntitySlotTable + *(unsigned short*) ((char*) e->root + 0x27) * 0x21c + 2) == 6 &&
		(id = hp_PickWeightedProdItem(e->root)) != 0) {
		scan = ai_ProductionGoodsPlans;
		i = 0;
		do {
			if (scan->goods_id == id) {
				prod = &ai_ProductionGoodsPlans[i];
				if (((OBJECT_INSTANCE*) stk)->f_1c.u8[0] < prod->min_1) {
					goto random_phase;
				}
				if (((OBJECT_INSTANCE*) stk)->f_1c.u8[1] < prod->min_2) {
					goto random_phase;
				}
				if (prod->capacity < ((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->value_036) {
					goto random_phase;
				}
				obj = gm_FindCityItemHolder(prod->goods_id);
				if (obj == 0) {
					goto random_phase;
				}
				amt = gm_eval_SlotVoll(obj, prod->goods_id, 1000000);
				if (amt < ((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->value_036 + prod->stock) {
					goto random_phase;
				}
				if (ai_CanProduceGood(e, prod, 1) == 0) {
					if (ai_CanProduceGood(e, prod, 0) == 0) {
						goto random_phase;
					}
					ai_PlanGoodIngredients(e, prod);
					e->item = prod->goods_id;
					wsprintfA(msg, (char*) WORKSHOP_FMT_PRIMARY, type_entry(prod->goods_id) + 1);
					goto after_start;
				}
				prod->flags |= 8;
				ai_PlanGoodIngredients(e, prod);
				e->item = prod->goods_id;
				wsprintfA(msg, (char*) WORKSHOP_FMT_FALLBACK, type_entry(prod->goods_id) + 1);
				goto after_start;
			}
			scan = (PRODUCTION_GOODS_RECORD*) ((char*) scan + 0x58);
			i++;
		} while ((int) scan < (int) WORKSHOP_GOODS_END);
	}

random_phase:
	for (i = 0; i < 0x20; i++) {
		order[i] = i;
	}
	for (i = 0; i < 0x20; i++) {
		r = gm_RandomMod(0x20) & 0xffff;
		t = order[i];
		order[i] = order[r];
		order[r] = t;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		prod = &ai_ProductionGoodsPlans[order[i]];
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x400) != 0) {
			continue;
		}
		if ((*(char*) type_entry(prod->goods_id) == 0x17 || *(char*) type_entry(prod->goods_id) == 0x25) &&
			prod->stock >= 5) {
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
		obj = gm_FindCityItemHolder(prod->goods_id);
		if (obj == 0) {
			continue;
		}
		amt = gm_eval_SlotVoll(obj, prod->goods_id, 1000000);
		if (amt < ((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->value_036 + prod->stock) {
			continue;
		}
		if (ai_CanProduceGood(e, prod, 1) == 0) {
			continue;
		}
		ai_ProductionGoodsPlans[order[i]].flags |= 8;
		ai_PlanGoodIngredients(e, &ai_ProductionGoodsPlans[order[i]]);
		e->item = ai_ProductionGoodsPlans[order[i]].goods_id;
		wsprintfA(msg, (char*) WORKSHOP_FMT_RANDOM_PRIMARY, type_entry(ai_ProductionGoodsPlans[order[i]].goods_id) + 1);
		goto after_start;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		prod = &ai_ProductionGoodsPlans[order[i]];
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x400) != 0) {
			continue;
		}
		if ((*(char*) type_entry(prod->goods_id) == 0x17 || *(char*) type_entry(prod->goods_id) == 0x25) &&
			prod->stock >= 5) {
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
		obj = gm_FindCityItemHolder(prod->goods_id);
		if (obj == 0) {
			continue;
		}
		amt = gm_eval_SlotVoll(obj, prod->goods_id, 1000000);
		if (amt < ((OBJECT_PROTOTYPE*) type_entry(prod->goods_id))->value_036 + prod->stock) {
			continue;
		}
		if (ai_CanProduceGood(e, prod, 0) != 0) {
			ai_PlanGoodIngredients(e, &ai_ProductionGoodsPlans[order[i]]);
			e->item = ai_ProductionGoodsPlans[order[i]].goods_id;
			wsprintfA(
				msg,
				(char*) WORKSHOP_FMT_RANDOM_FALLBACK,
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
	for (i = 0; i < ai_ResourceCount; i++) {
		res = (Res483f20*) ((char*) g_100b0c4 + i * 0x40);
		if ((res->flags & 0x400) != 0 && (res->flags & 0x10) != 0 && res->id >= 0) {
			ai_ProductionGoodsPlans[res->id].flags |= 0x10;
		}
	}

	i = 0;
	if (ai_MeisterDebugState == e->root && ai_TrackedGoodPlanCount < 4) {
		prod = ai_ProductionGoodsPlans;
		do {
			if (i >= ai_ProductionGoodsCount) {
				break;
			}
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
			i++;
			prod = (PRODUCTION_GOODS_RECORD*) ((char*) prod + 0x58);
		} while (ai_TrackedGoodPlanCount < 4);
	}

	ai_CancelBlockedActions(e, 4);

	built = 0;
	for (slot = gm_EntitySlotTable; slot < (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[0x300];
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
		built++;
	}
	if (ai_MeisterDebugState == e->root) {
		ai_MeisterHelperCount = built;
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
	if (n >= built) {
		n = built;
	}
	if (built == 0 || n == 0) {
		ai_MeisterCollectTrans(e);
		ai_MeisterTrade(e, rec);
		return;
	}

	plan.ent = (int) e;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			if ((ai_ProductionGoodsPlans[i].flags & 0x400) == 0) {
				continue;
			}
			plan.kind = 0x8c;
			plan.entry = (int) &ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction(&plan);
		}
		else if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			plan.kind = 4;
			plan.entry = (int) &ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction(&plan);
		}
		else {
			continue;
		}
		if (ai_MeisterDebugState == e->root && ai_MeisterDebugProdCount < 4) {
			memcpy(
				(char*) WORKSHOP_DISPATCH_SNAPSHOT + ai_MeisterDebugProdCount * 0x58,
				&ai_ProductionGoodsPlans[i],
				0x58
			);
			ai_MeisterDebugProdCount++;
		}
	}
	ai_MeisterCollectTrans(e);
	ai_MeisterTrade(e, rec);
}
