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
extern int g_100dc3c;
extern char ai_TrackedGoodPlanCounts[];
extern char g_100dc60[];
extern char g_100ddc0[];
extern char ai_TrackedGoodPlanEntries[];
extern unsigned short gm_GameTimeHour;
extern char gm_EntitySlotTable[];

int __cdecl gm_QueryEntities(int, int, int, int, int);
void __cdecl ai_CollectBuildingGoodsPlan(Bld*, int, int);
void __cdecl ai_ManageMeisterWorkers(Bld*);
void __cdecl gm_TryAutoUpgradeBuildingSlots(int, Bld*, int);
void __cdecl ai_RequestAusbauUpgrade(int, Bld*, int);
void __cdecl ai_BuyStallGoods(Bld*);
int __cdecl ai_CanProduceGood(Bld*, PRODUCTION_GOODS_RECORD*, int);
void __cdecl ai_PlanGoodIngredients(Bld*, PRODUCTION_GOODS_RECORD*);
int __cdecl hp_PickWeightedProdItem(int);
int __cdecl gm_FindCityItemHolder(int);
int __cdecl gm_eval_SlotVoll(int, int, int);
int __cdecl gm_RandomMod(unsigned short);
void __cdecl ai_RequestProductionGoods(int);
void __cdecl ai_PlanResourceRestock(Bld*, int);
void __cdecl he_AssignActionSlot(int, int, int, int);
void __cdecl ai_CancelBlockedActions(Bld*, int);
void __cdecl ai_DispatchMeisterAction(Req*);
void __cdecl ai_MeisterCollectTrans(Bld*);
void __cdecl ai_MeisterTrade(Bld*, int);


#if defined(REBREW_GOLD)
#define ENTITY_SCAN_BEGIN 0x770b82
#define ENTITY_SCAN_END 0x7d5f82
#else
#define ENTITY_SCAN_BEGIN 0x7f4ca2
#define ENTITY_SCAN_END 0x85a0a2
#endif

typedef struct Master47de Master47de;

/* Starts the production of the current goods if any producer in the building
 * table can run it in the current town. */
/* ADDRESS: GOLDTL 0x0047e270 */
/* ADDRESS: GOLDDE 0x0046d220 */
void __cdecl ai_UpdateMeisterBuilding(Master47de* master)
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
	int r;
	int n;
	PRODUCTION_GOODS_RECORD* rec;
	char* goods;

	bld = (Bld*) master;
	prod = gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0xff);
	if (prod == 0)
		return;
	craft = gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0x2a);
	if (craft == 0)
		return;
	ai_CollectBuildingGoodsPlan(bld, prod, craft);
	ai_ManageMeisterWorkers(bld);
	gm_TryAutoUpgradeBuildingSlots(craft, bld, 0x4b);
	ai_RequestAusbauUpgrade(craft, bld, 0x19);
	ai_BuyStallGoods(bld);
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		hit = 0;
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id != (int) bld->id)
				continue;
			if (((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].unk_40 >= (int) ((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id].value_036 &&
			    ai_CanProduceGood(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i], 1)) {
				((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].flags |= 8;
				ai_PlanGoodIngredients(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i]);
				bld->id = (unsigned short) ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id;
				hit = 1;
			}
			break;
		}
		bld->f1b4 = bld->f1b4 & 0xfffffeff;
		if (hit)
			goto done;
	}
	else if (!(bld->f1b4 & 0x100)) {
		bld->f1b4 |= 0x100;
		bld->id = 0;
	}
	else if (bld->id != 0) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id != (int) bld->id)
				continue;
			if (((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].unk_40 >= (int) ((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id].value_036 &&
			    ai_CanProduceGood(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i], 1)) {
				((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].flags |= 8;
				ai_PlanGoodIngredients(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i]);
				bld->id = (unsigned short) ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id;
				goto done;
			}
			break;
		}
	}
	if (*(unsigned char*) (((char*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[*(unsigned short*) (bld->x16c + 0x27)]) + 2) == 6) {
		n = hp_PickWeightedProdItem(bld->x16c);
		if (n != 0) {
			for (i = 0; i < 0x20; i++) {
				if (((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id != n)
					continue;
				if ((int) ((Craft*) craft)->x1c < ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].min_1)
					break;
				if ((int) ((Craft*) craft)->x1d < ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].min_2)
					break;
				if (((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].unk_40 < (int) ((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id].value_036)
					break;
				n = gm_FindCityItemHolder(((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id);
				if (n == 0)
					break;
				if (gm_eval_SlotVoll(n, ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id, 1000000) >=
				    (int) ((unsigned short) ((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id].value_036 +
				           ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].unk_3c)) {
					if (!ai_CanProduceGood(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i], 1)) {
						if (ai_CanProduceGood(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i], 0)) {
							ai_PlanGoodIngredients(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i]);
							bld->id = (unsigned short) ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id;
							sprintf(name, "Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
							             ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id]) + 1);
							goto done;
						}
					} else {
						((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].flags |= 8;
						ai_PlanGoodIngredients(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i]);
						bld->id = (unsigned short) ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id;
						sprintf(name, "Produktion von %s starten, da Humanplayer es so will.",
						             ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].goods_id]) + 1);
						goto done;
					}
				}
				break;
			}
		}
	}
	for (i = 0; i < 0x20; i++)
		order[i] = i;
	for (i = 0; i < 0x20; i++) {
		r = gm_RandomMod(0x20) & 0xffff;
		j = order[i];
		order[i] = order[r];
		order[r] = j;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		goods = ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id]);
		if ((((OBJECT_PROTOTYPE *)goods)->kind == 0x17 || ((OBJECT_PROTOTYPE *)goods)->kind == 0x25) && ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].unk_3c >= 5)
			continue;
		if ((int) ((Craft*) craft)->x1c < ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].min_1)
			continue;
		if ((int) ((Craft*) craft)->x1d < ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].min_2)
			continue;
		if (((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].unk_40 < (int) ((OBJECT_PROTOTYPE *)goods)->value_036)
			continue;
		n = gm_FindCityItemHolder(((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id);
		if (n == 0)
			continue;
		if (gm_eval_SlotVoll(n, ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id, 1000000) <
		    (int) ((unsigned short) ((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id].value_036 +
		           ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].unk_3c))
			continue;
		if (!ai_CanProduceGood(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]], 1))
			continue;
		((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].flags |= 8;
		ai_PlanGoodIngredients(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]]);
		bld->id = (unsigned short) ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id;
		sprintf(name, "Produktion von %s starten", ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id]) + 1);
		goto done;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		goods = ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id]);
		if ((((OBJECT_PROTOTYPE *)goods)->kind == 0x17 || ((OBJECT_PROTOTYPE *)goods)->kind == 0x25) && ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].unk_3c >= 5)
			continue;
		if ((int) ((Craft*) craft)->x1c < ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].min_1)
			continue;
		if ((int) ((Craft*) craft)->x1d < ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].min_2)
			continue;
		if (((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].unk_40 < (int) ((OBJECT_PROTOTYPE *)goods)->value_036)
			continue;
		n = gm_FindCityItemHolder(((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id);
		if (n == 0)
			continue;
		if (gm_eval_SlotVoll(n, ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id, 1000000) <
		    (int) ((unsigned short) ((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id].value_036 +
		           ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].unk_3c))
			continue;
		if (!ai_CanProduceGood(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]], 0))
			continue;
		ai_PlanGoodIngredients(bld, &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]]);
		bld->id = (unsigned short) ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id;
		sprintf(name, "Produktion von %s starten obwohl Rohstoffe fehlen", ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[order[i]].goods_id]) + 1);
		goto done;
	}
	bld->id = 0;
done:
	ai_RequestProductionGoods(craft);
	ai_PlanResourceRestock(bld, craft);
	if (ai_MeisterDebugState == bld->x16c) {
		i = 0;
		if (g_100dc38 < 4) {
			do {
				if (i >= ai_ProductionGoodsCount)
					break;
				((PRODUCTION_GOODS_RECORD*) g_100dc60)[g_100dc38] = ((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i];
				for (j = 0; j < 4; j++) {
					if (((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].building_indices[j] >= 0) {
						memcpy(ai_TrackedGoodPlanEntries + (*(int*) (ai_TrackedGoodPlanCounts + g_100dc38 * 4) + g_100dc38 * 4) * 0x40,
							&ai_ResourceRequests[((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].building_indices[j]], 0x40);
						*(int*) (ai_TrackedGoodPlanCounts + g_100dc38 * 4) = *(int*) (ai_TrackedGoodPlanCounts + g_100dc38 * 4) + 1;
					}
				}
				g_100dc38 = g_100dc38 + 1;
				i = i + 1;
			} while (g_100dc38 < 4);
		}
	}
	ai_CancelBlockedActions(bld, 4);
	put.count = 0;
	for (n = ENTITY_SCAN_BEGIN; n < ENTITY_SCAN_END; n += (int)sizeof(ENTITY_RECORD)) {
		if (*(unsigned char*) (n + 6) <= 0)
			continue;
		if (*(unsigned short*) (n - 2) == 0xffff)
			continue;
		if (*(unsigned char*) n == 0xa)
			continue;
		if (*(int*) (n + 0x16a) != bld->x16c)
			continue;
		if (*(unsigned char*) (n + 0x163) == 0)
			continue;
		if (*(int*) (n + 0x182) == 0)
			continue;
		if (*(int*) (*(int*) (n + 0x182) + 0x2c) != *(int*) (*(int*) (n + 0x16a) + 1))
			continue;
		he_AssignActionSlot(bld->x16c, 0, (int) *(unsigned short*) (n - 2), 0);
		put.count = put.count + 1;
	}
	if (ai_MeisterDebugState == bld->x16c)
		g_100dc34 = put.count;
	put.flags = 0;
	if (ai_ProductionGoodsCount > 0) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			rec = &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i];
			if (rec->flags & 8)
				put.flags = put.flags + 1;
			if (rec->flags & 0x10)
				put.flags = put.flags + 1;
		}
	}
	if (put.flags >= put.count)
		put.flags = put.count;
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
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i].flags & 8) {
			put.kind = 4;
			put.rec = (int) &((PRODUCTION_GOODS_RECORD*) ai_ProductionGoodsPlans)[i];
			ai_DispatchMeisterAction(&put);
			if (ai_MeisterDebugState == bld->x16c && g_100dc3c < 4) {
				((PRODUCTION_GOODS_RECORD*) g_100ddc0)[g_100dc3c] = *(PRODUCTION_GOODS_RECORD*) put.rec;
				g_100dc3c = g_100dc3c + 1;
			}
		}
	}
	ai_MeisterCollectTrans(bld);
	ai_MeisterTrade(bld, craft);
}
unsigned char _dpad_100dc40[736];
