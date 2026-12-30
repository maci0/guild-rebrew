/* clang-format off */
#include <stdio.h>
#include "Units/d3/d3_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include <stdlib.h>
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/ai_supply_candidate.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/command/command_ids.h"
#endif

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/client_table_names.h"
#include "Develop/DieGildeAddOn/game/crime_grid_fields.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/gm_slot_table_kind.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_envelope.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/plant_info.h"
#include "Develop/DieGildeAddOn/game/production_goods.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
/* clang-format on */

int ai_MeisterTradeAbortFlag;
void* ai_TradeCartList[16];

#if !defined(REBREW_GOLD)

/* Module globals */
int ai_DispatchedTradeCount = 0;
#endif

/* External function declarations */
void cm_BeginPacketFieldDelta(char*, int);
void cm_RequestChangeAttribute(void);
void cm_RequestClearLagerslot(int, int);
void cm_RequestMoveCredits(int, int, char, int);
int cm_SendChainRecordLookup(
	int entity_id,
	char grid_x,
	char grid_y,
	int plant_type_id,
	char lookup_mode,
	int action_serial
);
void cm_SendCopyEntityData(void*);
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
#endif
float eval_ObjektPreis2Credits(int id, int pct);
int gm_AccumulateTyped2(void*);
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void gm_AddTime(void* clock, int hours, int minutes, int seconds);
#endif
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
int gm_CalcEntityInventoryStats(void*, void*);
#endif
int gm_CalcOwnerAndStockValue(void*, int);
#if !defined(REBREW_GOLDDETL)
int gm_CalculateGebaeudeValue(int, int);
#endif
int ai_IsMeister(void* e);
#if !defined(REBREW_GOLDDETL)
int gm_CheckBuildingCategoryForItem(void*, int);
#endif
int gm_CheckEntityType(void* e);
#if !defined(REBREW_GOLDDETL)
int gm_CollectBuildingStock(void* o, void* out, int producers);
char* gm_FindBuildingPrimarySlot(void*);
#endif
char* gm_FindCityItemHolder(int who);
void* gm_FindNextFilteredEntity(void);
#if !defined(REBREW_GOLDDETL)
char* gm_FindObjektById(int id);
char* gm_FindSlotById(int a, int b);
int gm_GetBuildingTechEffect(void*, int, int);
#endif
int gm_GetBuildingTypeCategory(int building_type);
#if !defined(REBREW_GOLDDETL)
int gm_GetEntityMood(void* e);
#endif
int gm_GetEntityRelation(int, int);
#if !defined(REBREW_GOLDDETL)
float gm_GetHireWage(void*, int, int, int);
#endif
int gm_GetMsgField(void* msg, void* pkt);
#if !defined(REBREW_GOLDDETL)
int gm_GetMsgObjektField(void* msg, int obj_id);
#endif
float gm_GetSeasonPrice(int id, unsigned char k);
int gm_GetStorageSlotCapacity(void* pkt, int item_id);
#if !defined(REBREW_GOLDDETL)
WEAPON_SPEC* cmb_GetWeaponDesc(int);
#endif
void* gm_fn_Objekt(void);
int sim_Supermap2Tile(int, int*, int*);
void* gm_ff_Objekt(int container_id, int arg_count, ...);
#if !defined(REBREW_GOLDDETL)
int gm_QueryEntitySum(int, char);
#endif
double gm_RandomFloat01(void);
unsigned short gm_RandomMod(int n);
void* gm_SearchTable67(int id);
char* gm_SetupEntityQuery(void*);
void* gm_StartFilteredEntitySearch(int arg_count, ...);
int gm_eval_SlotVoll(void* a, int b, int c);
#if !defined(REBREW_GOLDDETL)
void gv_AssignGraveyardField(void* o);
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
unsigned char* gv_FindLowestCostSlot(void* e, unsigned char lim);
#endif
#if !defined(REBREW_GOLDDETL)
int ai_eval_CurrentTransporterCount(void);
#endif
int he_HasNoActiveAction0x62(void* b);
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void he_MessageBoxQuickjump(int a, int b, void* text, int c, int d, int e, int f, int g, int h);
#endif
void* he_ff_Handlung(int n, ...);
void* he_fn_Handlung(void);
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
float hp_GetProdSellPriceFactor(void* a);
#endif
int hp_PickWeightedProdItem(int);
int init_GetGebaeudeUniverse(void*);
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void io_sprintf(void* out, int id, ...);
#endif
int plt_PlantEntryValid(int, unsigned int, unsigned int, int);
char* plt_GetInfo(int);

/* ================================================================ */
/* [1] ai_CalcMeister.c (0x0047de50) */
/* ================================================================ */
#pragma pack(push, 1)
/* SIZE 0x29 */
typedef struct {
	unsigned char office;
	char pad1[4];
	char name[0x22];
	unsigned short owner;
} AI_MEISTER_BLD_VIEW;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x24c];
} AI_MEISTER_OFFICE_VIEW;
#pragma pack(pop)

/* SIZE 0x21c */
typedef struct {
	char pad0[0x21c];
} AI_MEISTER_ENT_VIEW;

/* SIZE 0x1bc */
typedef struct AI_MEISTER_CTX {
	unsigned short id;
	char pad2[0x2e];
	char name[0x13c];
	AI_MEISTER_BLD_VIEW* bld;
	char pad170[0x44];
	unsigned char flags;
	char pad1b5[3];
	int budget;
} AI_MEISTER_CTX;

/* Module forward declarations */
struct AI_WORKER_FLAG_ENTITY;
struct AI_TRAIN_MEISTER_ENTITY;
struct AI_TRAIN_WORKER_ENTITY;
struct WORKER_RECOVERY_UNIT;
void ai_CalcMeister(char* ent);
void ai_PlanResourceRestock(int building, char* pkt);
void ai_ClearUnusedPlannedStorage(OBJECT_INSTANCE* x);
void ai_CalcMeisterHandwerk(AI_MEISTER_CTX* master);
void ai_CalcMeisterKraut(AI_MEISTER_CTX* master);
void ai_CalcMeisterMine(ENTITY_SLOT* meister);
void ai_CalcMeisterWache(AI_MEISTER_CTX* master);
int ai_CalcAngriff(ENTITY_SLOT* attackerRec, int free_hits);
void ai_CalcMeisterDiebe(ENTITY_SLOT* meister);
void ai_CalcMeisterRaeuber(AI_MEISTER_CTX* master);
void ai_CalcMeisterBank(AI_MEISTER_CTX* master);
void ai_CalcMeisterFern(char* meister);
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void ai_StartGrabpflege(char* obj);
void ai_ClearWorkerAiFlag(struct AI_WORKER_FLAG_ENTITY* entity);
#endif
void ai_PlanMasterProduction(AI_MEISTER_CTX* master);
void ai_RunWorkshopMaster(AI_MEISTER_CTX* master);
void ai_CollectBuildingGoodsPlan(ENTITY_SLOT* entity, OBJECT_INSTANCE* prod, char* craft);
void ai_CollectGoodsResources(ENTITY_SLOT* a, char* b);
void ai_BuildFernTradeLists(void* actorArg, char* buildingPtr, int skipSell);
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void ai_CalcProductionGoodProfit(PRODUCTION_GOODS_RECORD* good);
#endif
int ai_CanProduceGood(char* building, int* goods_plan, int stock_only);
int ai_PlanGoodIngredients(char* actor, int* goodsPlan);
void ai_PlanMeisterSupplies(ENTITY_RECORD* entity, unsigned int unused, int budget);
void ai_ManageMeisterWorkers(ENTITY_SLOT* meister);
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void ai_TryHireWorker(ENTITY_SLOT* e);
#endif
void ai_MeisterUpgrades(ENTITY_SLOT* actor);
void ai_MeisterLagerBauen(char* building, ENTITY_SLOT* owner, int chance);
void ai_RequestAusbauUpgrade(char* slot, ENTITY_SLOT* entity, int chance);
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void ai_CountProductionGoodsKinds(int* ca, int* cb, PRODUCTION_GOODS_RECORD* n);
#endif
void ai_CancelBlockedActions(ENTITY_SLOT* workshop_entity, int action_kind);
void ai_DispatchMeisterAction(int* actionCtx_);
int ai_PickWorkersForTraining(struct AI_TRAIN_MEISTER_ENTITY* meister);
#if !defined(REBREW_GOLD)
int ai_FlagWorkerTrainingNeeded(struct AI_TRAIN_WORKER_ENTITY* e);
#endif
void ai_PostWorkerTraining(struct WORKER_RECOVERY_UNIT* meister);
#if !defined(REBREW_GOLD)
void ai_SendAction0x8f(char* e);
#endif
void ai_ArmMeisterWorkers(char* meister_entity, char* supply_slot);
void ai_MeisterCollectTrans(ENTITY_SLOT* e);
#if !defined(REBREW_GOLD)
void ai_RepairMeisterObjects(ENTITY_SLOT* e);
#endif
int ai_MeisterTrade(ENTITY_SLOT* besitzer, OBJECT_INSTANCE* anfrage);
int ai_MeisterTradeAllgemein(ENTITY_SLOT* besitzer, OBJECT_INSTANCE* anfrage);
int ai_MeisterTradeFernEinkauf(void* meisterArg, void* warehouseArg);
int ai_MeisterTradeFernEinkaufByRecipe(void* oArg, void* reqArg);

/* ADDRESS: GOLDDETL 0x0046ce00 */
/* ADDRESS: GOLDDE 0x0047e990 */
void ai_CalcMeister(char* ent)
{
	AI_MEISTER_CTX* m = (AI_MEISTER_CTX*) ent;
	char buf[0x100];
	unsigned char k;

	if ((*(GAME_TIMESTAMP*) &gm_ClockTimestampNow).hour < 6 ||
		((*(GAME_TIMESTAMP*) &gm_ClockTimestampNow).hour == 6 &&
		 (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow).minute < 30)) {
		return;
	}
	if (ai_IsMeister((char*) m) == 0) {
		return;
	}
	if (!(m->flags & 1)) {
		return;
	}
	if (m == (AI_MEISTER_CTX*) ai_GearData.ai_CurrentMeisterBuilding) {
		sprintf(
			buf,
			"Evaluation von Meister %s in %s beginnt...",
			((AI_MEISTER_CTX*) ai_GearData.ai_CurrentMeisterBuilding)->name,
			((AI_MEISTER_CTX*) ai_GearData.ai_CurrentMeisterBuilding)->bld->name
		);
		sprintf(buf, "Aktuelles Budget: %li", ((AI_MEISTER_CTX*) ai_GearData.ai_CurrentMeisterBuilding)->budget);
		sprintf(
			buf,
			"Tats\xe4"
			"chlich verf\xfcgbares Budget: %li",
			gm_AccumulateTyped2(&((AI_MEISTER_ENT_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[m->bld->owner])
		);
	}
	if (m->bld->owner == m->id) {
		m->budget = gm_AccumulateTyped2(m);
	}
	if (m->bld == ((AI_MEISTER_BLD_VIEW*) d2_VisitedBuilding) ||
		m->bld == ((AI_MEISTER_BLD_VIEW*) d2_InteriorBuilding)) {
		ai_Storage.ai_MeisterDebugState.owner = (char*) m->bld;
		(*(AI_MEISTER_CTX**) ((char*) &ai_Storage.ai_MeisterDebugState + 0x8)) = m;
		(*(AI_MEISTER_ENT_VIEW**) ((char*) &ai_Storage.ai_MeisterDebugState + 0xc)) =
			&((AI_MEISTER_ENT_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[m->bld->owner];
		(*(int*) ((char*) &ai_Storage.ai_MeisterDebugState + 0x10)) = m->budget;
	}
	if (gm_GetBuildingTypeCategory(m->bld->office) == 1 || gm_GetBuildingTypeCategory(m->bld->office) == 4) {
		k = ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[m->bld->office].category;
		if (k == 0xe || k == 8 || k == 0x20) {
			ai_CalcMeisterKraut(m);
		}
		else if (k == 0x1d) {
			ai_PlanMasterProduction(m);
		}
		else if (k == 0x1f) {
			ai_RunWorkshopMaster(m);
		}
		else {
			ai_CalcMeisterHandwerk(m);
		}
	}
	else if (gm_GetBuildingTypeCategory(m->bld->office) == 2) {
		ai_CalcMeisterMine((ENTITY_SLOT*) m);
	}
	else {
		k = ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[m->bld->office].category;
		if (k == 0x13) {
			ai_CalcMeisterWache(m);
		}
		else if (k == 4) {
			ai_CalcMeisterDiebe((ENTITY_SLOT*) m);
		}
		else if (k == 0x10) {
			ai_CalcMeisterRaeuber(m);
		}
		else if (k == 5) {
			ai_CalcMeisterBank(m);
		}
		else if (k == 9) {
			ai_CalcMeisterFern((char*) m);
		}
	}
}

/* ================================================================ */
/* [2] ai_PlanResourceRestock.c (0x0047e0e0) */
/* ================================================================ */
typedef struct Ware {
	unsigned short id;
	char pad2[0x1a];
	int unit;
} Ware;

/* ADDRESS: GOLD 0x0047ec10 */
/* ADDRESS: GOLDTL 0x0047e0e0 */
/* ADDRESS: GOLDDETL 0x0046d090 */
/* ADDRESS: GOLDDE 0x0047ec20 */
void ai_PlanResourceRestock(int building, char* pkt)
{
	float ratio;
	char* town;
	Ware* w;
	int want;
	int i;

	for (i = 0; i < ai_SupplyReqLen; i++) {
		if ((ai_MeisterReqTables.ai_ResourceRequests[i].flags & 0x20) == 0 &&
			(ai_MeisterReqTables.ai_ResourceRequests[i].flags & 0x200) == 0 &&
			ai_MeisterReqTables.ai_ResourceRequests[i].allocated == 0 &&
			ai_MeisterReqTables.ai_ResourceRequests[i].stock <
				gm_GetStorageSlotCapacity(pkt, ai_MeisterReqTables.ai_ResourceRequests[i].goods_id) / 4) {
			ratio = gm_GetSeasonPrice(ai_MeisterReqTables.ai_ResourceRequests[i].goods_id, gm_ActiveTownIndex) /
					eval_ObjektPreis2Credits(ai_MeisterReqTables.ai_ResourceRequests[i].goods_id, 100);
			if (ratio < 0.8f) {
				ai_MeisterReqTables.ai_ResourceRequests[i].supplier = 0;
				want = ((1.0f - ratio) * ai_MeisterReqTables.ai_ResourceRequests[i].capacity);
				ai_MeisterReqTables.ai_ResourceRequests[i].requested = want;
				if (want >= ai_MeisterReqTables.ai_ResourceRequests[i].capacity) {
					want = ai_MeisterReqTables.ai_ResourceRequests[i].capacity;
				}
				ai_MeisterReqTables.ai_ResourceRequests[i].requested = want;
				town = gm_FindCityItemHolder(ai_MeisterReqTables.ai_ResourceRequests[i].goods_id);
				if (town != 0) {
					w = gm_ff_Objekt(
						((OBJECT_INSTANCE*) town)->children,
						1,
						0,
						ai_MeisterReqTables.ai_ResourceRequests[i].goods_id
					);
					if (w != 0) {
						if (gm_GetMsgField(town, w) -
								(int) ((unsigned int) (gm_GetStorageSlotCapacity(town, w->id) * w->unit) >> 2) >=
							5) {
							ai_MeisterReqTables.ai_ResourceRequests[i].supplier = gm_MarketEntity;
						}
					}
				}
			}
		}
	}
}

/* ================================================================ */
/* [3] ai_RequestProductionGoods.c (0x0047e220) */
/* ================================================================ */
/* SIZE 0x58 */

/* ADDRESS: GOLDTL 0x0047e220 */
/* ADDRESS: GOLDDETL 0x0046d1d0 */
/* ADDRESS: GOLDDE 0x0047ed60 */
void ai_ClearUnusedPlannedStorage(OBJECT_INSTANCE* x)
{
	int i;

	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].stock == 0 &&
			(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) == 0) {
			cm_RequestClearLagerslot(x->entity_id.s32, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id);
		}
	}
}

/* ================================================================ */
/* [4] ai_CalcMeisterHandwerk.c (0x0047e270) */
/* ================================================================ */
/*
 * Production start for one building: probes the two crafting slots, resolves the goods record, then
 * walks the building table in random order for a producer that can start.
 */

typedef struct {
	char pad0[0x16c];
	int building_context; /* +0x16c: shared building state */
	char pad170[0x1b4 - 0x170];
	int production_flags; /* +0x1b4: selection flags */
	int pad1b8;
	unsigned short selected_goods_id; /* +0x1bc: current goods record id */
} Bld;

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
	OBJECT_INSTANCE* store;    /* +0x10 */
	int flagged_plan_count;    /* +0x14: flagged record count */
	int eligible_worker_count; /* +0x18: scanned record count */
	int x1c;                   /* +0x1c */
	int x20;                   /* +0x20 */
} Req;                         /* 0x24 */

/* Starts the production of the current goods if any producer in the building
 * table can run it in the current town. */

/* ADDRESS: GOLDTL 0x0047e270 */
/* ADDRESS: GOLDDETL 0x0046d220 */
/* ADDRESS: GOLDDE 0x0047edb0 */
void ai_CalcMeisterHandwerk(AI_MEISTER_CTX* master)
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
	int found;

	bld = (Bld*) master;
	prod = (int) gm_ff_Objekt(*(int*) (bld->building_context + 0x5d), 2, 6, 0, 0xff);
	if (!prod) {
		return;
	}
	craft = (int) gm_ff_Objekt(*(int*) (bld->building_context + 0x5d), 2, 6, 0, 0x2a);
	if (!craft) {
		return;
	}
	ai_CollectBuildingGoodsPlan((ENTITY_SLOT*) bld, (OBJECT_INSTANCE*) prod, (char*) craft);
	ai_ManageMeisterWorkers((ENTITY_SLOT*) bld);
	ai_MeisterLagerBauen((char*) craft, (ENTITY_SLOT*) bld, 0x4b);
	ai_RequestAusbauUpgrade((char*) craft, (ENTITY_SLOT*) bld, 0x19);
	ai_MeisterUpgrades((ENTITY_SLOT*) bld);
	found = 0;
	if ((*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 8 &&
		(*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 0xd) {
		for (i = 0; i < ai_GoodsPlanCount; i++) {
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id != (int) bld->selected_goods_id) {
				continue;
			}
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
						.value_036 &&
				ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1)) {
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
				ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
				bld->selected_goods_id = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
				found = 1;
			}
			break;
		}
		bld->production_flags &= ~0x100;
	}
	else if (!(bld->production_flags & 0x100)) {
		bld->production_flags |= 0x100;
		bld->selected_goods_id = 0;
	}
	else if (bld->selected_goods_id) {
		for (i = 0; i < ai_GoodsPlanCount; i++) {
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id != (int) bld->selected_goods_id) {
				continue;
			}
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
						.value_036 &&
				ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1)) {
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
				ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
				bld->selected_goods_id = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
				found = 1;
			}
			break;
		}
	}
	if (found) {
		goto done;
	}
	if ((
			(ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[*(unsigned short*) (bld->building_context + 0x27)]
			.entity_state.u8 == 6) {
		n = hp_PickWeightedProdItem(bld->building_context);
		if (n) {
			for (i = 0; i < 0x20; i++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id != n) {
					continue;
				}
				if ((int) ((Craft*) craft)->craft_value_1 < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_1) {
					break;
				}
				if ((int) ((Craft*) craft)->craft_value_2 < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_2) {
					break;
				}
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity <
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
						.value_036) {
					break;
				}
				n = (int) gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id);
				if (n == 0) {
					break;
				}
				if (gm_eval_SlotVoll((void*) n, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id, 1000000) >=
					((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
						 .value_036 +
					 ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].stock)) {
					if (!ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1)) {
						if (ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 0)) {
							ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
							bld->selected_goods_id = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
							sprintf(
								name,
								"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
								((char*) &((
									(OBJECT_PROTOTYPE*) lpObjektePROT
								)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])) +
									1
							);
							found = 1;
						}
					}
					else {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
						ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
						bld->selected_goods_id = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
						sprintf(
							name,
							"Produktion von %s starten, da Humanplayer es so will.",
							((char*) &(((OBJECT_PROTOTYPE*)
											lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])) +
								1
						);
						goto done;
					}
				}
				break;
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
		r = gm_RandomMod(0x20) & 0xffff;
		j = order[i];
		order[i] = order[r];
		order[r] = j;
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
					 .kind == 0x17 ||
			 (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
					 .kind == 0x25) &&
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			continue;
		}
		if ((int) ((Craft*) craft)->craft_value_1 < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_1) {
			continue;
		}
		if ((int) ((Craft*) craft)->craft_value_2 < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_2) {
			continue;
		}
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].capacity <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
				.value_036) {
			continue;
		}
		n = (int) gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id);
		if (n == 0) {
			continue;
		}
		if (gm_eval_SlotVoll((void*) n, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) <
			((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
				 .value_036 +
			 ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock)) {
			continue;
		}
		if (!ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]], 1)) {
			continue;
		}
		ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].flags |= 8;
		ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]]);
		bld->selected_goods_id = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id;
		sprintf(
			name,
			"Produktion von %s starten",
			((char*) &(
				((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id]
			)) + 1
		);
		goto done;
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
					 .kind == 0x17 ||
			 (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
					 .kind == 0x25) &&
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			continue;
		}
		if ((int) ((Craft*) craft)->craft_value_1 < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_1) {
			continue;
		}
		if ((int) ((Craft*) craft)->craft_value_2 < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_2) {
			continue;
		}
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].capacity <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
				.value_036) {
			continue;
		}
		n = (int) gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id);
		if (n == 0) {
			continue;
		}
		if (gm_eval_SlotVoll((void*) n, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) <
			((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
				 .value_036 +
			 ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock)) {
			continue;
		}
		if (!ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]], 0)) {
			continue;
		}
		ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]]);
		bld->selected_goods_id = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id;
		sprintf(
			name,
			"Produktion von %s starten obwohl Rohstoffe fehlen",
			((char*) &(
				((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id]
			)) + 1
		);
		goto done;
	}
	bld->selected_goods_id = 0;
done:
	ai_ClearUnusedPlannedStorage((OBJECT_INSTANCE*) craft);
	ai_PlanResourceRestock((int) bld, (char*) craft);
	if (ai_Storage.ai_MeisterDebugState.owner == (char*) bld->building_context) {
		for (i = 0; ai_Storage.ai_MeisterDebugState.tracked_count < 4 && i < ai_GoodsPlanCount; i++) {
			*(
				 PRODUCTION_GOODS_RECORD*
			) ai_Storage.ai_MeisterDebugState.tracked[ai_Storage.ai_MeisterDebugState.tracked_count] =
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
			for (j = 0; j < 4; j++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j] >= 0) {
					ai_Storage.ai_MeisterDebugState.entries
						[ai_Storage.ai_MeisterDebugState.entry_counts[ai_Storage.ai_MeisterDebugState.tracked_count] +
						 ai_Storage.ai_MeisterDebugState.tracked_count * 4] =
						ai_MeisterReqTables
							.ai_ResourceRequests[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j]];
					ai_Storage.ai_MeisterDebugState.entry_counts[ai_Storage.ai_MeisterDebugState.tracked_count]++;
				}
			}
			ai_Storage.ai_MeisterDebugState.tracked_count++;
		}
	}
	ai_CancelBlockedActions((ENTITY_SLOT*) bld, 4);
	put.eligible_worker_count = 0;
	for (i = 0; i < 768; i++) {
		if (((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].health.u8 > 0 &&
			((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_index.u16 != 0xffff &&
			((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_state.u8 != 0xa &&
			((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].home_building.s32 == bld->building_context &&
			((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].role_id.u8 != 0 &&
			((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].character_instance.s32 != 0 &&
			*(int*) (((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].character_instance.s32 + 0x2c) ==
				*(int*) (((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].home_building.s32 + 1)) {
			((void (*)(int, int, int, int)) he_AssignActionSlot)(
				bld->building_context,
				0,
				((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_index.u16,
				0
			);
			put.eligible_worker_count++;
		}
	}
	if (ai_Storage.ai_MeisterDebugState.owner == (char*) bld->building_context) {
		ai_Storage.ai_MeisterDebugState.helper_count = put.eligible_worker_count;
	}
	put.flagged_plan_count = 0;
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) {
			put.flagged_plan_count++;
		}
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x10) {
			put.flagged_plan_count++;
		}
	}
	if (put.flagged_plan_count >= put.eligible_worker_count) {
		put.flagged_plan_count = put.eligible_worker_count;
	}
	if (put.eligible_worker_count == 0 || put.flagged_plan_count == 0) {
		ai_MeisterCollectTrans((ENTITY_SLOT*) bld);
		ai_MeisterTrade((ENTITY_SLOT*) bld, (OBJECT_INSTANCE*) craft);
		return;
	}
	put.master_building = (int) bld;
	put.craft_slot = craft;
	put.store = 0;
	put.x20 = 0;
	put.x1c = 0;
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) {
			put.request_kind = 4;
			put.goods_plan = (int) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction((int*) &put);
			if (ai_Storage.ai_MeisterDebugState.owner == (char*) bld->building_context &&
				ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
				*(
					 PRODUCTION_GOODS_RECORD*
				) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
					*(PRODUCTION_GOODS_RECORD*) put.goods_plan;
				ai_Storage.ai_MeisterDebugState.dispatched_count++;
			}
		}
	}
	ai_MeisterCollectTrans((ENTITY_SLOT*) bld);
	ai_MeisterTrade((ENTITY_SLOT*) bld, (OBJECT_INSTANCE*) craft);
}

/* ================================================================ */
/* [5] ai_CalcMeisterKraut.c (0x0047ebc0) */
/* ================================================================ */
/*
 * AI master variant of the production start: probes both crafting slots,
 * tries the current goods record, then walks the building table in random
 * order looking for a producer that can start.
 */

typedef struct {
	char pad0[0x16c];
	int x16c; /* +0x16c: shared building state */
	char pad170[0x1b4 - 0x170];
	int f1b4; /* +0x1b4: selection flags */
	int pad1b8;
	unsigned short id; /* +0x1bc: current goods record id */
} AI_KRAUT_BUILDING_VIEW;

typedef struct {
	char pad0[0x1c];
	union {
		int s32;
		unsigned char u8[4];
	} f_1c; /* +0x1c: the two requirement levels */
} AI_KRAUT_CRAFT_REQ;

typedef struct {
	int kind;                     /* +0x00: request kind */
	AI_KRAUT_BUILDING_VIEW* bld;  /* +0x04: owning building */
	PRODUCTION_GOODS_RECORD* rec; /* +0x08: goods plan record */
	AI_KRAUT_CRAFT_REQ* craft;    /* +0x0c: crafting slot */
	OBJECT_INSTANCE* store;       /* +0x10 */
	int flags;                    /* +0x14: flagged record count */
	int count;                    /* +0x18: scanned record count */
	int x1c;                      /* +0x1c */
	int x20;                      /* +0x20 */
} AI_KRAUT_REQUEST;               /* 0x24 */

/* Starts the production of the current goods if any producer in the building
 * table can run it in the current town. */

/* ADDRESS: GOLD 0x0047f6f0 */
/* ADDRESS: GOLDTL 0x0047ebc0 */
/* ADDRESS: GOLDDETL 0x0046db70 */
/* ADDRESS: GOLDDE 0x0047f700 */
void ai_CalcMeisterKraut(AI_MEISTER_CTX* master)
{
	AI_KRAUT_BUILDING_VIEW* bld;
	int prod;
	AI_KRAUT_CRAFT_REQ* craft;
	int i;
	int j;
	int r;
	int t;
	int found;
	int gate;
	int res;
	AI_KRAUT_REQUEST put;
	int order[0x20];
	char name[0x100];

	bld = (AI_KRAUT_BUILDING_VIEW*) master;
	found = 0;
	prod = (int) gm_ff_Objekt(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0xff);
	if (prod == 0) {
		return;
	}
	craft = (AI_KRAUT_CRAFT_REQ*) gm_ff_Objekt(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0x2a);
	if (craft == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan((ENTITY_SLOT*) bld, (OBJECT_INSTANCE*) prod, (char*) craft);
	ai_ManageMeisterWorkers((ENTITY_SLOT*) bld);
	ai_MeisterLagerBauen((char*) craft, (ENTITY_SLOT*) bld, 0x4b);
	ai_RequestAusbauUpgrade((char*) craft, (ENTITY_SLOT*) bld, 0x19);
	ai_MeisterUpgrades((ENTITY_SLOT*) bld);
	if ((*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 8 &&
		(*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 0xd) {
		for (i = 0; i < ai_GoodsPlanCount; i++) {
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id == bld->id) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
						(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
							.value_036 &&
					ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
					bld->id = (unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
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
		for (i = 0; i < ai_GoodsPlanCount; i++) {
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id == bld->id) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
						(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
							.value_036 &&
					ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
					bld->id = (unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
					found = 1;
				}
				break;
			}
		}
	}
	if (found) {
		goto done;
	}
	if (((char*) spiel_ActorSlots.gm_EntitySlotTable)[*(unsigned short*) (bld->x16c + 0x27) * 0x21c + 2] == 6) {
		gate = hp_PickWeightedProdItem(bld->x16c);
		if (gate != 0) {
			for (i = 0; i < 0x20; i++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id == gate) {
					if (craft->f_1c.u8[0] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_1 &&
						craft->f_1c.u8[1] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_2 &&
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
							(((OBJECT_PROTOTYPE*)
								  lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
								.value_036 &&
						(res = (int) gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id)) !=
							0 &&
						gm_eval_SlotVoll(
							(void*) res,
							ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id,
							1000000
						) >= (((OBJECT_PROTOTYPE*)
								   lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
									 .value_036 +
								 ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].stock) {
						if (ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1) ==
							0) {
							if (ai_CanProduceGood(
									(char*) bld,
									(int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i],
									0
								) != 0) {
								ai_PlanGoodIngredients(
									(char*) bld,
									(int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]
								);
								bld->id = (unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
								sprintf(
									name,
									"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
									(char*) &((
										(OBJECT_PROTOTYPE*) lpObjektePROT
									)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]) +
										1
								);
								found = 1;
							}
						}
						else {
							ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
							ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
							bld->id = (unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
							sprintf(
								name,
								"Produktion von %s starten, da Humanplayer es so will.",
								(char*) &(((OBJECT_PROTOTYPE*)
											   lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]) +
									1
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
		r = gm_RandomMod(0x20);
		t = order[i];
		order[i] = order[r];
		order[r] = t;
	}
	for (i = 0; i < ai_GoodsPlanCount;) {                                               /* ready goods */
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].flags & 0x20) != 0 || /* 1f */
			(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].flags & 0x200) != 0) {
			i++;
			continue;
		}
		if (((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
					 .kind == 0x17 ||
			 (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
					 .kind == 0x25) &&
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			i++;
			continue;
		}
		{
			{
				if (/* 1c */ craft->f_1c.u8[0] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_1 &&
					craft->f_1c.u8[1] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_2 &&
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].capacity >=
						(((OBJECT_PROTOTYPE*)
							  lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
							.value_036 &&
					(res =
						 (int) gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id)) !=
						0 &&
					gm_eval_SlotVoll(
						(void*) res,
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id,
						1000000
					) >= (((OBJECT_PROTOTYPE*)
							   lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
								 .value_036 +
							 ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock &&
					ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]], 1) !=
						0) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].flags |= 8;
					ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]]);
					bld->id = (unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id;
					sprintf(
						name,
						"Produktion von %s starten",
						(char*) &(((OBJECT_PROTOTYPE*)
									   lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id]) +
							1
					);
					goto done; /* ready */
				}
			}
		}
		i++;
	}
	for (i = 0; i < ai_GoodsPlanCount;) { /* goods lacking resources */
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].flags & 0x20) != 0) {
			i++;
			continue;
		}
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].flags & 0x200) != 0) {
			i++; /* 2a */
			continue;
		}
		if (((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
					 .kind == 0x17 ||
			 (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
					 .kind == 0x25) &&
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			i++; /* 2b */
			continue;
		}
		{
			{
				if (/* 2c */ craft->f_1c.u8[0] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_1 &&
					craft->f_1c.u8[1] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_2 &&
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].capacity >=
						(((OBJECT_PROTOTYPE*)
							  lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
							.value_036 &&
					(res =
						 (int) gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id)) !=
						0 &&
					gm_eval_SlotVoll(
						(void*) res,
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id,
						1000000
					) >= (((OBJECT_PROTOTYPE*)
							   lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id])
								 .value_036 +
							 ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock &&
					ai_CanProduceGood((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]], 0) !=
						0) {
					ai_PlanGoodIngredients((char*) bld, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]]);
					bld->id = (unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id;
					sprintf(
						name,
						"Produktion von %s starten obwohl Rohstoffe fehlen",
						(char*) &(((OBJECT_PROTOTYPE*)
									   lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id]) +
							1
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
	ai_ClearUnusedPlannedStorage((OBJECT_INSTANCE*) craft);
	ai_PlanResourceRestock((int) bld, (char*) craft);
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			for (j = 0; j < 4; j++) {
				if (ai_MeisterReqTables
						.ai_ResourceRequests[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j]]
						.stock <
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
						.ingredient_amounts[j]) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags &= ~8;
				}
			}
		}
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x20) != 0) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags &= ~8;
		}
		else if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x200) != 0) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags &= ~8;
		}
	}
	for (i = 0; i < ai_SupplyReqLen; i++) {
		if (((ai_MeisterReqTables.ai_ResourceRequests[i].flags & 0x20) != 0 ||
			 (ai_MeisterReqTables.ai_ResourceRequests[i].flags & 0x200) != 0) &&
			(ai_MeisterReqTables.ai_ResourceRequests[i].flags & 0x10) != 0 &&
			ai_MeisterReqTables.ai_ResourceRequests[i].parent_index >= 0) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_MeisterReqTables.ai_ResourceRequests[i].parent_index].flags |=
				0x10;
		}
	}
	if (ai_Storage.ai_MeisterDebugState.owner == (char*) bld->x16c) {
		for (i = 0; ai_Storage.ai_MeisterDebugState.tracked_count < 4 && i < ai_GoodsPlanCount; i++) {
			*(
				 PRODUCTION_GOODS_RECORD*
			) ai_Storage.ai_MeisterDebugState.tracked[ai_Storage.ai_MeisterDebugState.tracked_count] =
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
			for (j = 0; j < 4; j++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j] >= 0) {
					ai_Storage.ai_MeisterDebugState.entries
						[ai_Storage.ai_MeisterDebugState.tracked_count * 4 +
						 ai_Storage.ai_MeisterDebugState.entry_counts[ai_Storage.ai_MeisterDebugState.tracked_count]] =
						ai_MeisterReqTables
							.ai_ResourceRequests[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j]];
					ai_Storage.ai_MeisterDebugState.entry_counts[ai_Storage.ai_MeisterDebugState.tracked_count]++;
				}
			}
			ai_Storage.ai_MeisterDebugState.tracked_count++;
		}
	}
	ai_CancelBlockedActions((ENTITY_SLOT*) bld, 4);
	put.count = 0;
	for (i = 0; i < 0x300; i++) {
		if (((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].health > 0 &&
			((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_type != 0xa &&
			(int) ((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].home_building == bld->x16c &&
			((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].active != 0 &&
			((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].character_instance != 0 &&
			*(int*) ((char*) ((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].character_instance +
					 0x2c) ==
				*(int*) ((char*) ((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].home_building + 1) &&
			(((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].assigned_action == 0 ||
			 (*(unsigned char*) ((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].assigned_action !=
				  0x14 &&
			  *(unsigned char*) ((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].assigned_action !=
				  0x15))) {
			he_AssignActionSlot(
				(struct BUILDING_RECORD*) bld->x16c,
				0,
				((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_index,
				0
			);
			put.count++;
		}
	}
	if (ai_Storage.ai_MeisterDebugState.owner == (char*) bld->x16c) {
		ai_Storage.ai_MeisterDebugState.helper_count = put.count;
	}
	put.flags = 0;
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			put.flags++;
		}
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			put.flags++;
		}
	}
	if (put.flags >= put.count) {
		put.flags = put.count;
	}
	if (put.count == 0 || put.flags == 0) {
		ai_MeisterCollectTrans((ENTITY_SLOT*) bld);
		ai_MeisterTrade((ENTITY_SLOT*) bld, (OBJECT_INSTANCE*) craft);
		return;
	}
	put.bld = bld;
	put.craft = craft;
	put.store = 0;
	put.x20 = 0;
	put.x1c = 0;
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x20) != 0) {
				put.kind = 0x14;
				put.rec = &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction((int*) &put);
				if (ai_Storage.ai_MeisterDebugState.owner == (char*) bld->x16c &&
					ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
					*(
						 PRODUCTION_GOODS_RECORD*
					) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
						*put.rec;
					ai_Storage.ai_MeisterDebugState.dispatched_count++;
				}
			}
			else if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x200) != 0) {
				put.kind = 0x15;
				put.rec = &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction((int*) &put);
				if (ai_Storage.ai_MeisterDebugState.owner == (char*) bld->x16c &&
					ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
					*(
						 PRODUCTION_GOODS_RECORD*
					) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
						*put.rec;
					ai_Storage.ai_MeisterDebugState.dispatched_count++;
				}
			}
		}
		else if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			put.kind = 4;
			put.rec = &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction((int*) &put);
			if (ai_Storage.ai_MeisterDebugState.owner == (char*) bld->x16c &&
				ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
				*(
					 PRODUCTION_GOODS_RECORD*
				) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
					*put.rec;
				ai_Storage.ai_MeisterDebugState.dispatched_count++;
			}
		}
	}
	ai_MeisterCollectTrans((ENTITY_SLOT*) bld);
	ai_MeisterTrade((ENTITY_SLOT*) bld, (OBJECT_INSTANCE*) craft);
}

/* ================================================================ */
/* [6] ai_CalcMeisterMine.c (0x0047f6b0) */
/* ================================================================ */
/* AI: production pass of a Meister in a raw material building (type category 2). */

/* Copy command sent to the server. */
typedef struct {
	int f_0;                /* +0x00 */
	unsigned char type;     /* +0x04 */
	char pad_5[3];          /* +0x05 */
	int owner_entity_id;    /* +0x08 */
	int building_entity_id; /* +0x0c */
	int f_10;               /* +0x10 */
	int f_14;               /* +0x14 */
	char pad_18[0x10];      /* +0x18 */
	int time_a;             /* +0x28 */
	int time_b;             /* +0x2c */
	int time_c;             /* +0x30 */
	short time_d;           /* +0x34 */
	unsigned char f_36;     /* +0x36 */
	char pad_37[0x21];      /* +0x37 */
	int f_58;               /* +0x58 */
	int f_5c;               /* +0x5c */
	int f_60;               /* +0x60 */
	char pad_64[0x94];      /* +0x64 */
} COPY_MESSAGE;             /* SIZE 0xf8 */

/* Start request handed to ai_DispatchMeisterAction. */
typedef struct {
	int kind;                     /* +0x00 */
	ENTITY_SLOT* meister;         /* +0x04 */
	PRODUCTION_GOODS_RECORD* rec; /* +0x08 */
	OBJECT_INSTANCE* craft;       /* +0x0c */
	OBJECT_INSTANCE* store;       /* +0x10 */
	int jobs;                     /* +0x14: starts to spread the workers over */
	int workers;                  /* +0x18: free workers */
	int done;                     /* +0x1c */
	int used;                     /* +0x20 */
} MEISTER_REQUEST;                /* SIZE 0x24 */

/* Building interior: a square tile map and eight named layers. */
typedef struct {
	int size;             /* +0x0000 */
	char pad_4[0x10];     /* +0x0004 */
	unsigned char* tiles; /* +0x0014 */
#if defined(REBREW_GOLD)
	char pad_18[0x1a4c]; /* +0x0018 */
#else
	char pad_18[0x7e0c]; /* +0x0018 */
#endif
	char layers[8][0x40]; /* +0x7e24, in the Gold clients +0x1a64 */
} INTERIOR_SCENE;

#if defined(REBREW_GOLD)
#define INTERIOR(slot) (*(INTERIOR_SCENE**) (d3_SceneCtxData.d3_Universes + 0xac + (slot) * 0x3e0))
#elif defined(REBREW_GOLDDETL)
#define INTERIOR(slot) (*(INTERIOR_SCENE**) (d3_SceneCtxData.d3_Universes + 0xac + (slot) * 0x3dc))
#else
#define INTERIOR(slot)                                                                                                 \
	(*(INTERIOR_SCENE**) ((char*) ((char (*)[])((char*) &d3_SceneCtxData.d3_Universes + 0xac)) + (slot) * 0x3dc))
#endif

/* ADDRESS: GOLDTL 0x0047f6b0 */
/* ADDRESS: GOLDDETL 0x0046e660 */
/* ADDRESS: GOLDDE 0x004801f0 */
void ai_CalcMeisterMine(ENTITY_SLOT* meister)
{
	OBJECT_INSTANCE* prod;
	OBJECT_INSTANCE* craft;
	OBJECT_INSTANCE* store;
	OBJECT_INSTANCE* item;
	INTERIOR_SCENE* scene;
	PLANT_INFO_VIEW* plant;
	char* action;
	void* holder;
	MEISTER_REQUEST request;
	int action_found;
	int wanted;
	int room;
	int plant_map;
	int layer;
	int planted;
	int i;
	int j;
	int k;

	prod = gm_ff_Objekt(((BUILDING_RECORD*) meister->home_building.p)->object_list_head.s32, 2, 6, 0, 0xff);
	if (prod == 0) {
		return;
	}
	craft = gm_ff_Objekt(((BUILDING_RECORD*) meister->home_building.p)->object_list_head.s32, 2, 6, 0, 0x2a);
	if (craft == 0) {
		return;
	}
	store = gm_ff_Objekt(((BUILDING_RECORD*) meister->home_building.p)->object_list_head.s32, 1, 0, 0xfe);
	if (store == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan(meister, prod, (char*) craft);

	/* A planned good that is an ingredient of another one is not made for itself. */
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		for (j = 0; j < 4; j++) {
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j] >= 0 &&
				ai_MeisterReqTables
						.ai_ResourceRequests[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j]]
						.parent_index >= 0) {
				ai_GoodsPlanBuffer
					.ai_ProductionGoodsPlans
						[ai_MeisterReqTables
							 .ai_ResourceRequests[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j]]
							 .parent_index]
					.flags |= 4;
				for (k = 0; k < ai_SupplyReqLen; k++) {
					if (ai_GoodsPlanBuffer
							.ai_ProductionGoodsPlans[ai_MeisterReqTables
														 .ai_ResourceRequests[ai_GoodsPlanBuffer
																				  .ai_ProductionGoodsPlans[i]
																				  .building_indices[j]]
														 .parent_index]
							.goods_id == ai_MeisterReqTables.ai_ResourceRequests[k].goods_id) {
						ai_MeisterReqTables.ai_ResourceRequests[k].flags |= 4;
					}
				}
			}
		}
	}

	ai_ManageMeisterWorkers(meister);
	ai_MeisterLagerBauen((char*) craft, meister, 10);
	ai_RequestAusbauUpgrade((char*) craft, meister, 0x19);
	ai_MeisterUpgrades(meister);

	/* Once per round: ask for the setup of the first raw material entry of quantity 1.
	 * item stays unset when this block is skipped, as in the native code: the test below
	 * then reads its stack slot, which still holds prod (GOLDTL 0x0047f950). */
	if ((meister->f_1c8.u8 & 0x10) == 0 && ((
												(BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT
										   )[((BUILDING_RECORD*) meister->home_building.p)->type.u8]
												.category) != 0xb) {
		item = gm_ff_Objekt(prod->children, 1, 4, 0x17);
		while (item != 0) {
			if (item->quantity == 1) {
				break;
			}
			item = gm_fn_Objekt();
		}
		if (item != 0) {
			COPY_MESSAGE message;

			memset(&message, 0, sizeof(message));
			message.type = 9;
			message.owner_entity_id = ((
										   ENTITY_SLOT*
			) spiel_ActorSlots.gm_EntitySlotTable)[((BUILDING_RECORD*) meister->home_building.p)->slot_index.u16]
										  .entity_id.s32;
			message.building_entity_id = ((BUILDING_RECORD*) meister->home_building.p)->entity_id.s32;
			message.f_10 = 0;
			message.f_14 = 0;
			message.time_a = gm_ClockTimestampNow.a;
			message.time_b = gm_ClockTimestampNow.b;
			message.time_c = gm_ClockTimestampNow.c;
			message.time_d = gm_ClockTimestampNow.d;
			message.f_36 = 1;
			message.f_58 = ((BUILDING_RECORD*) meister->home_building.p)->entity_id.s32;
			message.f_5c = prod->entity_id.s32;
			message.f_60 = store->entity_id.s32;
			cm_SendCopyEntityData(&message);
		}
		meister->f_1c8.s32 |= 0x10;
	}

	action_found = 0;
	action = he_ff_Handlung(2, 0, 9, 3, ((BUILDING_RECORD*) meister->home_building.p)->entity_id.s32);
	if (action != 0) {
		if (meister->assigned_action.p != action) {
			he_AssignActionSlot(
				((BUILDING_RECORD*) meister->home_building.p),
				0,
				meister->entity_index.u16,
				(unsigned char*) action
			);
		}
		action_found = 1;
	}

	if ((
			(ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[((BUILDING_RECORD*) meister->home_building.p)->slot_index.u16]
			.entity_state.u8 == 6) {
		wanted = hp_PickWeightedProdItem((int) ((BUILDING_RECORD*) meister->home_building.p));
		if (item != 0) {
			for (i = 0; i < 0x20; i++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id == wanted) {
					if (craft->f_1c.u8[0] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_1 &&
						craft->f_1c.u8[1] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_2 &&
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
							(((OBJECT_PROTOTYPE*)
								  lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
								.value_036 &&
						(holder = gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id)) != 0) {
						room = gm_eval_SlotVoll(
							(void*) holder,
							ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id,
							1000000
						);
						if (room >= (((OBJECT_PROTOTYPE*)
										  lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
											.value_036 +
										ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].stock) {
							if ((((OBJECT_PROTOTYPE*)
									  lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
									.kind == 0x17) {
								item = gm_ff_Objekt(
									store->children,
									1,
									0,
									ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id
								);
								if (item == 0 ||
									item->quantity < ((
														  (OBJECT_PROTOTYPE*) lpObjektePROT
													  )[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
														 .value_036) {
									break;
								}
							}
							else if (!ai_CanProduceGood(
										 (char*) meister,
										 (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i],
										 1
									 )) {
								if (!ai_CanProduceGood(
										(char*) meister,
										(int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i],
										0
									)) {
									break;
								}
								ai_PlanGoodIngredients(
									(char*) meister,
									(int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]
								);
								goto planned;
							}
							ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
							ai_PlanGoodIngredients(
								(char*) meister,
								(int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]
							);
							goto planned;
						}
					}
					break;
				}
			}
		}
	}

	/* The first good that can be made at once. */
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 4) {
			continue;
		}
		if (craft->f_1c.u8[0] < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_1) {
			continue;
		}
		if (craft->f_1c.u8[1] < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_2) {
			continue;
		}
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]).value_036) {
			continue;
		}
		holder = gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id);
		if (holder == 0) {
			continue;
		}
		room = gm_eval_SlotVoll((void*) holder, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id, 1000000);
		if (room <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]).value_036 +
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].stock) {
			continue;
		}
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]).kind ==
			0x17) {
			item = gm_ff_Objekt(store->children, 1, 0, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id);
			if (item == 0 ||
				item->quantity <
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
						.value_036) {
				continue;
			}
		}
		else if (!ai_CanProduceGood((char*) meister, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1)) {
			continue;
		}
		ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
		ai_PlanGoodIngredients((char*) meister, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
		break;
	}

	/* Otherwise the first good that lacks ingredients. */
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) {
			break;
		}
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 4) {
			continue;
		}
		if (craft->f_1c.u8[0] < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_1) {
			continue;
		}
		if (craft->f_1c.u8[1] < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_2) {
			continue;
		}
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]).value_036) {
			continue;
		}
		holder = gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id);
		if (holder == 0) {
			continue;
		}
		room = gm_eval_SlotVoll((void*) holder, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id, 1000000);
		if (room <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]).value_036 +
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].stock) {
			continue;
		}
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]).kind ==
			0x17) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 0x10;
			break;
		}
		if (ai_CanProduceGood((char*) meister, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 0)) {
			ai_PlanGoodIngredients((char*) meister, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
			break;
		}
	}

planned:
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) {
			if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]).kind ==
				0x17) {
				if ((((BUILDING_PROTOTYPE*)
						  gm_QueryBaseRegistry.lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8]
						 .category) == 0xb) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 0x10;
				}
				else {
					item = gm_ff_Objekt(store->children, 1, 0, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id);
					if (item == 0 || item->quantity < ((
														   (OBJECT_PROTOTYPE*) lpObjektePROT
													   )[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
														  .value_036) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags &= ~8;
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 0x10;
					}
				}
			}
			else {
				for (j = 0; j < 4; j++) {
					if (ai_MeisterReqTables
							.ai_ResourceRequests[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j]]
							.stock <
						(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id])
							.ingredient_amounts[j]) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags &= ~8;
					}
				}
			}
		}
	}

	ai_CancelBlockedActions(meister, 4);
	ai_CancelBlockedActions(meister, 8);
	ai_CancelBlockedActions(meister, 3);

	request.workers = 0;
	for (i = 0; i < 0x300; i++) {
		if (((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].health.u8 > 0 &&
			((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_index.u16 != 0xffff &&
			((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_state.u8 != 0xa &&
			((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].home_building.p == meister->home_building.p &&
			((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].role_id.u8 != 0 &&
			((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].character_instance.p != 0 &&
			*(int*) (((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].character_instance.p + 0x2c) ==
				((BUILDING_RECORD*) ((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].home_building.p)
					->entity_id.s32 &&
			(((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].assigned_action.p == 0 ||
			 *(unsigned char*) ((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].assigned_action.p != 0x28) &&
			(!action_found || meister != &((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i])) {
			he_AssignActionSlot(
				((BUILDING_RECORD*) meister->home_building.p),
				0,
				((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_index.u16,
				0
			);
			request.workers++;
		}
	}
	if (ai_Storage.ai_MeisterDebugState.owner == meister->home_building.p) {
		ai_Storage.ai_MeisterDebugState.helper_count = request.workers;
	}
	request.jobs = 0;
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) {
			request.jobs++;
		}
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x10) &&
			(((BUILDING_PROTOTYPE*)
				  gm_QueryBaseRegistry.lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8]
				 .category) != 0xb) {
			request.jobs++;
		}
	}
	if (request.jobs >= request.workers) {
		request.jobs = request.workers;
	}
	if (request.workers == 0 || request.jobs == 0) {
		ai_MeisterCollectTrans(meister);
		ai_MeisterTrade(meister, craft);
		return;
	}
	request.meister = meister;
	request.craft = craft;
	request.store = store;
	request.used = 0;
	request.done = 0;

	/* Category 0xb buildings plant a random crop once per odd hour. */
	if ((((BUILDING_PROTOTYPE*)
			  gm_QueryBaseRegistry.lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8]
			 .category) == 0xb) {
		if ((unsigned short) gm_ClockTimestampNow.b % 2 == 0) {
			meister->f_1b4.s32 &= ~0x20;
		}
		else if ((meister->f_1b4.s32 & 0x20) == 0) {
			scene = INTERIOR(init_GetGebaeudeUniverse(meister->home_building.p));
			if (scene == 0) {
				return;
			}
			plant_map = ((BUILDING_RECORD*) meister->home_building.p)->plant_map.s32;
			for (i = 0; i < 8; i++) {
				if (strstr(scene->layers[i], "PFLANZBAR")) {
					layer = i;
				}
			}
			for (i = 0; i < ai_GoodsPlanCount * 4; i++) {
				room = gm_RandomMod(ai_GoodsPlanCount);
				if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[room].goods_id])
						.kind == 0x17) {
					break;
				}
			}
			if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[room].goods_id]).kind ==
				0x17) {
				plant = (PLANT_INFO_VIEW*) plt_GetInfo(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[room].goods_id);
				planted = 0;
				for (i = 0; planted < 4 && i < scene->size; i++) {
					for (j = 0; planted < 4 && j < scene->size; j++) {
						if (scene->tiles[i * scene->size + j] == layer &&
							plt_PlantEntryValid(plant_map, j, i, plant->footprint_width.u8)) {
							cm_SendChainRecordLookup(
								((BUILDING_RECORD*) meister->home_building.p)->entity_id.s32,
								j,
								i,
								plant->id,
								0,
								-1
							);
							planted++;
						}
					}
				}
			}
			meister->f_1b4.s32 |= 0x20;
		}
	}

	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x10) &&
			(((BUILDING_PROTOTYPE*)
				  gm_QueryBaseRegistry.lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8]
				 .category) != 0xb) {
			request.kind = 8;
			request.rec = &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction((int*) &request);
		}
		if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) {
			if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]).kind ==
				0x17) {
				if ((((BUILDING_PROTOTYPE*)
						  gm_QueryBaseRegistry.lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8]
						 .category) != 0xb) {
					request.kind = 3;
					request.rec = &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
					ai_DispatchMeisterAction((int*) &request);
					if (ai_Storage.ai_MeisterDebugState.owner == meister->home_building.p &&
						ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
						*(
							 PRODUCTION_GOODS_RECORD*
						) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
							*request.rec;
						ai_Storage.ai_MeisterDebugState.dispatched_count++;
					}
				}
				else {
					request.kind = 0x28;
					request.rec = &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
					ai_DispatchMeisterAction((int*) &request);
					if (ai_Storage.ai_MeisterDebugState.owner == meister->home_building.p &&
						ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
						*(
							 PRODUCTION_GOODS_RECORD*
						) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
							*request.rec;
						ai_Storage.ai_MeisterDebugState.dispatched_count++;
					}
				}
			}
			else {
				request.kind = 4;
				request.rec = &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction((int*) &request);
				if (ai_Storage.ai_MeisterDebugState.owner == meister->home_building.p &&
					ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
					*(
						 PRODUCTION_GOODS_RECORD*
					) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
						*request.rec;
					ai_Storage.ai_MeisterDebugState.dispatched_count++;
				}
			}
		}
	}
	ai_ClearUnusedPlannedStorage((OBJECT_INSTANCE*) craft);
	ai_MeisterCollectTrans(meister);
	ai_MeisterTrade(meister, craft);
}

#undef INTERIOR

/* ================================================================ */
/* [7] ai_CalcMeisterWache.c (0x00480330) */
/* ================================================================ */
#if defined(REBREW_GOLD)
#define ENTITY_TABLE spiel_ActorSlots.gm_EntitySlotTable
#define ENTITY_TABLE_BASE ((int) spiel_ActorSlots.gm_EntitySlotTable)
#else
#define ENTITY_TABLE ((char*) spiel_ActorSlots.gm_EntitySlotTable)
#define ENTITY_TABLE_BASE ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable))
#endif

typedef struct {
	unsigned short id;  /* +0x000, 0xffff = free slot */
	unsigned char kind; /* +0x002 */
	char pad_3;
	int handle;         /* +0x004 */
	unsigned char used; /* +0x008 */
	char pad_9[0x15c];
	unsigned char active; /* +0x165 */
	char pad_166[6];
	int home; /* +0x16c */
	char pad_170[0xc];
	int busy; /* +0x17c */
	char pad_180[4];
	int place; /* +0x184 */
	char pad_188[0x94];
} WACHE_WORKER;

typedef struct {
	char f_0[4];
	char kind;
	char f_5[3];
	int f_8;
	int f_c;
	int f_10;
	int f_14;
	char f_18[0x28 - 0x18];
	GM_CLOCK_TIMESTAMP when;
	char f_36;
	char f_37;
	int targets[8];
	union {
		char name[0x20];
		int f_58;
		struct {
			int f_58, f_5c, f_60, f_64, f_68, f_6c, slots[2];
		} i;
	} u;
	int f_78;
	int f_7c;
	char f_80[9];
	char f_89;
	char f_8a[0xf8 - 0x8a];
} WACHE_MESSAGE;

/* ADDRESS: GOLD 0x00480e60 */
/* ADDRESS: GOLDTL 0x00480330 */
/* ADDRESS: GOLDDETL 0x0046f2e0 */
/* ADDRESS: GOLDDE 0x00480e70 */
void ai_CalcMeisterWache(AI_MEISTER_CTX* master)
{
	char buf[0x400];
	int seen;
	int count;
	BUILDING_RECORD* home;
	char* res;
	int action;
	int coord_x;
	unsigned char kind;
	int i;

	res = gm_ff_Objekt(*(int*) (((ENTITY_SLOT*) master)->home_building.s32 + 0x5d), 2, 6, 0, 0x2a);
	if (res != 0) {
		ai_GoodsPlanCount = 0;
		ai_SupplyReqLen = 0;
		ai_CollectGoodsResources((ENTITY_SLOT*) master, res);
		ai_PlanMeisterSupplies(
			(ENTITY_RECORD*) master,
			(unsigned int) res,
			*(int*) (((ENTITY_SLOT*) master)->home_building.s32 + 0x39)
		);
		ai_ArmMeisterWorkers((char*) master, res);
		ai_MeisterCollectTrans((ENTITY_SLOT*) master);
		ai_MeisterTrade((ENTITY_SLOT*) master, (OBJECT_INSTANCE*) res);
	}
	ai_ManageMeisterWorkers((ENTITY_SLOT*) master);
	ai_MeisterLagerBauen(res, (ENTITY_SLOT*) master, 10);
	ai_RequestAusbauUpgrade(res, (ENTITY_SLOT*) master, 10);
	ai_MeisterUpgrades((ENTITY_SLOT*) master);
	ai_PickWorkersForTraining((struct AI_TRAIN_MEISTER_ENTITY*) master);
	ai_PostWorkerTraining((struct WORKER_RECOVERY_UNIT*) master);
	if (((unsigned short) gm_ClockTimestampNow.b <= 6) ||
		((((ENTITY_SLOT*) master)->entity_id.s32 + (unsigned int) (unsigned short) gm_ClockTimestampNow.b) % 3 != 0)) {
		((ENTITY_SLOT*) master)->f_1b4.u32 &= 0xffffffdf;
		return;
	}
	if (((ENTITY_SLOT*) master)->f_1b4.u32 & 0x20) {
		return;
	}
	((ENTITY_SLOT*) master)->f_1b4.u32 |= 0x20;
	seen = 0;
	count = 0;
	for (i = 0; i < 768; i++) {
		if (((WACHE_WORKER*) ENTITY_TABLE)[i].used <= 0) {
			continue;
		}
		if (((WACHE_WORKER*) ENTITY_TABLE)[i].id == 0xffff) {
			continue;
		}
		if (((WACHE_WORKER*) ENTITY_TABLE)[i].kind == 0x0a) {
			continue;
		}
		if (((WACHE_WORKER*) ENTITY_TABLE)[i].home != ((ENTITY_SLOT*) master)->home_building.s32) {
			continue;
		}
		if (((WACHE_WORKER*) ENTITY_TABLE)[i].active == 0) {
			continue;
		}
		if (((WACHE_WORKER*) ENTITY_TABLE)[i].place == 0) {
			continue;
		}
		if (*(int*) (((WACHE_WORKER*) ENTITY_TABLE)[i].place + 0x2c) !=
			*(int*) (((WACHE_WORKER*) ENTITY_TABLE)[i].home + 1)) {
			continue;
		}
		seen++;
		if (((WACHE_WORKER*) ENTITY_TABLE)[i].busy == 0) {
			count++;
		}
	}
	if (ai_Storage.ai_MeisterDebugState.owner == ((ENTITY_SLOT*) master)->home_building.p) {
		(*(int*) ((char*) &ai_Storage.ai_MeisterDebugState + 0x14)) = count;
		if (((ENTITY_SLOT*) master)->ai_target_entity_id != -1) {
			(*(int*) ((char*) &ai_Storage.ai_MeisterDebugState + 0x4)) =
				(int) gm_SearchTable67(((ENTITY_SLOT*) master)->ai_target_entity_id);
		}
	}
	i = seen >> 1;
	if (i >= seen - i) {
		i = seen - i;
	}
	if (count < i) {
		sprintf(buf, "ai_CalcMeisterWache(): Meister %s hat gerade keine Leute...", ((char*) master) + 0x30);
		return;
	}
	home = (BUILDING_RECORD*) ((ENTITY_SLOT*) master)->home_building.p;
	kind = ((WACHE_WORKER*) ENTITY_TABLE)[home->slot_index.u16].kind;
	if (kind == 6 || kind == 7) {
		action = (unsigned short) gm_RandomMod(3);
		if (action != 0 && ((ENTITY_SLOT*) master)->ai_target_entity_id != -1 &&
			(unsigned short) gm_RandomMod(2) != 0) {
			action = 0;
		}
	}
	else {
		action = (gm_RandomFloat01() > 0.85 && count >= 3 && gm_ClockTimestampNow.a >= (7 - gm_DifficultyLevel))
					 ? 4
					 : (unsigned short) gm_RandomMod(3);
	}
	if (action == 4) {
		if (ai_CalcAngriff((ENTITY_SLOT*) master, count) == 0) {
			action = 0;
		}
	}
	if (action == 0) {
		WACHE_MESSAGE msg;
		int coord_y;
		char* quarter;
		char* cell;
		char* row;
		int rows;
		char* target;
		unsigned short owner;
		char* building;
		BUILDING_RECORD* home;
		int w;
		int sent;
		int wanted;

		sprintf(
			buf,
			"ai_CalcMeisterWache(): Meister %s m\xf6"
			"chte in der Stadt patroullieren",
			((char*) master) + 0x30
		);
		quarter = (char*) ((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)));
		coord_y = 8;
		row = quarter;
		coord_x = 8;
		for (; (int) row < (((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))) + 0xc0); row += 0x18) {
			rows = 8;
			cell = row;
			do {
				/* NOLINTNEXTLINE(bugprone-branch-clone): native keeps the two tests apart */
				if (*(unsigned char*) (quarter + CRIME_GRID_PATROL_CANDIDATE_OFFSET) == 0) {
					quarter = cell;
				}
				else if (
					*(unsigned char*) (cell + CRIME_GRID_PATROL_CANDIDATE_OFFSET) != 0 &&
					((int) (*(unsigned short*) cell >> 3) + *(unsigned short*) (cell + 2)) >
						((int) (*(unsigned short*) quarter >> 3) + *(unsigned short*) (quarter + 2))
				) {
					quarter = cell;
				}
				cell += 0xc0;
				rows--;
			} while (rows != 0);
		}
		target = 0;
		building = gm_StartFilteredEntitySearch(1, 6);
		while (building != 0) {
			if (*(int*) (building + 0x61) != 0 &&
				sim_Supermap2Tile(*(int*) (building + 0x61) + 0x4c, &coord_y, &coord_x) != 0 &&
				quarter == (char*) &sim_Globals.gm_CrimeGrid[coord_y][coord_x]) {
				if (target == 0) {
					target = building;
				}
				else {
					owner = *(unsigned short*) (building + 0x27);
					if (owner != 0xffff && gm_GetEntityRelation(((ENTITY_SLOT*) master)->entity_index.u16, owner) >
											   gm_GetEntityRelation(
												   ((ENTITY_SLOT*) master)->entity_index.u16,
												   *(unsigned short*) (target + 0x27)
											   )) {
						target = building;
					}
				}
			}
			building = gm_FindNextFilteredEntity();
		}
		if (target != 0) {
			sprintf(
				buf,
				"ai_CalcMeisterWache(): Meister %s patroulliert bei '%s'",
				((char*) master) + 0x30,
				target + 5
			);
			memset(&msg, 0, sizeof(msg));
			msg.kind = 0x43;
			home = (BUILDING_RECORD*) ((ENTITY_SLOT*) master)->home_building.p;
			msg.f_8 = ((WACHE_WORKER*) ENTITY_TABLE)[home->slot_index.u16].handle;
			msg.f_c = home->entity_id.s32;
			msg.when.a = gm_ClockTimestampNow.a;
			msg.when.b = gm_ClockTimestampNow.b;
			msg.when.c = gm_ClockTimestampNow.c;
			msg.when.d = gm_ClockTimestampNow.d;
			msg.f_36 = 2;
			msg.u.i.f_58 = *(int*) (target + 1);
			msg.u.i.f_5c = home->entity_id.s32;
			msg.f_89 = (unsigned char) (gm_RandomMod(4) + 2);
			wanted = count < 4 ? count : 4;
			sent = 0;
			for (w = 0; sent < wanted && w < 768; w++) {
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].id == 0xffff) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].home != ((ENTITY_SLOT*) master)->home_building.s32) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].active == 0) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].busy != 0) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].place == 0) {
					continue;
				}
				if (*(int*) (((WACHE_WORKER*) ENTITY_TABLE)[w].place + 0x2c) !=
					*(int*) (((WACHE_WORKER*) ENTITY_TABLE)[w].home + 1)) {
					continue;
				}
				msg.u.i.slots[sent] = ((WACHE_WORKER*) ENTITY_TABLE)[w].handle;
				sent++;
			}
			for (; sent < 4; sent++) {
				msg.u.i.slots[sent] = -1;
			}
			if (msg.u.i.slots[0] == -1) {
				return;
			}
			cm_SendCopyEntityData((char*) &msg);
			return;
		}
		action = 2;
	}
	if (action == 1) {
		WACHE_MESSAGE msg;
		int coord_y;
		char* quarter;
		char* cell;
		char* row;
		int rows;
		char* target;
		unsigned short owner;
		char* building;
		BUILDING_RECORD* home;
		char* meister_name;
		int w;
		int found;
		char* room;

		meister_name = ((char*) master) + 0x30;
		sprintf(
			buf,
			"ai_CalcMeisterWache(): Meister %s m\xf6"
			"chte Betrieb pr\xfc"
			"fen",
			meister_name
		);
		quarter = (char*) ((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)));
		coord_y = 8;
		row = quarter;
		coord_x = 8;
		for (; (int) row < (((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))) + 0xc0); row += 0x18) {
			rows = 8;
			cell = row;
			do {
				if (*(unsigned char*) (quarter + CRIME_GRID_PATROL_CANDIDATE_OFFSET) == 0 ||
					(*(unsigned char*) (cell + CRIME_GRID_PATROL_CANDIDATE_OFFSET) != 0 &&
					 ((int) (*(unsigned short*) cell >> 3) + *(unsigned short*) (cell + 2)) >
						 ((int) (*(unsigned short*) quarter >> 3) + *(unsigned short*) (quarter + 2)))) {
					quarter = cell;
				}
				cell += 0xc0;
				rows--;
			} while (rows != 0);
		}
		target = 0;
		building = gm_StartFilteredEntitySearch(1, 6);
		while (building != 0) {
			if (*(int*) (building + 0x61) != 0 &&
				sim_Supermap2Tile(*(int*) (building + 0x61) + 0x4c, &coord_y, &coord_x) != 0 &&
				quarter == (char*) ((coord_y * 8 + coord_x) * 0x18 +
									((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))))) {
				if (target == 0) {
					target = building;
				}
				else {
					owner = *(unsigned short*) (building + 0x27);
					if (owner != 0xffff && (*(unsigned char*) (building + 0x5a) & 1) == 0 &&
						gm_GetEntityRelation(((ENTITY_SLOT*) master)->entity_index.u16, owner) <
							gm_GetEntityRelation(
								((ENTITY_SLOT*) master)->entity_index.u16,
								*(unsigned short*) (target + 0x27)
							)) {
						target = building;
					}
				}
			}
			building = gm_FindNextFilteredEntity();
		}
		if (target != 0) {
			sprintf(
				buf,
				"ai_CalcMeisterWache(): Meister %s \xfc"
				"berpr\xfc"
				"ft '%s'",
				meister_name,
				target + 5
			);
			memset(&msg, 0, sizeof(msg));
			msg.kind = 0x64;
			home = (BUILDING_RECORD*) ((ENTITY_SLOT*) master)->home_building.p;
			msg.f_8 = ((WACHE_WORKER*) ENTITY_TABLE)[home->slot_index.u16].handle;
			msg.f_c = home->entity_id.s32;
			msg.when.a = gm_ClockTimestampNow.a;
			msg.when.b = gm_ClockTimestampNow.b;
			msg.when.c = gm_ClockTimestampNow.c;
			msg.when.d = gm_ClockTimestampNow.d;
			msg.f_36 = 1;
			msg.u.i.f_5c = *(int*) (target + 1);
			msg.u.i.f_60 = home->entity_id.s32;
			room = gm_SetupEntityQuery((char*) home);
			if (room == 0) {
				sprintf(buf, "ai_CalcMeisterWache() : gm_GetGebaeudeHauptraum() failed !!!");
				return;
			}
			msg.u.i.f_64 = *(int*) (room + 2);
			msg.u.i.f_58 = -1;
			for (w = 0; found == 0 && w < 768; w++) {
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].id == 0xffff) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].home != ((ENTITY_SLOT*) master)->home_building.s32) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].active == 0) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].busy != 0) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].place == 0) {
					continue;
				}
				if (*(int*) (((WACHE_WORKER*) ENTITY_TABLE)[w].place + 0x2c) !=
					*(int*) (((WACHE_WORKER*) ENTITY_TABLE)[w].home + 1)) {
					continue;
				}
				msg.u.i.f_58 = ((WACHE_WORKER*) ENTITY_TABLE)[w].handle;
				found++;
			}
			if (msg.u.i.f_58 == -1) {
				return;
			}
			cm_SendCopyEntityData((char*) &msg);
		}
		else {
			action = 2;
		}
	}
	if (action >= 2) {
		WACHE_MESSAGE msg;
		char* room;
		int w;
		int sent;
		int wanted;
		int slot;
		BUILDING_RECORD* home;

		sprintf(buf, "ai_CalcMeisterWache(): Meister %s patroulliert im Umland", ((char*) master) + 0x30);
		memset(&msg, 0, sizeof(msg));
		msg.kind = 0x65;
		home = (BUILDING_RECORD*) ((ENTITY_SLOT*) master)->home_building.p;
		msg.f_8 = ((WACHE_WORKER*) ENTITY_TABLE)[home->slot_index.u16].handle;
		msg.f_c = home->entity_id.s32;
		msg.when.a = gm_ClockTimestampNow.a;
		msg.when.b = gm_ClockTimestampNow.b;
		msg.when.c = gm_ClockTimestampNow.c;
		msg.when.d = gm_ClockTimestampNow.d;
		msg.f_36 = 2;
		strcpy(msg.u.name, g_AmbushLocationNames[gm_RandomMod(8)]);
		msg.f_78 = *(int*) (((ENTITY_SLOT*) master)->home_building.s32 + 1);
		room = gm_SetupEntityQuery(((ENTITY_SLOT*) master)->home_building.vp);
		if (room == 0) {
			sprintf(buf, "ai_CalcMeisterWache() : gm_GetGebaeudeHauptraum() failed !!!");
		}
		else {
			msg.f_7c = *(int*) (room + 2);
			wanted = count < 6 ? count : 6;
			sent = 0;
			slot = 0;
			for (w = 0; sent < wanted && w < 768; w++) {
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].id == 0xffff) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].home != ((ENTITY_SLOT*) master)->home_building.s32) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].active == 0) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].busy != 0) {
					continue;
				}
				if (((WACHE_WORKER*) ENTITY_TABLE)[w].place == 0) {
					continue;
				}
				if (*(int*) (((WACHE_WORKER*) ENTITY_TABLE)[w].place + 0x2c) !=
					*(int*) (((WACHE_WORKER*) ENTITY_TABLE)[w].home + 1)) {
					continue;
				}
				msg.targets[slot] = ((WACHE_WORKER*) ENTITY_TABLE)[w].handle;
				slot++;
				sent++;
			}
			for (; slot < 6; slot++) {
				msg.targets[slot] = -1;
			}
			if (msg.targets[0] == -1) {
				return;
			}
			if (sent < 2) {
				return;
			}
			cm_SendCopyEntityData((char*) &msg);
		}
	}
}

#undef ENTITY_TABLE
#undef ENTITY_TABLE_BASE

/* ================================================================ */
/* [8] ai_CalcAngriff.c (0x00480c60) */
/* ================================================================ */
typedef struct {
	unsigned short demand;
	unsigned short supply;
	char pad4[0x14];
} Cell99ef80;

/* ADDRESS: GOLD 0x00481790 */
/* ADDRESS: GOLDTL 0x00480c60 */
/* ADDRESS: GOLDDETL 0x0046fc10 */
/* ADDRESS: GOLDDE 0x004817a0 */
int ai_CalcAngriff(ENTITY_SLOT* attackerRec, int free_hits)
{
	char msg[0xf8];
	char buf[0x400];
	float w;
	float best;
	float fmax;
	char* attackerName;
	int r;
	Cell99ef80* cell;
	float v;
	int x;
	int y;
	char* cand;
	char* p;
	char* q;
	char* t;
	unsigned short *row, *pc;
	int n;
	int i;
	unsigned char* kind;
	char* rec;

	attackerName = ((char*) attackerRec) + 0x30;
	sprintf(
		buf,
		"ai_CalcAngriff(): Meister %s m\xf6"
		"chte angreifen",
		attackerName
	);
	if (attackerRec->ai_target_entity_id != -1) {
		cand = gm_SearchTable67(attackerRec->ai_target_entity_id);
		/* NOLINTNEXTLINE(bugprone-branch-clone) */
		if (cand == 0) {
			attackerRec->ai_target_entity_id = -1;
		}
		else if (*(unsigned short*) (cand + 0x27) == *(unsigned short*) (attackerRec->home_building.p + 0x27)) {
			attackerRec->ai_target_entity_id = -1;
		}
	}
	if (attackerRec->ai_target_entity_id == -1) {
		fmax = 0.0f;
		n = 8;
#if defined(REBREW_GOLD)
		/* MSVC6 Gold stack-slot order: reference y before x so y takes [esp+0x2c] and x takes [esp+0x24]. */
		y = n;
#endif
		x = n;
		row = (unsigned short*) ((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)) + 0x2);
		y = n;
		for (; (int) row < ((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)) + 0xc2); row += 12) {
			for (n = 8, pc = row; n != 0; n--, pc += 96) {
				v = (float) pc[-1] * 0.125f + pc[0];
				if (!(fmax > v)) {
					fmax = v;
				}
			}
		}
		if (fmax == 0.0f) {
			fmax = 1.0f;
		}
		cand = 0;
		n = 0x100;
		for (p = (char*) spiel_BuildingStateData.lpGebaeudeINST; n != 0; n--, p += 0xa9) {
			if (*(unsigned char*) p == 0) {
				continue;
			}
			kind = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + *(unsigned char*) p +
				   *(unsigned char*) p * 0x24c;
			if (*(unsigned short*) (p + 0x27) == *(unsigned short*) (attackerRec->home_building.p + 0x27)) {
				continue;
			}
			if (*(unsigned short*) (p + 0x27) == 0xffff) {
				continue;
			}
			if (*(unsigned char*) (p + 0x5a) & 1) {
				continue;
			}
			if (*(unsigned short*) (p + 0x27) == *(unsigned short*) gm_CityEntity) {
				continue;
			}
			if (*kind != 0x13 && *kind != 4 && *kind != 0x10) {
				continue;
			}
			if (he_HasNoActiveAction0x62(p) == 0) {
				continue;
			}
			if (*(int*) (p + 0x61) != 0 && sim_Supermap2Tile(*(int*) (p + 0x61) + 0x4c, &x, &y) != 0) {
				r = (y + x * 8) * 0x18;
				w = 1.0f -
					((float) *(unsigned short*) ((char*) &((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[0] + r) *
						 0.125f +
					 *(unsigned short*) (((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)) + 0x2) + r)) /
						fmax;
			}
			else {
				w = 0.0f;
			}
			w = (8.0f - (float) gm_GetBuildingProtLevel((unsigned char*) p)) * w * 0.5;
			r = gm_RandomMod(0x64) & 0xffff;
			w = (float) r * w * 0.01;
			if (cand == 0) {
				best = w;
			}
			else {
				v = (float) gm_CalcOwnerAndStockValue(p, 0) * w;
				if ((float) gm_CalcOwnerAndStockValue(cand, 0) * best < v) {
					best = w;
				}
				else {
					continue;
				}
			}
			cand = p;
		}
		attackerRec->ai_target_entity_id = *(int*) (cand + 1);
	}
	if (cand == 0) {
		goto ret0;
	}
	kind = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + *(unsigned char*) cand +
		   *(unsigned char*) cand * 0x24c;
	if (*kind != 0x13 && *kind != 4 && *kind != 0x10) {
	ret0:
		return 0;
	}
	for (q = gm_ff_Objekt(*(int*) (attackerRec->home_building.p + 0x5d), 1, 0, 0xca); q != 0; q = gm_fn_Objekt()) {
		if (*(int*) (q + 0x2a) == *(int*) (cand + 1)) {
			if (*(unsigned char*) (q + 0x37) < (gm_RandomMod(0x32) & 0xffff) + 0x32) {
				break;
			}
			if (free_hits >= 3) {
				for (t = he_ff_Handlung(2, 0, 0x40, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
					 t = he_fn_Handlung()) {
					if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
						break;
					}
				}
				if (t == 0) {
					for (t = he_ff_Handlung(2, 0, 0x3f, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
						 t = he_fn_Handlung()) {
						if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
							break;
						}
					}
				}
				if (t == 0) {
					for (t = he_ff_Handlung(2, 0, 0x49, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
						 t = he_fn_Handlung()) {
						if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
							break;
						}
					}
				}
				if (t == 0) {
					sprintf(buf, "ai_CalcAngriff(): Meister %s greift an '%s' ", attackerName, cand + 5);
					memset(msg, 0, sizeof(msg));
					msg[4] = 0x49;
					*(int*) (msg + 8) = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
												 *(unsigned short*) (attackerRec->home_building.p + 0x27) * 0x21c);
					*(int*) (msg + 0xc) = *(int*) (attackerRec->home_building.p + 1);
					*(int*) (msg + 0x28) = *(int*) &gm_ClockTimestampNow;
					*(int*) (msg + 0x2c) = gm_ClockTimestampNow.b;
					*(int*) (msg + 0x30) = gm_ClockTimestampNow.c;
					*(short*) (msg + 0x34) = gm_ClockTimestampNow.d;
					msg[0x36] = 1;
					*(int*) (msg + 0x58) = *(int*) (cand + 1);
					*(int*) (msg + 0x5c) = *(int*) (attackerRec->home_building.p + 1);
					n = free_hits < 8 ? free_hits : 8;
					i = 0;
					if (n > 0) {
						rec = ((char*) spiel_ActorSlots.gm_EntitySlotTable);
						do {
							if ((int) (rec + 0x165) >= ((int) spiel_ActorSlots.g_entity_base + 0x165)) {
								break;
							}
							if (*(unsigned short*) rec != 0xffff &&
								*(int*) (rec + 0x16c) == attackerRec->home_building.s32 &&
								*(unsigned char*) (rec + 0x165) != 0 && *(int*) (rec + 0x17c) == 0 &&
								*(int*) (rec + 0x184) != 0 &&
								*(int*) (*(int*) (rec + 0x184) + 0x2c) == *(int*) (*(int*) (rec + 0x16c) + 1)) {
								*(int*) (msg + 0x38 + i * 4) = *(int*) (rec + 4);
								i++;
							}
							rec += 0x21c;
						} while (i < n);
					}
					if (i < 8) {
						for (n = i; n < 8; n++) {
							*(int*) (msg + 0x38 + n * 4) = -1;
						}
					}
					if (*(int*) (msg + 0x38) != -1) {
						cm_SendCopyEntityData(msg);
						attackerRec->ai_target_entity_id = -1;
					}
					return 1;
				}
				sprintf(
					buf,
					"ai_CalcAngriff(): Meister %s hat aber noch eine Spionage bei '%s' nicht beendet",
					attackerName,
					cand + 5
				);
				return 1;
			}
			return 0;
		}
	}
	for (t = he_ff_Handlung(2, 0, 0x40, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0; t = he_fn_Handlung()) {
		if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
			break;
		}
	}
	if (t == 0) {
		for (t = he_ff_Handlung(2, 0, 0x3f, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
			 t = he_fn_Handlung()) {
			if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
				break;
			}
		}
		if (t == 0) {
			for (t = he_ff_Handlung(2, 0, 0x49, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
				 t = he_fn_Handlung()) {
				if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
					break;
				}
			}
			if (t == 0) {
				sprintf(buf, "ai_CalcAngriff(): Meister %s spioniert bei '%s'", attackerName, cand + 5);
				memset(msg, 0, sizeof(msg));
				msg[4] = 0x40;
				*(int*) (msg + 8) = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
											 *(unsigned short*) (attackerRec->home_building.p + 0x27) * 0x21c);
				*(int*) (msg + 0xc) = *(int*) (attackerRec->home_building.p + 1);
				*(int*) (msg + 0x28) = *(int*) &gm_ClockTimestampNow;
				*(int*) (msg + 0x2c) = gm_ClockTimestampNow.b;
				*(int*) (msg + 0x30) = gm_ClockTimestampNow.c;
				*(short*) (msg + 0x34) = gm_ClockTimestampNow.d;
				msg[0x36] = 1;
				*(int*) (msg + 0x58) = *(int*) (cand + 1);
				*(int*) (msg + 0x5c) = *(int*) (attackerRec->home_building.p + 1);
				n = free_hits < 8 ? free_hits : 8;
				i = 0;
				if (n > 0) {
					rec = ((char*) spiel_ActorSlots.gm_EntitySlotTable);
					do {
						if ((int) (rec + 0x165) >= ((int) spiel_ActorSlots.g_entity_base + 0x165)) {
							break;
						}
						if (*(unsigned short*) rec != 0xffff &&
							*(int*) (rec + 0x16c) == attackerRec->home_building.s32 &&
							*(unsigned char*) (rec + 0x165) != 0 && *(int*) (rec + 0x17c) == 0 &&
							*(int*) (rec + 0x184) != 0 &&
							*(int*) (*(int*) (rec + 0x184) + 0x2c) == *(int*) (*(int*) (rec + 0x16c) + 1)) {
							*(int*) (msg + 0x38 + i * 4) = *(int*) (rec + 4);
							i++;
						}
						rec += 0x21c;
					} while (i < n);
				}
				if (i < 8) {
					for (n = i; n < 8; n++) {
						*(int*) (msg + 0x38 + n * 4) = -1;
					}
				}
				cm_SendCopyEntityData(msg);
				return 1;
			}
		}
	}
	sprintf(buf, "ai_CalcAngriff(): Meister %s hat schon eine Spionage bei '%s' laufen", attackerName, cand + 5);
	return 1;
}

#if defined(REBREW_GOLD)

/* Module globals */
int ai_DispatchedTradeCount = 0;
#endif

#if defined(REBREW_GOLD)
void ai_CountProductionGoodsKinds(int* ca, int* cb, PRODUCTION_GOODS_RECORD* n);
int ai_FlagWorkerTrainingNeeded(struct AI_TRAIN_WORKER_ENTITY* e);
void ai_SendAction0x8f(char* e);
void ai_RepairMeisterObjects(ENTITY_SLOT* e);
#endif
/* ================================================================ */
#if defined(REBREW_GOLD)
/* Moving this header above the Gold bodies changes VC6 stack slots in
 * ai_CalcMeisterWache and ai_CalcAngriff in both DirectDraw editions. */
#include "Develop/DieGildeAddOn/game/aemter.h"
#endif
/* [9] ai_CalcMeisterDiebe.c (0x004813b0) */
/* ================================================================ */
typedef struct AI_THIEF_ACTION_MSG {
	int f0;                     /* 0x00 */
	unsigned char message_type; /* 0x04 */
	char pad5[3];
	int owner_entity_id;         /* 0x08 */
	int home_building_entity_id; /* 0x0c */
	char pad10[0x18];
	int game_time;                      /* 0x28 */
	int game_time_hour;                 /* 0x2c */
	int game_time_slice;                /* 0x30 */
	unsigned short game_time_tail_word; /* 0x34 */
	unsigned char f36;                  /* 0x36 */
	char pad37[1];
	int candidate_entity_ids[8]; /* 0x38 */
	int f58;                     /* 0x58 */
	int f5c;                     /* 0x5c */
	int f60;                     /* 0x60 */
	char pad64[0x1c];
	int f80; /* 0x80 */
	char pad84[0x74];
} AI_THIEF_ACTION_MSG; /* SIZE 0xf8 */

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ENTITIES ((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)
#define HOME ((BUILDING_RECORD*) meister->home_building.p)
#define MEISTER_NAME ((char*) &meister->f_30)

/* ADDRESS: GOLDTL 0x004813b0 */
/* ADDRESS: GOLDDETL 0x00470360 */
/* ADDRESS: GOLDDE 0x00481ef0 */
void ai_CalcMeisterDiebe(ENTITY_SLOT* meister)
{
	OBJECT_INSTANCE* objekt;
	OBJECT_INSTANCE* lager;
	OBJECT_INSTANCE* besitzer;
	BUILDING_RECORD* gebaeude;
	BUILDING_RECORD* ziel;
	BUILDING_PROTOTYPE* prototyp;
	HE_ACTION_RECORD* handlung;
	AI_THIEF_ACTION_MSG nachricht;
	char text_buf[0x400];
	float faktor;
	float max_faktor;
	float beste_wertung;
	float wert;
	int zentrum_x;
	int zentrum_y;
	int treffer;
	int summe;
	int auswahl;
	int ressourcen_zahl;
	int anzahl;
	int i;
	int j;

	lager = 0;
	for (objekt = gm_ff_Objekt(HOME->object_list_head.s32, 2, 6, 0, 0x116); !lager && objekt; objekt = gm_fn_Objekt()) {
		if (gm_FindById(0, (void**) &besitzer, 0, objekt->parent_entity_id.s32) &&
			((OBJECT_PROTOTYPE*) lpObjektePROT)[besitzer->type.u16].kind == 2) {
			lager = objekt;
		}
	}
	if (lager) {
		ai_GoodsPlanCount = 0;
		ai_SupplyReqLen = 0;
		ai_CollectGoodsResources(meister, (char*) lager);
		ai_PlanMeisterSupplies((ENTITY_RECORD*) meister, (unsigned int) lager, HOME->ai_budget_allowance);
		ai_ArmMeisterWorkers((char*) meister, (char*) lager);
		if (ai_Storage.ai_MeisterDebugState.owner == meister->home_building.p) {
			for (i = 0; ai_Storage.ai_MeisterDebugState.tracked_count < 4 && i < ai_SupplyReqLen; i++) {
				ai_Storage.ai_MeisterDebugState.entries[ai_Storage.ai_MeisterDebugState.tracked_count] =
					ai_MeisterReqTables.ai_ResourceRequests[i];
				ai_Storage.ai_MeisterDebugState.tracked_count++;
			}
		}
		ai_MeisterCollectTrans(meister);
		ai_MeisterTrade(meister, lager);
	}
	ai_ManageMeisterWorkers(meister);
	ai_MeisterLagerBauen((char*) lager, meister, 10);
	ai_RequestAusbauUpgrade((char*) lager, meister, 10);
	ai_MeisterUpgrades(meister);
	if (gm_ff_Objekt(HOME->object_list_head.s32, 2, 6, 0, 0x60)) {
		ai_PickWorkersForTraining((struct AI_TRAIN_MEISTER_ENTITY*) meister);
	}
	ai_PostWorkerTraining((struct WORKER_RECOVERY_UNIT*) meister);

	if ((unsigned short) gm_ClockTimestampNow.b > 6 &&
		((unsigned short) gm_ClockTimestampNow.b + meister->entity_id.u32) % 3 == 0) {
		if (meister->f_1b4.s32 & 0x20) {
			return;
		}
		meister->f_1b4.s32 |= 0x20;

		/* helpers at home, and those without a task */
		summe = 0;
		treffer = 0;
		for (i = 0; i < 768; i++) {
			if (ENTITIES[i].health.u8 > 0 && ENTITIES[i].entity_index.u16 != 0xffff &&
				ENTITIES[i].entity_state.u8 != 0xa && ENTITIES[i].home_building.p == meister->home_building.p &&
				ENTITIES[i].role_id.u8 && ENTITIES[i].character_instance.p &&
				*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
					((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32) {
				summe++;
				if (!ENTITIES[i].assigned_action.p) {
					treffer++;
				}
			}
		}
		if (ai_Storage.ai_MeisterDebugState.owner == meister->home_building.p) {
			(*(int*) ((char*) &ai_Storage.ai_MeisterDebugState + 0x14)) = treffer;
			if (meister->ai_target_entity_id != -1) {
				(*(int*) ((char*) &ai_Storage.ai_MeisterDebugState + 0x4)) =
					(int) gm_SearchTable67(meister->ai_target_entity_id);
			}
		}
		if (treffer < MIN(summe >> 1, summe - (summe >> 1))) {
			sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s hat gerade keine Leute...", MEISTER_NAME);
			return;
		}

		if (ENTITIES[HOME->slot_index.u16].entity_state.u8 != 6 &&
			ENTITIES[HOME->slot_index.u16].entity_state.u8 != 7) {
			if (gm_RandomFloat01() > 0.85 && treffer >= 3 && gm_ClockTimestampNow.a >= 7 - gm_DifficultyLevel) {
				auswahl = 3;
			}
			else {
				auswahl = gm_RandomMod(3);
			}
		}
		else {
			auswahl = gm_RandomMod(2);
			if (auswahl && meister->ai_target_entity_id != -1 && gm_RandomMod(2)) {
				auswahl = 0;
			}
		}

		/* kidnapping is rare */
		if (auswahl == 1 && gm_RandomFloat01() < 0.95) {
			auswahl = 2;
		}

		/* burglary, or spying first */
		if (auswahl == 0) {
			sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s m\366chte einbrechen", MEISTER_NAME);
			if (meister->ai_target_entity_id != -1) {
				ziel = gm_SearchTable67(meister->ai_target_entity_id);
				/* NOLINTBEGIN(bugprone-branch-clone): native clears target on null or same-town. */
				if (!ziel) {
					meister->ai_target_entity_id = -1;
				}
				else if (ziel->slot_index.u16 == HOME->slot_index.u16) {
					meister->ai_target_entity_id = -1;
				}
				/* NOLINTEND(bugprone-branch-clone) */
			}
			if (meister->ai_target_entity_id == -1) {
				max_faktor = 0.0f;
				zentrum_x = 0;
				for (zentrum_y = 0; zentrum_y < 8; zentrum_y++) {
					for (zentrum_x = 0; zentrum_x < 8; zentrum_x++) {
						wert =
							(unsigned short) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[zentrum_x][zentrum_y]
									.demand *
								0.125f +
							(unsigned short) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[zentrum_x][zentrum_y]
								.supply;
						if (!(max_faktor > wert)) {
							max_faktor = wert;
						}
					}
				}
				if (max_faktor == 0.0f) {
					max_faktor = 1.0f;
				}
				ziel = 0;
				for (i = 0, gebaeude = (BUILDING_RECORD*) spiel_BuildingStateData.lpGebaeudeINST; i < 256;
					 i++, gebaeude++) {
					if (gebaeude->type.u8) {
						prototyp = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[gebaeude->type.u8];
						if (gebaeude->slot_index.u16 != HOME->slot_index.u16 && gebaeude->slot_index.u16 != 0xffff &&
							!(gebaeude->state_flags.u8[0] & 1) &&
							gebaeude->slot_index.u16 != *(unsigned short*) gm_CityEntity &&
							!gm_CheckEntityType(gebaeude) && prototyp->category != 0x21 &&
							he_HasNoActiveAction0x62(gebaeude)) {
							if (gebaeude->scene_object.p &&
								sim_Supermap2Tile(gebaeude->scene_object.s32 + 0x4c, &zentrum_x, &zentrum_y)) {
								faktor =
									1.0f - ((unsigned short) ((CRIME_GRID_CELL*)
																  sim_Globals.gm_CrimeGrid)[zentrum_y + zentrum_x * 8]
													.demand *
												0.125f +
											(unsigned short) ((CRIME_GRID_CELL*)
																  sim_Globals.gm_CrimeGrid)[zentrum_y + zentrum_x * 8]
												.supply) /
											   max_faktor;
							}
							else {
								faktor = 0.0f;
							}
							faktor = (8.0f - gm_GetBuildingProtLevel((unsigned char*) gebaeude)) * faktor * 0.5;
							faktor = gm_RandomMod(100) * faktor * 0.01;
							/* NOLINTNEXTLINE(bugprone-branch-clone): native keeps both stores. */
							if (!ziel) {
								beste_wertung = faktor;
								ziel = gebaeude;
							}
							else if (
								gm_CalcOwnerAndStockValue(gebaeude, lager != 0) * faktor >
								gm_CalcOwnerAndStockValue(ziel, lager != 0) * beste_wertung
							) {
								beste_wertung = faktor;
								ziel = gebaeude;
							}
						}
					}
				}
				if (ziel) {
					meister->ai_target_entity_id = ziel->entity_id.s32;
				}
				else {
					meister->ai_target_entity_id = -1;
				}
			}
			if (ziel) {
				for (objekt = gm_ff_Objekt(HOME->object_list_head.s32, 1, 0, 0xca); objekt; objekt = gm_fn_Objekt()) {
					if (*(int*) ((char*) objekt + 0x2a) == ziel->entity_id.s32) {
						break;
					}
				}
				if (objekt &&
					(objekt->f_37 >= 0x5f || !((float) objekt->f_37 < gm_RandomMod(20) + objekt->f_36.u8 * 2.0f))) {
					handlung = he_ff_Handlung(2, 0, 0x40, 3, HOME->entity_id.s32);
					while (handlung && handlung->f_ac.s32 != ziel->entity_id.s32) {
						handlung = he_fn_Handlung();
					}
					if (!handlung) {
						handlung = he_ff_Handlung(2, 0, 0x3f, 3, HOME->entity_id.s32);
						while (handlung && handlung->f_ac.s32 != ziel->entity_id.s32) {
							handlung = he_fn_Handlung();
						}
					}
					if (!handlung) {
						sprintf(
							text_buf,
							"ai_CalcMeisterDiebe(): Meister %s bricht bei '%s' ein",
							MEISTER_NAME,
							&ziel->name_first_byte
						);
						memset(&nachricht, 0, sizeof(nachricht));
						nachricht.message_type = 0x3f;
						nachricht.owner_entity_id = ENTITIES[HOME->slot_index.u16].entity_id.s32;
						nachricht.home_building_entity_id = HOME->entity_id.s32;
						nachricht.game_time = gm_ClockTimestampNow.a;
						nachricht.game_time_hour = gm_ClockTimestampNow.b;
						nachricht.game_time_slice = gm_ClockTimestampNow.c;
						nachricht.game_time_tail_word = gm_ClockTimestampNow.d;
						nachricht.f36 = 1;
						nachricht.f58 = ziel->entity_id.s32;
						nachricht.f5c = HOME->entity_id.s32;
						ressourcen_zahl = MIN(treffer, 8);
						anzahl = 0;
						for (i = 0; anzahl < ressourcen_zahl && i < 768; i++) {
							if (ENTITIES[i].entity_index.u16 != 0xffff &&
								ENTITIES[i].home_building.p == meister->home_building.p && ENTITIES[i].role_id.u8 &&
								!ENTITIES[i].assigned_action.p && ENTITIES[i].character_instance.p &&
								*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
									((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32) {
								nachricht.candidate_entity_ids[anzahl] = ENTITIES[i].entity_id.s32;
								anzahl++;
							}
						}
						for (; anzahl < 8; anzahl++) {
							nachricht.candidate_entity_ids[anzahl] = -1;
						}
						if (nachricht.candidate_entity_ids[0] == -1) {
							return;
						}
						cm_SendCopyEntityData(&nachricht);
						meister->ai_target_entity_id = -1;
					}
					else {
						sprintf(
							text_buf,
							"ai_CalcMeisterDiebe(): Meister %s hat aber noch eine Spionage bei '%s' nicht beendet",
							MEISTER_NAME,
							&ziel->name_first_byte
						);
					}
					return;
				}
				handlung = he_ff_Handlung(2, 0, 0x40, 3, HOME->entity_id.s32);
				while (handlung && handlung->f_ac.s32 != ziel->entity_id.s32) {
					handlung = he_fn_Handlung();
				}
				if (!handlung) {
					handlung = he_ff_Handlung(2, 0, 0x3f, 3, HOME->entity_id.s32);
					while (handlung && handlung->f_ac.s32 != ziel->entity_id.s32) {
						handlung = he_fn_Handlung();
					}
				}
				if (!handlung) {
					sprintf(
						text_buf,
						"ai_CalcMeisterDiebe(): Meister %s spioniert bei '%s'",
						MEISTER_NAME,
						&ziel->name_first_byte
					);
					memset(&nachricht, 0, sizeof(nachricht));
					nachricht.message_type = 0x40;
					nachricht.owner_entity_id = ENTITIES[HOME->slot_index.u16].entity_id.s32;
					nachricht.home_building_entity_id = HOME->entity_id.s32;
					nachricht.game_time = gm_ClockTimestampNow.a;
					nachricht.game_time_hour = gm_ClockTimestampNow.b;
					nachricht.game_time_slice = gm_ClockTimestampNow.c;
					nachricht.game_time_tail_word = gm_ClockTimestampNow.d;
					nachricht.f36 = 1;
					nachricht.f58 = ziel->entity_id.s32;
					nachricht.f5c = HOME->entity_id.s32;
					ressourcen_zahl = MIN(treffer, 8);
					anzahl = 0;
					for (i = 0; anzahl < ressourcen_zahl && i < 768; i++) {
						if (ENTITIES[i].entity_index.u16 != 0xffff &&
							ENTITIES[i].home_building.p == meister->home_building.p && ENTITIES[i].role_id.u8 &&
							!ENTITIES[i].assigned_action.p && ENTITIES[i].character_instance.p &&
							*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
								((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32) {
							nachricht.candidate_entity_ids[anzahl] = ENTITIES[i].entity_id.s32;
							anzahl++;
						}
					}
					for (; anzahl < 8; anzahl++) {
						nachricht.candidate_entity_ids[anzahl] = -1;
					}
					cm_SendCopyEntityData(&nachricht);
				}
				else {
					sprintf(
						text_buf,
						"ai_CalcMeisterDiebe(): Meister %s hat schon eine Spionage bei '%s' laufen",
						MEISTER_NAME,
						&ziel->name_first_byte
					);
				}
				return;
			}
			auswahl = 2;
		}

		/* attack */
		if (auswahl == 3) {
			ai_CalcAngriff(meister, treffer);
			auswahl = 2;
		}

		/* kidnapping */
		if (auswahl == 1) {
			sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s m\366chte entf\374hren", MEISTER_NAME);
			max_faktor = 0.0f;
			for (zentrum_y = 0; zentrum_y < 8; zentrum_y++) {
				for (zentrum_x = 0; zentrum_x < 8; zentrum_x++) {
					wert = (unsigned short) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[zentrum_x][zentrum_y]
								   .demand *
							   0.125f +
						   (unsigned short) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[zentrum_x][zentrum_y]
							   .supply;
					if (!(max_faktor > wert)) {
						max_faktor = wert;
					}
				}
			}
			if (max_faktor == 0.0f) {
				max_faktor = 1.0f;
			}
			ziel = 0;
			for (i = 0, gebaeude = (BUILDING_RECORD*) spiel_BuildingStateData.lpGebaeudeINST; i < 256;
				 i++, gebaeude++) {
				if (gebaeude->type.u8) {
					j = gm_GetBuildingTypeCategory(gebaeude->type.u8);
					if (gebaeude->slot_index.u16 != HOME->slot_index.u16 && gebaeude->slot_index.u16 != 0xffff &&
						!(gebaeude->state_flags.u8[0] & 1) && j != 3 && j != 5 && j != 0 &&
						(!ENTITIES[gebaeude->slot_index.u16].home_building.p ||
						 ((BUILDING_RECORD*) ENTITIES[gebaeude->slot_index.u16].home_building.p)->slot_index.u16 !=
							 HOME->slot_index.u16) &&
						ENTITIES[gebaeude->slot_index.u16].entity_state.u8 <= 7) {
						if (gebaeude->scene_object.p &&
							sim_Supermap2Tile(gebaeude->scene_object.s32 + 0x4c, &zentrum_x, &zentrum_y)) {
							faktor = 1.0f - ((unsigned short) ((CRIME_GRID_CELL(*)[8])(
												 &sim_Globals.gm_CrimeGrid
											 ))[zentrum_x][zentrum_y]
													 .demand *
												 0.125f +
											 (unsigned short) ((CRIME_GRID_CELL(*)[8])(
												 &sim_Globals.gm_CrimeGrid
											 ))[zentrum_x][zentrum_y]
												 .supply) /
												max_faktor;
						}
						else {
							faktor = 0.0f;
						}
						faktor = gm_RandomMod(100) * faktor * 0.01;
						/* NOLINTNEXTLINE(bugprone-branch-clone): native keeps both stores. */
						if (!ziel) {
							beste_wertung = faktor;
							ziel = gebaeude;
						}
						else if (
							gm_AccumulateTyped2(&ENTITIES[gebaeude->slot_index.u16]) * faktor >
							gm_AccumulateTyped2(&ENTITIES[ziel->slot_index.u16]) * beste_wertung
						) {
							beste_wertung = faktor;
							ziel = gebaeude;
						}
					}
				}
			}
			if (gm_ff_Objekt(HOME->object_list_head.s32, 1, 0, 0x65) && ziel && HOME->f_65.s32 == -1) {
				if (he_ff_Handlung(2, 0, 0x3c, 3, HOME->entity_id.s32)) {
					return;
				}
				sprintf(
					text_buf,
					"ai_CalcMeisterDiebe(): Meister %s entf\374hrt %s aus '%s'",
					MEISTER_NAME,
					(char*) &ENTITIES[ziel->slot_index.u16].f_30,
					&ziel->name_first_byte
				);
				memset(&nachricht, 0, sizeof(nachricht));
				nachricht.message_type = 0x3c;
				nachricht.owner_entity_id = ENTITIES[HOME->slot_index.u16].entity_id.s32;
				nachricht.home_building_entity_id = HOME->entity_id.s32;
				nachricht.game_time = gm_ClockTimestampNow.a;
				nachricht.game_time_hour = gm_ClockTimestampNow.b;
				nachricht.game_time_slice = gm_ClockTimestampNow.c;
				nachricht.game_time_tail_word = gm_ClockTimestampNow.d;
				nachricht.f36 = 1;
				nachricht.f58 = ENTITIES[ziel->slot_index.u16].entity_id.s32;
				nachricht.f5c = ziel->entity_id.s32;
				nachricht.f60 = HOME->entity_id.s32;
				ressourcen_zahl = MIN(treffer, gm_RandomMod(3) + 1);
				anzahl = 0;
				for (i = 0; anzahl < ressourcen_zahl && i < 768; i++) {
					if (ENTITIES[i].entity_index.u16 != 0xffff &&
						ENTITIES[i].home_building.p == meister->home_building.p && ENTITIES[i].role_id.u8 &&
						!ENTITIES[i].assigned_action.p && ENTITIES[i].character_instance.p &&
						*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
							((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32) {
						nachricht.candidate_entity_ids[anzahl] = ENTITIES[i].entity_id.s32;
						anzahl++;
					}
				}
				for (; anzahl < 8; anzahl++) {
					nachricht.candidate_entity_ids[anzahl] = -1;
				}
				if (nachricht.candidate_entity_ids[0] == -1) {
					return;
				}
				cm_SendCopyEntityData(&nachricht);
				meister->ai_target_entity_id = -1;
				return;
			}
			auswahl = 2;
		}

		/* pickpocketing */
		if (auswahl > 1) {
			sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s m\366chte Taschen dieben", MEISTER_NAME);
			memset(&nachricht, 0, sizeof(nachricht));
			nachricht.message_type = 0x61;
			nachricht.owner_entity_id = ENTITIES[HOME->slot_index.u16].entity_id.s32;
			nachricht.home_building_entity_id = HOME->entity_id.s32;
			nachricht.game_time = gm_ClockTimestampNow.a;
			nachricht.game_time_hour = gm_ClockTimestampNow.b;
			nachricht.game_time_slice = gm_ClockTimestampNow.c;
			nachricht.game_time_tail_word = gm_ClockTimestampNow.d;
			nachricht.f36 = 1;
			nachricht.f80 = ENTITIES[HOME->slot_index.u16].entity_id.s32;
			ressourcen_zahl = MIN(treffer, 8);
			anzahl = 0;
			for (i = 0; anzahl < ressourcen_zahl && i < 768; i++) {
				if (ENTITIES[i].entity_index.u16 != 0xffff && ENTITIES[i].home_building.p == meister->home_building.p &&
					ENTITIES[i].role_id.u8 && !ENTITIES[i].assigned_action.p && ENTITIES[i].character_instance.p &&
					*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
						((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32) {
					nachricht.candidate_entity_ids[anzahl] = ENTITIES[i].entity_id.s32;
					anzahl++;
				}
			}
			for (; anzahl < 8; anzahl++) {
				nachricht.candidate_entity_ids[anzahl] = -1;
			}
			if (nachricht.candidate_entity_ids[0] != -1) {
				cm_SendCopyEntityData(&nachricht);
			}
		}
	}
	else {
		meister->f_1b4.s32 &= ~0x20;
	}
}

#undef MIN
#undef ENTITIES
#undef HOME
#undef MEISTER_NAME

#if defined(REBREW_GOLDDETL)
void ai_CountProductionGoodsKinds(int* ca, int* cb, PRODUCTION_GOODS_RECORD* n);
#endif
#if defined(REBREW_GOLD)
float hp_GetProdSellPriceFactor(void* a);
void ai_StartGrabpflege(char* obj);
void ai_ClearWorkerAiFlag(struct AI_WORKER_FLAG_ENTITY* entity);
void ai_CalcProductionGoodProfit(PRODUCTION_GOODS_RECORD* good);
void ai_TryHireWorker(ENTITY_SLOT* e);
#endif
/* ================================================================ */
/* [10] ai_CalcMeisterRaeuber.c (0x004823c0) */
/* ================================================================ */
#if !defined(REBREW_GOLD)
int ai_GetMaxActiveTradeActions(void);
#endif
#if defined(REBREW_GOLDDETL)
int gm_CalculateGebaeudeValue(int, int);
int gm_CheckBuildingCategoryForItem(void*, int);
int gm_CollectBuildingStock(void* o, void* out, int producers);
char* gm_FindBuildingPrimarySlot(void*);
char* gm_FindObjektById(int id);
char* gm_FindSlotById(int a, int b);
int gm_GetBuildingTechEffect(void*, int, int);
int gm_GetEntityMood(void* e);
float gm_GetHireWage(void*, int, int, int);
int gm_GetMsgObjektField(void* msg, int obj_id);
WEAPON_SPEC* cmb_GetWeaponDesc(int);
int gm_QueryEntitySum(int, char);
void gv_AssignGraveyardField(void* o);
#endif
void cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int gm_CalcEntityInventoryStats(void*, void*);
#endif

#define ENTITY_SCAN_END ((int) spiel_ActorSlots.g_entity_base)
#define ai_CRIME_GRID_BASE ((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)))

/* ADDRESS: GOLD 0x00482ef0 */
/* ADDRESS: GOLDTL 0x004823c0 */
/* ADDRESS: GOLDDETL 0x00471370 */
/* ADDRESS: GOLDDE 0x00482f00 */
void ai_CalcMeisterRaeuber(AI_MEISTER_CTX* master)
{
	ENTITY_SLOT* meister;
	char buf[0x400];
	char msg[0xf8];
	BUILDING_RECORD* bld;
	char* res;
	char* p;
	char* cand;
	char* query;
	Cell99ef80* cell;
	float weight;
	int n;
	int r;
	float fmax;
	int coord_y;
	float best;
	int coord_x;
	float v;
	int cnt = 0;
	int action;
	char* prot;
	unsigned char kind;
	int hits;
	int freehits;
	int half;
	int i;
	int j;
	int limit;
	int found;
	int idx;
	int scanned;

	meister = (ENTITY_SLOT*) master;
	res = gm_ff_Objekt(*(int*) (meister->home_building.p + 0x5d), 2, 6, 0, 0x116);
	if (res != 0) {
		ai_GoodsPlanCount = 0;
		ai_SupplyReqLen = 0;
		ai_CollectGoodsResources(meister, res);
		ai_PlanMeisterSupplies((ENTITY_RECORD*) meister, (unsigned int) res, *(int*) (meister->home_building.p + 0x39));
		ai_ArmMeisterWorkers((char*) meister, res);
		ai_MeisterCollectTrans(meister);
		ai_MeisterTrade(meister, (OBJECT_INSTANCE*) res);
	}
	ai_ManageMeisterWorkers(meister);
	ai_MeisterLagerBauen(res, meister, 10);
	ai_RequestAusbauUpgrade(res, meister, 10);
	ai_MeisterUpgrades(meister);
	ai_PickWorkersForTraining((struct AI_TRAIN_MEISTER_ENTITY*) meister);
	ai_PostWorkerTraining((struct WORKER_RECOVERY_UNIT*) meister);
	if ((unsigned short) gm_ClockTimestampNow.b > 6 &&
		((unsigned short) gm_ClockTimestampNow.b + meister->entity_id.u32) % 3 == 0) {
		if (meister->f_1b4.s32 & 0x20) {
			return;
		}
		meister->f_1b4.s32 |= 0x20;
		hits = 0;
		freehits = 0;
		for (i = 0; i < 768; i++) {
			if (*(unsigned char*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 8] <= 0) {
				continue;
			}
			if (*(unsigned short*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c] == 0xffff) {
				continue;
			}
			if (((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 2] == 0x0a) {
				continue;
			}
			if (*(int*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x16c] !=
				meister->home_building.s32) {
				continue;
			}
			if (((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x165] == 0) {
				continue;
			}
			if (*(int*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x184] == 0) {
				continue;
			}
			if (*(int*) (*(int*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x184] + 0x2c) !=
				*(int*) (*(int*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x16c] + 1)) {
				continue;
			}
			hits++;
			if (*(int*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x17c] == 0) {
				freehits++;
			}
		}
		if (ai_Storage.ai_MeisterDebugState.owner == (char*) meister->home_building.s32) {
			(*(int*) ((char*) &ai_Storage.ai_MeisterDebugState + 0x14)) = freehits;
			if (meister->ai_target_entity_id != -1) {
				(*(int*) ((char*) &ai_Storage.ai_MeisterDebugState + 0x4)) =
					(int) gm_SearchTable67(meister->ai_target_entity_id);
			}
		}
		half = hits >> 1;
		if (half >= hits - half) {
			half = hits - half;
		}
		if (freehits < half) {
			sprintf(buf, "ai_CalcMeisterR\xe4uber(): Meister %s hat gerade keine Leute...", ((char*) meister) + 0x30);
			return;
		}
		bld = (BUILDING_RECORD*) meister->home_building.p;
		kind = *(unsigned char*) ((char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) +
								  bld->slot_index.u16 * sizeof(ENTITY_RECORD));
		if (kind != 6 && kind != 7) {
			if (gm_RandomFloat01() > 0.85) {
				if (freehits >= 3 && *(int*) &gm_ClockTimestampNow >= 7 - gm_DifficultyLevel) {
					goto attack;
				}
			}
			action = (unsigned short) gm_RandomMod(4);
		}
		else {
			action = (unsigned short) gm_RandomMod(2);
			if (action != 0 && meister->ai_target_entity_id != -1 && gm_RandomMod(2) != 0) {
				goto send48;
			}
		}
		if (action == 3) {
		attack:
			ai_CalcAngriff(meister, freehits);
			goto send48;
		}
		if (action == cnt) {
			if (gm_RandomFloat01() < 0.75) {
				goto send48;
			}
			sprintf(
				buf,
				"ai_CalcMeisterR\xe4uber(): Meister %s m\xf6"
				"chte Geld sch\xfctzen",
				((char*) meister) + 0x30
			);
			fmax = 0.0f;
#if defined(REBREW_GOLD)
			coord_x = (coord_y = 8, p = (char*) ai_CRIME_GRID_BASE + 2, coord_y);
#else
			coord_y = 8;
			j = 8;
			coord_x = 8;
			p = (char*) ai_CRIME_GRID_BASE + 2;
			coord_x = 8;
#endif
			for (; (int) p < ai_CRIME_GRID_BASE + 2 + 0xc0; p += 0x18) {
				for (cell = (Cell99ef80*) p, j = 8; j != 0; j--, cell = (Cell99ef80*) ((char*) cell + 0xc0)) {
					v = (float) *(unsigned short*) ((char*) cell - 2) * 0.125f + (float) *(unsigned short*) cell;
					if (!(fmax > v)) {
						fmax = v;
					}
				}
			}
			if (fmax == 0.0f) {
				fmax = 1.0f;
			}
			cand = 0;
			n = 0x100;
			for (p = (char*) spiel_BuildingStateData.lpGebaeudeINST; n != 0; n--, p += 0xa9) {
				if (*(unsigned char*) p == 0) {
					continue;
				}
				prot = (char*) gm_QueryBaseRegistry.lpGebaeudePROT + *(unsigned char*) p * 0x24d;
				bld = (BUILDING_RECORD*) meister->home_building.p;
				if (*(unsigned short*) (p + 0x27) == bld->slot_index.u16) {
					continue;
				}
				if (*(unsigned short*) (p + 0x27) == 0xffff) {
					continue;
				}
				if (*(unsigned char*) (p + 0x5a) & 1) {
					continue;
				}
				if (*(unsigned short*) (p + 0x27) == *(unsigned short*) gm_CityEntity) {
					continue;
				}
				if (gm_CheckEntityType((unsigned char*) p) != 0) {
					continue;
				}
				if (*(unsigned char*) prot == 0x21) {
					continue;
				}
				if (*(int*) (p + 0x61) != 0 && sim_Supermap2Tile(*(int*) (p + 0x61) + 0x4c, &coord_y, &coord_x) != 0) {
					r = (coord_y * 8 + coord_x) * 0x18;
					weight = 1.0f - ((float) (*(unsigned short*) ((char*) ai_CRIME_GRID_BASE + r)) * 0.125f +
									 (float) (*(unsigned short*) ((char*) ai_CRIME_GRID_BASE + r + 2))) /
										fmax;
				}
				else {
					weight = 0.0f;
				}
				r = gm_RandomMod(100);
				weight = (float) r * weight * 0.01;
				if (cand == 0) {
					best = weight;
				}
				else {
					v = (float) gm_AccumulateTyped2(
							((char*) spiel_ActorSlots.gm_EntitySlotTable) +
							*(unsigned short*) (p + 0x27) * sizeof(ENTITY_RECORD)
						) *
						weight;
					if ((float) gm_AccumulateTyped2(
							((char*) spiel_ActorSlots.gm_EntitySlotTable) +
							*(unsigned short*) (cand + 0x27) * sizeof(ENTITY_RECORD)
						) * best <
						v) {
						best = weight;
					}
					else {
						continue;
					}
				}
				cand = p;
			}
			meister->ai_target_entity_id = *(int*) (cand + 1);
			sprintf(
				buf,
				"ai_CalcMeisterR\xe4uber(): Meister %s sch\xfctzt Geld bei '%s'",
				((char*) meister) + 0x30,
				cand + 5
			);
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x62;
			bld = (BUILDING_RECORD*) meister->home_building.p;
			idx = bld->slot_index.u16;
			((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 =
				*(int*) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + idx * sizeof(ENTITY_RECORD));
			((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = bld->entity_id.s32;
			((HE_MESSAGE_HEADER*) msg)->game_time = *(int*) &gm_ClockTimestampNow;
			((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_ClockTimestampNow.b;
			((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_ClockTimestampNow.c;
			((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_ClockTimestampNow.d;
			msg[0x36] = 2;
			*(int*) (msg + 0x58) = -1;
			*(int*) (msg + 0x5c) = *(int*) (cand + 1);
			*(int*) (msg + 0x68) = bld->entity_id.s32;
			query = gm_SetupEntityQuery((char*) bld);
			if (query == 0) {
				sprintf(buf, "ai_CalcMeisterWache() : gm_GetGebaeudeHauptraum() failed !!!");
				return;
			}
			*(int*) (msg + 0x6c) = *(int*) (query + 2);
			for (p = ((char*) spiel_ActorSlots.gm_EntitySlotTable);
				 cnt == 0 && (int) (p + 0x165) < ENTITY_SCAN_END + 0x165;
				 p += sizeof(ENTITY_RECORD)) {
				if (*(unsigned short*) p != 0xffff && *(int*) (p + 0x16c) == meister->home_building.s32 &&
					*(unsigned char*) (p + 0x165) != 0 && *(int*) (p + 0x17c) == 0 && *(int*) (p + 0x184) != 0 &&
					*(int*) (*(int*) (p + 0x184) + 0x2c) == *(int*) (*(int*) (p + 0x16c) + 1)) {
					*(int*) (msg + 0x58) = *(int*) (p + 4);
					cnt++;
				}
			}
			if (*(int*) (msg + 0x58) == -1) {
				return;
			}
			cm_SendCopyEntityData(msg);
			return;
		}
		if (action < 1) {
			return;
		}
	send48:
		sprintf(
			buf,
			"ai_CalcMeisterR\xe4uber(): Meister %s m\xf6"
			"chte sich auf die Lauer legen",
			((char*) meister) + 0x30
		);
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x48;
		bld = (BUILDING_RECORD*) meister->home_building.p;
		idx = bld->slot_index.u16;
		((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 =
			*(int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 4 + idx * sizeof(ENTITY_RECORD));
		((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = bld->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->game_time = *(int*) &gm_ClockTimestampNow;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_ClockTimestampNow.b;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_ClockTimestampNow.c;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_ClockTimestampNow.d;
		msg[0x36] = 2;
		r = gm_RandomMod(8);
		{
			char* s = g_AmbushLocationNames[r];
			char* d = msg + 0x58;
			while ((*d++ = *s++) != 0)
				;
		}
		limit = freehits;
		if (limit >= 8) {
			limit = 8;
		}
		scanned = 0;
		found = 0;
		if (limit > 0) {
			p = ((char*) spiel_ActorSlots.gm_EntitySlotTable);
			for (; scanned < limit; p += sizeof(ENTITY_RECORD)) {
				if (scanned >= 4) {
					break;
				}
				if ((int) (p + 0x165) >= ENTITY_SCAN_END + 0x165) {
					break;
				}
				if (*(unsigned short*) p != 0xffff && *(int*) (p + 0x16c) == meister->home_building.s32 &&
					*(unsigned char*) (p + 0x165) != 0 && *(int*) (p + 0x17c) == 0 && *(int*) (p + 0x184) != 0 &&
					*(int*) (*(int*) (p + 0x184) + 0x2c) == *(int*) (*(int*) (p + 0x16c) + 1)) {
					*(int*) (msg + 0x38 + found * 4) = *(int*) (p + 4);
					found++;
					scanned++;
				}
			}
		}
		if (found < 8) {
			for (i = found; i < 8; i++) {
				*(int*) (msg + 0x38 + i * 4) = -1;
			}
		}
		if (((HE_MESSAGE_HEADER*) msg)->actor_entity_id == -1) {
			return;
		}
		if (scanned < 2) {
			return;
		}
		cm_SendCopyEntityData(msg);
	}
	else {
		meister->f_1b4.s32 &= ~0x20;
	}
}

#undef ENTITY_SCAN_END
#undef ai_CRIME_GRID_BASE

/* ================================================================ */
/* [11] ai_CalcMeisterBank.c (0x00482b60) */
/* ================================================================ */
typedef struct Stat {
	int v[9];
} Stat;
/* SIZE 0x24 */

/* Nudges the stock level of the entity's home building towards the level the
   entity is drifting to, then rebalances the building's per-kind stock against
   the entity's total. */
/* ADDRESS: GOLDTL 0x00482b60 */
/* ADDRESS: GOLDDETL 0x00471b10 */
/* ADDRESS: GOLD 0x00483690 */
/* ADDRESS: GOLDDE 0x004836a0 */
void ai_CalcMeisterBank(AI_MEISTER_CTX* master)
{
	ENTITY_SLOT* e;
	Stat st;
	BUILDING_RECORD* o;
	int n;
	int i;
	int sum;
	int d;
	int t;
	int total;

	e = (ENTITY_SLOT*) master;
	if (e->f_1c8.s32 & 8) {
		return;
	}
	if (!gm_GetLawEntry(0xe, &st)) {
		return;
	}
	n = 0;
	if (he_ff_Handlung(2, 0, 0x23, 3, ((BUILDING_RECORD*) e->home_building.p)->entity_id.s32)) {
		do {
			n++;
		} while (he_fn_Handlung());
	}
	if (abs(((BUILDING_RECORD*) e->home_building.p)->f_65.s32 - st.v[6]) > 3) {
		if (((BUILDING_RECORD*) e->home_building.p)->f_65.s32 > st.v[6]) {
			t = ((BUILDING_RECORD*) e->home_building.p)->f_65.s32 - 1;
		}
		else {
			t = ((BUILDING_RECORD*) e->home_building.p)->f_65.s32 + 1;
		}
		cm_BeginPacketFieldDelta(
			(char*) ((BUILDING_RECORD*) e->home_building.p),
			((BUILDING_RECORD*) e->home_building.p)->entity_id.s32
		);
		cm_AppendPacketFieldDelta(
			4,
			1,
			(unsigned short) (e->home_building.u16 - *(unsigned short*) &cm_AttrDeltaBase) + 0x65,
			(char*) &t
		);
		cm_RequestChangeAttribute();
	}
	else if (n == 0) {
		if (((BUILDING_RECORD*) e->home_building.p)->f_65.s32 <= st.v[6] - 2) {
			goto stock_done;
		}
		t = ((BUILDING_RECORD*) e->home_building.p)->f_65.s32 - (gm_RandomMod(3) & 0xffff) - 1;
		if (st.v[6] - 2 > t) {
			t = st.v[6] - 2;
		}
		if (t < 4) {
			t = 4;
		}
		cm_BeginPacketFieldDelta(
			(char*) ((BUILDING_RECORD*) e->home_building.p),
			((BUILDING_RECORD*) e->home_building.p)->entity_id.s32
		);
		cm_AppendPacketFieldDelta(
			4,
			1,
			(unsigned short) (e->home_building.u16 - *(unsigned short*) &cm_AttrDeltaBase) + 0x65,
			(char*) &t
		);
		cm_RequestChangeAttribute();
	}
	else {
		if (n <= 3 || ((BUILDING_RECORD*) e->home_building.p)->f_65.s32 >= st.v[6]) {
			goto stock_done;
		}
		t = ((BUILDING_RECORD*) e->home_building.p)->f_65.s32 + (gm_RandomMod(3) & 0xffff) + 1;
		if (t >= st.v[6] + 3) {
			t = st.v[6] + 3;
		}
		cm_BeginPacketFieldDelta(
			(char*) ((BUILDING_RECORD*) e->home_building.p),
			((BUILDING_RECORD*) e->home_building.p)->entity_id.s32
		);
		cm_AppendPacketFieldDelta(
			4,
			1,
			(unsigned short) (e->home_building.u16 - *(unsigned short*) &cm_AttrDeltaBase) + 0x65,
			(char*) &t
		);
		cm_RequestChangeAttribute();
	}
stock_done:
	sum = 0;
	for (i = 1; i < 4; i++) {
		t = gm_QueryEntitySum(((BUILDING_RECORD*) e->home_building.p)->object_list_head.s32, i);
		total = e->ai_spending_budget;
		if (t < total * 3 / 0x14) {
			d = total * 5 / 0x14 - t;
			sum += d;
			cm_SendLogAction((int) "Bankmeister");
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(o->entity_id.s32, -1, i, d);
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(
				-1,
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + o->slot_index.u16 * 0x21c),
				gm_ActiveTownIndex,
				(d * 1.03)
			);
			cm_SendTraceEnd((int) "Bankmeister");
		}
		else if (t > total * 6 / 0x14) {
			d = t - total * 4 / 0x14;
			sum -= d;
			cm_SendLogAction((int) "Bankmeister");
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + o->slot_index.u16 * 0x21c),
				-1,
				gm_ActiveTownIndex,
				d
			);
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(-1, o->entity_id.s32, i, (d * 1.03));
			cm_SendTraceEnd((int) "Bankmeister");
		}
	}
	t = gm_QueryEntitySum(((BUILDING_RECORD*) e->home_building.p)->object_list_head.s32, gm_ActiveTownIndex);
	total = e->ai_spending_budget;
	if ((double) t < 1.5 * (double) total && total - sum > 0) {
		o = (BUILDING_RECORD*) e->home_building.p;
		d = o->entity_id.s32;
		cm_RequestMoveCredits(
			d,
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + o->slot_index.u16 * 0x21c),
			gm_ActiveTownIndex,
			((total - sum) * 0.8)
		);
	}
	else {
		o = (BUILDING_RECORD*) e->home_building.p;
		if (((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2))[o->slot_index.u16].kind != 6 &&
			((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2))[o->slot_index.u16].kind != 7 &&
			t > total * 2) {
			d = o->entity_id.s32;
			cm_RequestMoveCredits(
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + o->slot_index.u16 * 0x21c),
				d,
				gm_ActiveTownIndex,
				(t - total * 2.25)
			);
		}
	}
	e->f_1c8.s32 |= 8;
}

/* ================================================================ */
/* [12] ai_CalcMeisterFern.c (0x00482f20) */
/* ================================================================ */
#pragma pack(push, 1)
/* SIZE 0x43 */
typedef struct {
	unsigned short id;
	char pad2[0x1a];
	int owner;
	char pad20[0x23];
} Slot;

/* SIZE 0x41 */
typedef struct {
	unsigned char kind;
	char pad1[0x40];
} Kind;

/* SIZE 0x24d */
typedef struct {
	char pad0[0x247];
	unsigned char level;
	char pad248[5];
} Level;
#pragma pack(pop)

#if defined(REBREW_GOLD)
int ai_GetMaxActiveTradeActions(void);
#endif

#if defined(REBREW_GOLDDETL)
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void gm_AddTime(void* clock, int hours, int minutes, int seconds);
unsigned char* gv_FindLowestCostSlot(void* e, unsigned char lim);
int ai_eval_CurrentTransporterCount(void);
void he_MessageBoxQuickjump(int a, int b, void* text, int c, int d, int e, int f, int g, int h);
float hp_GetProdSellPriceFactor(void* a);
void io_sprintf(void* out, int id, ...);
void ai_StartGrabpflege(char* obj);
void ai_ClearWorkerAiFlag(struct AI_WORKER_FLAG_ENTITY* entity);
void ai_CalcProductionGoodProfit(PRODUCTION_GOODS_RECORD* good);
void ai_TryHireWorker(ENTITY_SLOT* e);
#endif
/* ADDRESS: GOLDDETL 0x00471ed0 */
/* ADDRESS: GOLDDE 0x00483a60 */
void ai_CalcMeisterFern(char* meister)
{
	int flag;
	char* warehouse;
	char* cart;
	char* e;
	char* bld;
	Slot* s;
	float f;
	int i;
	unsigned char lvl;

	if ((((ENTITY_SLOT*) meister)->entity_id.u32 + (unsigned short) gm_ClockTimestampNow.b) % 3 == 0) {
		if (((ENTITY_SLOT*) meister)->f_1b4.s32 & 0x20) {
			return;
		}
		warehouse = gm_ff_Objekt(*(int*) (*(char**) (meister + 0x16c) + 0x5d), 2, 6, 0, 0x116);
		if (warehouse == 0) {
			return;
		}
		ai_MeisterLagerBauen(warehouse, (ENTITY_SLOT*) meister, 0x14);
		ai_RequestAusbauUpgrade(warehouse, (ENTITY_SLOT*) meister, 0x32);
		flag = 1;
		s = (Slot*) gm_QueryBaseRegistry.lpObjekteINST;
		for (i = 0; flag && i < 0x5008; s++, i++) {
			if (s->id != 0 && ((OBJECT_PROTOTYPE*) lpObjektePROT)[s->id].kind == 0x1d &&
				s->owner == *(int*) (*(char**) (meister + 0x16c) + 1) && s->id == 0x136) {
				flag = 0;
			}
		}
		ai_GearData.ai_TradeCartCount = 0;
		bld = *(char**) (meister + 0x16c);
		for (cart = gm_ff_Objekt(
				 ((BUILDING_RECORD*) bld)->object_list_head.s32,
				 3,
				 6,
				 4,
				 0x1d,
				 3,
				 ((BUILDING_RECORD*) bld)->slot_index.u16
			 );
			 cart != 0;
			 cart = gm_fn_Objekt()) {
			if (((OBJECT_INSTANCE*) cart)->f_1c.s32 != *(int*) (*(char**) (meister + 0x16c) + 1)) {
				continue;
			}
			for (e = he_ff_Handlung(2, 0, 0xb, 3, *(int*) (*(char**) (meister + 0x16c) + 1)); e != 0;
				 e = he_fn_Handlung()) {
				if (((HE_ACTION_RECORD*) e)->f_ac.s32 == ((OBJECT_INSTANCE*) cart)->entity_id.s32) {
					break;
				}
			}
			if (e == 0 && ai_GearData.ai_TradeCartCount < 0x10) {
				ai_TradeCartList[ai_GearData.ai_TradeCartCount++] = cart;
			}
		}
		if (ai_GearData.ai_TradeCartCount == 0) {
			ai_MeisterCollectTrans((ENTITY_SLOT*) meister);
			return;
		}
		((ENTITY_SLOT*) meister)->f_1b4.s32 |= 0x20;
		ai_BuildFernTradeLists(meister, warehouse, flag);
		bld = *(char**) (meister + 0x16c);
		lvl = ((Level*) gm_QueryBaseRegistry.lpGebaeudePROT)[((BUILDING_RECORD*) bld)->type.u8].level;
		if (lvl == 1) {
			f = ((BUILDING_RECORD*) bld)->ai_budget_allowance * 1.5625e-05f;
		}
		else if (lvl == 2) {
			f = ((BUILDING_RECORD*) bld)->ai_budget_allowance * 7.8125e-06f;
		}
		else if (lvl == 3) {
			f = ((BUILDING_RECORD*) bld)->ai_budget_allowance * 3.90625e-06f;
		}
		f = f * 0.5f + 0.25f;
		if (ai_SupplyReqLen != 0) {
			if (ai_GoodsPlanCount != 0) {
				if ((*(int*) ((char*) ai_MeisterReqTables.ai_ResourceRequests + 0x34)) *
						(*(float*) ((char*) ai_MeisterReqTables.ai_ResourceRequests + 0x20)) * f >
					(1.0f - f) * (*(int*) ((char*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans + 0x4c)) *
						(*(float*) ((char*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans + 0x34))) {
					ai_MeisterTradeFernEinkauf(meister, warehouse);
				}
				else {
					ai_MeisterTradeFernEinkaufByRecipe(meister, warehouse);
				}
			}
			else {
				ai_MeisterTradeFernEinkauf(meister, warehouse);
			}
		}
		else if (ai_GoodsPlanCount != 0) {
			ai_MeisterTradeFernEinkaufByRecipe(meister, warehouse);
		}
		if (ai_Storage.ai_MeisterDebugState.owner == *(char**) (meister + 0x16c)) {
			for (i = 0; ai_Storage.ai_MeisterDebugState.tracked_count < 4 && i < ai_SupplyReqLen; i++) {
				ai_Storage.ai_MeisterDebugState.entries[ai_Storage.ai_MeisterDebugState.tracked_count] =
					ai_MeisterReqTables.ai_ResourceRequests[i];
				ai_Storage.ai_MeisterDebugState.tracked_count++;
			}
		}
	}
	else {
		((ENTITY_SLOT*) meister)->f_1b4.s32 &= ~0x20;
	}
}

#if defined(REBREW_GOLD)
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void gm_AddTime(void* clock, int hours, int minutes, int seconds);
unsigned char* gv_FindLowestCostSlot(void* e, unsigned char lim);
void he_MessageBoxQuickjump(int a, int b, void* text, int c, int d, int e, int f, int g, int h);
void io_sprintf(void* out, int id, ...);
#endif
/* ================================================================ */
/* [13] ai_StartGrabpflege.c (0x004831f0) */
/* ================================================================ */

struct unit;

/* ADDRESS: GOLD 0x00483d20 */
/* ADDRESS: GOLDDE 0x00483d30 */
/* ADDRESS: GOLDTL 0x004831f0 */
/* ADDRESS: GOLDDETL 0x004721a0 */
void ai_StartGrabpflege(char* obj)
{
	char* e;
	char* found;
	ENTITY_RECORD* p;
	char* parent;
	char* q;
	char* r;
	int mode;

	mode = gm_ClockTimestampNow.b;
	if ((short) mode != 7 && (short) mode != 0xc && (short) mode != 0x12) {
		((ENTITY_SLOT*) obj)->f_1b4.s32 &= ~0x800;
		return;
	}
	if (((ENTITY_SLOT*) obj)->f_1b4.s32 & 0x800) {
		return;
	}
	((ENTITY_SLOT*) obj)->f_1b4.s32 |= 0x800;
	if (he_ff_Handlung(2, 0, 0x8d, 3, *(int*) ((char*) ((ENTITY_SLOT*) obj)->home_building.s32 + 1)) != 0) {
		return;
	}
	e = (char*) gv_FindLowestCostSlot((char*) ((ENTITY_SLOT*) obj)->home_building.s32, (gm_RandomMod(0x40) + 0x80));
	if (e == 0) {
		return;
	}
	found = 0;
	p = (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable);
	while (found == 0) {
		if ((int) &((ENTITY_SLOT*) p)->assigned_action >=
			((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 0x65578))) {
			break;
		}
		if (p->entity_index != 0xffff) {
			parent = p->home_building_ptr;
			if (parent == (char*) ((ENTITY_SLOT*) obj)->home_building.s32) {
				if (p->role_flags[0] != 0) {
					q = ((ENTITY_SLOT*) p)->assigned_action.p;
					if (q == 0 || *(unsigned char*) q == 4 || *(unsigned char*) q == 0x8c) {
						r = ((ENTITY_SLOT*) p)->character_instance.p;
						if (r != 0 && *(int*) (r + 0x2c) == *(int*) (parent + 1)) {
							found = (char*) p;
						}
					}
				}
			}
		}
		p++;
	}
	if (found != 0) {
		{
			char s[0xf8];
			BUILDING_RECORD* c;

			memset(s, 0, sizeof(s));
			c = (BUILDING_RECORD*) ((ENTITY_SLOT*) obj)->home_building.s32;
			s[4] = 0x8d;
			((HE_MESSAGE_HEADER*) s)->owner_entity_id.s32 =
				*(int*) (c->slot_index.u16 * 0x21c + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)));
			((HE_MESSAGE_HEADER*) s)->target_entity_id.s32 = c->entity_id.s32;
			((HE_MESSAGE_HEADER*) s)->game_time = gm_ClockTimestampNow.a;
			((HE_MESSAGE_HEADER*) s)->game_time_hour.s32 = gm_ClockTimestampNow.b;
			((HE_MESSAGE_HEADER*) s)->game_time_slice = gm_ClockTimestampNow.c;
			((HE_MESSAGE_HEADER*) s)->game_time_tail.u16 = gm_ClockTimestampNow.d;
			s[0x36] = 1;
			*(int*) (s + 0x5c) = *(int*) e;
			s[0x60] = gm_GetEntitySlotIndex((int) c->f_65.p, e);
			((HE_MESSAGE_HEADER*) s)->actor_entity_id = *(int*) (found + 4);
			cm_SendCopyEntityData(s);
		}
	}
}

/* ================================================================ */
/* [14] gm_UpdateWorkerArrival.c (0x004833a0) */
/* ================================================================ */
typedef struct AI_WORKER_FLAG_ENTITY {
	unsigned short id;
	unsigned char kind;
	char pad3[0x165 - 3];
	unsigned char role;
	char pad166[0x16c - 0x166];
	char* home;
	char pad170[0x184 - 0x170];
	char* job;
	char pad188[0x1b4 - 0x188];
	unsigned int flags;
	char pad1b8[0x21c - 0x1b8];
} AI_WORKER_FLAG_ENTITY;
/* SIZE 0x21c */

/* ADDRESS: GOLDTL 0x004833a0 */
/* ADDRESS: GOLDDETL 0x00472350 */
/* ADDRESS: GOLDDE 0x00483ee0 */
void ai_ClearWorkerAiFlag(AI_WORKER_FLAG_ENTITY* entity)
{
	AI_WORKER_FLAG_ENTITY* found;
	int i;

	found = 0;
	if ((*(short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 7 &&
		(*(short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 0xc &&
		(*(short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 0x12) {
		entity->flags &= ~0x1000;
		return;
	}
	if (entity->flags & 0x1000) {
		return;
	}
	entity->flags |= 0x1000;
	for (i = 0; found == 0 && i < 768; i++) {
		if (((AI_WORKER_FLAG_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id != 0xffff &&
			((AI_WORKER_FLAG_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].home == entity->home &&
			((AI_WORKER_FLAG_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].role == 0x1c &&
			((AI_WORKER_FLAG_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].kind == 0x14 &&
			(((AI_WORKER_FLAG_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].flags & 1) &&
			((AI_WORKER_FLAG_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].job &&
			*(int*) (((AI_WORKER_FLAG_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].job + 0x2c) ==
				*(int*) (((AI_WORKER_FLAG_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].home + 1)) {
			found = &((AI_WORKER_FLAG_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
		}
	}
	if (found && (float) gm_RandomFloat01() > 0.75f) {
		he_SetEntityScriptFlag((char*) found, 0);
	}
}

/* ================================================================ */
/* [15] ai_PlanMasterProduction.c (0x00483480) */
/* ================================================================ */
#define PROT(id) (((OBJECT_PROTOTYPE*) lpObjektePROT)[id])

/* ADDRESS: GOLDTL 0x00483480 */
/* ADDRESS: GOLDDETL 0x00472430 */
/* ADDRESS: GOLDDE 0x00483fc0 */
void ai_PlanMasterProduction(AI_MEISTER_CTX* master)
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
	rec0 = (OBJECT_INSTANCE*) gm_ff_Objekt(*(int*) (e->home_building.p + 0x5d), 2, 6, 0, 0xff);
	if (rec0 == 0) {
		return;
	}
	rec1 = (OBJECT_INSTANCE*) gm_ff_Objekt(*(int*) (e->home_building.p + 0x5d), 2, 6, 0, 0x2a);
	if (rec1 == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan((ENTITY_SLOT*) e, (OBJECT_INSTANCE*) rec0, (char*) rec1);
	ai_TryHireWorker((ENTITY_SLOT*) e);
	ai_MeisterLagerBauen((char*) rec1, (ENTITY_SLOT*) e, 0x4b);
	ai_RequestAusbauUpgrade((char*) rec1, (ENTITY_SLOT*) e, 0x19);
	ai_MeisterUpgrades((ENTITY_SLOT*) e);
	ai_FlagWorkerTrainingNeeded((struct AI_TRAIN_WORKER_ENTITY*) e);
	ai_SendAction0x8f((char*) e);
	ai_ClearWorkerAiFlag((AI_WORKER_FLAG_ENTITY*) e);
	if ((*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 8 &&
		(*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 0xd) {
		for (i = 0; i < ai_GoodsPlanCount; i++) {
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id == e->ai_planned_goods_id) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
						PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
					e->ai_planned_goods_id = (unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
					found = 1;
				}
				break;
			}
		}
		e->f_1b4.u32 &= ~0x100;
	}
	else if ((e->f_1b4.u32 & 0x100) == 0) {
		e->ai_planned_goods_id = 0;
		e->f_1b4.u32 |= 0x100;
	}
	else if (e->ai_planned_goods_id != 0) {
		for (i = 0; i < ai_GoodsPlanCount; i++) {
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id == e->ai_planned_goods_id) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
						PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
					e->ai_planned_goods_id = (unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
					found = 1;
				}
				break;
			}
		}
	}
	if (found) {
		goto tail;
	}
	if (((char*) spiel_ActorSlots.gm_EntitySlotTable)[*(unsigned short*) (e->home_building.p + 0x27) * 0x21c + 2] ==
		6) {
		gate = hp_PickWeightedProdItem(e->home_building.s32);
		if (gate != 0) {
			for (i = 0; i < 0x20; i++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id == gate) {
					if (rec1->f_1c.u8[0] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_1 &&
						rec1->f_1c.u8[1] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].min_2 &&
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
							PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id).value_036 &&
						(res = (int) gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id)) !=
							0 &&
						gm_eval_SlotVoll(
							(void*) res,
							ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id,
							1000000
						) >= PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id).value_036 +
								 ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].stock) {
						if (ai_CanProduceGood((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1) ==
							0) {
							if (ai_CanProduceGood(
									(char*) e,
									(int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i],
									0
								) != 0) {
								ai_PlanGoodIngredients(
									(char*) e,
									(int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]
								);
								e->ai_planned_goods_id =
									(unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
								sprintf(
									msg,
									"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
									(char*) &PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id) + 1
								);
								goto tail;
							}
						}
						else {
							ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
							ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
							e->ai_planned_goods_id =
								(unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
							sprintf(
								msg,
								"Produktion von %s starten, da Humanplayer es so will.",
								(char*) &PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id) + 1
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
		r = gm_RandomMod(0x20);
		t = order[i];
		order[i] = order[r];
		order[r] = t;
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].flags & 0x400) != 0) {
			continue;
		}
		if ((PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x17 ||
			 PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x25) &&
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			continue;
		}
		if (rec1->f_1c.u8[0] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_1 &&
			rec1->f_1c.u8[1] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_2 &&
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].capacity >=
				PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id).value_036 &&
			(res = (int) gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id)) != 0 &&
			gm_eval_SlotVoll((void*) res, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) >=
				PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id).value_036 +
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock &&
			ai_CanProduceGood((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]], 1) != 0) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].flags |= 8;
			ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]]);
			e->ai_planned_goods_id = (unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(
				msg,
				"Produktion von %s starten",
				(char*) &PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id) + 1
			);
			goto tail;
		}
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].flags & 0x400) != 0) {
			continue;
		}
		if ((PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x17 ||
			 PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id).kind == 0x25) &&
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			continue;
		}
		if (rec1->f_1c.u8[0] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_1 &&
			rec1->f_1c.u8[1] >= ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].min_2 &&
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].capacity >=
				PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id).value_036 &&
			(res = (int) gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id)) != 0 &&
			gm_eval_SlotVoll((void*) res, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) >=
				PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id).value_036 +
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].stock &&
			ai_CanProduceGood((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]], 0) != 0) {
			ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]]);
			e->ai_planned_goods_id = (unsigned short) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(
				msg,
				"Produktion von %s starten obwohl Rohstoffe fehlen",
				(char*) &PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id) + 1
			);
			goto tail;
		}
	}
	e->ai_planned_goods_id = 0;
tail:
	ai_ClearUnusedPlannedStorage((void*) rec1);
	ai_PlanResourceRestock((int) e, (void*) rec1);
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			for (j = 0; j < 4; j++) {
				if (ai_MeisterReqTables
						.ai_ResourceRequests[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j]]
						.stock < PROT(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id).ingredient_amounts[j]) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags &= ~8;
				}
			}
		}
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x400) != 0) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags &= ~8;
		}
	}
	for (i = 0; i < ai_SupplyReqLen; i++) {
		if ((ai_MeisterReqTables.ai_ResourceRequests[i].flags & 0x400) != 0 &&
			(ai_MeisterReqTables.ai_ResourceRequests[i].flags & 0x10) != 0 &&
			ai_MeisterReqTables.ai_ResourceRequests[i].parent_index >= 0) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_MeisterReqTables.ai_ResourceRequests[i].parent_index].flags |=
				0x10;
		}
	}
	if (ai_Storage.ai_MeisterDebugState.owner == e->home_building.p) {
		for (i = 0; ai_Storage.ai_MeisterDebugState.tracked_count < 4 && i < ai_GoodsPlanCount; i++) {
			*(
				 PRODUCTION_GOODS_RECORD*
			) ai_Storage.ai_MeisterDebugState.tracked[ai_Storage.ai_MeisterDebugState.tracked_count] =
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
			for (j = 0; j < 4; j++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j] >= 0) {
					ai_Storage.ai_MeisterDebugState.entries
						[ai_Storage.ai_MeisterDebugState.tracked_count * 4 +
						 ai_Storage.ai_MeisterDebugState.entry_counts[ai_Storage.ai_MeisterDebugState.tracked_count]] =
						ai_MeisterReqTables
							.ai_ResourceRequests[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j]];
					ai_Storage.ai_MeisterDebugState.entry_counts[ai_Storage.ai_MeisterDebugState.tracked_count]++;
				}
			}
			ai_Storage.ai_MeisterDebugState.tracked_count++;
		}
	}
	ai_CancelBlockedActions((ENTITY_SLOT*) e, 4);
	arg.available_slot_count = 0;
	for (i = 0; i < 768; i++) {
		if (*(unsigned char*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 8] > 0 &&
			*(unsigned short*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c] != 0xffff &&
			((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 2] != 0xa &&
			*(int*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x16c] == e->home_building.s32 &&
			((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x165] != 0 &&
			*(int*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x184] != 0 &&
			*(int*) (*(int*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x184] + 0x2c) ==
				*(int*) (*(int*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x16c] + 1) &&
			(*(char**) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x17c] == 0 ||
			 **(char**) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 0x17c] == 4)) {
			((void (*)(int, int, int, int)) he_AssignActionSlot)(
				e->home_building.s32,
				0,
				*(unsigned short*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c],
				0
			);
			arg.available_slot_count++;
		}
	}
	if (ai_Storage.ai_MeisterDebugState.owner == e->home_building.p) {
		ai_Storage.ai_MeisterDebugState.helper_count = arg.available_slot_count;
	}
	ai_StartGrabpflege((char*) e);
	arg.plan_task_count = 0;
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			arg.plan_task_count++;
		}
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			arg.plan_task_count++;
		}
	}
	if (arg.plan_task_count >= arg.available_slot_count) {
		arg.plan_task_count = arg.available_slot_count;
	}
	if (arg.available_slot_count == 0 || arg.plan_task_count == 0) {
		ai_MeisterCollectTrans((ENTITY_SLOT*) e);
		ai_MeisterTrade((ENTITY_SLOT*) e, (OBJECT_INSTANCE*) rec1);
		return;
	}
	arg.master_entity = e;
	arg.rec = rec1;
	arg.zero = 0;
	arg.assigned_slot_count = 0;
	arg.dispatch_round = 0;
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x400) != 0) {
				arg.action_type = 0x8c;
				arg.goods_plan = &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction((int*) &arg);
				if (ai_Storage.ai_MeisterDebugState.owner == e->home_building.p &&
					ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
					*(
						 PRODUCTION_GOODS_RECORD*
					) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
						*arg.goods_plan;
					ai_Storage.ai_MeisterDebugState.dispatched_count++;
				}
			}
		}
		else if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			arg.action_type = 4;
			arg.goods_plan = &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction((int*) &arg);
			if (ai_Storage.ai_MeisterDebugState.owner == e->home_building.p &&
				ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
				*(
					 PRODUCTION_GOODS_RECORD*
				) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
					*arg.goods_plan;
				ai_Storage.ai_MeisterDebugState.dispatched_count++;
			}
		}
	}
	ai_MeisterCollectTrans((ENTITY_SLOT*) e);
	ai_MeisterTrade((ENTITY_SLOT*) e, (OBJECT_INSTANCE*) rec1);
}

#undef PROT

/* ================================================================ */
/* [16] ai_RunWorkshopMaster.c (0x00483f20) */
/* ================================================================ */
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

/* SIZE 0x40, resource entry */
typedef struct {
	int id; /* +0x00 */
	char pad04[0x34];
	int flags; /* +0x38 */
} AI_STORAGE_ITEM_VIEW;

/* Start request handed to ai_DispatchMeisterAction. */
typedef struct {
	int kind;               /* +0x00 */
	int ent;                /* +0x04 */
	int entry;              /* +0x08 */
	void* stock;            /* +0x0c */
	OBJECT_INSTANCE* store; /* +0x10 */
	int jobs;               /* +0x14, starts to spread the workers over */
	int workers;            /* +0x18, free workers */
	int done;               /* +0x1c */
	int used;               /* +0x20 */
} AI_MEISTER_PLAN;

#define type_entry(id) (((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(id)]))
#define PROTO(id) (((OBJECT_PROTOTYPE*) lpObjektePROT)[(id)])
#define ENTITY(id) (((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[(id)])

/* Checks the workshop levels, the capacity and the room for one more batch. */
__inline static int can_store(OBJECT_INSTANCE* stk, int n)
{
	void* holder;

	if (stk->f_1c.u8[0] < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].min_1) {
		return 0;
	}
	if (stk->f_1c.u8[1] < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].min_2) {
		return 0;
	}
	if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].capacity <
		PROTO(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].goods_id).value_036) {
		return 0;
	}
	holder = gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].goods_id);
	if (holder == 0) {
		return 0;
	}
	if (gm_eval_SlotVoll(holder, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].goods_id, 1000000) <
		PROTO(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].goods_id).value_036 +
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].stock) {
		return 0;
	}
	return 1;
}

/* Runs the start preconditions and returns ai_CanProduceGood's answer. */
__inline static int can_start(AI_MASTER_ENTITY* e, OBJECT_INSTANCE* stk, int n, int stock_only)
{
	void* holder;

	if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].flags & 0x400) != 0) {
		return 0;
	}
	if ((PROTO(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].goods_id).kind == 0x17 ||
		 PROTO(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].goods_id).kind == 0x25) &&
		ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].stock >= 5) {
		return 0;
	}
	if (stk->f_1c.u8[0] < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].min_1) {
		return 0;
	}
	if (stk->f_1c.u8[1] < ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].min_2) {
		return 0;
	}
	if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].capacity <
		PROTO(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].goods_id).value_036) {
		return 0;
	}
	holder = gm_FindCityItemHolder(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].goods_id);
	if (holder == 0) {
		return 0;
	}
	if (gm_eval_SlotVoll(holder, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].goods_id, 1000000) <
		PROTO(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].goods_id).value_036 +
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n].stock) {
		return 0;
	}
	return ai_CanProduceGood((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[n], stock_only);
}

/* ADDRESS: GOLDTL 0x00483f20 */
/* ADDRESS: GOLDDETL 0x00472ed0 */
/* ADDRESS: GOLDDE 0x00484a60 */
void ai_RunWorkshopMaster(AI_MEISTER_CTX* master)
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
	rec = gm_ff_Objekt(*(int*) ((char*) e->root + 0x5d), 2, 6, 0, 0xff);
	if (rec == 0) {
		return;
	}
	stk = gm_ff_Objekt(*(int*) ((char*) e->root + 0x5d), 2, 6, 0, 0x2a);
	if (stk == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan((ENTITY_SLOT*) e, (OBJECT_INSTANCE*) rec, (char*) stk);
	ai_ManageMeisterWorkers((ENTITY_SLOT*) e);
	ai_MeisterLagerBauen((char*) stk, (ENTITY_SLOT*) e, 0x4b);
	ai_RequestAusbauUpgrade((char*) stk, (ENTITY_SLOT*) e, 0x19);
	ai_MeisterUpgrades((ENTITY_SLOT*) e);

	found = 0;
	if ((*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 8 &&
		(*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) != 0xd) {
		for (i = 0; i < ai_GoodsPlanCount; i++) {
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id == e->item) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
						PROTO(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
					e->item = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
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
		for (i = 0; i < ai_GoodsPlanCount; i++) {
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id == e->item) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity >=
						PROTO(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
					e->item = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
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
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id == id) {
				if (can_store(stk, i)) {
					if (ai_CanProduceGood((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 1) == 0) {
						if (ai_CanProduceGood((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i], 0) !=
							0) {
							ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
							e->item = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
							sprintf(
								msg,
								"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
								type_entry(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id) + 1
							);
							goto after_start;
						}
					}
					else {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags |= 8;
						ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
						e->item = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id;
						sprintf(
							msg,
							"Produktion von %s starten, da Humanplayer es so will.",
							type_entry(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id) + 1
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
		r = gm_RandomMod(0x20);
		t = order[i];
		order[i] = order[r];
		order[r] = t;
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (can_start(e, stk, order[i], 1) != 0) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].flags |= 8;
			ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]]);
			e->item = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(
				msg,
				"Produktion von %s starten",
				type_entry(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id) + 1
			);
			goto after_start;
		}
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if (can_start(e, stk, order[i], 0) != 0) {
			ai_PlanGoodIngredients((char*) e, (int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]]);
			e->item = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(
				msg,
				"Produktion von %s starten obwohl Rohstoffe fehlen",
				type_entry(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[order[i]].goods_id) + 1
			);
			goto after_start;
		}
	}
	e->item = 0;

after_start:
	ai_ClearUnusedPlannedStorage((void*) stk);
	ai_PlanResourceRestock((int) e, (void*) stk);

	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			for (k = 0; k < 4; k++) {
				if (ai_MeisterReqTables
						.ai_ResourceRequests[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[k]]
						.stock < PROTO(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id).ingredient_amounts[k]) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags &= ~8;
				}
			}
		}
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x400) != 0) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags &= ~8;
		}
	}
	for (i = 0; i < ai_SupplyReqLen; i++) {
		if ((ai_MeisterReqTables.ai_ResourceRequests[i].flags & 0x400) != 0 &&
			(ai_MeisterReqTables.ai_ResourceRequests[i].flags & 0x10) != 0 &&
			ai_MeisterReqTables.ai_ResourceRequests[i].parent_index >= 0) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_MeisterReqTables.ai_ResourceRequests[i].parent_index].flags |=
				0x10;
		}
	}

	if (ai_Storage.ai_MeisterDebugState.owner == (char*) e->root) {
		for (i = 0; ai_Storage.ai_MeisterDebugState.tracked_count < 4 && i < ai_GoodsPlanCount; i++) {
			*(
				 PRODUCTION_GOODS_RECORD*
			) ai_Storage.ai_MeisterDebugState.tracked[ai_Storage.ai_MeisterDebugState.tracked_count] =
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
			for (k = 0; k < 4; k++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[k] >= 0) {
					ai_Storage.ai_MeisterDebugState.entries
						[ai_Storage.ai_MeisterDebugState.entry_counts[ai_Storage.ai_MeisterDebugState.tracked_count] +
						 ai_Storage.ai_MeisterDebugState.tracked_count * 4] =
						ai_MeisterReqTables
							.ai_ResourceRequests[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[k]];
					ai_Storage.ai_MeisterDebugState.entry_counts[ai_Storage.ai_MeisterDebugState.tracked_count]++;
				}
			}
			ai_Storage.ai_MeisterDebugState.tracked_count++;
		}
	}

	ai_CancelBlockedActions((ENTITY_SLOT*) e, 4);

	plan.workers = 0;
	for (i = 0; i < 0x300; i++) {
		if ((unsigned char) ENTITY(i).health > 0 && ENTITY(i).entity_index != 0xffff && ENTITY(i).entity_state != 0xa &&
			ENTITY(i).home_building_ptr == (char*) e->root && ENTITY(i).role_flags[0] != 0 &&
			((ENTITY_SLOT*) &ENTITY(i))->character_instance.p != 0 &&
			*(int*) (((ENTITY_SLOT*) &ENTITY(i))->character_instance.p + 0x2c) ==
				*(int*) (ENTITY(i).home_building_ptr + 1) &&
			(((ENTITY_SLOT*) &ENTITY(i))->assigned_action.p == 0 ||
			 *((ENTITY_SLOT*) &ENTITY(i))->assigned_action.p == 4)) {
			he_AssignActionSlot((struct BUILDING_RECORD*) e->root, 0, ENTITY(i).entity_index, 0);
			plan.workers++;
		}
	}
	if (ai_Storage.ai_MeisterDebugState.owner == (char*) e->root) {
		ai_Storage.ai_MeisterDebugState.helper_count = plan.workers;
	}

	plan.jobs = 0;
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			plan.jobs++;
		}
		if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
			plan.jobs++;
		}
	}
	if (plan.jobs >= plan.workers) {
		plan.jobs = plan.workers;
	}
	if (plan.workers != 0 && plan.jobs != 0) {
		plan.ent = (int) e;
		plan.stock = stk;
		plan.store = 0;
		plan.used = 0;
		plan.done = 0;
		for (i = 0; i < ai_GoodsPlanCount; i++) {
			if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x10) != 0) {
				if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 0x400) != 0) {
					plan.kind = 0x8c;
					plan.entry = (int) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
					ai_DispatchMeisterAction((int*) &plan);
					if (ai_Storage.ai_MeisterDebugState.owner == (char*) e->root &&
						ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
						*(
							 PRODUCTION_GOODS_RECORD*
						) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
							*(PRODUCTION_GOODS_RECORD*) plan.entry;
						ai_Storage.ai_MeisterDebugState.dispatched_count++;
					}
				}
			}
			else if ((ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].flags & 8) != 0) {
				plan.kind = 4;
				plan.entry = (int) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction((int*) &plan);
				if (ai_Storage.ai_MeisterDebugState.owner == (char*) e->root &&
					ai_Storage.ai_MeisterDebugState.dispatched_count < 4) {
					*(
						 PRODUCTION_GOODS_RECORD*
					) ai_Storage.ai_MeisterDebugState.dispatched[ai_Storage.ai_MeisterDebugState.dispatched_count] =
						*(PRODUCTION_GOODS_RECORD*) plan.entry;
					ai_Storage.ai_MeisterDebugState.dispatched_count++;
				}
			}
		}
		ai_MeisterCollectTrans((ENTITY_SLOT*) e);
		ai_MeisterTrade((ENTITY_SLOT*) e, (OBJECT_INSTANCE*) stk);
		return;
	}
	ai_MeisterCollectTrans((ENTITY_SLOT*) e);
	ai_MeisterTrade((ENTITY_SLOT*) e, (OBJECT_INSTANCE*) stk);
}

#undef type_entry
#undef PROTO
#undef ENTITY

/* ================================================================ */
/* [17] ai_CollectBuildingGoodsPlan.c (0x004849b0) */
/* ================================================================ */
/*
 * Collects the goods a building needs into the object record table
 * (g_100d0c0), prices them, and ranks them.
 */

/* g_100d0c0: 0x58-byte object records. */
#pragma pack(push, 1)

/* Statistics block filled by gm_CalcEntityInventoryStats. */
typedef struct Stats {
	int slot_limit;
	int item_count;
	int capacities[16];
	unsigned short goods_ids[16];
	int quantities[16];
	int total_capacity;
	int total_quantity;
	int total_value;
	char* inventory;
} Stats;

/* g_868050: 0x24d-byte level records. */
typedef struct Lvl {
	unsigned char kind; /* 0x000 */
	char pad1[0x24c];
} Lvl;
#pragma pack(pop)

/* ADDRESS: GOLDTL 0x004849b0 */
/* ADDRESS: GOLDDETL 0x00473960 */
/* ADDRESS: GOLDDE 0x004854f0 */
void ai_CollectBuildingGoodsPlan(ENTITY_SLOT* entity, OBJECT_INSTANCE* prod, char* craft)
{
	Stats st;
	PRODUCTION_GOODS_RECORD tmp;
	char* goodsSlot;
	char* action;
	char* actor;
	int i;
	int j;
	int k;
	int found;
	unsigned short id;
	unsigned char kind;

	ai_GoodsPlanCount = 0;
	goodsSlot = gm_ff_Objekt(prod->children, 1, 5);
	while (goodsSlot != 0) {
		if (((OBJECT_INSTANCE*) goodsSlot)->quantity > 1 && ai_GoodsPlanCount < 0x20) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].goods_id =
				((OBJECT_INSTANCE*) goodsSlot)->type.u16;
			for (j = 0; j < 4; j++) {
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].building_indices[j] = -1;
			}
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].min_1 = 0;
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].min_2 = 0;
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].value = -1.0e10f;
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].amount = 0;
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].stock = 0;
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].capacity = 0;
			((PRODUCTION_GOODS_RECORD*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans)[ai_GoodsPlanCount].sell_quantity =
				0;
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].plan_index = 0x21;
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].flags = 0;
			ai_GoodsPlanCount++;
		}
		goodsSlot = gm_fn_Objekt();
	}

	ai_SupplyReqLen = 0;
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		for (j = 0; j < 4; j++) {
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]
					.ingredient_ids[j] != 0) {
				for (k = 0; k < ai_SupplyReqLen; k++) {
					if (ai_MeisterReqTables.ai_ResourceRequests[k].goods_id ==
						((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]
							.ingredient_ids[j]) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j] = k;
						break;
					}
				}
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j] == -1) {
					if (ai_SupplyReqLen >= 0x80) {
						return;
					}
					ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].goods_id =
						((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id]
							.ingredient_ids[j];
					ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].parent_index = -1;
					ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].supplier = 0;
					((GOODS_PLAN_ENTRY*) ai_MeisterReqTables.ai_ResourceRequests)[ai_SupplyReqLen].unk_10 = 0;
					ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].requested = 0;
					((GOODS_PLAN_ENTRY*) ai_MeisterReqTables.ai_ResourceRequests)[ai_SupplyReqLen].sell_quantity = 0;
					ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].price = -1.0e10f;
					ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].allocated = 0;
					ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].stock = 0;
					ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].state_30 = 0x21;
					ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].flags = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].building_indices[j] = ai_SupplyReqLen;
					ai_SupplyReqLen++;
				}
			}
		}
	}

	kind =
		((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 0xe || kind == 8 || kind == 0x20) {
		for (i = 0; i < ai_SupplyReqLen; i++) {
			if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x1c7 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x1c4 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x1c5 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x1c6 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x2af ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x2b0) {
				ai_MeisterReqTables.ai_ResourceRequests[i].flags |= 0x24;
				for (k = 0; k < ai_GoodsPlanCount; k++) {
					if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[k].goods_id ==
						ai_MeisterReqTables.ai_ResourceRequests[i].goods_id) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[k].flags |= 0x24;
						break;
					}
				}
				if (k < ai_GoodsPlanCount) {
					goto next_resource;
				}
				if (k >= ai_GoodsPlanCount) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].goods_id =
						ai_MeisterReqTables.ai_ResourceRequests[i].goods_id;
					for (j = 0; j < 4; j++) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].building_indices[j] = -1;
					}
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].min_1 = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].min_2 = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].value = -1.0e10f;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].amount = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].stock = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].capacity = 0;
					((PRODUCTION_GOODS_RECORD*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans)[ai_GoodsPlanCount]
						.sell_quantity = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].plan_index = 0x21;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].flags = 0x24;
					ai_GoodsPlanCount = ai_GoodsPlanCount + 1;
					goto next_resource;
				}
			}
			if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x1c1 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x1c2 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x1c3) {
				ai_MeisterReqTables.ai_ResourceRequests[i].flags |= 0x204;
				for (k = 0; k < ai_GoodsPlanCount; k++) {
					if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[k].goods_id ==
						ai_MeisterReqTables.ai_ResourceRequests[i].goods_id) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[k].flags |= 0x204;
						break;
					}
				}
				if (k >= ai_GoodsPlanCount) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].goods_id =
						ai_MeisterReqTables.ai_ResourceRequests[i].goods_id;
					for (j = 0; j < 4; j++) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].building_indices[j] = -1;
					}
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].min_1 = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].min_2 = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].value = -1.0e10f;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].amount = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].stock = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].capacity = 0;
					((PRODUCTION_GOODS_RECORD*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans)[ai_GoodsPlanCount]
						.sell_quantity = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].plan_index = 0x21;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].flags = 0x204;
					ai_GoodsPlanCount = ai_GoodsPlanCount + 1;
				next_resource:;
				}
			}
		}
	}

	kind =
		((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 0x1d || kind == 0x1f) {
		for (i = 0; i < ai_SupplyReqLen; i++) {
			if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x225 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x226 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x227 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x293 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x294 ||
				ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == 0x295) {
				ai_MeisterReqTables.ai_ResourceRequests[i].flags |= 0x404;
				for (k = 0; k < ai_GoodsPlanCount; k++) {
					if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[k].goods_id ==
						ai_MeisterReqTables.ai_ResourceRequests[i].goods_id) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[k].flags |= 0x404;
						break;
					}
				}
				if (k >= ai_GoodsPlanCount) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].goods_id =
						ai_MeisterReqTables.ai_ResourceRequests[i].goods_id;
					for (j = 0; j < 4; j++) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].building_indices[j] = -1;
					}
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].min_1 = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].min_2 = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].value = -1.0e10f;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].amount = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].stock = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].capacity = 0;
					((PRODUCTION_GOODS_RECORD*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans)[ai_GoodsPlanCount]
						.sell_quantity = 0;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].plan_index = 0x21;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].flags = 0x404;
					ai_GoodsPlanCount = ai_GoodsPlanCount + 1;
				}
			}
		}
	}

	for (i = 0; i < ai_SupplyReqLen; i++) {
		for (k = 0; k < ai_GoodsPlanCount; k++) {
			if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id ==
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[k].goods_id) {
				ai_MeisterReqTables.ai_ResourceRequests[i].parent_index = k;
				break;
			}
		}
	}

	for (i = 0; i < ai_GoodsPlanCount; i++) {
		goodsSlot = gm_ff_Objekt(
			((OBJECT_INSTANCE*) craft)->children,
			1,
			0,
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id
		);
		if (goodsSlot == 0) {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].stock = 0;
		}
		else {
			ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].stock = gm_GetMsgField(craft, goodsSlot);
		}
		ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].capacity =
			gm_eval_SlotVoll(craft, ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id, 0xf4240);
	}

	for (i = 0; i < ai_SupplyReqLen; i++) {
		goodsSlot = gm_ff_Objekt(
			((OBJECT_INSTANCE*) craft)->children,
			1,
			0,
			ai_MeisterReqTables.ai_ResourceRequests[i].goods_id
		);
		if (goodsSlot == 0) {
			ai_MeisterReqTables.ai_ResourceRequests[i].stock = 0;
		}
		else {
			ai_MeisterReqTables.ai_ResourceRequests[i].stock = gm_GetMsgField(craft, goodsSlot);
			if (ai_MeisterReqTables.ai_ResourceRequests[i].stock == 0) {
				cm_RequestClearLagerslot(
					((OBJECT_INSTANCE*) craft)->entity_id.s32,
					ai_MeisterReqTables.ai_ResourceRequests[i].goods_id
				);
			}
		}
		ai_MeisterReqTables.ai_ResourceRequests[i].capacity =
			gm_eval_SlotVoll(craft, ai_MeisterReqTables.ai_ResourceRequests[i].goods_id, 0xf4240);
	}

	for (action = he_ff_Handlung(2, 0, 0xb, 3, *(int*) (entity->home_building.p + 1)); action != 0;
		 action = he_fn_Handlung()) {
		actor = gm_FindObjektById(((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (actor == 0) {
			continue;
		}
		gm_CalcEntityInventoryStats(actor, &st);
		for (i = 0; i < st.slot_limit; i++) {
			id = st.goods_ids[i];
			if (id == 0) {
				continue;
			}
			found = 0;
			for (j = 0; found == 0 && j < 3; j++) {
				if (((unsigned short*) (action + 0xd0))[j] == id) {
					found = 1;
				}
			}
			if (found != 0) {
				continue;
			}
			for (j = 0; j < ai_GoodsPlanCount; j++) {
				if (id == ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[j].goods_id) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[j].amount += st.quantities[i];
				}
			}
			for (j = 0; j < ai_SupplyReqLen; j++) {
				if (id == ai_MeisterReqTables.ai_ResourceRequests[j].goods_id) {
					ai_MeisterReqTables.ai_ResourceRequests[j].allocated += st.quantities[i];
				}
			}
		}
		for (j = 0; j < 3; j++) {
			if (((unsigned short*) (action + 0xd6))[j] != 0) {
				for (i = 0; i < ai_GoodsPlanCount; i++) {
					if (((unsigned short*) (action + 0xd6))[j] ==
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].goods_id) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].amount += ((int*) (action + 0xdc))[j];
					}
				}
				for (i = 0; i < ai_SupplyReqLen; i++) {
					if (((unsigned short*) (action + 0xd6))[j] == ai_MeisterReqTables.ai_ResourceRequests[i].goods_id) {
						ai_MeisterReqTables.ai_ResourceRequests[i].allocated += ((int*) (action + 0xdc))[j];
					}
				}
			}
		}
	}

	kind =
		((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 8 || kind == 0xe) {
		for (action = he_ff_Handlung(2, 0, 0x14, 3, *(int*) (entity->home_building.p + 1)); action != 0;
			 action = he_fn_Handlung()) {
			for (i = 0; i < ai_SupplyReqLen; i++) {
				if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id != (int) *(unsigned short*) (action + 0xae)) {
					continue;
				}
				ai_MeisterReqTables.ai_ResourceRequests[i].allocated =
					(((float) gm_GetBuildingTechEffect(entity->home_building.p, 0xb, 1) * 0.01f + 1.0f) * 7.5f +
					 (float) ai_MeisterReqTables.ai_ResourceRequests[i].allocated);
			}
		}
	}

	kind =
		((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 8) {
		for (action = he_ff_Handlung(2, 0, 0x15, 3, *(int*) (entity->home_building.p + 1)); action != 0;
			 action = he_fn_Handlung()) {
			for (i = 0; i < ai_SupplyReqLen; i++) {
				if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id != (int) *(unsigned short*) (action + 0xae)) {
					continue;
				}
				ai_MeisterReqTables.ai_ResourceRequests[i].allocated =
					(((float) gm_GetBuildingTechEffect(entity->home_building.p, 0xb, 1) * 0.01f + 1.0f) * 7.5f +
					 (float) ai_MeisterReqTables.ai_ResourceRequests[i].allocated);
			}
		}
	}

	kind =
		((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 0x1d || kind == 0x1f) {
		for (action = he_ff_Handlung(2, 0, 0x8c, 3, *(int*) (entity->home_building.p + 1)); action != 0;
			 action = he_fn_Handlung()) {
			for (i = 0; i < ai_SupplyReqLen; i++) {
				if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id !=
					(int) ((HE_ACTION_RECORD*) action)->f_ac.u16) {
					continue;
				}
				ai_MeisterReqTables.ai_ResourceRequests[i].allocated =
					(((float) gm_GetBuildingTechEffect(entity->home_building.p, 0xb, 1) * 0.01f + 1.0f) * 7.5f +
					 (float) ai_MeisterReqTables.ai_ResourceRequests[i].allocated);
			}
		}
	}

	for (i = 0; i < ai_GoodsPlanCount; i++) {
		ai_CalcProductionGoodProfit(&ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i]);
	}

	for (i = 0; i < ai_GoodsPlanCount; i++) {
		for (j = i; j < ai_GoodsPlanCount; j++) {
			if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].slope <
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[j].slope) {
				tmp = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i];
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i] = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[j];
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[j] = tmp;
			}
		}
	}

	for (i = 0; i < ai_SupplyReqLen; i++) {
		if (ai_MeisterReqTables.ai_ResourceRequests[i].parent_index != -1) {
			for (j = 0; j < ai_GoodsPlanCount; j++) {
				if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id ==
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[j].goods_id) {
					ai_MeisterReqTables.ai_ResourceRequests[i].flags |= 0x40;
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[j].flags |= 0x40;
					ai_MeisterReqTables.ai_ResourceRequests[i].parent_index = j;
				}
			}
		}
	}

	for (i = 0; i < ai_GoodsPlanCount; i++) {
		ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[i].plan_index = i;
	}
}

/* ================================================================ */
/* [18] ai_CollectGoodsResources.c (0x00485650) */
/* ================================================================ */
/* Collects the goods ids of the two id lists (VA_100E760, VA_100E720) into the */
/* segment table, then adds each production record's stock to the matching */
/* segments. The second list prices its entries by the first list's id at the */
/* same index. */

/* SIZE 0xb8 */

/* ADDRESS: GOLD 0x486180 */
/* ADDRESS: GOLDDETL 0x00474600 */
/* ADDRESS: GOLD 0x00486180 */
/* ADDRESS: GOLDDE 0x00486190 */
void ai_CollectGoodsResources(ENTITY_SLOT* a, char* b)
{
	int i;
	int j;
	int k;
	int m;
	int found;
	unsigned short id;
	char* e;
	char* r;
	Stats st;

	for (j = 0; ai_WeaponEntries.ai_WeaponGoodsIds[j] != 0; j++) {
		for (i = 0; i < ai_SupplyReqLen; i++) {
			if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == ai_WeaponEntries.ai_WeaponGoodsIds[j]) {
				break;
			}
		}
		if (i >= ai_SupplyReqLen) {
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].goods_id = ai_WeaponEntries.ai_WeaponGoodsIds[j];
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].parent_index = -1;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].supplier = 0;
			((GOODS_PLAN_ENTRY*) ai_MeisterReqTables.ai_ResourceRequests)[ai_SupplyReqLen].unk_10 = 0;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].requested = 0;
			((GOODS_PLAN_ENTRY*) ai_MeisterReqTables.ai_ResourceRequests)[ai_SupplyReqLen].sell_quantity = 0;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].price =
				gm_GetSeasonPrice(ai_WeaponEntries.ai_WeaponGoodsIds[j], gm_ActiveTownIndex);
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].allocated = 0;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].stock = 0;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].state_30 = 0x81;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].flags = 0;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].stock =
				gm_GetMsgObjektField(b, ai_WeaponEntries.ai_WeaponGoodsIds[j]);
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].capacity =
				gm_eval_SlotVoll(b, ai_WeaponEntries.ai_WeaponGoodsIds[j], 1000000);
			ai_SupplyReqLen++;
		}
	}
	for (j = 0; ai_GearData.ai_ArmorGoodsIds[j] != 0; j++) {
		for (i = 0; i < ai_SupplyReqLen; i++) {
			if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == ai_GearData.ai_ArmorGoodsIds[j]) {
				break;
			}
		}
		if (i >= ai_SupplyReqLen) {
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].goods_id = ai_GearData.ai_ArmorGoodsIds[j];
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].parent_index = -1;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].supplier = 0;
			((GOODS_PLAN_ENTRY*) ai_MeisterReqTables.ai_ResourceRequests)[ai_SupplyReqLen].unk_10 = 0;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].requested = 0;
			((GOODS_PLAN_ENTRY*) ai_MeisterReqTables.ai_ResourceRequests)[ai_SupplyReqLen].sell_quantity = 0;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].price =
				gm_GetSeasonPrice(ai_WeaponEntries.ai_WeaponGoodsIds[j], gm_ActiveTownIndex);
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].allocated = 0;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].stock = 0;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].state_30 = 0x81;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].flags = 0;
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].stock =
				gm_GetMsgObjektField(b, ai_GearData.ai_ArmorGoodsIds[j]);
			ai_MeisterReqTables.ai_ResourceRequests[ai_SupplyReqLen].capacity =
				gm_eval_SlotVoll(b, ai_GearData.ai_ArmorGoodsIds[j], 1000000);
			ai_SupplyReqLen++;
		}
	}
	for (e = he_ff_Handlung(2, 0, 0xb, 3, *(int*) (a->home_building.p + 1)); e != 0; e = he_fn_Handlung()) {
		r = gm_FindObjektById(((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (r == 0) {
			continue;
		}
		gm_CalcEntityInventoryStats(r, &st);
		for (k = 0; k < st.slot_limit; k++) {
			id = st.goods_ids[k];
			if (id == 0) {
				continue;
			}
			found = 0;
			for (m = 0; found == 0 && m < 3; m++) {
				if (((unsigned short*) (e + 0xd0))[m] == id) {
					found = 1;
				}
			}
			if (found == 0) {
				for (i = 0; i < ai_SupplyReqLen; i++) {
					if (id == ai_MeisterReqTables.ai_ResourceRequests[i].goods_id) {
						ai_MeisterReqTables.ai_ResourceRequests[i].allocated += st.quantities[k];
					}
				}
			}
		}
		for (m = 0; m < 3; m++) {
			if (((unsigned short*) (e + 0xd6))[m] != 0) {
				for (i = 0; i < ai_SupplyReqLen; i++) {
					if (((unsigned short*) (e + 0xd6))[m] == ai_MeisterReqTables.ai_ResourceRequests[i].goods_id) {
						ai_MeisterReqTables.ai_ResourceRequests[i].allocated += ((int*) (e + 0xdc))[m];
					}
				}
			}
		}
	}
}

/* ================================================================ */
/* [19] ai_CollectThiefGoodsResources.c (0x00485970) */
/* ================================================================ */
typedef struct {
	int goods_id;
	int f04;
	int f08;
	int f0c;
	int f10;
	char* building;
	char* container;
	int f1c;
	int f20;
	int f24;
	int f28;
	int f2c;
	int f30;
	float unit_margin;
	int allocated_quantity;
	int building_stock;
	int building_capacity;
	int f44;
	int rank_index;
	int planned_quantity;
	int container_quantity;
	int f54;
} AI_THIEF_SELL_ENTRY;
/* SIZE 0x58 */

/* The thief planner reuses the production plan table. */
#define ai_ThiefSellEntries ((AI_THIEF_SELL_ENTRY*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans)

/* ADDRESS: GOLDTL 0x00485970 */
/* ADDRESS: GOLDDETL 0x00474920 */
/* ADDRESS: GOLDDE 0x004864b0 */
void ai_BuildFernTradeLists(void* actorArg, char* buildingPtr, int skipSell)
{
	ENTITY_SLOT* actor = (ENTITY_SLOT*) actorArg;
	int building;
	GOODS_PLAN_ENTRY ta;
	AI_THIEF_SELL_ENTRY tb;
	BUILDING_RECORD* ent;
	char* cont;
	char* cont2;
	char* slot;
	char* q;
	char* obj;
	char* rec;
	char* recs2;
	struct {
		int recs[18];
		unsigned short slots[16];
		int vals[20];
	} rb;
	int i;
	int j;
	int k;
	int idx;
	int found;
	int t;
	int cnt;
	unsigned short sid;
	float base_price_or_buy_margin;
	float season_price_or_sell_margin;
	float planned_quantity;
	float affordable_quantity;

	building = (int) buildingPtr;
	ai_GoodsPlanCount = 0;
	ai_SupplyReqLen = 0;
	if (!skipSell) {
		ent = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x47);
		while (ent) {
			cont = gm_ff_Objekt(ent->object_list_head.s32, 2, 0, 0x1db, 6);
			if (cont) {
				for (slot = gm_ff_Objekt(((OBJECT_INSTANCE*) cont)->children, 1, 5); slot; slot = gm_fn_Objekt()) {
					obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
					if (obj && *(int*) (obj + 4)) {
						season_price_or_sell_margin =
							gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c);
						base_price_or_buy_margin = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100) -
												   season_price_or_sell_margin;
						for (idx = 0; idx < ai_SupplyReqLen; idx++) {
							if (ai_MeisterReqTables.ai_ResourceRequests[idx].goods_id ==
								((OBJECT_INSTANCE*) slot)->type.u16) {
								break;
							}
						}
						if (idx < ai_SupplyReqLen &&
							base_price_or_buy_margin < ai_MeisterReqTables.ai_ResourceRequests[idx].margin) {
							continue;
						}
						if (idx >= 0x80) {
							continue;
						}
						ai_MeisterReqTables.ai_ResourceRequests[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
						ai_MeisterReqTables.ai_ResourceRequests[idx].parent_index = -1;
						ai_MeisterReqTables.ai_ResourceRequests[idx].supplier = (char*) ent;
						ai_MeisterReqTables.ai_ResourceRequests[idx].container = cont;
						((GOODS_PLAN_ENTRY*) ai_MeisterReqTables.ai_ResourceRequests)[idx].unk_10 = 0;
						ai_MeisterReqTables.ai_ResourceRequests[idx].requested = 0;
						((GOODS_PLAN_ENTRY*) ai_MeisterReqTables.ai_ResourceRequests)[idx].sell_quantity = 0;
						ai_MeisterReqTables.ai_ResourceRequests[idx].price = season_price_or_sell_margin;
						ai_MeisterReqTables.ai_ResourceRequests[idx].margin = base_price_or_buy_margin;
						ai_MeisterReqTables.ai_ResourceRequests[idx].allocated = 0;
						ai_MeisterReqTables.ai_ResourceRequests[idx].state_30 = 0x81;
						ai_MeisterReqTables.ai_ResourceRequests[idx].flags = 0x80;
						ai_MeisterReqTables.ai_ResourceRequests[idx].stock =
							gm_GetMsgObjektField((void*) building, ((OBJECT_INSTANCE*) slot)->type.u16);
						ai_MeisterReqTables.ai_ResourceRequests[idx].capacity =
							gm_eval_SlotVoll((void*) building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
						ai_MeisterReqTables.ai_ResourceRequests[idx].planned_quantity = 0;
						ai_MeisterReqTables.ai_ResourceRequests[idx].container_quantity =
							gm_GetMsgObjektField((void*) (int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (idx == ai_SupplyReqLen) {
							ai_SupplyReqLen++;
						}
						for (q = gm_ff_Objekt(((OBJECT_INSTANCE*) cont)->children, 1, 5); q && q != slot;
							 q = gm_fn_Objekt()) {
						}
					}
				}
				cont2 = gm_ff_Objekt(ent->object_list_head.s32, 2, 0, 0x1db, 6);
				if (cont2) {
					for (slot = gm_ff_Objekt(((OBJECT_INSTANCE*) cont2)->children, 1, 5); slot; slot = gm_fn_Objekt()) {
						obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (obj && *(int*) (obj + 4)) {
							base_price_or_buy_margin =
								eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
							season_price_or_sell_margin =
								gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c) -
								base_price_or_buy_margin;
							for (idx = 0; idx < ai_GoodsPlanCount; idx++) {
								if (ai_ThiefSellEntries[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
									break;
								}
							}
							if (idx < ai_GoodsPlanCount &&
								season_price_or_sell_margin < ai_ThiefSellEntries[idx].unit_margin) {
								continue;
							}
							if (ai_GoodsPlanCount < 0x20) {
								ai_ThiefSellEntries[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
								for (j = 0; j < 4; j++) {
									ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[idx].building_indices[j] = -1;
								}
								ai_ThiefSellEntries[idx].building = (char*) ent;
								ai_ThiefSellEntries[idx].container = cont2;
								ai_ThiefSellEntries[idx].f44 = 0;
								ai_ThiefSellEntries[idx].f24 = 0;
								ai_ThiefSellEntries[idx].unit_margin = season_price_or_sell_margin;
								ai_ThiefSellEntries[idx].allocated_quantity = 0;
								ai_ThiefSellEntries[idx].rank_index = 0x21;
								ai_ThiefSellEntries[idx].f54 = 0x100;
								ai_ThiefSellEntries[idx].building_stock =
									gm_GetMsgObjektField((void*) building, ((OBJECT_INSTANCE*) slot)->type.u16);
								ai_ThiefSellEntries[idx].building_capacity =
									gm_eval_SlotVoll((void*) building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
								ai_ThiefSellEntries[idx].planned_quantity = 0;
								ai_ThiefSellEntries[idx].container_quantity =
									gm_eval_SlotVoll((void*) (int) cont2, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
								if (idx == ai_GoodsPlanCount) {
									ai_GoodsPlanCount++;
								}
								for (q = gm_ff_Objekt(((OBJECT_INSTANCE*) cont)->children, 1, 5); q && q != slot;
									 q = gm_fn_Objekt()) {
								}
							}
						}
					}
				}
			}
			ent = (BUILDING_RECORD*) gm_FindNextFilteredEntity();
		}
	}
	for (i = 0, ent = (BUILDING_RECORD*) spiel_BuildingStateData.lpGebaeudeINST; i < 0x100;
		 i++, ent = (BUILDING_RECORD*) (spiel_BuildingStateData.lpGebaeudeINST + i * 0xa9)) {
		if (gm_GetBuildingTypeCategory(ent->type.u8) != 2) {
			continue;
		}
		cont = gm_ff_Objekt(ent->object_list_head.s32, 2, 0, 0x2a, 6);
		if (!cont) {
			continue;
		}
		for (slot = gm_ff_Objekt(((OBJECT_INSTANCE*) cont)->children, 1, 5); slot; slot = gm_fn_Objekt()) {
			obj = gm_FindSlotById((unsigned char) gm_ActiveTownIndex, ((OBJECT_INSTANCE*) slot)->type.u16);
			if (obj && *(int*) (obj + 4)) {
				season_price_or_sell_margin =
					gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, gm_ActiveTownIndex) *
					(float) ent->goods_price_percent * 0.01f;
				base_price_or_buy_margin =
					eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100) - season_price_or_sell_margin;
				for (idx = 0; idx < ai_SupplyReqLen; idx++) {
					if (ai_MeisterReqTables.ai_ResourceRequests[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
						break;
					}
				}
				if (idx < ai_SupplyReqLen &&
					base_price_or_buy_margin < ai_MeisterReqTables.ai_ResourceRequests[idx].margin) {
					continue;
				}
				if (idx >= 0x80) {
					continue;
				}
				ai_MeisterReqTables.ai_ResourceRequests[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
				ai_MeisterReqTables.ai_ResourceRequests[idx].parent_index = -1;
				ai_MeisterReqTables.ai_ResourceRequests[idx].supplier = (char*) ent;
				ai_MeisterReqTables.ai_ResourceRequests[idx].container = cont;
				((GOODS_PLAN_ENTRY*) ai_MeisterReqTables.ai_ResourceRequests)[idx].unk_10 = 0;
				ai_MeisterReqTables.ai_ResourceRequests[idx].requested = 0;
				((GOODS_PLAN_ENTRY*) ai_MeisterReqTables.ai_ResourceRequests)[idx].sell_quantity = 0;
				ai_MeisterReqTables.ai_ResourceRequests[idx].price = season_price_or_sell_margin;
				ai_MeisterReqTables.ai_ResourceRequests[idx].margin = base_price_or_buy_margin;
				ai_MeisterReqTables.ai_ResourceRequests[idx].allocated = 0;
				ai_MeisterReqTables.ai_ResourceRequests[idx].state_30 = 0x81;
				ai_MeisterReqTables.ai_ResourceRequests[idx].flags = 0;
				ai_MeisterReqTables.ai_ResourceRequests[idx].stock =
					gm_GetMsgObjektField((void*) building, ((OBJECT_INSTANCE*) slot)->type.u16);
				ai_MeisterReqTables.ai_ResourceRequests[idx].capacity =
					gm_eval_SlotVoll((void*) building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
				ai_MeisterReqTables.ai_ResourceRequests[idx].planned_quantity = 0;
				ai_MeisterReqTables.ai_ResourceRequests[idx].container_quantity =
					gm_GetMsgObjektField((void*) (int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
				if (idx == ai_SupplyReqLen) {
					ai_SupplyReqLen++;
				}
				for (q = gm_ff_Objekt(((OBJECT_INSTANCE*) cont)->children, 1, 5); q && q != slot; q = gm_fn_Objekt()) {
				}
			}
		}
	}
	for (i = 0; i < ai_SupplyReqLen; i++) {
		for (j = 0; j < ai_GoodsPlanCount; j++) {
			if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == ai_ThiefSellEntries[j].goods_id) {
				break;
			}
		}
		if (j < ai_GoodsPlanCount) {
			continue;
		}
		obj = gm_FindCityItemHolder(ai_MeisterReqTables.ai_ResourceRequests[i].goods_id);
		if (obj) {
			base_price_or_buy_margin =
				eval_ObjektPreis2Credits(ai_MeisterReqTables.ai_ResourceRequests[i].goods_id, 100);
			season_price_or_sell_margin =
				gm_GetSeasonPrice(ai_MeisterReqTables.ai_ResourceRequests[i].goods_id, gm_ActiveTownIndex) -
				base_price_or_buy_margin;
			if (ai_GoodsPlanCount < 0x20) {
				ai_ThiefSellEntries[ai_GoodsPlanCount].goods_id = ai_MeisterReqTables.ai_ResourceRequests[i].goods_id;
				t = ai_ThiefSellEntries[ai_GoodsPlanCount].goods_id;
				for (j = 0; j < 4; j++) {
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[ai_GoodsPlanCount].building_indices[j] = -1;
				}
				ai_ThiefSellEntries[ai_GoodsPlanCount].building = gm_MarketEntity;
				ai_ThiefSellEntries[ai_GoodsPlanCount].container = obj;
				ai_ThiefSellEntries[ai_GoodsPlanCount].f44 = 0;
				ai_ThiefSellEntries[ai_GoodsPlanCount].f24 = 0;
				ai_ThiefSellEntries[ai_GoodsPlanCount].unit_margin = season_price_or_sell_margin;
				ai_ThiefSellEntries[ai_GoodsPlanCount].allocated_quantity = 0;
				ai_ThiefSellEntries[ai_GoodsPlanCount].rank_index = 0x21;
				ai_ThiefSellEntries[ai_GoodsPlanCount].f54 = 0;
				ai_ThiefSellEntries[ai_GoodsPlanCount].building_stock = gm_GetMsgObjektField((void*) building, t);
				ai_ThiefSellEntries[ai_GoodsPlanCount].building_capacity =
					gm_eval_SlotVoll((void*) building, ai_MeisterReqTables.ai_ResourceRequests[i].goods_id, 1000000);
				t = ai_MeisterReqTables.ai_ResourceRequests[i].goods_id;
				ai_ThiefSellEntries[ai_GoodsPlanCount].planned_quantity = 0;
				ai_ThiefSellEntries[ai_GoodsPlanCount].container_quantity =
					gm_eval_SlotVoll((void*) (int) obj, t, 1000000);
				ai_GoodsPlanCount++;
			}
		}
		else {
			ai_MeisterReqTables.ai_ResourceRequests[i].margin = -1000000.0f;
		}
	}
	rec = he_ff_Handlung(2, 0, 0xb, 3, *(int*) (actor->home_building.p + 1));
	while (rec) {
		recs2 = gm_FindObjektById(*(int*) (rec + 0xac));
		if (recs2) {
			gm_CalcEntityInventoryStats((void*) (int) recs2, rb.recs);
			for (k = 0; k < rb.recs[0]; k++) {
				sid = rb.slots[k];
				if (sid == 0) {
					continue;
				}
				found = 0;
				for (j = 0; found == 0 && j < 3; j++) {
					if (((unsigned short*) (rec + 0xd0))[j] == sid) {
						found = 1;
					}
				}
				if (found == 0) {
					for (i = 0; i < ai_GoodsPlanCount; i++) {
						if (sid == ai_ThiefSellEntries[i].goods_id) {
							ai_ThiefSellEntries[i].allocated_quantity += rb.vals[k];
						}
					}
					if (*(volatile int*) &ai_SupplyReqLen > 0) {
						GOODS_PLAN_ENTRY* req = ai_MeisterReqTables.ai_ResourceRequests;
						cnt = *(volatile int*) &ai_SupplyReqLen;
						do {
							if (sid == req->goods_id) {
								req->allocated += rb.vals[k];
							}
							req++;
						} while (--cnt != 0);
					}
				}
			}
			for (j = 0; j < 3; j++) {
				if (((unsigned short*) (rec + 0xd6))[j] != 0) {
					for (i = 0; i < ai_GoodsPlanCount; i++) {
						if (((unsigned short*) (rec + 0xd6))[j] == ai_ThiefSellEntries[i].goods_id) {
							ai_ThiefSellEntries[i].allocated_quantity += ((int*) (rec + 0xdc))[j];
						}
					}
					cnt = *(volatile int*) &ai_SupplyReqLen;
					for (i = 0; i < cnt; i++) {
						if (((unsigned short*) (rec + 0xd6))[j] ==
							ai_MeisterReqTables.ai_ResourceRequests[i].goods_id) {
							ai_MeisterReqTables.ai_ResourceRequests[i].allocated += ((int*) (rec + 0xdc))[j];
						}
					}
				}
			}
		}
		rec = he_fn_Handlung();
	}
	for (i = 0; i < ai_SupplyReqLen; i++) {
		for (j = 0; j < ai_GoodsPlanCount; j++) {
			if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == ai_ThiefSellEntries[j].goods_id) {
				ai_MeisterReqTables.ai_ResourceRequests[i].planned_quantity =
					ai_MeisterReqTables.ai_ResourceRequests[i].capacity < ai_ThiefSellEntries[j].container_quantity
						? ai_MeisterReqTables.ai_ResourceRequests[i].capacity
						: ai_ThiefSellEntries[j].container_quantity;
				ai_MeisterReqTables.ai_ResourceRequests[i].planned_quantity =
					ai_MeisterReqTables.ai_ResourceRequests[i].planned_quantity <
							actor->ai_spending_budget / 4 / ai_MeisterReqTables.ai_ResourceRequests[i].price
						? ai_MeisterReqTables.ai_ResourceRequests[i].planned_quantity
						: actor->ai_spending_budget / 4 / ai_MeisterReqTables.ai_ResourceRequests[i].price;
			}
		}
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		ai_ThiefSellEntries[i].planned_quantity =
			ai_ThiefSellEntries[i].container_quantity < ai_ThiefSellEntries[i].building_stock
				? ai_ThiefSellEntries[i].container_quantity
				: ai_ThiefSellEntries[i].building_stock;
	}
	for (i = 0; i < ai_SupplyReqLen; i++) {
		for (j = i; j < ai_SupplyReqLen; j++) {
			if (ai_MeisterReqTables.ai_ResourceRequests[i].planned_quantity *
					ai_MeisterReqTables.ai_ResourceRequests[i].margin <
				ai_MeisterReqTables.ai_ResourceRequests[j].planned_quantity *
					ai_MeisterReqTables.ai_ResourceRequests[j].margin) {
				ta = ai_MeisterReqTables.ai_ResourceRequests[i];
				ai_MeisterReqTables.ai_ResourceRequests[i] = ai_MeisterReqTables.ai_ResourceRequests[j];
				ai_MeisterReqTables.ai_ResourceRequests[j] = ta;
			}
		}
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		for (j = i; j < ai_GoodsPlanCount; j++) {
			if (ai_ThiefSellEntries[i].planned_quantity * ai_ThiefSellEntries[i].unit_margin <
				ai_ThiefSellEntries[j].planned_quantity * ai_ThiefSellEntries[j].unit_margin) {
				tb = ai_ThiefSellEntries[i];
				ai_ThiefSellEntries[i] = ai_ThiefSellEntries[j];
				ai_ThiefSellEntries[j] = tb;
			}
		}
	}
	for (i = 0; i < ai_GoodsPlanCount; i++) {
		ai_ThiefSellEntries[i].rank_index = i;
	}
	for (i = 0; i < ai_SupplyReqLen; i++) {
		ai_MeisterReqTables.ai_ResourceRequests[i].state_30 = i;
	}
	return;
}

#undef ai_ThiefSellEntries

/* ================================================================ */
/* [20] ai_CalcProductionGoodProfit.c (0x00486500) */
/* ================================================================ */
#pragma pack(push, 1)
typedef struct Rec {
	char type;
	char pad1[0x21];
	unsigned int cap;
	unsigned short weight[4];
	char pad2e[8];
	unsigned short div;
	char pad38[9];
} Rec;
/* SIZE 0x41 */
#pragma pack(pop)

/* ADDRESS: GOLD 0x00487030 */
/* ADDRESS: GOLDTL 0x00486500 */
/* ADDRESS: GOLDDETL 0x004754b0 */
/* ADDRESS: GOLDDE 0x00487040 */
void ai_CalcProductionGoodProfit(PRODUCTION_GOODS_RECORD* good)
{
	GOODS_PLAN_ENTRY* ingredient;
	int i;

	if (!(good->value > -10000000000.0)) {
		good->sum = 0;
		for (i = 0; i < 4; i++) {
			if (good->building_indices[i] >= 0) {
				ingredient = &ai_MeisterReqTables.ai_ResourceRequests[good->building_indices[i]];
				if (!(ingredient->price > -10000000000.0)) {
					if (ingredient->parent_index != -1) {
						ingredient->price = (gm_GetSeasonPrice(ingredient->goods_id, gm_ActiveTownIndex) * 0.9);
					}
					else {
						ingredient->price = gm_GetSeasonPrice(ingredient->goods_id, gm_ActiveTownIndex);
					}
				}
				good->sum +=
					((OBJECT_PROTOTYPE*) lpObjektePROT)[good->goods_id].ingredient_amounts[i] * ingredient->price;
			}
		}
		good->sum = good->sum / ((OBJECT_PROTOTYPE*) lpObjektePROT)[good->goods_id].value_036;
		good->base = gm_CalcGoodBaseValue(good->goods_id);
		good->value = good->base + good->sum;
		good->price = gm_GetSeasonPrice(good->goods_id, gm_ActiveTownIndex);
		good->slope = (good->price - good->value) / ((OBJECT_PROTOTYPE*) lpObjektePROT)[good->goods_id].value_022;
	}
}

/* ================================================================ */
/* [21] ai_CanProduceGood.c (0x00486640) */
/* ================================================================ */
/* ADDRESS: GOLDTL 0x00486640 */
/* ADDRESS: GOLDDETL 0x004755f0 */
/* ADDRESS: GOLDDE 0x00487180 */
int ai_CanProduceGood(char* building, int* goods_plan, int stock_only)
{
	int ingredient_index;
	int found;
	int supplier_index;

	int required_amount;
	int supplier_limit;
	int requested_quantity;
	int batch_multiplier;
	int prototype_amount;
	int half_capacity_remaining;
	int available_quantity;
	float requested_quantity_float;
	float affordable_quantity;
	GOODS_PLAN_ENTRY* resource_request;

	ingredient_index = 0;
	do {
		if (goods_plan[ingredient_index + 1] < 0) {
			goto next;
		}
		resource_request = &ai_MeisterReqTables.ai_ResourceRequests[goods_plan[ingredient_index + 1]];
		required_amount = ((OBJECT_PROTOTYPE*) lpObjektePROT)[goods_plan[0]].ingredient_amounts[ingredient_index];
		if (resource_request->stock < required_amount) {
			if (stock_only != 0) {
				return 0;
			}
			if (resource_request->capacity == 0) {
				return 0;
			}
			if (resource_request->allocated == 0 && resource_request->goods_id != 0x1c7 &&
				resource_request->goods_id != 0x1c4 && resource_request->goods_id != 0x1c5 &&
				resource_request->goods_id != 0x1c6 && resource_request->goods_id != 0x2af &&
				resource_request->goods_id != 0x2b0 && resource_request->goods_id != 0x1c1 &&
				resource_request->goods_id != 0x1c2 && resource_request->goods_id != 0x1c3) {
				if (resource_request->parent_index != -1) {
					if (!ai_CanProduceGood(
							building,
							(int*) (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans + resource_request->parent_index),
							0
						)) {
						return 0;
					}
				}
				else {
					gm_CollectItemSuppliers(resource_request->goods_id);
					found = 0;
					for (supplier_index = 0; !found && supplier_index < gm_SellerTotal; supplier_index++) {
						if (gm_TradeCoreData.ai_SupplyCandidates[supplier_index].entity !=
								*(char**) (building + 0x16c) &&
							gm_GetBuildingTypeCategory(
								(unsigned char) *gm_TradeCoreData.ai_SupplyCandidates[supplier_index].entity
							) != 2 &&
							gm_TradeCoreData.ai_SupplyCandidates[supplier_index].holder_slot != 0) {
							supplier_limit = gm_TradeCoreData.ai_SupplyCandidates[supplier_index].limit;
							required_amount =
								((OBJECT_PROTOTYPE*) lpObjektePROT)[goods_plan[0]].ingredient_amounts[ingredient_index];
							if (supplier_limit >= required_amount) {
								if (*(short*) (gm_TradeCoreData.ai_SupplyCandidates[supplier_index].entity + 0x27) ==
									*(short*) (*(int*) (building + 0x16c) + 0x27)) {
									found = 1;
								}
								else {
									batch_multiplier = *(int*) ((char*) goods_plan + 0x40) >> 1;
									if (batch_multiplier < 1) {
										batch_multiplier = 1;
									}
									prototype_amount = ((OBJECT_PROTOTYPE*) lpObjektePROT)[goods_plan[0]]
														   .ingredient_amounts[supplier_index];
									requested_quantity = prototype_amount * batch_multiplier;
									requested_quantity -= resource_request->allocated + resource_request->stock;

									half_capacity_remaining =
										(resource_request->capacity >> 1) - resource_request->allocated;
									if (requested_quantity <= half_capacity_remaining) {
										requested_quantity = half_capacity_remaining;
									}
									if (resource_request->capacity - resource_request->allocated - 1 <
										requested_quantity) {
										requested_quantity =
											resource_request->capacity - resource_request->allocated - 1;
									}
									affordable_quantity = (float) *(int*) (building + 0x1b8) / resource_request->price;
									requested_quantity_float = requested_quantity;
									available_quantity =
										(affordable_quantity < requested_quantity_float ? affordable_quantity
																						: requested_quantity_float);
									if (supplier_limit < available_quantity) {
										available_quantity = supplier_limit;
									}
									if (available_quantity >= prototype_amount) {
										found = 1;
									}
								}
							}
						}
					}
					if (!found) {
						return 0;
					}
				}
			}
		}
	next:
		ingredient_index++;
	} while (ingredient_index < 4);
	return 1;
}

/* ================================================================ */
/* [22] ai_PlanGoodIngredients.c (0x004868d0) */
/* ================================================================ */
/* The 15 goods that are planned against their parent plan's stock. */
__inline static int ai_IsParentStockGood(int id)
{
	return id == 0x1c7 || id == 0x1c4 || id == 0x1c5 || id == 0x1c6 || id == 0x2af || id == 0x2b0 || id == 0x1c1 ||
		   id == 0x1c2 || id == 0x1c3 || id == 0x225 || id == 0x226 || id == 0x227 || id == 0x293 || id == 0x294 ||
		   id == 0x295;
}

/* ADDRESS: GOLDTL 0x004868d0 */
/* ADDRESS: GOLD 0x00487400 */
/* ADDRESS: GOLDDETL 0x00475880 */
/* ADDRESS: GOLDDE 0x00487410 */
int ai_PlanGoodIngredients(char* actor, int* goodsPlan)
{
	int ingredient;
	int t;
	int supplier_index;
	int n;
	int w;
	int parent_plan_index;
	GOODS_PLAN_ENTRY* resource_request;
	int scale;

	ingredient = 0;
	do {
		if (goodsPlan[1 + ingredient] >= 0) {
			resource_request = &ai_MeisterReqTables.ai_ResourceRequests[goodsPlan[1 + ingredient]];
			resource_request->state_30 =
				resource_request->state_30 < goodsPlan[18] ? resource_request->state_30 : goodsPlan[18];
			resource_request->flags |= 2;
			if (ai_IsParentStockGood(resource_request->goods_id)) {
				parent_plan_index = resource_request->parent_index;
				t = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[parent_plan_index].stock;
				n = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[parent_plan_index].amount;
				scale = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[parent_plan_index].capacity;
				if ((t + n) * 4 < scale) {
					t = resource_request->stock + resource_request->allocated;
					if (t < ((OBJECT_PROTOTYPE*) lpObjektePROT)[goodsPlan[0]].ingredient_amounts[ingredient] * 4) {
						resource_request->flags |= 0x10;
					}
				}
			}
			else if (resource_request->parent_index != -1) {
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[resource_request->parent_index].plan_index =
					ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[resource_request->parent_index].plan_index <
							goodsPlan[18]
						? ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[resource_request->parent_index].plan_index
						: goodsPlan[18];
				ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[resource_request->parent_index].flags |= 2;
				t = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[resource_request->parent_index].stock;
				n = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[resource_request->parent_index].amount;
				scale = ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[resource_request->parent_index].capacity;
				if ((t + n) * 4 < scale) {
					if (scale >
						*(unsigned short*) (lpObjektePROT +
											ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[resource_request->parent_index]
													.goods_id *
												0x41 +
											0x36)) {
						ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[resource_request->parent_index].flags |= 8;
					}
					ai_PlanGoodIngredients(
						actor,
						(int*) &ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[resource_request->parent_index]
					);
				}
			}
			else {
				t = resource_request->stock;
				if (t + resource_request->allocated <
					((OBJECT_PROTOTYPE*) lpObjektePROT)[goodsPlan[0]].ingredient_amounts[ingredient] * 4) {
					gm_CollectItemSuppliers(resource_request->goods_id);
					supplier_index = 0;
					while (1) {
						int limit;
						float fl;
						float affordable_quantity;

						if (supplier_index >= gm_SellerTotal) {
							break;
						}
						if (gm_TradeCoreData.ai_SupplyCandidates[supplier_index].entity == *(char**) (actor + 0x16c)) {
							goto next_rec;
						}
						if (gm_GetBuildingTypeCategory(
								(unsigned char) *gm_TradeCoreData.ai_SupplyCandidates[supplier_index].entity
							) == 2) {
							goto next_rec;
						}
						if (gm_TradeCoreData.ai_SupplyCandidates[supplier_index].holder_slot == 0) {
							goto next_rec;
						}
						limit = gm_TradeCoreData.ai_SupplyCandidates[supplier_index].limit;
						w = ((OBJECT_PROTOTYPE*) lpObjektePROT)[goodsPlan[0]].ingredient_amounts[ingredient];
						if (limit < w) {
							goto next_rec;
						}
						{
							resource_request->supplier = gm_TradeCoreData.ai_SupplyCandidates[supplier_index].entity;
							if (*(short*) (gm_TradeCoreData.ai_SupplyCandidates[supplier_index].entity + 0x27) ==
								*(short*) (*(int*) (actor + 0x16c) + 0x27)) {
								resource_request->requested = resource_request->capacity;
								goto next_rec;
							}
							else {
								scale = goodsPlan[16] >> 1;
								if (scale < 1) {
									scale = 1;
								}
								n = resource_request->capacity;
								w = ((OBJECT_PROTOTYPE*) lpObjektePROT)[goodsPlan[0]].ingredient_amounts[ingredient];
								t = w * scale - resource_request->allocated - resource_request->stock;
								n = (n >> 1) - resource_request->allocated;
								if (t <= n) {
									t = n;
								}
								if (resource_request->capacity - resource_request->allocated - 1 < t) {
									t = resource_request->capacity - resource_request->allocated - 1;
								}
								affordable_quantity = (float) *(int*) (actor + 0x1b8) / resource_request->price;
								fl = t;
								n = (affordable_quantity < fl ? affordable_quantity : fl);
								if (limit < n) {
									n = limit;
								}
								if (n >= w) {
									resource_request->requested =
										resource_request->requested <= n ? n : resource_request->requested;
								}
							}
						}
					next_rec:
						supplier_index++;
					}
				}
			}
		}
		ingredient++;
	} while (ingredient < 4);
	return 1;
}

/* ================================================================ */
/* [23] ai_PlanMeisterSupplies.c (0x00486c40) */
/* ================================================================ */
#define MAX(a, b) ((a) < (b) ? (b) : (a))

/* ADDRESS: GOLDTL 0x00486c40 */
/* ADDRESS: GOLDDETL 0x00475bf0 */
/* ADDRESS: GOLDDE 0x00487780 */
void ai_PlanMeisterSupplies(ENTITY_RECORD* entity, unsigned int unused, int budget)
{
	OBJECT_INSTANCE* q;
	int i;
	int j;
	int k;
	int found;
	int sum;

	(void) unused;
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[i].home_building_ptr == entity->home_building_ptr &&
			((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[i].role_flags[0] != 0) {
			q = gm_ff_Objekt((int) ((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[i].object_list, 1, 4, 0xc);
			if (q == 0) {
				for (k = 0; k < ai_SupplyReqLen; k++) {
					if (ai_MeisterReqTables.ai_ResourceRequests[k].goods_id == ai_WeaponEntries.ai_WeaponGoodsIds[0]) {
						ai_MeisterReqTables.ai_ResourceRequests[k].requested++;
						ai_MeisterReqTables.ai_ResourceRequests[k].flags |= 2;
						break;
					}
				}
			}
			else {
				found = 0;
				j = 0;
				while (!found) {
					if (ai_WeaponEntries.ai_WeaponGoodsIds[j] == 0 || ai_WeaponEntries.ai_WeaponGoodsIds[j + 1] == 0) {
						break;
					}
					ai_WeaponEntries.ai_WeaponGoodsIds[j] = q->type.u16;
					if (ai_WeaponEntries.ai_WeaponGoodsIds[j] != 0) {
						for (k = 0; !found && k < ai_SupplyReqLen; k++) {
							if (ai_MeisterReqTables.ai_ResourceRequests[k].goods_id ==
								ai_WeaponEntries.ai_WeaponGoodsIds[j + 1]) {
								ai_MeisterReqTables.ai_ResourceRequests[k].requested++;
								ai_MeisterReqTables.ai_ResourceRequests[k].flags |= 2;
								found = 1;
							}
						}
					}
					j++;
				}
				if (!found) {
					j = 0;
					while (!found) {
						if (ai_GearData.ai_ArmorGoodsIds[j] == 0 || ai_GearData.ai_ArmorGoodsIds[j + 1] == 0) {
							break;
						}
						ai_GearData.ai_ArmorGoodsIds[j] = q->type.u16;
						if (ai_GearData.ai_ArmorGoodsIds[j] != 0) {
							for (k = 0; !found && k < ai_SupplyReqLen; k++) {
								if (ai_MeisterReqTables.ai_ResourceRequests[k].goods_id ==
									ai_GearData.ai_ArmorGoodsIds[j + 1]) {
									ai_MeisterReqTables.ai_ResourceRequests[k].requested++;
									ai_MeisterReqTables.ai_ResourceRequests[k].flags |= 2;
									found = 1;
								}
							}
						}
						j++;
					}
				}
			}
		}
	}
	for (i = 0; i < ai_SupplyReqLen; i++) {
		if (ai_MeisterReqTables.ai_ResourceRequests[i].requested != 0) {
			found = 0;
			k = 0;
			while (!found) {
				if (ai_WeaponEntries.ai_WeaponGoodsIds[k] == 0) {
					break;
				}
				if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == ai_WeaponEntries.ai_WeaponGoodsIds[k]) {
					ai_MeisterReqTables.ai_ResourceRequests[i].requested -=
						ai_MeisterReqTables.ai_ResourceRequests[i].stock +
						ai_MeisterReqTables.ai_ResourceRequests[i].allocated;
					ai_MeisterReqTables.ai_ResourceRequests[i].requested =
						MAX(ai_MeisterReqTables.ai_ResourceRequests[i].requested, 0);
					found = 1;
				}
				k++;
			}
			if (!found) {
				k = 0;
				while (!found) {
					if (ai_GearData.ai_ArmorGoodsIds[k] == 0) {
						break;
					}
					if (ai_MeisterReqTables.ai_ResourceRequests[i].goods_id == ai_GearData.ai_ArmorGoodsIds[k]) {
						ai_MeisterReqTables.ai_ResourceRequests[i].requested -=
							ai_MeisterReqTables.ai_ResourceRequests[i].stock +
							ai_MeisterReqTables.ai_ResourceRequests[i].allocated;
						ai_MeisterReqTables.ai_ResourceRequests[i].requested =
							MAX(ai_MeisterReqTables.ai_ResourceRequests[i].requested, 0);
						found = 1;
					}
					k++;
				}
			}
			if (ai_MeisterReqTables.ai_ResourceRequests[i].requested != 0) {
				gm_CollectItemSuppliers(ai_MeisterReqTables.ai_ResourceRequests[i].goods_id);
				found = 0;
				for (k = 0; !found && k < gm_SellerTotal; k++) {
					if (gm_TradeCoreData.ai_SupplyCandidates[k].holder_slot != 0 &&
						gm_TradeCoreData.ai_SupplyCandidates[k].limit >= 1) {
						ai_MeisterReqTables.ai_ResourceRequests[i].supplier =
							gm_TradeCoreData.ai_SupplyCandidates[k].entity;
					}
				}
			}
			if (ai_MeisterReqTables.ai_ResourceRequests[i].supplier == 0) {
				ai_MeisterReqTables.ai_ResourceRequests[i].requested = 0;
			}
		}
	}
	sum = 0;
	for (k = 0; ai_WeaponEntries.ai_WeaponGoodsIds[k] != 0; k++) {
		for (i = 0; i < ai_SupplyReqLen; i++) {
			if (ai_WeaponEntries.ai_WeaponGoodsIds[k] == ai_MeisterReqTables.ai_ResourceRequests[i].goods_id &&
				ai_MeisterReqTables.ai_ResourceRequests[i].requested != 0) {
				while (ai_MeisterReqTables.ai_ResourceRequests[i].requested > 0 &&
					   ai_MeisterReqTables.ai_ResourceRequests[i].requested *
								   ai_MeisterReqTables.ai_ResourceRequests[i].price +
							   (float) sum >
						   (float) budget) {
					ai_MeisterReqTables.ai_ResourceRequests[i].requested--;
				}
				sum =
					(ai_MeisterReqTables.ai_ResourceRequests[i].requested *
						 ai_MeisterReqTables.ai_ResourceRequests[i].price +
					 sum);
			}
		}
	}
	for (k = 0; ai_GearData.ai_ArmorGoodsIds[k] != 0; k++) {
		for (i = 0; i < ai_SupplyReqLen; i++) {
			if (ai_GearData.ai_ArmorGoodsIds[k] == ai_MeisterReqTables.ai_ResourceRequests[i].goods_id &&
				ai_MeisterReqTables.ai_ResourceRequests[i].requested != 0) {
				while (ai_MeisterReqTables.ai_ResourceRequests[i].requested > 0 &&
					   ai_MeisterReqTables.ai_ResourceRequests[i].requested *
								   ai_MeisterReqTables.ai_ResourceRequests[i].price +
							   (float) sum >
						   (float) budget) {
					ai_MeisterReqTables.ai_ResourceRequests[i].requested--;
				}
				sum =
					(ai_MeisterReqTables.ai_ResourceRequests[i].requested *
						 ai_MeisterReqTables.ai_ResourceRequests[i].price +
					 sum);
			}
		}
	}
}

#undef MAX

/* ================================================================ */
/* [24] ai_ManageMeisterWorkers.c (0x00487000) */
/* ================================================================ */
/* One 0x21c-byte record of the 0x7f4ca0 table. Only the fields this body
 * reads are named; the rest stays padding. */
typedef struct AI_WORKER_MGMT_ENTITY {
	unsigned short id;
	unsigned char kind;
	char pad3[1];
	int entity_id;
	char pad8[0x165 - 8];
	unsigned char role;
	char pad166[0x16c - 0x166];
	char* home;
	char pad170[0x174 - 0x170];
	int slots;
	char pad178[0x21c - 0x178];
} AI_WORKER_MGMT_ENTITY;
/* SIZE 0x21c */

/* Offers a building slot to the local player: counts the records and work slots bound to the
 * entity's owner, then reports the pending offer or asks for a new builder. */

/* ADDRESS: GOLDTL 0x00487000 */
/* ADDRESS: GOLDDETL 0x00475fb0 */
/* ADDRESS: GOLDDE 0x00487b40 */
void ai_ManageMeisterWorkers(ENTITY_SLOT* meister)
{
	char msg[0xf8];
	char* ent;
	int p;
	char* rec;
	char* sp;
	int q;
	char* slot;
	int n;
	int tick;
	int i;
	AI_WORKER_MGMT_ENTITY* e;

	if ((*(short*) &(*(int*) ((char*) &gm_ClockTimestampNow + 0x4))) != 7 &&
		(*(short*) &(*(int*) ((char*) &gm_ClockTimestampNow + 0x4))) != 0xc &&
		(*(short*) &(*(int*) ((char*) &gm_ClockTimestampNow + 0x4))) != 0x12) {
		meister->f_1b4.u32 &= 0xffffffbf;
		return;
	}
	if (meister->f_1b4.u32 & 0x40) {
		return;
	}
	meister->f_1b4.u32 |= 0x40;
	if ((*(unsigned char*) ((char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)) +
							*(unsigned short*) (meister->home_building.p + 0x27) * 0x21c + 2) == 6 ||
		 *(unsigned char*) ((char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)) +
							*(unsigned short*) (meister->home_building.p + 0x27) * 0x21c + 2) == 7) &&
		!(meister->f_1b4.u32 & 2)) {
		return;
	}
	ent = (unsigned char*) &(
		(BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT
	)[*(unsigned char*) (meister->home_building.p)];
	for (p = 0; p < 0x300; p++) {
		e = &((AI_WORKER_MGMT_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[p];
		if (e->id == 0xffff) {
			continue;
		}
		if (e->home != meister->home_building.p) {
			continue;
		}
		if (e->role == 0) {
			continue;
		}
		if (e->role != ((BUILDING_PROTOTYPE*) ent)->role_230) {
			continue;
		}
		if (e->slots < 4) {
			continue;
		}
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x32;
		((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 =
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
					 *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c);
		((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = *(int*) (meister->home_building.p + 1);
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_ClockTimestampNow.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		msg[0x36] = 2;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		*(int*) (msg + 0x58) = e->entity_id;
		cm_SendCopyEntityData(msg);
	}
	n = 0;
	for (q = ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x16c);
		 q < ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x6556c);
		 q += 0x21c) {
		if (*(unsigned short*) (q - 0x16c) == 0xffff) {
			continue;
		}
		if (*(char**) q != meister->home_building.p) {
			continue;
		}
		if (*(unsigned char*) (q - 7) == 0) {
			continue;
		}
		n++;
	}
	slot = he_ff_Handlung(2, 0, 6, 3, *(int*) (meister->home_building.p + 1));
	if (slot != 0) {
		sp = slot + 0xb0;
		for (i = 0xc; i != 0; i--) {
			if (*(int*) sp != 0) {
				n++;
			}
			sp += 4;
		}
	}
	p = *(unsigned char*) (meister->home_building.p);
	if (n >= (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p].capacity_231 +
			  ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p].capacity_232)) {
		return;
	}
	rec = (char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)) +
		  *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c;
	tick = gm_GetHireWage((unsigned char*) rec, p, -1, 1);
	if (n != 0) {
		if (meister->f_1c8.u32 & 8) {
			return;
		}
		if (meister->ai_spending_budget < tick) {
			return;
		}
		if ((gm_RandomMod(0x48) & 0xffff) < (0x12 - n) * 2) {
			return;
		}
	}
	if (slot != 0) {
		return;
	}
	memset(msg, 0, sizeof(msg));
	msg[4] = 6;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 =
		*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
				 *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = *(int*) (meister->home_building.p + 1);
	((HE_MESSAGE_HEADER*) msg)->game_time = gm_ClockTimestampNow.a;
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	*(int*) (msg + 0x5c) = 1;
	gm_CheckEntityType((unsigned char*) meister->home_building.p);
	*(int*) (msg + 0x8c) = -1;
	msg[0x59] = 1;
	msg[0x58] =
		((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) (meister->home_building.p)]
			.role_230;
	cm_SendCopyEntityData(msg);
	meister->ai_spending_budget -= tick;
}

/* ================================================================ */
/* [25] ai_TryHireWorker.c (0x00487360) */
/* ================================================================ */
/* ADDRESS: GOLDDETL 0x00476310 */
/* ADDRESS: GOLDDE 0x00487ea0 */
void ai_TryHireWorker(ENTITY_SLOT* e)
{
	short k;
	BUILDING_RECORD* o;
	unsigned char kind;
	int n;
	int i;

	k = *(volatile short*) ((char*) &gm_ClockTimestampNow + 0x4);
	if (k != 7 && k != 12 && k != 18) {
		e->f_1b4.s32 &= ~0x40;
		return;
	}
	if (e->f_1b4.s32 & 0x40) {
		return;
	}
	o = (BUILDING_RECORD*) e->home_building.p;
	e->f_1b4.s32 |= 0x40;
	kind = ((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[o->slot_index.u16].entity_state;
	if ((kind == 6 || kind == 7) && !(e->f_1b4.s32 & 2)) {
		return;
	}
	n = 0;
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[i].home_building_ptr == ((char*) o) &&
			((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[i].role_flags[0] != 0) {
			n++;
		}
	}
	if (n >= ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[o->type.u8].capacity_232 +
				 ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[o->type.u8].capacity_231) {
		return;
	}
	if (n != 0) {
		if (e->f_1c8.c & 8) {
			return;
		}
		if (gm_RandomMod(0x48) < (0x12 - n) * 2) {
			return;
		}
	}
	gv_AssignGraveyardField(e->home_building.p);
}

/* ================================================================ */
/* ADDRESS: GOLDDETL 0x00476420 */
/* ADDRESS: GOLDTL 0x00487470 */
/* ADDRESS: GOLDDE 0x00487fb0 */
void ai_MeisterUpgrades(ENTITY_SLOT* actor)
{
	unsigned int found;
	int cand;
	float amountf;
	unsigned char pkt2[0xf8];
	unsigned char pkt1[0xf8];
	char* p;
	BUILDING_PROTOTYPE* row;
	BUILDING_RECORD* building;
	ENTITY_TABLE_ENTRY* other;
	int i;
	register int id;
	unsigned int objectOffset;
	int amount;
	char kind;
	unsigned short w;
	int slot;
	unsigned short* entry;
	char* object;

	found = 0;
	cand = 0xfd;
	if (actor->f_1c8.u8 & 8) {
		return;
	}
	if ((short) (*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) != 7 &&
		(short) (*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) != 0xc &&
		(short) (*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) != 0x12) {
		actor->f_1b4.s32 &= ~0x400;
		return;
	}
	if (actor->f_1b4.s32 & 0x400) {
		return;
	}
	p = (char*) actor->home_building.s32;
	actor->f_1b4.s32 |= 0x400;
	kind = ((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[*(unsigned short*) (p + 0x27)].entity_state;
	if (kind != 6 && kind != 7) {
		return;
	}
	if (!(actor->f_1b4.s32 & 8)) {
		return;
	}
	if (gm_GetEntityMood((unsigned char*) p) < gm_RandomMod(0x14) + 0x4b) {
		amountf = (float) gm_CalculateGebaeudeValue(actor->home_building.s32, 100) * 0.005f;
		amountf *= 0.005f;
		if (128.0f > amountf) {
			amountf = 128.0f;
		}
		if ((float) actor->ai_spending_budget * 0.75f > amountf) {
			memset(pkt1, 0, 0xf8);
			p = actor->home_building.p;
			pkt1[4] = 0x1c;
			slot = *(unsigned short*) (p + 0x27);
			((HE_MESSAGE_HEADER*) pkt1)->target_entity_id.s32 = -1;
			pkt1[0x36] = 1;
			((HE_MESSAGE_HEADER*) pkt1)->owner_entity_id.s32 =
				((ENTITY_RECORD*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)))[slot].entity_id;
			*(int*) (pkt1 + 0x58) = *(int*) (p + 1);
			*(int*) (pkt1 + 0x5c) = 100 - p[0x5c];
			cm_SendLogAction((int) "renovieren");
			p = actor->home_building.p;
			cm_RequestMoveCredits(
				-1,
				((ENTITY_RECORD*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)))[*(unsigned short*) (p + 0x27)]
					.entity_id,
				gm_ActiveTownIndex,
				amountf
			);
			cm_SendCopyEntityData(pkt1);
			cm_SendTraceEnd((int) "renovieren");
			slot = *(unsigned short*) (actor->home_building.p + 0x27);
			other = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(
				(char*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x21c * slot)
			);
			if (other != 0) {
				other->round_renovation_cost = ((float) other->round_renovation_cost + amountf);
			}
			actor->ai_spending_budget = ((float) actor->ai_spending_budget - amountf);
		}
	}
	id = *(unsigned char*) actor->home_building.p;
	row = (BUILDING_PROTOTYPE*) (gm_QueryBaseRegistry.lpGebaeudePROT + id + (id * 0x24c));
	if (row->component_count > 0) {
		i = 0;
		entry = row->components;
		do {
			if (found != 0) {
				goto have;
			}
			w = *entry;
			if (w & 0x7fff) {
				id = w & 0x7fff;
				objectOffset = (w & 0x7fff) * sizeof(OBJECT_PROTOTYPE);
				object = lpObjektePROT + objectOffset;
				if (*object != 2 && *object != 6) {
					if (cand != 0xfd && gm_ff_Objekt(*(int*) (actor->home_building.s32 + 0x5d), 2, 6, 0, id) == 0) {
						found = *entry & 0x7fff;
					}
				}
				else {
					cand = id;
				}
			}
			i++;
			entry++;
		} while (i < row->component_count);
		if (found != 0) {
			goto have;
		}
	}
	i = 0;
	cand = 0;
	if (row->component_count <= 0) {
		return;
	}
	entry = row->components;
	do {
		if (found != 0) {
			goto have;
		}
		w = *entry;
		if (w & 0x7fff) {
			id = w & 0x7fff;
			objectOffset = (w & 0x7fff) * sizeof(OBJECT_PROTOTYPE);
			object = lpObjektePROT + objectOffset;
			if (*object != 2 && *object != 6) {
				if (cand == 0xfd && gm_ff_Objekt(*(int*) (actor->home_building.s32 + 0x5d), 2, 6, 0, id) == 0) {
					found = *entry & 0x7fff;
				}
			}
			else {
				cand = id;
			}
		}
		i++;
		entry++;
	} while (i < row->component_count);
	if (found == 0) {
		return;
	}

have:
	p = gm_ff_Objekt(*(int*) (actor->home_building.s32 + 0x5d), 1, 0, cand);
	if (p != 0) {
		amount = eval_ObjektPreis2Credits(found, 100);
		if (actor->ai_spending_budget > amount * 3) {
			memset(pkt2, 0, 0xf8);
			building = (BUILDING_RECORD*) actor->home_building.p;
			pkt2[4] = 2;
			((HE_MESSAGE_HEADER*) pkt2)->owner_entity_id.s32 =
				((ENTITY_RECORD*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)))[building->owner_slot_index.u16]
					.entity_id;
			((HE_MESSAGE_HEADER*) pkt2)->target_entity_id.s32 = building->entity_id.s32;
			((HE_MESSAGE_HEADER*) pkt2)->game_time = *(int*) &gm_ClockTimestampNow;
			((HE_MESSAGE_HEADER*) pkt2)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
			((HE_MESSAGE_HEADER*) pkt2)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
			((HE_MESSAGE_HEADER*) pkt2)->game_time_tail.u16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
			pkt2[0x36] = 1;
			*(int*) (pkt2 + 0x5c) = *(int*) (p + 2);
			*(unsigned short*) (pkt2 + 0x58) = found;
			*(int*) (pkt2 + 0x64) = 1;
			slot = building->owner_slot_index.u16;
			other = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(
				(char*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x21c * slot)
			);
			if (other != 0) {
				other->round_upgrade_cost = other->round_upgrade_cost + amount;
			}
			cm_SendLogAction((int) "upgrade_meister_ai");
			building = (BUILDING_RECORD*) actor->home_building.p;
			cm_RequestMoveCredits(
				-1,
				((ENTITY_RECORD*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)))[building->owner_slot_index.u16]
					.entity_id,
				gm_ActiveTownIndex,
				amount
			);
			cm_SendCopyEntityData(pkt2);
			cm_SendTraceEnd((int) "upgrade_meister_ai");
			actor->ai_spending_budget = actor->ai_spending_budget - amount;
		}
	}
	actor->f_1c8.s32 |= 8;
}

/* ================================================================ */
/* [27] ai_MeisterLagerBauen.c (0x00487970) */
/* ================================================================ */
/* SIZE 0x21c */
typedef struct AI_LAGER_BUILD_ENTITY {
	int id;
	int handle;
	char pad8[0x21c - 8];
} AI_LAGER_BUILD_ENTITY;

/* SIZE 0x24d */
typedef struct Race {
	char pad0[0x240];
	unsigned char cap_x;
	unsigned char cap_y;
	char pad242[0x24d - 0x242];
} Race;

/* ADDRESS: GOLD 0x4884a0 */
/* ADDRESS: GOLDDETL 0x00476920 */
/* ADDRESS: GOLD 0x004884a0 */
/* ADDRESS: GOLDDE 0x004884b0 */
void ai_MeisterLagerBauen(char* building, ENTITY_SLOT* owner, int chance)
{
	char msg[0xf8];
	char buf[0x400];
	BUILDING_RECORD* h;
	HE_ACTION_RECORD* it;
	BUILDING_PROTOTYPE* r;
	int x;
	int y;
	int dx;
	int dy;
	int n;

	if (building == 0) {
		return;
	}
	if (owner->f_1c8.s32 & 8) {
		return;
	}
	if (gm_RandomMod(100) < chance) {
		return;
	}
	x = *(unsigned char*) (building + 0x1c);
	y = *(unsigned char*) (building + 0x1d);
	for (it = he_ff_Handlung(2, 0, 0x12, 3, *(int*) (owner->home_building.p + 1)); it != 0; it = he_fn_Handlung()) {
		x += it->f_b0;
		y += it->f_b4.s32;
	}
	h = (BUILDING_RECORD*) owner->home_building.p;
	r = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[h->type.u8];
	dy = r->dimension_241 - y;
	dx = r->dimension_240 - x;
	if (dx <= 0 && dy <= 0) {
		return;
	}
	if (owner->ai_spending_budget < 24000) {
		return;
	}
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x12;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 =
		((AI_LAGER_BUILD_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[h->slot_index.u16].handle;
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = h->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg[0x36] = 1;
	*(int*) (msg + 0x64) = 1;
	*(int*) (msg + 0x58) = *(int*) (building + 2);
	*(int*) (msg + 0x5c) = dx != 0;
	*(int*) (msg + 0x60) = dy != 0;
	n = *(int*) (msg + 0x5c) + *(int*) (msg + 0x60);
	cm_SendLogAction((int) "AI-Slots");
	cm_SendCopyEntityData(msg);
	cm_RequestMoveCredits(
		-1,
		(
			(AI_LAGER_BUILD_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
		)[*(unsigned short*) (owner->home_building.p + 0x27)]
			.handle,
		((char) gm_ActiveTownIndex),
		0x1f40
	);
	switch (main_GetLanguage()) {
	/* NOLINTNEXTLINE(bugprone-branch-clone) */
	case 0:
		if (n == 1) {
			io_sprintf(buf, 0x1bbc, owner->entity_index.u16, owner->home_building.p);
		}
		else {
			io_sprintf(buf, 0x1bbd, owner->entity_index.u16, owner->home_building.p, n);
		}
		break;
	case 1:
		if (n == 1) {
			io_sprintf(buf, 0x1bbc, owner->entity_index.u16, owner->home_building.p);
		}
		else {
			io_sprintf(buf, 0x1bbd, owner->entity_index.u16, owner->home_building.p, n);
		}
		break;
	}
	h = (BUILDING_RECORD*) owner->home_building.p;
	he_MessageBoxQuickjump(
		((AI_LAGER_BUILD_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[h->slot_index.u16].handle,
		((AI_LAGER_BUILD_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[h->slot_index.u16].handle,
		buf,
		0,
		0x60b,
		h->entity_id.s32,
		-1,
		0,
		0
	);
	owner->ai_spending_budget -= n * 8000;
	cm_SendTraceEnd((int) "AI-Slots");
	owner->f_1c8.s32 |= 8;
}

/* ================================================================ */
/* [28] ai_RequestAusbauUpgrade.c (0x00487c00) */
/* ================================================================ */
struct unit;

/* ADDRESS: GOLD 0x00488730 */
/* ADDRESS: GOLDTL 0x00487c00 */
/* ADDRESS: GOLDDETL 0x00476bb0 */
/* ADDRESS: GOLDDE 0x00488740 */
void ai_RequestAusbauUpgrade(char* slot, ENTITY_SLOT* entity, int chance)
{
	unsigned char msg[0xf8];

	if (slot == 0) {
		return;
	}
	if ((entity->f_1c8.u32 & 8) != 0) {
		return;
	}
	if ((gm_RandomMod(100) & 0xffff) < chance) {
		return;
	}
	if (he_ff_Handlung(2, 0, 0x13, 3, *(int*) (entity->home_building.p + 1)) != 0) {
		return;
	}
	if (*(int*) (slot + 0xe) >= 3) {
		return;
	}
	if (entity->ai_spending_budget < 0x9600) {
		return;
	}
	memset(msg, 0, 0xf8);
	msg[4] = 0x13;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 =
		*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
				 *(unsigned short*) (entity->home_building.p + 0x27) * 0x21c);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = *(int*) (entity->home_building.p + 1);
	msg[0x36] = 1;
	*(GM_CLOCK_TIMESTAMP*) (msg + 0x28) = gm_ClockTimestampNow;
	*(int*) (msg + 0x58) = *(int*) (slot + 2);
	*(int*) (msg + 0x5c) = 1;
	*(int*) (msg + 0x64) = 1;
	cm_SendLogAction((int) "AI-kapazit\xe4t");
	cm_SendCopyEntityData(msg);
	cm_RequestMoveCredits(
		-1,
		*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
				 *(unsigned short*) (entity->home_building.p + 0x27) * 0x21c),
		gm_ActiveTownIndex,
		0x3200
	);
	entity->ai_spending_budget += -0x3200;
	cm_SendTraceEnd((int) "AI-kapazit\xe4t");
	entity->f_1c8.u32 |= 8;
}

/* ================================================================ */
/* [29] ai_CountProductionGoodsKinds.c (0x00487d80) */
/* ================================================================ */
typedef struct AI_PROD_GOODS_KIND_REC {
	char type;
	char rest[0x40];
} AI_PROD_GOODS_KIND_REC;
/* SIZE 0x41 */

/* SIZE 0x58 */

/* ADDRESS: GOLDTL 0x00487d80 */
void ai_CountProductionGoodsKinds(int* ca, int* cb, PRODUCTION_GOODS_RECORD* n)
{
	int i;
	GOODS_PLAN_ENTRY* s;

	if (!(n->flags & 1)) {
		if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[n->goods_id].kind) == 0x17 ||
			(*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[n->goods_id].kind) == 0x25) {
			(*ca)++;
		}
		else {
			(*cb)++;
		}
		n->flags |= 1;
	}
	for (i = 0; i < 4; i++) {
		if (n->building_indices[i] < 0) {
			continue;
		}
		s = &ai_MeisterReqTables.ai_ResourceRequests[n->building_indices[i]];
		if (!(s->flags & 1)) {
			if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[s->goods_id].kind) == 0x17 ||
				(*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[s->goods_id].kind) == 0x25) {
				(*ca)++;
			}
			else {
				(*cb)++;
			}
			s->flags |= 1;
			if (s->parent_index != -1) {
				(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans)[s->parent_index].flags |= 1;
			}
		}
		if (s->parent_index != -1) {
			ai_CountProductionGoodsKinds(ca, cb, &(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans)[s->parent_index]);
		}
	}
}

/* ================================================================ */
/* [30] ai_CancelBlockedActions.c (0x00487e60) */
/* ================================================================ */
typedef struct AI_BLOCKED_ACTION_ENTITY {
	unsigned short id;
	char pad2[0x17c - 2];
	char* host;
	char pad180[0x21c - 0x180];
} AI_BLOCKED_ACTION_ENTITY;
/* SIZE 0x21c */

/* SIZE 0x58 */

/* ADDRESS: GOLDDETL 0x00476d30 */
/* ADDRESS: GOLDDE 0x004888c0 */
void ai_CancelBlockedActions(ENTITY_SLOT* workshop_entity, int action_kind)
{
	HE_ACTION_RECORD* blocked_action;
	int found;
	int plan_index;
	int entity_slot_index;

	for (blocked_action = he_ff_Handlung(2, 0, action_kind, 3, *(int*) (workshop_entity->home_building.p + 1));
		 blocked_action != 0;
		 blocked_action = he_fn_Handlung()) {
		found = 0;
		if (action_kind == 4) { /* NOLINT(bugprone-branch-clone): preserve the native action-kind branch order. */
			for (plan_index = 0; plan_index < ai_GoodsPlanCount; plan_index++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[plan_index].goods_id == blocked_action->f_ac.u16 &&
					!(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[plan_index].flags & 8)) {
					found = 1;
				}
			}
		}
		else if (action_kind == 8) {
			for (plan_index = 0; plan_index < ai_GoodsPlanCount; plan_index++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[plan_index].goods_id == blocked_action->f_ac.u16 &&
					!(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[plan_index].flags & 0x10)) {
					found = 1;
				}
			}
		}
		else if (action_kind == 3) {
			for (plan_index = 0; plan_index < ai_GoodsPlanCount; plan_index++) {
				if (ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[plan_index].goods_id == blocked_action->f_ac.u16 &&
					!(ai_GoodsPlanBuffer.ai_ProductionGoodsPlans[plan_index].flags & 8)) {
					found = 1;
				}
			}
		}
		if (found) {
			for (entity_slot_index = 0; entity_slot_index < 768; entity_slot_index++) {
				if ((*&((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[entity_slot_index].entity_index) !=
						0xffff &&
					(*(char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[entity_slot_index]
						  .assigned_action) == ((char*) blocked_action)) {
					((void (*)(char* o, int a, int id, int b)) he_AssignActionSlot)(
						workshop_entity->home_building.p,
						0,
						(*&((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[entity_slot_index].entity_index),
						0
					);
				}
			}
		}
	}
}

/* ================================================================ */
/* [31] ai_DispatchMeisterAction.c (0x00487f90) */
/* ================================================================ */
/* Entity slot (0x21c bytes), the fields the worker scans read. */
typedef struct {
	unsigned short id; /* +0x000, 0xffff = free slot */
	char pad_2[2];
	int handle; /* +0x004 */
	char pad_8[0x15d];
	char active; /* +0x165 */
	char pad_166[6];
	int home; /* +0x16c */
	char pad_170[0xc];
	int busy; /* +0x17c */
	char pad_180[4];
	int place; /* +0x184 */
	char pad_188[0x94];
} MEISTER_WORKER;

#define WORKERS ((MEISTER_WORKER*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))

/* Message layout (0xf8 bytes).  The type byte at +4 selects the payload:
   +8/+0xc entity ids, +0x10 selection counter, +0x28..+0x36 stamp, +0x38
   entity id list, +0x58 count/length, +0x5a..+0x6c per-type fields. */
typedef struct {
	char pad_0[4];
	char kind; /* +0x04 */
	char pad_5[3];
	int f_8;
	int f_c;
	int target_count; /* +0x10 */
	int f_14;
	char pad_18[0x10];
	GM_CLOCK_TIMESTAMP when; /* +0x28 */
	char f_36;
	char pad_37;
	int targets[8]; /* +0x38 */
	union {         /* +0x58 */
		int i;
		short s;
		char c;
		struct {
			short lo;
			short hi;
		} w;
	} f_58;
	int f_5c;
	int f_60;
	int f_64;
	int f_68;
	int f_6c;
	char pad_70[0x88];
} MEISTER_MESSAGE;

/* ADDRESS: GOLDTL 0x00487f90 */
/* ADDRESS: GOLDDETL 0x00476e60 */
/* ADDRESS: GOLDDE 0x004889f0 */
void ai_DispatchMeisterAction(int* actionCtx_)
{
	int* actionCtx = actionCtx_;
	char* rec;
	char* free_rec;
	int n;
	int base;
	int k;
	int v;
	int w;
	int extra;

	if (actionCtx[0] == 0x28) {
		base = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x71);
		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] % actionCtx[5];
			extra = actionCtx[6] / actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5];
			extra = actionCtx[8];
		}
		n += extra;
		for (rec = he_ff_Handlung(2, 0, 0x28, 3, *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1)); rec != 0;
			 rec = he_fn_Handlung()) {
			v = (int) plt_FindPlantById((char*) base, *(int*) (rec + 0xb8));
			if (v != 0 && *(unsigned short*) (v + 0xa) == *(int*) actionCtx[2]) {
				n--;
			}
		}
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (WORKERS[w].id != 0xffff && WORKERS[w].home == *(int*) (actionCtx[1] + 0x16c) &&
				WORKERS[w].active != 0 && WORKERS[w].busy == 0 && WORKERS[w].place != 0 &&
				*(int*) (WORKERS[w].place + 0x2c) == *(int*) (WORKERS[w].home + 1)) {
				MEISTER_MESSAGE m;

				free_rec = 0;
				for (k = 0; free_rec == 0 && k < 0x40; k++) {
					if (*((char*) base + k * 0x18 + 0xd) > 1 && *(int*) ((char*) base + k * 0x18 + 0x10) == -1) {
						free_rec = (char*) base + k * 0x18;
					}
				}
				if (free_rec == 0) {
					return;
				}
				memset(&m, 0, sizeof(m));
				m.kind = actionCtx[0];
				m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
				m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
				m.target_count = 1;
				m.f_14 = 0;
				m.when = gm_ClockTimestampNow;
				m.f_36 = 1;
				m.f_64 = *(int*) free_rec;
				m.f_58.i = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
				m.f_5c = WORKERS[w].handle;
				cm_SendCopyEntityData((char*) &m);
				actionCtx[8]++;
			}
		}
		actionCtx[7]++;
		return;
	}
	if (actionCtx[0] == 0x14) {
		MEISTER_MESSAGE m;

		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
			n = n + actionCtx[6] % actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		memset(&m, 0, sizeof(m));
		m.kind = actionCtx[0];
		m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
		m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		m.target_count = 0;
		m.f_14 = 0;
		m.when = gm_ClockTimestampNow;
		m.f_36 = 1;
		m.f_58.w.hi = *(short*) actionCtx[2];
		m.f_5c = *(int*) (gm_FindBuildingPrimarySlot((unsigned char*) *(int*) (actionCtx[1] + 0x16c)) + 2);
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (WORKERS[w].id != 0xffff && WORKERS[w].home == *(int*) (actionCtx[1] + 0x16c) &&
				WORKERS[w].active != 0 && WORKERS[w].busy == 0 && WORKERS[w].place != 0 &&
				*(int*) (WORKERS[w].place + 0x2c) == *(int*) (WORKERS[w].home + 1)) {
				m.targets[m.target_count++] = WORKERS[w].handle;
				actionCtx[8]++;
			}
		}
		m.f_58.c = m.target_count;
		if (m.target_count == 0) {
			actionCtx[7]++;
			return;
		}
		if (m.f_58.w.hi == 0) {
			actionCtx[7]++;
			return;
		}
		cm_SendCopyEntityData((char*) &m);
		actionCtx[7]++;
		return;
	}
	if (actionCtx[0] == 0x15) {
		MEISTER_MESSAGE m;

		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] % actionCtx[5] + actionCtx[6] / actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		rec = gm_ff_Objekt(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 2, 6, 0, 0xdd);
		memset(&m, 0, sizeof(m));
		m.kind = actionCtx[0];
		m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
		m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		m.target_count = 0;
		m.f_14 = 0;
		m.when = gm_ClockTimestampNow;
		m.f_36 = 1;
		m.f_58.w.hi = *(short*) actionCtx[2];
		if (rec != 0) {
			m.f_60 = *(int*) (rec + 2);
		}
		else {
			rec = gm_FindBuildingPrimarySlot((unsigned char*) *(int*) (actionCtx[1] + 0x16c));
			if (rec != 0) {
				m.f_60 = *(int*) (rec + 2);
			}
			else {
				m.f_60 = -1;
			}
		}
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (WORKERS[w].id != 0xffff && WORKERS[w].home == *(int*) (actionCtx[1] + 0x16c) &&
				WORKERS[w].active != 0 && WORKERS[w].busy == 0 && WORKERS[w].place != 0 &&
				*(int*) (WORKERS[w].place + 0x2c) == *(int*) (WORKERS[w].home + 1)) {
				m.targets[m.target_count++] = WORKERS[w].handle;
				actionCtx[8]++;
			}
		}
		m.f_58.c = m.target_count;
		if (m.target_count != 0 && m.f_58.w.hi != 0) {
			cm_SendCopyEntityData((char*) &m);
		}
		actionCtx[7]++;
		return;
	}
	if (actionCtx[0] == 0x8c) {
		MEISTER_MESSAGE m;

		rec = gm_ff_Objekt(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 1, 0, 0xfd);
		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] % actionCtx[5] + actionCtx[6] / actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		memset(&m, 0, sizeof(m));
		m.kind = actionCtx[0];
		m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
		m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		m.target_count = 0;
		m.f_14 = 0;
		m.when = gm_ClockTimestampNow;
		m.f_36 = 1;
		m.f_58.s = *(short*) actionCtx[2];
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (WORKERS[w].id != 0xffff && WORKERS[w].home == *(int*) (actionCtx[1] + 0x16c) &&
				WORKERS[w].active != 0 && WORKERS[w].busy == 0 && WORKERS[w].place != 0 &&
				*(int*) (WORKERS[w].place + 0x2c) == *(int*) (WORKERS[w].home + 1)) {
				m.targets[m.target_count++] = WORKERS[w].handle;
				actionCtx[8]++;
			}
		}
		if (m.target_count == 0) {
			actionCtx[7]++;
			return;
		}
		if (m.f_58.s == 0) {
			actionCtx[7]++;
			return;
		}
		cm_SendCopyEntityData((char*) &m);
		actionCtx[7]++;
		return;
	}
	rec = he_ff_Handlung(2, 0, actionCtx[0], 3, *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1));
	while (rec != 0) {
		if ((actionCtx[0] == 4 && *(unsigned short*) (rec + 0xac) == *(int*) actionCtx[2]) ||
			(actionCtx[0] == 8 && *(unsigned short*) (rec + 0xac) == *(int*) actionCtx[2]) ||
			(actionCtx[0] == 3 && *(unsigned short*) (rec + 0xac) == *(int*) actionCtx[2])) {
			break;
		}
		rec = he_fn_Handlung();
	}
	if (rec == 0) {
		MEISTER_MESSAGE m;

		memset(&m, 0, sizeof(m));
		m.kind = actionCtx[0];
		m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
		m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		m.target_count = 0;
		m.f_14 = 0;
		m.when = gm_ClockTimestampNow;
		m.f_36 = 1;
		if (actionCtx[0] == 4) {
			m.f_58.s = *(short*) actionCtx[2];
			m.f_5c = -1;
			m.f_68 = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			m.f_6c = *(int*) (actionCtx[3] + 2);
		}
		if (actionCtx[0] == 8) {
			m.f_58.s = *(short*) actionCtx[2];
			m.f_5c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			m.f_60 = *(int*) (actionCtx[4] + 2);
		}
		if (actionCtx[0] == 3) {
			m.f_58.s = *(short*) actionCtx[2];
			m.f_64 = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			m.f_6c = *(int*) (actionCtx[3] + 2);
			m.f_68 = *(int*) (actionCtx[4] + 2);
		}
		cm_SendCopyEntityData((char*) &m);
	}
	else {
		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] / actionCtx[5] + actionCtx[6] % actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		v = 0;
		if (actionCtx[0] == 8 || actionCtx[0] == 3) {
			v = (int) gm_ff_Objekt(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 1, 0, 0x37);
		}
		else if (actionCtx[0] == 4) {
			v = (int) gm_FindBuildingPrimarySlot((unsigned char*) *(int*) (actionCtx[1] + 0x16c));
		}
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (WORKERS[w].id != 0xffff && WORKERS[w].home == *(int*) (actionCtx[1] + 0x16c) &&
				WORKERS[w].active != 0 && WORKERS[w].busy == 0) {
				((void (*)(int, int, unsigned int, int))
					 he_AssignActionSlot)(*(int*) (actionCtx[1] + 0x16c), v, WORKERS[w].id, (int) rec);
				actionCtx[8]++;
			}
		}
	}
	actionCtx[7]++;
}

#undef WORKERS

/* ================================================================ */
/* [32] ai_FlagIdleWorkersForRecovery.c (0x004888a0) */
/* ================================================================ */
typedef struct AI_TRAIN_MEISTER_ENTITY {
	unsigned short id;
	char pad2[0x80];
	unsigned char food;
	unsigned char rest;
	char pad84[0x165 - 0x84];
	unsigned char alive;
	char pad166[6];
	int owner;
	char pad170[0xc];
	int task;
	char pad180[0x34];
	int flags;
	char pad1b8[0x10];
	int state;
	char pad1cc[0x21c - 0x1cc];
} AI_TRAIN_MEISTER_ENTITY;
/* SIZE 0x21c */

/* ADDRESS: GOLD 0x004892f0 */
/* ADDRESS: GOLDTL 0x004888a0 */
/* ADDRESS: GOLDDETL 0x00477770 */
/* ADDRESS: GOLDDE 0x00489300 */
int ai_PickWorkersForTraining(AI_TRAIN_MEISTER_ENTITY* meister)
{
	int found;
	int i;

	if (meister->state & 4) {
		return 0;
	}
	meister->state |= 4;
	found = 0;
	for (i = 0; !found && i < 768; i++) {
		if (((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id != 0xffff &&
			((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].owner == meister->owner &&
			((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].alive != 0 &&
			((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].task == 0 &&
			(((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].state & 4) == 0) {
			if (((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].rest < 168.0f ||
				((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].food < 168.0f) {
				found = 1;
			}
		}
	}
	if (found && gm_RandomMod(0x80) < 0x20) {
		return 0;
	}
	if (!found &&
		(((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].rest < 252.0f ||
		 ((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].food < 252.0f) &&
		gm_RandomMod(0x80) > 0x60) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id != 0xffff &&
			((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].owner == meister->owner &&
			((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].alive != 0 &&
			((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].task == 0 &&
			(((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].state & 4) == 0) {
			((AI_TRAIN_MEISTER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].flags |= 0x10;
		}
	}
	return 1;
}

/* ================================================================ */
/* [33] ai_FlagWorkerTrainingNeeded.c (0x00488a20) */
/* ================================================================ */
typedef struct AI_TRAIN_WORKER_ENTITY {
	unsigned short id;
	char pad2[0x7f];
	unsigned char b81;
	unsigned char b82;
	unsigned char b83;
	unsigned char b84;
	char pad85[0x165 - 0x85];
	unsigned char alive;
	char pad166[6];
	int owner;
	char pad170[0xc];
	unsigned char* job;
	char pad180[0x34];
	int flags;
	char pad1b8[0x10];
	int state;
	char pad1cc[0x21c - 0x1cc];
} AI_TRAIN_WORKER_ENTITY;
/* SIZE 0x21c */

/* ADDRESS: GOLDTL 0x00488a20 */
/* ADDRESS: GOLDDETL 0x004778f0 */
/* ADDRESS: GOLDDE 0x00489480 */
int ai_FlagWorkerTrainingNeeded(AI_TRAIN_WORKER_ENTITY* e)
{
	int found;
	int i;

	if (e->state & 4) {
		return 0;
	}
	e->state |= 4;
	found = 0;
	for (i = 0; !found && i < 768; i++) {
		if (((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id != 0xffff &&
			((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].owner == e->owner &&
			((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].alive != 0 &&
			(((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].job == 0 ||
			 *((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].job == 4 ||
			 *((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].job == 0x8c) &&
			(((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].state & 4) == 0) {
			if (((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b81 < 168.0f ||
				((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b82 < 168.0f ||
				((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b84 < 168.0f) {
				found = 1;
			}
		}
	}
	if (found && gm_RandomMod(0x80) < 0x60) {
		return 0;
	}
	if (!found &&
		(((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b81 < 252.0f ||
		 ((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b82 < 252.0f ||
		 ((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b84 < 252.0f) &&
		gm_RandomMod(0x80) > 0x20) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id != 0xffff &&
			((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].owner == e->owner &&
			((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].alive != 0 &&
			(((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].job == 0 ||
			 *((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].job == 4 ||
			 *((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].job == 0x8c) &&
			(((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].state & 4) == 0) {
			((AI_TRAIN_WORKER_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].flags |= 0x10;
		}
	}
	return 1;
}

/* ================================================================ */
/* [34] ai_DispatchWorkerRecovery.c (0x00488c00) */
/* ================================================================ */
/* The second scan indexes g_7f4ca0[i] directly and decrements cnt inside each */
/* call arm; an entity pointer or a shared decrement moves the strength-reduced */
/* anchor field and reorders the tail. */

typedef struct WORKER_RECOVERY_AUX {
	char pad0[0x2c];
	int id;
} WORKER_RECOVERY_AUX;

typedef struct WORKER_RECOVERY_ENTITY {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int seed;
	char pad8[0x81 - 8];
	char pad81[0x82 - 0x81];
	unsigned char b82;
	unsigned char b83;
	char pad84[0x165 - 0x84];
	char active;
	char pad166[0x16c - 0x166];
	char* owner;
	char pad170[0x17c - 0x170];
	char* job;
	int pad180;
	WORKER_RECOVERY_AUX* aux;
	char pad188[0x1b4 - 0x188];
	int flags;
	char pad1b8[0x1c8 - 0x1b8];
	int flags2;
	char pad1cc[0x21c - 0x1cc];
} WORKER_RECOVERY_ENTITY;
/* SIZE 0x21c */

#pragma pack(push, 2)

typedef struct WORKER_RECOVERY_MSG {
	int pad0;
	unsigned char type;
	char pad5[3];
	int seed;
	int id;
	char pad10[0x28 - 0x10];
	GM_CLOCK_TIMESTAMP pos;
	unsigned char flag;
	char pad37[0x58 - 0x37];
	unsigned char mode;
	char pad59[3];
	int target;
	int from;
	char pad64[0xf8 - 0x64];
} WORKER_RECOVERY_MSG;
#pragma pack(pop)

typedef struct WORKER_RECOVERY_UNIT {
	char pad0[0x16c];
	char* info;
} WORKER_RECOVERY_UNIT;

#pragma pack(push, 1)
typedef struct WORKER_RECOVERY_RACE {
	char kind;
	char pad1[0x24d - 1];
} WORKER_RECOVERY_RACE;
#pragma pack(pop)

/* ADDRESS: GOLDDETL 0x00477ad0 */
/* ADDRESS: GOLDDE 0x00489660 */
void ai_PostWorkerTraining(WORKER_RECOVERY_UNIT* meister)
{
	WORKER_RECOVERY_MSG msg;
	OBJECT_INSTANCE* res;
	int cnt;
	int i;
	BUILDING_PROTOTYPE* race;

	cnt = 2;
	for (i = 0; i < 768; i++) {
		if (((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].id != 0xffff &&
			((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].owner == meister->info &&
			((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].active &&
			((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].job != 0 &&
			*((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].job == 0x16) {
			cnt--;
		}
	}
	if (cnt <= 0) {
		return;
	}
	race = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) meister->info];
	if (((char) race->category) == 4) {
		res = gm_ff_Objekt(*(int*) (meister->info + 0x5d), 2, 6, 0, 0x60);
	}
	else if (((char) race->category) == 0x13) {
		res = gm_ff_Objekt(*(int*) (meister->info + 0x5d), 2, 6, 0, 0x145);
	}
	else {
		res = 0;
	}
	memset(&msg, 0, sizeof(msg));
	msg.type = 0x16;
	msg.seed =
		((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[*(unsigned short*) (meister->info + 0x27)].seed;
	msg.id = *(int*) (meister->info + 1);
	msg.pos = (*&gm_ClockTimestampNow);
	msg.flag = 1;
	if (res != 0) {
		msg.from = res->entity_id.s32;
	}
	else {
		msg.from = -1;
	}
	i = 0;
	do {
		if (i >= 768) {
			return;
		}
		if (((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].id != 0xffff &&
			((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].owner == meister->info &&
			((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].active &&
			(((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].flags & 0x10)) {
			if (((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].job != 0) {
				if (*((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].job == 0x16) {
					((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].flags &= ~0x10;
				}
			}
			else if (
				((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].aux != 0 &&
				((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].aux->id ==
					*(int*) (((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].owner + 1)
			) {
				if (((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].b83 <
					((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].b82) {
					msg.target = ((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].seed;
					msg.mode = 3;
					cm_SendCopyEntityData(&msg);
					cnt--;
				}
				else {
					msg.target = ((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].seed;
					msg.mode = 2;
					cm_SendCopyEntityData(&msg);
					cnt--;
				}
				((WORKER_RECOVERY_ENTITY*) spiel_ActorSlots.gm_EntitySlotTable)[i].flags2 |= 4;
			}
		}
		i++;
	} while (cnt > 0);
}

/* ================================================================ */
/* [35] ai_SendAction0x8f.c (0x00488e10) */
/* ================================================================ */
/* ADDRESS: GOLDTL 0x00488e10 */
/* ADDRESS: GOLDDETL 0x00477ce0 */
/* ADDRESS: GOLDDE 0x00489870 */
void ai_SendAction0x8f(char* e)
{
	char s[0xf8];
	char* p;
	char* q;
	OBJECT_INSTANCE* r;
	char* o;
	ENTITY_RECORD* rec;
	unsigned int f;
	int cnt;

	cnt = 1;
	rec = (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable);
	do {
		if (rec->entity_index != 0xffff && *(int*) &rec->home_building_ptr == ((ENTITY_SLOT*) e)->home_building.s32 &&
			rec->role_flags[0] != 0 && (q = ((ENTITY_SLOT*) rec)->assigned_action.p) != 0 &&
			*(unsigned char*) q == 0x8f) {
			cnt--;
		}
		rec++;
	} while ((int) &rec->home_building_ptr < ((int) spiel_ActorSlots.g_entity_base + 0x16c));
	if (cnt <= 0) {
		return;
	}
	q = ((ENTITY_SLOT*) e)->home_building.p;
	if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) q].category != 0x1d) {
		return;
	}
	r = gm_ff_Objekt(*(int*) (q + 0x5d), 2, 6, 0, 0x211);
	if (r == 0) {
		return;
	}
	memset(s, 0, 0xf8);
	q = ((ENTITY_SLOT*) e)->home_building.p;
	s[4] = 0x8f;
	((HE_MESSAGE_HEADER*) s)->owner_entity_id.s32 =
		*(int*) (*(unsigned short*) (q + 0x27) * 0x21c + ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
	((HE_MESSAGE_HEADER*) s)->target_entity_id.s32 = *(int*) (q + 1);
	{
		*(GM_CLOCK_TIMESTAMP*) (s + 0x28) = gm_ClockTimestampNow;
		s[0x36] = 1;
	}
	*(int*) (s + 0x60) = r->entity_id.s32;
	p = ((char*) spiel_ActorSlots.gm_EntitySlotTable);
	do {
		if ((int) (p + 0x17c) >= ((int) spiel_ActorSlots.g_entity_base + 0x17c)) {
			break;
		}
		if (*(unsigned short*) p == 0xffff) {
			goto next;
		}
		if (*(int*) (p + 0x16c) != ((ENTITY_SLOT*) e)->home_building.s32) {
			goto next;
		}
		if (p[0x165] == 0) {
			goto next;
		}
		f = *(unsigned int*) (p + 0x1b4);
		if ((0x10 & f) == 0) {
			goto next;
		}
		o = *(char**) (p + 0x17c);
		if (o != 0) {
			if (*(unsigned char*) o != 0x8f) {
				goto next;
			}
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			goto next;
		}
		o = *(char**) (p + 0x184);
		if (o == 0) {
			goto next;
		}
		if (*(int*) (o + 0x2c) != *(int*) (*(char**) (0x16c + p) + 1)) {
			goto next;
		}
		if (*(unsigned char*) (p + 0x81) < *(unsigned char*) (p + 0x82)) {
			*(int*) (s + 0x58) = *(int*) (p + 4);
			*(int*) (s + 0x5c) = 1;
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			cm_SendCopyEntityData(s);
			cnt--;
			*(int*) (p + 0x1c8) |= 4;
		}
		else if (*(unsigned char*) (p + 0x82) < *(unsigned char*) (p + 0x84)) {
			*(int*) (s + 0x58) = *(int*) (p + 4);
			*(int*) (s + 0x5c) = 2;
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			cm_SendCopyEntityData(s);
			cnt--;
			*(int*) (p + 0x1c8) |= 4;
		}
		else {
			*(int*) (s + 0x58) = *(int*) (p + 4);
			*(int*) (s + 0x5c) = 4;
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			cm_SendCopyEntityData(s);
			cnt--;
			*(int*) (p + 0x1c8) |= 4;
		}
	next:
		p += 0x21c;
	} while (cnt > 0);
}

/* ================================================================ */
/* [36] ai_ArmMeisterWorkers.c (0x00489010) */
/* ================================================================ */
/* 0x21c-stride entity-table sweep from 0x7f4ca0 to 0x85a0a0: matches the
   record whose owner pointer equals the driver's, resolves its type row
   through 0x100e764/0x100e724 and reports the 0x39 event. */

/* ADDRESS: GOLDTL 0x00489010 */
/* ADDRESS: GOLDDETL 0x00477ee0 */
/* ADDRESS: GOLDDE 0x00489a70 */
void ai_ArmMeisterWorkers(char* meister_entity, char* supply_slot)
{
	char buf[0x400];
	int worker_slot_index;
	ENTITY_SLOT* worker;
	OBJECT_INSTANCE* worker_item;
	char* request_row_cursor;
	char* equipment_id_cursor;
	char* selected_request;
	int request_index;
	int worker_item_type;
	int request_match_found;

	for (worker_slot_index = 0; worker_slot_index < 0x300; worker_slot_index++) {
		worker = (ENTITY_SLOT*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + worker_slot_index * 0x21c);
		if (worker->entity_index.u16 == 0xffff ||
			worker->home_building.p != ((ENTITY_SLOT*) meister_entity)->home_building.p || worker->role_id.c == 0 ||
			worker->character_instance.p == 0 ||
			*(int*) (worker->character_instance.p + 0x2c) != *(int*) (worker->home_building.p + 1)) {
			continue;
		}
		selected_request = 0;
		worker_item = (OBJECT_INSTANCE*) gm_ff_Objekt(worker->linked_list_head, 1, 4, 0xc);
		if (worker_item == 0) {
			return;
		}
		request_match_found = 0;
		for (request_row_cursor = (char*) ((char (*)[])((char*) ai_MeisterReqTables.ai_ResourceRequests + 0x40)),
			equipment_id_cursor = (char*) &(*(int*) ((char*) ai_WeaponEntries.ai_WeaponGoodsIds + 0x4));
			 !request_match_found;
			 equipment_id_cursor += 4, request_row_cursor += 0x40) {
			if (*(int*) (equipment_id_cursor - 4) == 0 || *(int*) equipment_id_cursor == 0) {
				break;
			}
			worker_item_type = worker_item->type.u16;
			*(int*) (equipment_id_cursor - 4) = worker_item_type;
			if (worker_item_type != 0) {
				for (request_index = 0; !request_match_found && request_index < ai_SupplyReqLen; request_index++) {
					if (*(int*) ((int) &ai_MeisterReqTables.ai_ResourceRequests + request_index * 0x40) ==
						*(int*) equipment_id_cursor) {
						selected_request = request_row_cursor;
						request_match_found = 1;
					}
				}
			}
		}
		if (!request_match_found) {
			for (request_row_cursor = (char*) ((char (*)[])((char*) ai_MeisterReqTables.ai_ResourceRequests + 0x40)),
				equipment_id_cursor = (char*) &(*(int*) ((char*) ai_GearData.ai_ArmorGoodsIds + 0x4));
				 !request_match_found;
				 equipment_id_cursor += 4, request_row_cursor += 0x40) {
				if (*(int*) (equipment_id_cursor - 4) == 0 || *(int*) equipment_id_cursor == 0) {
					break;
				}
				worker_item_type = worker_item->type.u16;
				*(int*) (equipment_id_cursor - 4) = worker_item_type;
				if (worker_item_type != 0) {
					for (request_index = 0; !request_match_found && request_index < ai_SupplyReqLen; request_index++) {
						if (*(int*) ((int) &ai_MeisterReqTables.ai_ResourceRequests + request_index * 0x40) ==
							*(int*) equipment_id_cursor) {
							selected_request = request_row_cursor;
							request_match_found = 1;
						}
					}
				}
			}
		}
		if (selected_request != 0 && *(int*) (selected_request + 0x28) != 0 &&
			cmb_GetWeaponDesc(*(int*) selected_request) != 0 &&
			gm_CheckBuildingCategoryForItem(meister_entity, *(int*) selected_request) != 0) {
			sprintf(
				buf,
				"Meister %s bewaffnet %s mit %s",
				meister_entity + 0x30,
				((char*) worker) + 0x30,
				(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(int*) selected_request] + 1
			);
			sprintf(
				buf,
				"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
				worker->entity_id.s32,
				*(int*) (supply_slot + 2),
				*(int*) selected_request,
				1,
				gm_ActiveTownIndex,
				0
			);
			cm_SendSellObjekt(
				worker->entity_id.s32,
				*(int*) (supply_slot + 2),
				*(int*) selected_request,
				1,
				gm_ActiveTownIndex,
				0
			);
			*(int*) (selected_request + 0x28) = *(int*) (selected_request + 0x28) - 1;
		}
	}
}

/* ================================================================ */
/* [37] ai_MeisterCollectTrans.c (0x00489250) */
/* ================================================================ */
typedef struct AI_BUILDING_CAPACITY_ROW {
	unsigned char kind;
	char fields[0x246];
	unsigned char capacity;
	char tail[5];
} AI_BUILDING_CAPACITY_ROW;

/* Master AI: counts the transports the master already runs, then reports a
   free transporter (job 0x135/0x136) to the server. */

/* ADDRESS: GOLDTL 0x00489250 */
/* ADDRESS: GOLDDETL 0x00478120 */
/* ADDRESS: GOLD 0x00489ca0 */
/* ADDRESS: GOLDDE 0x00489cb0 */
void ai_MeisterCollectTrans(ENTITY_SLOT* e)
{
	BUILDING_RECORD* found;
	int n136;
	char* slot;
	int count;
	int iter;
	OBJECT_INSTANCE* out2;
	unsigned char pkt[0xf8];
	char buf[0x400];
	BUILDING_PROTOTYPE* row;
	HE_ACTION_RECORD* u;
	int type;
	int id;
	int t;
	unsigned short object_type_id;
	int flags;
	unsigned short tailWord;
	int missing;

	if (((unsigned short) (*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) % 2) != 0) {
		flags = e->f_1b4.s32;
		if (flags & 0x80) {
			return;
		}
		e->f_1b4.s32 = flags | 0x80;
		sprintf(
			buf,
			"ai_MeisterCollectTrans(): Check um %li:%li Uhr",
			*(unsigned short*) &(*(int*) ((char*) &gm_ClockTimestampNow + 0x4)),
			(*(int*) ((char*) &gm_ClockTimestampNow + 0x6))
		);
		count = 0;
		n136 = 0;
		slot = (char*) gm_QueryBaseRegistry.lpObjekteINST;
		iter = 0x5008;
		do {
			object_type_id = *(unsigned short*) slot;
			if (object_type_id != 0 &&
				*(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(unsigned int) object_type_id])) == 0x1d &&
				*(int*) (slot + 0x1c) == *(int*) (e->home_building.p + 1)) {
				count++;
				if (object_type_id == 0x136) {
					n136++;
				}
				u = he_ff_Handlung(2, 0, 0xb, 3, *(int*) (e->home_building.p + 1));
				while (u != 0) {
					if (u->f_ac.s32 == *(int*) (slot + 2)) {
						goto next;
					}
					u = he_fn_Handlung();
				}
				u = he_ff_Handlung(2, 0, 0xf, 2, *(unsigned short*) (e->home_building.p + 0x27));
				while (u != 0) {
					if (u->f_ac.s32 == *(int*) (slot + 2)) {
						goto next;
					}
					u = he_fn_Handlung();
				}
				id = *(int*) (slot + 6);
				found = 0;
				while (found == 0 && id != -1) {
					if (!gm_FindById((void**) &found, (void**) &out2, 0, id)) {
						id = -1;
					}
					else if (out2 != 0) {
						id = out2->parent_entity_id.s32;
					}
				}
				if (found != 0) {
					if ((char*) found != e->home_building.p) {
						memset(pkt, 0, 0xf8);
						pkt[4] = 0xf;
						type = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
										*(unsigned short*) (e->home_building.p + 0x27) * 0x21c);
						pkt[0x36] = 2;
						((HE_MESSAGE_HEADER*) pkt)->game_time = *(int*) &gm_ClockTimestampNow;
						((HE_MESSAGE_HEADER*) pkt)->game_time_hour.s32 =
							(*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
						((HE_MESSAGE_HEADER*) pkt)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
						tailWord = *(volatile unsigned short*) ((char*) &gm_ClockTimestampNow + 0xc);
						((HE_MESSAGE_HEADER*) pkt)->owner_entity_id.s32 = type;
						((HE_MESSAGE_HEADER*) pkt)->game_time_tail.u16 = tailWord;
						memset(&missing, -1, sizeof(missing));
						id = *(int*) (slot + 2);
						((HE_MESSAGE_HEADER*) pkt)->target_entity_id.s32 = missing;
						*(int*) (pkt + 0x58) = id;
						*(int*) (pkt + 0x5c) = found->entity_id.s32;
						*(int*) (pkt + 0x60) = *(int*) (e->home_building.p + 1);
						*(int*) (pkt + 0xa0) = missing;
						cm_SendCopyEntityData(pkt);
						sprintf(
							buf,
							"ai_MeisterCollectTrans(): Verlorener Transporter wird von %s nach %s geschickt",
							(char*) found + 5,
							e->home_building.p + 5
						);
					}
				}
			}
		next:
			slot += 0x43;
			iter--;
		} while (iter != 0);
		type = *e->home_building.up;
		row = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[type];
		if (row->category == 9) {
			if (count - n136 == 0) {
				t = eval_ObjektPreis2Credits(0x134, 100);
				cm_RequestMoveCredits(
					-1,
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
							 *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
					gm_ActiveTownIndex,
					t
				);
				cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x134, 1, gm_ActiveTownIndex, 0);
				sprintf(buf, "ai_MeisterCollectTrans(): Transporter f\xfcr %s gekauft", e->home_building.p + 5);
				return;
			}
			if (n136 == 0) {
				if (e->f_1c8.s32 & 8) {
					return;
				}
				if (count >= row->level) {
					return;
				}
				if (gm_RandomMod(0x2ee) >= 2) {
					return;
				}
				t = eval_ObjektPreis2Credits(0x136, 100);
				if (e->ai_spending_budget <= t * 2) {
					return;
				}
				t = eval_ObjektPreis2Credits(0x136, 100);
				cm_RequestMoveCredits(
					-1,
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
							 *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
					gm_ActiveTownIndex,
					t
				);
				cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x136, 1, gm_ActiveTownIndex, 0);
				sprintf(
					buf,
					"ai_MeisterCollectTrans(): Um %li:%li Uhr zus\xe4tzlichen Transporter f\xfcr %s gekauft",
					*(unsigned short*) &(*(int*) ((char*) &gm_ClockTimestampNow + 0x4)),
					(*(int*) ((char*) &gm_ClockTimestampNow + 0x6)),
					e->home_building.p + 5
				);
				e->f_1c8.s32 |= 8;
				return;
			}
			else {
				if (e->f_1c8.s32 & 8) {
					return;
				}
				if (count >= row->level) {
					return;
				}
				if (gm_RandomMod(0x2ee) >= 2) {
					return;
				}
				id = (gm_RandomMod(8) < 4) ? 0x135 : 0x136;
				t = eval_ObjektPreis2Credits(id, 100);
				if (e->ai_spending_budget <= t * 2) {
					return;
				}
				t = eval_ObjektPreis2Credits(id, 100);
				cm_RequestMoveCredits(
					-1,
					*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
							 *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
					gm_ActiveTownIndex,
					t
				);
				cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, id, 1, gm_ActiveTownIndex, 0);
				sprintf(
					buf,
					"ai_MeisterCollectTrans(): Um %li:%li Uhr zus\xe4tzlichen Transporter f\xfcr %s gekauft",
					*(unsigned short*) &(*(int*) ((char*) &gm_ClockTimestampNow + 0x4)),
					(*(int*) ((char*) &gm_ClockTimestampNow + 0x6)),
					e->home_building.p + 5
				);
				e->f_1c8.s32 |= 8;
				return;
			}
		}
		if (count == 0) {
			if (*((char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) +
				  *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 6 ||
				*((char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) +
				  *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 7) {
				if (!(e->f_1b4.s32 & 4)) {
					return;
				}
			}
			t = eval_ObjektPreis2Credits(0x134, 100);
			cm_RequestMoveCredits(
				-1,
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
						 *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
				gm_ActiveTownIndex,
				t
			);
			cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x134, 1, gm_ActiveTownIndex, 0);
			sprintf(buf, "ai_MeisterCollectTrans(): Transporter f\xfcr %s gekauft", e->home_building.p + 5);
			return;
		}
		if (*((char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) +
			  *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 6 ||
			*((char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) +
			  *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 7) {
			if (!(e->f_1b4.s32 & 4)) {
				return;
			}
		}
		if (e->f_1c8.s32 & 8) {
			return;
		}
		if (count >= row->level) {
			return;
		}
		if (gm_RandomMod(0x2ee) >= 2) {
			return;
		}
		t = eval_ObjektPreis2Credits(0x135, 100);
		if (e->ai_spending_budget <= t * 2) {
			return;
		}
		t = eval_ObjektPreis2Credits(0x135, 100);
		cm_RequestMoveCredits(
			-1,
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
					 *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
			gm_ActiveTownIndex,
			t
		);
		cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x135, 1, gm_ActiveTownIndex, 0);
		sprintf(
			buf,
			"ai_MeisterCollectTrans(): Um %li:%li Uhr zus\xe4tzlichen Transporter f\xfcr %s gekauft",
			*(unsigned short*) &(*(int*) ((char*) &gm_ClockTimestampNow + 0x4)),
			(*(int*) ((char*) &gm_ClockTimestampNow + 0x6)),
			e->home_building.p + 5
		);
		e->f_1c8.s32 |= 8;
	}
	else {
		e->f_1b4.s32 &= ~0x80;
	}
}

/* ================================================================ */
/* [38] ai_RepairMeisterObjects.c (0x00489920) */
/* ================================================================ */
#pragma pack(push, 1)
typedef struct {
	int x00;
	unsigned short x04;
	int x06;
	int x0a;
} AI_REPAIR_SIM_CLOCK;
#pragma pack(pop)

/* ADDRESS: GOLD 0x0048a370 */
/* ADDRESS: GOLDTL 0x00489920 */
/* ADDRESS: GOLDDETL 0x004787f0 */
/* ADDRESS: GOLDDE 0x0048a380 */
void ai_RepairMeisterObjects(ENTITY_SLOT* e)
{
	BUILDING_RECORD* o;
	OBJECT_INSTANCE* q;

	if (ai_IsMeister((char*) e) == 0) {
		return;
	}
	if ((e->f_1b4.u8 & 1) == 0) {
		return;
	}
	o = (BUILDING_RECORD*) e->home_building.p;
	q = gm_ff_Objekt(o->object_list_head.s32, 3, 6, 4, 0x1d, 3, o->slot_index.u16);
	if (q == 0) {
		return;
	}
	do {
		if ((unsigned char) q->condition_percent.c < (gm_RandomMod(0x20) & 0xffff) + 0x28) {
			char s[0xf8];
			memset(s, 0, sizeof(s));
			o = (BUILDING_RECORD*) e->home_building.p;
			s[4] = 0x10;
			((HE_MESSAGE_HEADER*) s)->owner_entity_id.s32 =
				*(int*) (o->slot_index.u16 * 0x21c + ((int) &gm_ClockTimestampNow + 0xa4));
			((HE_MESSAGE_HEADER*) s)->target_entity_id.s32 = o->entity_id.s32;

			s[0x36] = 1;
			*(GM_CLOCK_TIMESTAMP*) (s + 0x28) = gm_ClockTimestampNow;
			gm_AddTime((AI_REPAIR_SIM_CLOCK*) (s + 0x28), 0, 0, 10);
			*(int*) (s + 0x58) = q->entity_id.s32;
			*(int*) (s + 0x64) = 5;
			*(int*) (s + 0x84) = 0;
			*(int*) (s + 0x5c) = 100 - q->condition_percent.u8;
			cm_SendCopyEntityData(s);
		}
		q = gm_fn_Objekt();
	} while (q != 0);
}

/* ================================================================ */
/* [39] ai_MeisterTrade.c (0x00489a70) */
/* ================================================================ */
/*
 * ai_MeisterTrade - master trade decisions for one building: prices and sells
 * town stock, fills the cart requests, unloads carts, routes stock into the
 * request message and sells leftovers.
 *
 * Native body 0x489a70-0x48b1f4 (1785 instructions, frame 0x74c, kept EBP
 * frame with 8-byte stack alignment). Block comments use native offsets.
 * Special request type 0x116 delegates to ai_MeisterTradeAllgemein.
 */

/* Request message, 0xf8 bytes. */
typedef struct {
	int f00;            /* +0x00 */
	unsigned char type; /* +0x04 */
	unsigned char f05;
	unsigned char flag; /* +0x06 */
	unsigned char f07;
	int state; /* +0x08 */
	int f0c;   /* +0x0c */
	int f10;
	int f14;
	int f18;
	char pad1c[0x28 - 0x1c];
	int p28; /* +0x28 */
	int p2c;
	int p30;
	unsigned short p34;  /* +0x34 */
	unsigned char flag2; /* +0x36 */
	char pad37[0x58 - 0x37];
	int f58;               /* +0x58 */
	int f5c;               /* +0x5c */
	int f60;               /* +0x60 */
	int slots[6];          /* +0x64 */
	unsigned short ids[6]; /* +0x7c */
	int f88[4];            /* +0x88 */
	char pad98[0xf8 - 0x98];
} Msg;
/* Producer record, 0x40 bytes. */
typedef struct {
	int object_id; /* +0x00 */
	int f04;
	int f08;
	int f0c;
	int f10;
	int f14;
	int sell_quantity; /* +0x18 */
	int f1c;
	int f20;
	int f24;
	int qty28; /* +0x28 */
	int f2c;
	int f30;
	int f34;
	int f38;
	int flags; /* +0x3c */
} Prod;

/* Town stock record, 0x58 bytes. */
typedef struct {
	int object_id; /* +0x00 */
	int f04;
	int f08;
	int f0c;
	int f10;
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	int f28;
	int f2c;
	int f30;
	int f34;
	int f38;
	int available_quantity; /* +0x3c */
	int f40;
	int sell_quantity; /* +0x44 */
	int f48;
	int f4c;
	int f50;
	int flags54; /* +0x54 */
} Town;

/* Stock/Stats record filled by gm_CollectBuildingStock and gm_CalcEntityInventoryStats, 0xb8 bytes. */
typedef struct {
	int cap;                /* +0x00 */
	int n;                  /* +0x04 */
	int caps[16];           /* +0x08 */
	unsigned short ids[16]; /* +0x48 */
	int vals[16];           /* +0x68 */
	int xa8;
	int xac;
	int xb0;
	char* xb4;
} Stock;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define PRODUCERS ((Prod*) ai_MeisterReqTables.ai_ResourceRequests)
#define TOWN_STOCK ((Town*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans)
#define ENTITIES ((ENTITY_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)
#define HOME ((BUILDING_RECORD*) besitzer->home_building.p)
#define OBJECT_NAME(id) (((OBJECT_PROTOTYPE*) lpObjektePROT)[id].name_bytes)

/* ADDRESS: GOLDTL 0x00489a70 */
/* ADDRESS: GOLDDETL 0x00478940 */
/* ADDRESS: GOLDDE 0x0048a4d0 */
int ai_MeisterTrade(ENTITY_SLOT* besitzer, OBJECT_INSTANCE* anfrage)
{
	OBJECT_INSTANCE* objekt_b;
	OBJECT_INSTANCE* objekt_a;
	HE_ACTION_RECORD* handlung;
	Prod* produzent;
	int i;
	int j;
	int k;
	int n;
	int anzahl;
	int anzahl_einheiten;
	int menge;
	int gesendet;
	int gefunden;
	unsigned char type;
	float preis_faktor;
	Msg m;
	Stock s1;
	Stock s2;
	Stock s3;
	char line[0x400];

	/* 0x0000: general trade for special request type 0x116 */
	if (anfrage->type.u16 == 0x116) {
		return ai_MeisterTradeAllgemein(besitzer, anfrage);
	}

	/* 0x002d-0x00b0: producer records holding more than a third of demand */
	for (i = 0; i < ai_SupplyReqLen; i++) {
		if (!(PRODUCERS[i].flags & 6) && (PRODUCERS[i].flags & 8)) {
			if (PRODUCERS[i].qty28 > gm_GetStorageSlotCapacity((char*) anfrage, PRODUCERS[i].object_id) / 3) {
				if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[HOME->type.u8].category == 0x16) {
					PRODUCERS[i].sell_quantity = PRODUCERS[i].qty28 / 2;
				}
				else {
					PRODUCERS[i].sell_quantity = PRODUCERS[i].qty28;
				}
			}
		}
	}

	/* 0x00b0-0x00c0: building busy flag; the pricing pass runs once */
	if (((*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) & 0xffff) % 2) {
		if (!(besitzer->f_1b4.s32 & 0x200)) {
			/* 0x00c0-0x0247: sell town stock on a good price */
			for (i = 0; i < ai_GoodsPlanCount; i++) {
				if ((TOWN_STOCK[i].flags54 & 6) ||
					((TOWN_STOCK[i].flags54 & 8) && TOWN_STOCK[i].available_quantity <= 3)) {
					continue;
				}
				if (ENTITIES[HOME->slot_index.u16].entity_state.u8 == 6) {
					preis_faktor = hp_GetProdSellPriceFactor((char*) HOME);
					if (preis_faktor <= gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex) /
											eval_ObjektPreis2Credits(TOWN_STOCK[i].object_id, 100)) {
						TOWN_STOCK[i].sell_quantity = TOWN_STOCK[i].available_quantity;
						if ((char*) besitzer == ai_GearData.ai_CurrentMeisterBuilding) {
							sprintf(
								line,
								"Verkauf von %li Einheiten %s, weil der Preis f\374r den Boss ok ist",
								TOWN_STOCK[i].sell_quantity,
								OBJECT_NAME(TOWN_STOCK[i].object_id)
							);
						}
					}
				}
				else {
					if ((preis_faktor = eval_ObjektPreis2Credits(TOWN_STOCK[i].object_id, 100) /
										gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex)) < 1.0f &&
						((float (*)(void)) gm_RandomFloat01)() * 1.25f + 0.25 >= preis_faktor) {
						TOWN_STOCK[i].sell_quantity = TOWN_STOCK[i].available_quantity;
						if ((char*) besitzer == ai_GearData.ai_CurrentMeisterBuilding) {
							sprintf(
								line,
								"Verkauf wegen guter Gewinnspanne von %li Einheiten %s",
								TOWN_STOCK[i].sell_quantity,
								OBJECT_NAME(TOWN_STOCK[i].object_id)
							);
						}
					}
				}
			}

			/* 0x0247-0x0391: emergency sales until the budget reaches 32000 */
			if (besitzer->ai_spending_budget < 0xc80 || gm_AccumulateTyped2(&ENTITIES[HOME->slot_index.u16]) < 0x1f40) {
				anzahl_einheiten =
					MIN(besitzer->ai_spending_budget, gm_AccumulateTyped2(&ENTITIES[HOME->slot_index.u16]));
				for (i = 0; anzahl_einheiten < 0x7d00 && i < ai_GoodsPlanCount; i++) {
					if (!(TOWN_STOCK[i].flags54 & 6)) {
						int preis;

						preis = (int) gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex);
						j = MAX(0x7d00 / preis, 1);
						TOWN_STOCK[i].sell_quantity = MIN(j, TOWN_STOCK[i].available_quantity);
						anzahl_einheiten += j * preis;
						if ((char*) besitzer == ai_GearData.ai_CurrentMeisterBuilding) {
							sprintf(
								line,
								"Notverkauf von %li Einheiten %s",
								TOWN_STOCK[i].sell_quantity,
								OBJECT_NAME(TOWN_STOCK[i].object_id)
							);
						}
					}
				}
			}

			/* 0x0391-0x0436: sell a quarter of an overfull store */
			for (i = 0; i < ai_GoodsPlanCount; i++) {
				if (!(TOWN_STOCK[i].flags54 & 6)) {
					if (TOWN_STOCK[i].available_quantity >
						gm_GetStorageSlotCapacity((char*) anfrage, TOWN_STOCK[i].object_id) * 3 / 4) {
						TOWN_STOCK[i].sell_quantity = MAX(TOWN_STOCK[i].available_quantity / 4, 5);
						TOWN_STOCK[i].sell_quantity =
							MIN(TOWN_STOCK[i].sell_quantity, TOWN_STOCK[i].available_quantity);
						if ((char*) besitzer == ai_GearData.ai_CurrentMeisterBuilding) {
							sprintf(
								line,
								"Notverkauf von %li Einheiten %s wegen \374berf\374lltem Lager",
								TOWN_STOCK[i].sell_quantity,
								OBJECT_NAME(TOWN_STOCK[i].object_id)
							);
						}
					}
				}
			}
		}
		besitzer->f_1b4.s32 |= 0x200;
	}
	else {
		besitzer->f_1b4.s32 &= ~0x200;
	}

	/* 0x0450: collect the own stock lanes */
	gm_CollectBuildingStock((char*) HOME, &s1, 1);
	gm_CollectBuildingStock((char*) HOME, &s3, 0);

	/* 0x0498-0x0503: mark the store slots of requested goods */
	for (i = 0; i < ai_SupplyReqLen; i++) {
		if (PRODUCERS[i].flags & 6) {
			objekt_b = gm_ff_Objekt(anfrage->children, 1, 0, PRODUCERS[i].object_id);
			if (objekt_b) {
				anzahl_einheiten = 4;
				if (objekt_b->f_1c.s32 != 4) {
					cm_BeginPacketFieldDelta((char*) objekt_b, objekt_b->entity_id.s32);
					cm_AppendPacketFieldDelta(
						4,
						1,
						(char*) &objekt_b->f_1c - cm_AttrDeltaBase,
						(char*) &anzahl_einheiten
					);
					cm_RequestChangeAttribute();
				}
			}
		}
	}

	/* 0x0503-0x05ac: clear the marks of produced goods */
	type = ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[HOME->type.u8].category;
	if (type == 0xd || type == 0xb || type == 0xc) {
		for (i = 0; i < ai_GoodsPlanCount; i++) {
			if (!(TOWN_STOCK[i].flags54 & 6)) {
				objekt_b = gm_ff_Objekt(anfrage->children, 1, 0, TOWN_STOCK[i].object_id);
				if (objekt_b) {
					if (objekt_b->f_1c.s32) {
						anzahl_einheiten = 0;
						cm_BeginPacketFieldDelta((char*) objekt_b, objekt_b->entity_id.s32);
						cm_AppendPacketFieldDelta(
							4,
							1,
							(char*) &objekt_b->f_1c - cm_AttrDeltaBase,
							(char*) &anzahl_einheiten
						);
						cm_RequestChangeAttribute();
					}
				}
			}
		}
	}

	/* 0x05ac: every cart of the building */
	objekt_b = gm_ff_Objekt(HOME->object_list_head.s32, 3, 6, 4, 0x1d, 3, HOME->slot_index.u16);
	while (objekt_b) {
		if (objekt_b->f_1c.s32 == HOME->entity_id.s32) {
			if (objekt_b->condition_percent.u8 < 0x21) {
				/* 0x0602-0x06b5: repair the cart */
				memset(&m, 0, sizeof(m));
				m.type = 0x10;
				m.state = ENTITIES[HOME->slot_index.u16].entity_id.s32;
				m.f0c = HOME->entity_id.s32;
				m.flag2 = 1;
				m.p28 = *(int*) &gm_ClockTimestampNow;
				m.p2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
				m.p30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
				m.p34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
				gm_AddTime(&m.p28, 0, 0, 0xa);
				m.f58 = objekt_b->entity_id.s32;
				m.slots[0] = 5;
				*(int*) ((char*) &m + 0x84) = 0;
				m.f5c = 0x64 - objekt_b->condition_percent.u8;
				cm_SendCopyEntityData(&m);
				objekt_b = (OBJECT_INSTANCE*) gm_fn_Objekt();
				continue;
			}

			/* 0x06b5-0x06e4: is the cart already in use? */
			handlung = he_ff_Handlung(2, 0, 0xb, 3, HOME->entity_id.s32);
			while (handlung && handlung->f_ac.s32 != objekt_b->entity_id.s32) {
				handlung = he_fn_Handlung();
			}
			if (!handlung) {
				/* 0x06e4-0x0780: prepare the cart stock and message */
				anzahl = 0;
				n = 0;
				memset(&m, 0, sizeof(m));
				if (ai_eval_CurrentTransporterCount() > ai_GetMaxActiveTradeActions()) {
					*(unsigned char*) ((char*) &m + 0x9d) = 1;
				}
				for (i = 0; i < 3; i++) {
					m.ids[i] = 0;
					m.slots[i] = -1;
					m.ids[3 + i] = 0;
					m.slots[3 + i] = -1;
				}
				gm_CalcEntityInventoryStats((char*) objekt_b, &s2);
				objekt_a = gm_ff_Objekt(objekt_b->children, 1, 0, 0x1dd);
				if (!objekt_a) {
					objekt_a = gm_ff_Objekt(objekt_b->children, 1, 0, 0x1dd);
				}

				/* 0x0780-0x0dcf: unload every cart position */
				gesendet = 0;
				for (i = 0; i < s2.cap; i++) {
					if (s2.ids[i]) {
						sprintf(
							line,
							"ai_MeisterTrade(): Von Auto in \"%s\" %li Einheiten %s entladen",
							&HOME->name_first_byte,
							s2.vals[i],
							OBJECT_NAME(s2.ids[i])
						);
						produzent = 0;
						for (j = 0; !produzent && j < 128; j++) {
							if (PRODUCERS[j].object_id == s2.ids[i]) {
								produzent = &PRODUCERS[j];
							}
						}
						if (produzent && (produzent->flags & 2)) {
							gefunden = 0;
							for (j = 0; !gefunden && j < s1.cap; j++) {
								if (s1.ids[j] == s2.ids[i]) {
									sprintf(
										line,
										"ai_MeisterTrade(): %s ist in \"%s\" schon vorhanden",
										OBJECT_NAME(s2.ids[i]),
										&HOME->name_first_byte
									);
									menge = MIN(s2.vals[i], s1.caps[j] - s1.vals[j]);
									if (menge) {
										sprintf(
											line,
											"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
											anfrage->entity_id.s32,
											objekt_a->entity_id.s32,
											s2.ids[i],
											menge,
											gm_ActiveTownIndex,
											0
										);
										cm_SendSellObjekt(
											anfrage->entity_id.s32,
											objekt_a->entity_id.s32,
											s2.ids[i],
											menge,
											gm_ActiveTownIndex,
											0
										);
									}
									s2.vals[i] -= menge;
									if (!s2.vals[i]) {
										s2.ids[i] = 0;
									}
									s1.vals[j] += menge;
									gefunden = 1;
								}
							}
							for (j = 0; !gefunden && j < s1.cap; j++) {
								if (!s1.ids[j]) {
									sprintf(
										line,
										"ai_MeisterTrade(): \"%s\" hat leeren Slot f\374r %s",
										&HOME->name_first_byte,
										OBJECT_NAME(s2.ids[i])
									);
									menge = gm_GetStorageSlotCapacity((char*) anfrage, s2.ids[i]);
									menge = MIN(s2.vals[i], menge);
									sprintf(
										line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										anfrage->entity_id.s32,
										objekt_a->entity_id.s32,
										s2.ids[i],
										menge,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										anfrage->entity_id.s32,
										objekt_a->entity_id.s32,
										s2.ids[i],
										menge,
										gm_ActiveTownIndex,
										0
									);
									s2.vals[i] -= menge;
									if (!s2.vals[i]) {
										s2.ids[i] = 0;
									}
									s1.ids[j] = s2.ids[i];
									s1.vals[j] += menge;
									gefunden = 1;
								}
							}
							/* 0x0a61-0x0cab: free a slot with a fake sale out of the store */
							for (j = 0; !gefunden && j < s1.cap; j++) {
								for (k = 0; !gefunden && k < 128; k++) {
									if (PRODUCERS[k].object_id == s1.ids[j]) {
										if (!(PRODUCERS[k].flags & 2) || PRODUCERS[k].f30 > produzent->f30) {
											int preis;

											sprintf(
												line,
												"ai_MeisterTrade(): Fake-Verkauf aus Lager in \"%s\" von %li Einheiten "
												"%s",
												&HOME->name_first_byte,
												s1.vals[j],
												OBJECT_NAME(s1.ids[j])
											);
											preis = (int) gm_GetSeasonPrice(s1.ids[j], gm_ActiveTownIndex);
											sprintf(
												line,
												"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
												-1,
												anfrage->entity_id.s32,
												s1.ids[j],
												s1.vals[j],
												gm_ActiveTownIndex,
												(double) preis
											);
											cm_SendSellObjekt(
												-1,
												anfrage->entity_id.s32,
												s1.ids[j],
												s1.vals[j],
												gm_ActiveTownIndex,
												(int) gm_GetSeasonPrice(s1.ids[j], gm_ActiveTownIndex)
											);
											besitzer->ai_spending_budget +=
												gm_GetSeasonPrice(s1.ids[j], gm_ActiveTownIndex);
											s1.ids[j] = 0;
											s1.vals[j] = 0;
											menge = gm_GetStorageSlotCapacity((char*) anfrage, s2.ids[i]);
											menge = MIN(s2.vals[i], menge);
											sprintf(
												line,
												"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
												anfrage->entity_id.s32,
												objekt_a->entity_id.s32,
												s2.ids[i],
												menge,
												gm_ActiveTownIndex,
												0
											);
											cm_SendSellObjekt(
												anfrage->entity_id.s32,
												objekt_a->entity_id.s32,
												s2.ids[i],
												menge,
												gm_ActiveTownIndex,
												0
											);
											s2.vals[i] -= menge;
											if (!s2.vals[i]) {
												s2.ids[i] = 0;
											}
											s1.ids[j] = s2.ids[i];
											s1.vals[j] += menge;
											gefunden = 1;
										}
									}
								}
							}
						}
						/* 0x0cab-0x0dcf: fake sale of what is left on the cart */
						if (s2.vals[i]) {
							int preis;

							sprintf(
								line,
								"ai_MeisterTrade(): Fake-Verkauf aus Auto in \"%s\" von %li Einheiten %s",
								&HOME->name_first_byte,
								s2.vals[i],
								OBJECT_NAME(s2.ids[i])
							);
							preis = (int) gm_GetSeasonPrice(s2.ids[i], gm_ActiveTownIndex);
							sprintf(
								line,
								"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
								-1,
								objekt_a->entity_id.s32,
								s2.ids[i],
								s2.vals[i],
								gm_ActiveTownIndex,
								(double) preis
							);
							cm_SendSellObjekt(
								-1,
								objekt_a->entity_id.s32,
								s2.ids[i],
								s2.vals[i],
								gm_ActiveTownIndex,
								(int) gm_GetSeasonPrice(s2.ids[i], gm_ActiveTownIndex)
							);
							besitzer->ai_spending_budget += gm_GetSeasonPrice(s2.ids[i], gm_ActiveTownIndex);
							s2.ids[i] = 0;
							s2.vals[i] = 0;
						}
					}
				}

				/* 0x0dcf-0x0ffe: load stored goods the building neither makes nor needs */
				for (i = 0; anzahl < 3 && i < s1.cap; i++) {
					if (s1.ids[i]) {
						gefunden = 0;
						for (j = 0; !gefunden && j < ai_GoodsPlanCount; j++) {
							if (s1.ids[i] == TOWN_STOCK[j].object_id) {
								gefunden = 1;
							}
						}
						for (j = 0; !gefunden && j < ai_SupplyReqLen; j++) {
							if (s1.ids[i] == PRODUCERS[j].object_id) {
								gefunden = 1;
							}
						}
						if (!gefunden) {
							int kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, s1.ids[i]);
							for (j = 0; s1.vals[i] && j < s2.cap; j++) {
								if (!s2.ids[j] || s2.ids[j] == s1.ids[i]) {
									anzahl_einheiten = MIN(kapazitaet, s1.vals[i]);
									sprintf(
										line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										s1.ids[i],
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										s1.ids[i],
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									m.ids[anzahl] = s1.ids[i];
									m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
									anzahl++;
									s1.vals[i] -= anzahl_einheiten;
									gesendet = 1;
									s2.ids[j] = s1.ids[i];
								}
							}
							if (!s1.vals[i]) {
								cm_RequestClearLagerslot(anfrage->entity_id.s32, s1.ids[i]);
								s1.ids[i] = 0;
							}
						}
					}
				}
				/* 0x0ffe-0x1229: the same for the second stock */
				for (i = 0; anzahl < 3 && i < s3.cap; i++) {
					if (s3.ids[i]) {
						gefunden = 0;
						for (j = 0; !gefunden && j < ai_GoodsPlanCount; j++) {
							if (s3.ids[i] == TOWN_STOCK[j].object_id) {
								gefunden = 1;
							}
						}
						for (j = 0; !gefunden && j < ai_SupplyReqLen; j++) {
							if (s3.ids[i] == PRODUCERS[j].object_id) {
								gefunden = 1;
							}
						}
						if (!gefunden) {
							int kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, s3.ids[i]);
							for (j = 0; s3.vals[i] && j < s2.cap; j++) {
								if (!s2.ids[j] || s2.ids[j] == s3.ids[i]) {
									anzahl_einheiten = MIN(kapazitaet, s3.vals[i]);
									sprintf(
										line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										s3.ids[i],
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										s3.ids[i],
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									m.ids[anzahl] = s3.ids[i];
									m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
									anzahl++;
									s3.vals[i] -= anzahl_einheiten;
									gesendet = 1;
									s2.ids[j] = s3.ids[i];
								}
							}
							if (!s3.vals[i]) {
								cm_RequestClearLagerslot(anfrage->entity_id.s32, s3.ids[i]);
								s3.ids[i] = 0;
							}
						}
					}
				}

				/* 0x1229-0x1377: load the produced goods chosen above */
				for (i = 0; anzahl < 3 && i < ai_GoodsPlanCount; i++) {
					if (TOWN_STOCK[i].sell_quantity) {
						int kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, TOWN_STOCK[i].object_id);
						for (j = 0; TOWN_STOCK[i].sell_quantity && j < s2.cap; j++) {
							if (!s2.ids[j] || s2.ids[j] == TOWN_STOCK[i].object_id) {
								anzahl_einheiten = MIN(kapazitaet, TOWN_STOCK[i].sell_quantity);
								sprintf(
									line,
									"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
									objekt_a->entity_id.s32,
									anfrage->entity_id.s32,
									TOWN_STOCK[i].object_id,
									anzahl_einheiten,
									gm_ActiveTownIndex,
									0
								);
								cm_SendSellObjekt(
									objekt_a->entity_id.s32,
									anfrage->entity_id.s32,
									TOWN_STOCK[i].object_id,
									anzahl_einheiten,
									gm_ActiveTownIndex,
									0
								);
								m.ids[anzahl] = TOWN_STOCK[i].object_id;
								m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
								anzahl++;
								TOWN_STOCK[i].sell_quantity -= anzahl_einheiten;
								gesendet = 1;
								s2.ids[j] = TOWN_STOCK[i].object_id;
							}
						}
					}
				}
				/* 0x1377-0x1590: load the requested goods chosen above */
				for (i = 0; anzahl < 3 && i < ai_SupplyReqLen; i++) {
					if (PRODUCERS[i].sell_quantity) {
						if (!gm_FindCityItemHolder(PRODUCERS[i].object_id)) {
							sprintf(
								line,
								"ai_MeisterTrade(): Fake-Verkauf in \"%s\" von %li Einheiten %s, weil kein Marktlager",
								&HOME->name_first_byte,
								PRODUCERS[i].sell_quantity,
								OBJECT_NAME(PRODUCERS[i].object_id)
							);
							sprintf(
								line,
								"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
								-1,
								anfrage->entity_id.s32,
								PRODUCERS[i].object_id,
								PRODUCERS[i].sell_quantity,
								gm_ActiveTownIndex,
								(int) gm_GetSeasonPrice(PRODUCERS[i].object_id, gm_ActiveTownIndex)
							);
							cm_SendSellObjekt(
								-1,
								anfrage->entity_id.s32,
								PRODUCERS[i].object_id,
								PRODUCERS[i].sell_quantity,
								gm_ActiveTownIndex,
								(int) gm_GetSeasonPrice(PRODUCERS[i].object_id, gm_ActiveTownIndex)
							);
							PRODUCERS[i].sell_quantity = 0;
						}
						else {
							int kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, PRODUCERS[i].object_id);
							for (j = 0; PRODUCERS[i].sell_quantity && j < s2.cap; j++) {
								if (!s2.ids[j] || s2.ids[j] == PRODUCERS[i].object_id) {
									anzahl_einheiten = MIN(kapazitaet, PRODUCERS[i].sell_quantity);
									sprintf(
										line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										PRODUCERS[i].object_id,
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										PRODUCERS[i].object_id,
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									m.ids[anzahl] = PRODUCERS[i].object_id;
									m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
									anzahl++;
									PRODUCERS[i].sell_quantity -= anzahl_einheiten;
									gesendet = 1;
									s2.ids[j] = PRODUCERS[i].object_id;
								}
							}
						}
					}
				}

				/* 0x1590-0x15fd: order the missing goods */
				for (i = 0; n < 3 && i < ai_SupplyReqLen; i++) {
					if (PRODUCERS[i].f14) {
						int kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, PRODUCERS[i].object_id);
						if (PRODUCERS[i].f08) {
							m.ids[3 + n] = PRODUCERS[i].object_id;
							m.slots[3 + n] = *(int*) (PRODUCERS[i].f08 + 1);
							m.f88[n] = MIN(kapazitaet, PRODUCERS[i].f14);
							n++;
							PRODUCERS[i].f14 = 0;
							gesendet = 1;
						}
					}
				}

				/* 0x15fd-0x1755: log and send the request */
				if (gesendet) {
					if ((char*) besitzer == ai_GearData.ai_CurrentMeisterBuilding) {
						for (i = 0; i < 3; i++) {
							if (m.ids[i]) {
								sprintf(line, "Verkauf von %s", OBJECT_NAME(m.ids[i]));
							}
						}
						for (i = 0; i < 3; i++) {
							if (m.ids[3 + i]) {
								sprintf(line, "Einkauf von %li Einheiten %s", m.f88[i], OBJECT_NAME(m.ids[3 + i]));
							}
						}
					}
					n = m.slots[0];
					if (n == -1) {
						n = m.slots[3];
					}
					m.type = 0xb;
					m.state = ENTITIES[HOME->slot_index.u16].entity_id.s32;
					m.f0c = HOME->entity_id.s32;
					m.p28 = *(int*) &gm_ClockTimestampNow;
					m.p2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
					m.p30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
					m.p34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
					m.flag2 = 1;
					m.f58 = objekt_b->entity_id.s32;
					m.f5c = n;
					m.f60 = besitzer->entity_id.s32;
					if (!ai_MeisterTradeAbortFlag) {
						cm_SendCopyEntityData(&m);
						ai_DispatchedTradeCount++;
					}
				}
			}
		}

		/* 0x1755-0x1788: put the nested query back on this cart */
		if (gm_ff_Objekt(HOME->object_list_head.s32, 3, 6, 4, 0x1d, 3, HOME->slot_index.u16) != objekt_b) {
			while ((OBJECT_INSTANCE*) gm_fn_Objekt() != objekt_b) {
				;
			}
		}
		objekt_b = (OBJECT_INSTANCE*) gm_fn_Objekt();
	}
	return 1;
}

/* ================================================================ */
/* [40] ai_MeisterTradeAllgemein.c (0x0048b220) */
/* ================================================================ */
#pragma function(memcpy)

/* ADDRESS: GOLDTL 0x0048b220 */
/* ADDRESS: GOLDDETL 0x0047a0f0 */
/* ADDRESS: GOLDDE 0x0048bc80 */
int ai_MeisterTradeAllgemein(ENTITY_SLOT* besitzer, OBJECT_INSTANCE* anfrage)
{
	OBJECT_INSTANCE* objekt_b;
	OBJECT_INSTANCE* objekt_a;
	HE_ACTION_RECORD* handlung;
	Prod* produzent;
	int i;
	int j;
	int k;
	int n;
	int anzahl;
	int menge;
	int gesendet;
	int gefunden;
	float preis_faktor;
	Msg m;
	Stock s1;
	Stock s2;
	char line[0x400];

	/* producer records holding more than a third of demand */
	for (i = 0; i < ai_SupplyReqLen; i++) {
		if (!(PRODUCERS[i].flags & 6) && (PRODUCERS[i].flags & 8)) {
			if (PRODUCERS[i].qty28 > gm_GetStorageSlotCapacity((char*) anfrage, PRODUCERS[i].object_id) / 3) {
				PRODUCERS[i].sell_quantity = PRODUCERS[i].qty28;
			}
		}
	}

	/* building busy flag; the pricing pass runs once */
	if (((*(int*) ((char*) &gm_ClockTimestampNow + 0x4)) & 0xffff) % 2) {
		if (!(besitzer->f_1b4.s32 & 0x200)) {
			/* sell town stock on a good price */
			for (i = 0; i < ai_GoodsPlanCount; i++) {
				if ((TOWN_STOCK[i].flags54 & 6) ||
					((TOWN_STOCK[i].flags54 & 8) &&
					 TOWN_STOCK[i].available_quantity <=
						 gm_GetStorageSlotCapacity((char*) anfrage, TOWN_STOCK[i].object_id) / 3)) {
					continue;
				}
				preis_faktor = eval_ObjektPreis2Credits(TOWN_STOCK[i].object_id, 100) /
							   gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex);
				if (preis_faktor < 1.0f && ((float (*)(void)) gm_RandomFloat01)() * 1.25f >= preis_faktor) {
					TOWN_STOCK[i].sell_quantity = TOWN_STOCK[i].available_quantity;
					if ((char*) besitzer == ai_GearData.ai_CurrentMeisterBuilding) {
						sprintf(
							line,
							"Verkauf wegen guter Gewinnspanne von %li Einheiten %s",
							TOWN_STOCK[i].sell_quantity,
							OBJECT_NAME(TOWN_STOCK[i].object_id)
						);
					}
				}
			}

			/* emergency sales until the budget reaches 32000 */
			if (besitzer->ai_spending_budget < 0xc80 || gm_AccumulateTyped2(&ENTITIES[HOME->slot_index.u16]) < 0x1f40) {
				int budget;

				budget = MIN(besitzer->ai_spending_budget, gm_AccumulateTyped2(&ENTITIES[HOME->slot_index.u16]));
				for (i = 0; budget < 0x7d00 && i < ai_GoodsPlanCount; i++) {
					if (!(TOWN_STOCK[i].flags54 & 6)) {
						int preis;

						preis = (int) gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex);
						j = MAX(0x7d00 / preis, 1);
						TOWN_STOCK[i].sell_quantity = MIN(j, TOWN_STOCK[i].available_quantity);
						budget += j * preis;
						if ((char*) besitzer == ai_GearData.ai_CurrentMeisterBuilding) {
							sprintf(
								line,
								"Notverkauf von %li Einheiten %s",
								TOWN_STOCK[i].sell_quantity,
								OBJECT_NAME(TOWN_STOCK[i].object_id)
							);
						}
					}
				}
			}

			/* sell a quarter of an overfull store */
			for (i = 0; i < ai_GoodsPlanCount; i++) {
				if (!(TOWN_STOCK[i].flags54 & 6)) {
					if (TOWN_STOCK[i].available_quantity >
						gm_GetStorageSlotCapacity((char*) anfrage, TOWN_STOCK[i].object_id) * 3 / 4) {
						TOWN_STOCK[i].sell_quantity = MAX(TOWN_STOCK[i].available_quantity / 4, 5);
						TOWN_STOCK[i].sell_quantity =
							MIN(TOWN_STOCK[i].sell_quantity, TOWN_STOCK[i].available_quantity);
						if ((char*) besitzer == ai_GearData.ai_CurrentMeisterBuilding) {
							sprintf(
								line,
								"Notverkauf von %li Einheiten %s wegen \374berf\374lltem Lager",
								TOWN_STOCK[i].sell_quantity,
								OBJECT_NAME(TOWN_STOCK[i].object_id)
							);
						}
					}
				}
			}
		}
		besitzer->f_1b4.s32 |= 0x200;
	}
	else {
		besitzer->f_1b4.s32 &= ~0x200;
	}

	/* collect the stored goods */
	gm_CollectBuildingStock((char*) HOME, &s1, 0);

	/* every cart of the building */
	objekt_b = gm_ff_Objekt(HOME->object_list_head.s32, 3, 6, 4, 0x1d, 3, HOME->slot_index.u16);
	while (objekt_b) {
		if (objekt_b->f_1c.s32 == HOME->entity_id.s32) {
			if (objekt_b->condition_percent.u8 < 0x21) {
				/* repair the cart */
				memset(&m, 0, sizeof(m));
				m.type = 0x10;
				m.state = ENTITIES[HOME->slot_index.u16].entity_id.s32;
				m.f0c = HOME->entity_id.s32;
				m.flag2 = 1;
				m.p28 = *(int*) &gm_ClockTimestampNow;
				m.p2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
				m.p30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
				m.p34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
				gm_AddTime(&m.p28, 0, 0, 0xa);
				m.f58 = objekt_b->entity_id.s32;
				m.slots[0] = 5;
				*(int*) ((char*) &m + 0x84) = 0;
				m.f5c = 0x64 - objekt_b->condition_percent.u8;
				cm_SendCopyEntityData(&m);
				objekt_b = (OBJECT_INSTANCE*) gm_fn_Objekt();
				continue;
			}

			/* is the cart already in use? */
			handlung = he_ff_Handlung(2, 0, 0xb, 3, HOME->entity_id.s32);
			while (handlung && handlung->f_ac.s32 != objekt_b->entity_id.s32) {
				handlung = he_fn_Handlung();
			}
			if (!handlung) {
				/* prepare the cart stock and message */
				anzahl = 0;
				n = 0;
				memset(&m, 0, sizeof(m));
				if (ai_eval_CurrentTransporterCount() > ai_GetMaxActiveTradeActions()) {
					*(unsigned char*) ((char*) &m + 0x9d) = 1;
				}
				for (i = 0; i < 3; i++) {
					m.ids[i] = 0;
					m.slots[i] = -1;
					m.ids[3 + i] = 0;
					m.slots[3 + i] = -1;
				}
				gm_CalcEntityInventoryStats((char*) objekt_b, &s2);
				objekt_a = gm_ff_Objekt(objekt_b->children, 1, 0, 0x1dd);

				/* unload every cart position */
				gesendet = 0;
				for (i = 0; i < s2.cap; i++) {
					if (s2.ids[i]) {
						sprintf(
							line,
							"ai_MeisterTradeAllgemein(): Von Auto in \"%s\" %li Einheiten %s entladen",
							&HOME->name_first_byte,
							s2.vals[i],
							OBJECT_NAME(s2.ids[i])
						);
						produzent = 0;
						for (j = 0; !produzent && j < 128; j++) {
							if (PRODUCERS[j].object_id == s2.ids[i]) {
								produzent = &PRODUCERS[j];
							}
						}
						if (produzent && (produzent->flags & 2)) {
							gefunden = 0;
							for (j = 0; !gefunden && j < s1.cap; j++) {
								if (s1.ids[j] == s2.ids[i]) {
									sprintf(
										line,
										"ai_MeisterTradeAllgemein(): %s ist in \"%s\" schon vorhanden",
										OBJECT_NAME(s2.ids[i]),
										&HOME->name_first_byte
									);
									menge = MIN(s2.vals[i], s1.caps[j] - s1.vals[j]);
									if (menge) {
										sprintf(
											line,
											"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
											anfrage->entity_id.s32,
											objekt_a->entity_id.s32,
											s2.ids[i],
											menge,
											gm_ActiveTownIndex,
											0
										);
										cm_SendSellObjekt(
											anfrage->entity_id.s32,
											objekt_a->entity_id.s32,
											s2.ids[i],
											menge,
											gm_ActiveTownIndex,
											0
										);
									}
									s2.vals[i] -= menge;
									if (!s2.vals[i]) {
										s2.ids[i] = 0;
									}
									s1.vals[j] += menge;
									gefunden = 1;
								}
							}
							for (j = 0; !gefunden && j < s1.cap; j++) {
								if (!s1.ids[j]) {
									sprintf(
										line,
										"ai_MeisterTradeAllgemein(): \"%s\" hat leeren Slot f\374r %s",
										&HOME->name_first_byte,
										OBJECT_NAME(s2.ids[i])
									);
									menge = gm_GetStorageSlotCapacity((char*) anfrage, s2.ids[i]);
									menge = MIN(s2.vals[i], menge);
									sprintf(
										line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										anfrage->entity_id.s32,
										objekt_a->entity_id.s32,
										s2.ids[i],
										menge,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										anfrage->entity_id.s32,
										objekt_a->entity_id.s32,
										s2.ids[i],
										menge,
										gm_ActiveTownIndex,
										0
									);
									s2.vals[i] -= menge;
									if (!s2.vals[i]) {
										s2.ids[i] = 0;
									}
									s1.ids[j] = s2.ids[i];
									s1.vals[j] += menge;
									gefunden = 1;
								}
							}
							/* free a slot with a fake sale out of the store */
							for (j = 0; !gefunden && j < s1.cap; j++) {
								for (k = 0; !gefunden && k < 128; k++) {
									if (PRODUCERS[k].object_id == s1.ids[j]) {
										if (!(PRODUCERS[k].flags & 2) || PRODUCERS[k].f30 > produzent->f30) {
											int preis;

											sprintf(
												line,
												"ai_MeisterTradeAllgemein(): Fake-Verkauf aus Lager in \"%s\" von %li "
												"Einheiten %s",
												&HOME->name_first_byte,
												s1.vals[j],
												OBJECT_NAME(s1.ids[j])
											);
											preis = (int) gm_GetSeasonPrice(s1.ids[j], gm_ActiveTownIndex);
											sprintf(
												line,
												"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
												-1,
												anfrage->entity_id.s32,
												s1.ids[j],
												s1.vals[j],
												gm_ActiveTownIndex,
												(double) preis
											);
											cm_SendSellObjekt(
												-1,
												anfrage->entity_id.s32,
												s1.ids[j],
												s1.vals[j],
												gm_ActiveTownIndex,
												(int) gm_GetSeasonPrice(s1.ids[j], gm_ActiveTownIndex)
											);
											besitzer->ai_spending_budget +=
												gm_GetSeasonPrice(s1.ids[j], gm_ActiveTownIndex);
											s1.ids[j] = 0;
											s1.vals[j] = 0;
											menge = gm_GetStorageSlotCapacity((char*) anfrage, s2.ids[i]);
											menge = MIN(s2.vals[i], menge);
											sprintf(
												line,
												"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
												anfrage->entity_id.s32,
												objekt_a->entity_id.s32,
												s2.ids[i],
												menge,
												gm_ActiveTownIndex,
												0
											);
											cm_SendSellObjekt(
												anfrage->entity_id.s32,
												objekt_a->entity_id.s32,
												s2.ids[i],
												menge,
												gm_ActiveTownIndex,
												0
											);
											s2.vals[i] -= menge;
											if (!s2.vals[i]) {
												s2.ids[i] = 0;
											}
											s1.ids[j] = s2.ids[i];
											s1.vals[j] += menge;
											gefunden = 1;
										}
									}
								}
							}
						}
						/* fake sale of what is left on the cart */
						if (s2.vals[i]) {
							int preis;

							sprintf(
								line,
								"ai_MeisterTradeAllgemein(): Fake-Verkauf aus Auto in \"%s\" von %li Einheiten %s",
								&HOME->name_first_byte,
								s2.vals[i],
								OBJECT_NAME(s2.ids[i])
							);
							preis = (int) gm_GetSeasonPrice(s2.ids[i], gm_ActiveTownIndex);
							sprintf(
								line,
								"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
								-1,
								objekt_a->entity_id.s32,
								s2.ids[i],
								s2.vals[i],
								gm_ActiveTownIndex,
								(double) preis
							);
							cm_SendSellObjekt(
								-1,
								objekt_a->entity_id.s32,
								s2.ids[i],
								s2.vals[i],
								gm_ActiveTownIndex,
								(int) gm_GetSeasonPrice(s2.ids[i], gm_ActiveTownIndex)
							);
							besitzer->ai_spending_budget += gm_GetSeasonPrice(s2.ids[i], gm_ActiveTownIndex);
							s2.ids[i] = 0;
							s2.vals[i] = 0;
						}
					}
				}

				/* load stored goods the building neither makes nor needs */
				for (i = 0; anzahl < 3 && i < s1.cap; i++) {
					if (s1.ids[i]) {
						gefunden = 0;
						for (j = 0; !gefunden && j < ai_GoodsPlanCount; j++) {
							if (s1.ids[i] == TOWN_STOCK[j].object_id) {
								gefunden = 1;
							}
						}
						for (j = 0; !gefunden && j < ai_SupplyReqLen; j++) {
							if (s1.ids[i] == PRODUCERS[j].object_id) {
								gefunden = 1;
							}
						}
						if (!gefunden) {
							int kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, s1.ids[i]);
							for (j = 0; s1.vals[i] && j < s2.cap; j++) {
								if (!s2.ids[j] || s2.ids[j] == s1.ids[i]) {
									menge = MIN(kapazitaet, s1.vals[i]);
									sprintf(
										line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										s1.ids[i],
										menge,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										s1.ids[i],
										menge,
										gm_ActiveTownIndex,
										0
									);
									m.ids[anzahl] = s1.ids[i];
									m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
									anzahl++;
									s1.vals[i] -= menge;
									gesendet = 1;
									s2.ids[j] = s1.ids[i];
								}
							}
							if (!s1.vals[i]) {
								cm_RequestClearLagerslot(anfrage->entity_id.s32, s1.ids[i]);
								s1.ids[i] = 0;
							}
						}
					}
				}
				/* load the produced goods chosen above */
				for (i = 0; anzahl < 3 && i < ai_GoodsPlanCount; i++) {
					if (TOWN_STOCK[i].sell_quantity) {
						int kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, TOWN_STOCK[i].object_id);
						for (j = 0; TOWN_STOCK[i].sell_quantity && j < s2.cap; j++) {
							if (!s2.ids[j] || s2.ids[j] == TOWN_STOCK[i].object_id) {
								menge = MIN(kapazitaet, TOWN_STOCK[i].sell_quantity);
								sprintf(
									line,
									"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
									objekt_a->entity_id.s32,
									anfrage->entity_id.s32,
									TOWN_STOCK[i].object_id,
									menge,
									gm_ActiveTownIndex,
									0
								);
								cm_SendSellObjekt(
									objekt_a->entity_id.s32,
									anfrage->entity_id.s32,
									TOWN_STOCK[i].object_id,
									menge,
									gm_ActiveTownIndex,
									0
								);
								m.ids[anzahl] = TOWN_STOCK[i].object_id;
								m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
								anzahl++;
								TOWN_STOCK[i].sell_quantity -= menge;
								gesendet = 1;
								s2.ids[j] = TOWN_STOCK[i].object_id;
							}
						}
					}
				}
				/* load the requested goods chosen above */
				for (i = 0; anzahl < 3 && i < ai_SupplyReqLen; i++) {
					if (PRODUCERS[i].sell_quantity) {
						if (!gm_FindCityItemHolder(PRODUCERS[i].object_id)) {
							sprintf(
								line,
								"ai_MeisterTrade(): Fake-Verkauf in \"%s\" von %li Einheiten %s, weil kein Marktlager",
								&HOME->name_first_byte,
								PRODUCERS[i].sell_quantity,
								OBJECT_NAME(PRODUCERS[i].object_id)
							);
							sprintf(
								line,
								"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
								-1,
								anfrage->entity_id.s32,
								PRODUCERS[i].object_id,
								PRODUCERS[i].sell_quantity,
								gm_ActiveTownIndex,
								(int) gm_GetSeasonPrice(PRODUCERS[i].object_id, gm_ActiveTownIndex)
							);
							cm_SendSellObjekt(
								-1,
								anfrage->entity_id.s32,
								PRODUCERS[i].object_id,
								PRODUCERS[i].sell_quantity,
								gm_ActiveTownIndex,
								(int) gm_GetSeasonPrice(PRODUCERS[i].object_id, gm_ActiveTownIndex)
							);
							PRODUCERS[i].sell_quantity = 0;
						}
						else {
							int kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, PRODUCERS[i].object_id);
							for (j = 0; PRODUCERS[i].sell_quantity && j < s2.cap; j++) {
								if (!s2.ids[j] || s2.ids[j] == PRODUCERS[i].object_id) {
									menge = MIN(kapazitaet, PRODUCERS[i].sell_quantity);
									sprintf(
										line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										PRODUCERS[i].object_id,
										menge,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										PRODUCERS[i].object_id,
										menge,
										gm_ActiveTownIndex,
										0
									);
									m.ids[anzahl] = PRODUCERS[i].object_id;
									m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
									anzahl++;
									PRODUCERS[i].sell_quantity -= menge;
									gesendet = 1;
									s2.ids[j] = PRODUCERS[i].object_id;
								}
							}
						}
					}
				}

				/* order the missing goods */
				for (i = 0; n < 3 && i < ai_SupplyReqLen; i++) {
					if (PRODUCERS[i].f14) {
						menge = gm_GetStorageSlotCapacity((char*) objekt_a, PRODUCERS[i].object_id);
						if (PRODUCERS[i].f08) {
							m.ids[3 + n] = PRODUCERS[i].object_id;
							m.slots[3 + n] = *(int*) (PRODUCERS[i].f08 + 1);
							m.f88[n] = MIN(menge, PRODUCERS[i].f14);
							n++;
							PRODUCERS[i].f14 = 0;
							gesendet = 1;
						}
					}
				}

				/* log and send the request */
				if (gesendet) {
					if ((char*) besitzer == ai_GearData.ai_CurrentMeisterBuilding) {
						for (i = 0; i < 3; i++) {
							if (m.ids[i]) {
								sprintf(line, "Verkauf von %s", OBJECT_NAME(m.ids[i]));
							}
						}
						for (i = 0; i < 3; i++) {
							if (m.ids[3 + i]) {
								sprintf(line, "Einkauf von %li Einheiten %s", m.f88[i], OBJECT_NAME(m.ids[3 + i]));
							}
						}
					}
					n = m.slots[0];
					if (n == -1) {
						n = m.slots[3];
					}
					m.type = 0xb;
					m.state = ENTITIES[HOME->slot_index.u16].entity_id.s32;
					m.f0c = HOME->entity_id.s32;
					m.p28 = *(int*) &gm_ClockTimestampNow;
					m.p2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
					m.p30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
					m.p34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
					m.flag2 = 1;
					m.f58 = objekt_b->entity_id.s32;
					m.f5c = n;
					m.f60 = besitzer->entity_id.s32;
					if (!ai_MeisterTradeAbortFlag) {
						cm_SendCopyEntityData(&m);
						ai_DispatchedTradeCount++;
					}
				}
			}
		}

		/* put the nested query back on this cart */
		if (gm_ff_Objekt(HOME->object_list_head.s32, 3, 6, 4, 0x1d, 3, HOME->slot_index.u16) != objekt_b) {
			while ((OBJECT_INSTANCE*) gm_fn_Objekt() != objekt_b) {
				;
			}
		}
		objekt_b = (OBJECT_INSTANCE*) gm_fn_Objekt();
	}
	return 1;
}

#undef MIN
#undef MAX
#undef PRODUCERS
#undef TOWN_STOCK
#undef ENTITIES
#undef HOME
#undef OBJECT_NAME

/* ================================================================ */
/* [41] ai_MeisterTradeFernEinkauf.c (0x0048c5b0) */
/* ================================================================ */
typedef struct {
	int goods_count;
	int n;
	int x8[16];
	unsigned short goods_ids[16];
	int goods_quantities[16];
	int xa8;
	int xac;
	int xb0;
	char* xb4;
} AI_FERN_TRADE_STOCK; /* 0xb8 */
typedef struct {
	int f00;                    /* +0x00 */
	unsigned char message_type; /* +0x04 */
	unsigned char f05;
	unsigned char flag; /* +0x06 */
	unsigned char f07;
	int town_entity_id; /* +0x08 */
	int f0c;            /* +0x0c */
	int f10;
	int f14;
	int f18;
	char pad1c[0x28 - 0x1c];
	int game_time;
	int game_time_hour;
	int game_time_slice_dword;
	unsigned short game_time_tail_word;
	unsigned char flag2; /* +0x36 */
	char pad37[0x58 - 0x37];
	int trade_cart_entity_id;
	int f5c;
	int meister_entity_id;       /* +0x60 */
	int goods_slot_ids[6];       /* +0x64 */
	unsigned short goods_ids[6]; /* +0x7c */
	int goods_quantities[4];     /* +0x88 */
	char pad98[0x9d - 0x98];
	unsigned char skip; /* +0x9d */
	char pad9e[0xf8 - 0x9e];
} AI_FERN_TRADE_MESSAGE; /* 0xf8 */

#define FERN_RESOURCE_BASE ((int) ai_MeisterReqTables.ai_ResourceRequests)
#define FERN_ENTITY_IDS ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))
#define FERN_TRACE_TAG ((int) "Fernh\xe4ndler")

/* ADDRESS: GOLDTL 0x0048c5b0 */
/* ADDRESS: GOLD 0x0048d000 */
/* ADDRESS: GOLDDETL 0x0047b480 */
/* ADDRESS: GOLDDE 0x0048d010 */
int ai_MeisterTradeFernEinkauf(void* meisterArg, void* warehouseArg)
{
	ENTITY_SLOT* meister = (ENTITY_SLOT*) meisterArg;
	OBJECT_INSTANCE* warehouse = (OBJECT_INSTANCE*) warehouseArg;
	int i;
	int purchase_count;
	int sale_count;
	OBJECT_INSTANCE* cart_contents;
	int tmp;
	int trade_cart_index;
	int j;
	char* trade_cart;
	int currency;
	int currency_stock_totals[4];
	AI_FERN_TRADE_MESSAGE trade_message;
	AI_FERN_TRADE_STOCK cart_stock;
	AI_FERN_TRADE_STOCK home_stock;
	char log_message[0x400];
	char* goods_cursor;
	unsigned short goods_id;

	purchase_count = sale_count = 0;
	if (ai_MeisterReqTables.ai_ResourceRequests[0].margin <= 0.0f ||
		ai_MeisterReqTables.ai_ResourceRequests[0].planned_quantity == 0) {
		return 0;
	}
	gm_CollectBuildingStock(meister->home_building.p, &home_stock, 0);
	for (trade_cart_index = 0; trade_cart_index < ai_GearData.ai_TradeCartCount; trade_cart_index++) {
		if (purchase_count > 3) {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			/* clang-format off */
			__asm {
				int 3 ; breakpoint trap
			}
			/* clang-format on */
#endif
		}
		trade_cart = ai_TradeCartList[trade_cart_index];
		if (*(unsigned char*) (trade_cart + 0x12) < 0x21) {
			memset(&trade_message, 0, sizeof(trade_message));
			trade_message.message_type = 0x10;
			trade_message.town_entity_id =
				*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c);
			trade_message.f0c = *(int*) (meister->home_building.s32 + 1);
			trade_message.game_time = *(int*) &gm_ClockTimestampNow;
			trade_message.game_time_hour = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
			trade_message.flag2 = 1;
			trade_message.game_time_slice_dword = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
			trade_message.game_time_tail_word = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
			gm_AddTime(&trade_message.game_time, 0, 0, 10);
			trade_message.trade_cart_entity_id = *(int*) (trade_cart + 2);
			trade_message.goods_slot_ids[0] = 5;
			*(int*) (&trade_message.goods_ids[4]) = 0;
			trade_message.f5c = 100 - (int) *(unsigned char*) (trade_cart + 0x12);
			cm_SendCopyEntityData(&trade_message);
			continue;
		}
		memset(&trade_message, 0, sizeof(trade_message));
		if (ai_eval_CurrentTransporterCount() > ai_GetMaxActiveTradeActions()) {
			trade_message.skip = 1;
		}
		for (i = 0; i < 3; i++) {
			trade_message.goods_ids[i] = 0;
			trade_message.goods_slot_ids[i] = -1;
			trade_message.goods_ids[i + 3] = 0;
			trade_message.goods_slot_ids[i + 3] = -1;
		}
		gm_CalcEntityInventoryStats(trade_cart, &cart_stock);
		cart_contents = gm_ff_Objekt(*(int*) (trade_cart + 0x14), 1, 0, 0x1dd);
		for (i = 0; i < cart_stock.goods_count; i++) {
			goods_cursor = (char*) &cart_stock.goods_ids[i];
			if (*(unsigned short*) goods_cursor != 0) {
				sprintf(
					log_message,
					"ai_MeisterTradeFernEinkauf(): Von Auto in \"%s\" %li Einheiten %s entladen",
					meister->home_building.s32 + 5,
					cart_stock.goods_quantities[i],
					*(unsigned short*) goods_cursor * 0x41 + 1 + lpObjektePROT
				);
				tmp = 0;
				for (currency = FERN_RESOURCE_BASE; tmp == 0; currency += 0x40) {
					if (currency >= ((int) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans)) {
						break;
					}
					if (*(int*) currency == (int) *(unsigned short*) goods_cursor) {
						tmp = currency;
					}
				}
				if (cart_stock.goods_quantities[i] != 0) {
					sprintf(
						log_message,
						"ai_MeisterTradeFernEinkauf(): Fake-Verkauf aus Auto in \"%s\" von %li Einheiten %s",
						meister->home_building.s32 + 5,
						cart_stock.goods_quantities[i],
						*(unsigned short*) goods_cursor * 0x41 + 1 + lpObjektePROT
					);
					sprintf(
						log_message,
						"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
						-1,
						cart_contents->entity_id.s32,
						*(unsigned short*) goods_cursor,
						cart_stock.goods_quantities[i],
						gm_ActiveTownIndex,
						(double) (int) gm_GetSeasonPrice(*(unsigned short*) goods_cursor, gm_ActiveTownIndex)
					);
					cm_SendSellObjekt(
						-1,
						cart_contents->entity_id.s32,
						*(unsigned short*) goods_cursor,
						cart_stock.goods_quantities[i],
						gm_ActiveTownIndex,
						gm_GetSeasonPrice(*(unsigned short*) goods_cursor, gm_ActiveTownIndex)
					);
					meister->ai_spending_budget =
						(gm_GetSeasonPrice(*(unsigned short*) goods_cursor, gm_ActiveTownIndex) +
						 meister->ai_spending_budget);
					*(unsigned short*) goods_cursor = 0;
					cart_stock.goods_quantities[i] = 0;
				}
			}
		}
		memset(currency_stock_totals, 0, sizeof(currency_stock_totals));
		purchase_count = 0;
		i = 0;
		if (ai_MeisterReqTables.ai_ResourceRequests[0].goods_id != 0) {
			tmp = gm_GetStorageSlotCapacity((char*) cart_contents, ai_MeisterReqTables.ai_ResourceRequests[0].goods_id);
			trade_message.goods_ids[3] = *(unsigned short*) FERN_RESOURCE_BASE;
			trade_message.goods_slot_ids[3] = *(int*) (*(int*) (FERN_RESOURCE_BASE + 8) + 1);
			if (tmp >= ai_MeisterReqTables.ai_ResourceRequests[0].planned_quantity) {
				tmp = ai_MeisterReqTables.ai_ResourceRequests[0].planned_quantity;
			}
			trade_message.goods_quantities[0] = tmp;
			purchase_count = 1;
			i = 1;
		}
		goods_cursor = (char*) (FERN_RESOURCE_BASE + i * 0x40 + 0x34);
		while (1) {
			if (i >= ai_SupplyReqLen) {
				break;
			}
			if (!(*(float*) (goods_cursor - 0x14) <= 0.0f)) {
				break;
			}
			if (trade_message.goods_slot_ids[3] == *(int*) (*(int*) (goods_cursor - 0x2c) + 1) &&
				*(int*) goods_cursor != 0) {
				tmp = gm_GetStorageSlotCapacity((char*) cart_contents, *(int*) (goods_cursor - 0x34));
				currency = *(int*) (goods_cursor - 0x2c);
				if (currency != 0) {
					trade_message.goods_ids[purchase_count + 3] = *(unsigned short*) (goods_cursor - 0x34);
					trade_message.goods_slot_ids[purchase_count + 3] = *(int*) (currency + 1);
					trade_message.goods_quantities[purchase_count] =
						tmp < *(int*) goods_cursor ? tmp : *(int*) goods_cursor;
					if (*(char*) currency == 'G') {
						currency_stock_totals[*(int*) (currency + 0x65)] +=
							(float) trade_message.goods_quantities[purchase_count] * *(float*) (goods_cursor - 0x18);
					}
					purchase_count++;
				}
			}
			i++;
			goods_cursor += 0x40;
			if (purchase_count >= 3) {
				break;
			}
		}
		{
			for (currency = 1; currency < 4; currency++) {
				tmp = gm_QueryEntitySum(
					*(int*) (((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 0x174)) +
							 *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
					currency
				);
				if (tmp < currency_stock_totals[currency]) {
					i = currency_stock_totals[currency] * 9 / 8;
					cm_SendLogAction(FERN_TRACE_TAG);
					cm_RequestMoveCredits(
						*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
						-1,
						currency,
						i
					);
					cm_RequestMoveCredits(
						-1,
						*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
						gm_ActiveTownIndex,
						((double) i * 1.03)
					);
					cm_SendTraceEnd(FERN_TRACE_TAG);
				}
				else if (tmp > currency_stock_totals[currency] * 2) {
					i = tmp - currency_stock_totals[currency] * 9 / 8;
					cm_SendLogAction(FERN_TRACE_TAG);
					cm_RequestMoveCredits(
						*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
						-1,
						gm_ActiveTownIndex,
						i
					);
					cm_RequestMoveCredits(
						-1,
						*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
						currency,
						((double) i * 1.03)
					);
					cm_SendTraceEnd(FERN_TRACE_TAG);
				}
			}
		}
		i = 0;
		if (sale_count < 3) {
			goods_cursor = (char*) (((int) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans) + 0x4c);
			while (1) {
				if (i >= ai_GoodsPlanCount) {
					break;
				}
				if (!(*(float*) (goods_cursor - 0x18) <= 0.0f)) {
					break;
				}
				if (trade_message.goods_slot_ids[3] == *(int*) (*(int*) (goods_cursor - 0x38) + 1) &&
					*(int*) goods_cursor != 0) {
					int capacity = gm_GetStorageSlotCapacity((char*) cart_contents, *(int*) (goods_cursor - 0x4c));

					for (j = 0; j < cart_stock.goods_count; j++) {
						if (cart_stock.goods_ids[j] != 0) {
							continue;
						}
						sprintf(
							log_message,
							"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
							cart_contents->entity_id.s32,
							warehouse->entity_id.s32,
							*(int*) (goods_cursor - 0x4c),
							capacity < *(int*) goods_cursor ? capacity : *(int*) goods_cursor,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							cart_contents->entity_id.s32,
							warehouse->entity_id.s32,
							*(int*) (goods_cursor - 0x4c),
							capacity < *(int*) goods_cursor ? capacity : *(int*) goods_cursor,
							gm_ActiveTownIndex,
							0
						);
						goods_id = *(unsigned short*) (goods_cursor - 0x4c);
						trade_message.goods_ids[sale_count] = goods_id;
						trade_message.goods_slot_ids[sale_count] = *(int*) (*(int*) (goods_cursor - 0x38) + 1);
						sale_count++;
						cart_stock.goods_ids[j] = goods_id;
					}
				}
				i++;
				goods_cursor += 0x58;
				if (sale_count >= 3) {
					break;
				}
			}
		}
		tmp = trade_message.goods_slot_ids[0];
		if (tmp == -1) {
			tmp = trade_message.goods_slot_ids[3];
		}
		trade_message.message_type = 0x0b;
		trade_message.town_entity_id =
			*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c);
		trade_message.f0c = *(int*) (meister->home_building.s32 + 1);
		trade_message.game_time = *(int*) &gm_ClockTimestampNow;
		trade_message.game_time_hour = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		trade_message.game_time_slice_dword = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		trade_message.game_time_tail_word = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		trade_message.flag2 = 1;
		trade_message.trade_cart_entity_id = *(int*) (trade_cart + 2);
		trade_message.f5c = tmp;
		trade_message.meister_entity_id = meister->entity_id.s32;
		if (ai_MeisterTradeAbortFlag == 0) {
			cm_SendCopyEntityData(&trade_message);
			ai_DispatchedTradeCount++;
		}
	}
	return 1;
}

#undef FERN_RESOURCE_BASE
#undef FERN_ENTITY_IDS
#undef FERN_TRACE_TAG

/* ================================================================ */
/* [42] ai_RebalanceCityStock.c (0x0048cdb0) */
/* ================================================================ */
typedef struct {
	int slot_limit;
	int item_count;
	int capacities[16];
	unsigned short goods_ids[16];
	int quantities[16];
	int total_capacity;
	int total_quantity;
	int total_value;
	char* inventory;
} AI_RECIPE_TRADE_STOCK; /* 0xb8 */

typedef struct {
	int f00;            /* +0x00 */
	unsigned char type; /* +0x04 */
	unsigned char f05;
	unsigned char flag; /* +0x06 */
	unsigned char f07;
	int state; /* +0x08 */
	int f0c;   /* +0x0c */
	int f10;
	int f14;
	int f18;
	char pad1c[0x28 - 0x1c];
	int p28;
	int p2c;
	int p30;
	unsigned short p34;
	unsigned char flag2; /* +0x36 */
	char pad37[0x58 - 0x37];
	int f58;
	int f5c;               /* +0x5c */
	int f60;               /* +0x60 */
	int slots[6];          /* +0x64 */
	unsigned short ids[6]; /* +0x7c */
	int f88[4];            /* +0x88 */
	char pad98[0x9d - 0x98];
	unsigned char skip; /* +0x9d */
	char pad9e[0xf8 - 0x9e];
} AI_RECIPE_TRADE_MESSAGE; /* 0xf8 */

/* ADDRESS: GOLDTL 0x0048cdb0 */
/* ADDRESS: GOLDDETL 0x0047bc80 */
/* ADDRESS: GOLDDE 0x0048d810 */
int ai_MeisterTradeFernEinkaufByRecipe(void* oArg, void* reqArg)
{
	ENTITY_SLOT* o = (ENTITY_SLOT*) oArg;
	OBJECT_INSTANCE* req = (OBJECT_INSTANCE*) reqArg;
	AI_RECIPE_TRADE_MESSAGE m;
	AI_RECIPE_TRADE_STOCK st;
	char name[0xb8];
	char line[0x400];
	int totals[4];
	char* item;
	int i;
	int n;
	int k;
	OBJECT_INSTANCE* q;
	int j;
	char* e;
	char* g;
	int amt;
	int lim;
	int sum;
	int want;
	int idx;
	unsigned short* sp;

	n = 0;
	k = 0;
	if (!((*(float*) ((char*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans + 0x34)) <= 0.0f) &&
		(*(int*) ((char*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans + 0x4c)) != 0) {
		gm_CollectBuildingStock(o->home_building.p, name, 0);
		for (i = 0; i < ai_GearData.ai_TradeCartCount; i++) {
			item = ai_TradeCartList[i];
			if (*(unsigned char*) (item + 0x12) < 0x21) {
				memset(&m, 0, sizeof(m));
				m.type = 0x10;
				m.state = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
								   *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c);
				m.f0c = *(int*) (o->home_building.s32 + 1);
				m.p28 = (*(int*) (&gm_ClockTimestampNow));
				m.p2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
				m.flag2 = 1;
				m.p30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
				m.p34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
				gm_AddTime(&m.p28, 0, 0, 10);
				m.f58 = *(int*) (item + 2);
				m.slots[0] = 5;
				*(int*) &m.ids[4] = 0;

				m.f5c = 100 - (int) *(unsigned char*) (item + 0x12);
				cm_SendCopyEntityData((void*) &m);
			}
			else {
				memset(&m, 0, sizeof(m));
				if (ai_eval_CurrentTransporterCount() > ai_GetMaxActiveTradeActions()) {
					m.skip = 1;
				}
				for (j = 0; j < 3; j++) {
					m.ids[j] = 0;
					m.slots[j] = -1;
					m.ids[j + 3] = 0;
					m.slots[j + 3] = -1;
				}
				gm_CalcEntityInventoryStats(item, &st);
				q = gm_ff_Objekt(*(int*) (item + 0x14), 1, 0, 0x1dd);
				j = 0;
				if (st.slot_limit > 0) {
					sp = st.goods_ids;
					do {
						if (*sp == 0) {
							goto L_skip_sell;
						}

						sprintf(
							line,
							"ai_MeisterTradeFernEinkauf(): Von Auto in \"%s\" %li Einheiten %s entladen",
							o->home_building.s32 + 5,
							st.quantities[j],
							(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*sp] + 1
						);
						for (e = 0, lim = (int) ((char*) ai_MeisterReqTables.ai_ResourceRequests);
							 e == 0 && lim < (int) &(*(int*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans);
							 lim += 0x40) {
							if (*(int*) lim == *sp) {
								e = (char*) lim;
							}
						}
						if (st.quantities[j] == 0) {
							goto L_skip_sell;
						}
						sprintf(
							line,
							"ai_MeisterTradeFernEinkauf(): Fake-Verkauf aus Auto in \"%s\" von %li Einheiten %s",
							o->home_building.s32 + 5,
							st.quantities[j],
							(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*sp] + 1
						);
						sprintf(
							line,
							"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
							-1,
							q->entity_id.s32,
							(int) *sp,
							st.quantities[j],
							gm_ActiveTownIndex,
							(double) (int) gm_GetSeasonPrice((unsigned short) *sp, gm_ActiveTownIndex)
						);
						cm_SendSellObjekt(
							-1,
							q->entity_id.s32,
							(int) *sp,
							st.quantities[j],
							gm_ActiveTownIndex,
							gm_GetSeasonPrice((unsigned short) *sp, gm_ActiveTownIndex)
						);
						o->ai_spending_budget =
							(gm_GetSeasonPrice((unsigned short) *sp, gm_ActiveTownIndex) + o->ai_spending_budget);
						*sp = 0;
						st.quantities[j] = 0;
					L_skip_sell:;
						j++;
						sp++;
					} while (j < st.slot_limit);
				}
				amt = gm_GetStorageSlotCapacity((char*) q, (*(int*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans));
				lim = (*(int*) ((char*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans + 0x4c));
				if (amt < lim) {
					lim = amt;
				}
				sprintf(
					line,
					"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
					q->entity_id.s32,
					req->entity_id.s32,
					(*(int*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans),
					lim,
					gm_ActiveTownIndex,
					0
				);
				if (amt < (*(int*) ((char*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans + 0x4c))) {
				}
				else {
					amt = (*(int*) ((char*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans + 0x4c));
				}
				sum = (*(int*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans);
				cm_SendSellObjekt(q->entity_id.s32, req->entity_id.s32, sum, amt, gm_ActiveTownIndex, 0);
				amt = (*(int*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans);
				m.ids[n] = amt;
				m.slots[n] = *(int*) ((*(int*) ((char*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans + 0x14)) + 1);
				n++;
				st.goods_ids[0] = amt;
				for (j = 1; n < 3; j++) {
					if (j >= ai_GoodsPlanCount) {
						break;
					}
					e = (char*) &(*(int*) ai_GoodsPlanBuffer.ai_ProductionGoodsPlans) + j * 0x58;
					if (!(*(float*) (e + 0x34) <= 0.0f)) {
						break;
					}
					if (m.slots[3] == *(int*) (*(int*) (e + 0x14) + 1) && *(int*) (e + 0x4c) != 0) {
						lim = gm_GetStorageSlotCapacity((char*) q, *(int*) e);
						for (idx = 0; idx < st.slot_limit; idx++) {
							if (st.goods_ids[idx] != 0) {
								continue;
							}
							want = *(int*) (e + 0x4c);
							if (lim < want) {
								want = lim;
							}
							sprintf(
								line,
								"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
								q->entity_id.s32,
								req->entity_id.s32,
								*(int*) e,
								want,
								gm_ActiveTownIndex,
								0
							);
							want = *(int*) (e + 0x4c);
							if (lim < want) {
								want = lim;
							}
							sum = *(int*) e;
							cm_SendSellObjekt(q->entity_id.s32, req->entity_id.s32, sum, want, gm_ActiveTownIndex, 0);
							m.ids[n] = *(unsigned short*) e;
							m.slots[n] = *(int*) (*(int*) (e + 0x14) + 1);
							n++;
							st.goods_ids[idx] = *(unsigned short*) e;
						}
					}
				}
				memset(totals, 0, sizeof(totals));
				for (j = 0; k < 3; j++) {
					if (j >= ai_SupplyReqLen) {
						break;
					}
					e = ((char*) ai_MeisterReqTables.ai_ResourceRequests) + j * 0x40;
					if (!(*(float*) (e + 0x20) <= 0.0f)) {
						break;
					}
					g = (char*) *(int*) (e + 8);
					if (m.slots[0] != *(int*) (g + 1)) {
						continue;
					}
					if (*(int*) (e + 0x34) == 0) {
						continue;
					}
					lim = gm_GetStorageSlotCapacity((char*) q, *(int*) e);
					g = (char*) *(int*) (e + 8);
					if (g == 0) {
						continue;
					}
					m.ids[k + 3] = *(unsigned short*) e;
					m.slots[k + 3] = *(int*) (g + 1);
					amt = (lim >= *(int*) (e + 0x34)) ? *(int*) (e + 0x34) : lim;
					m.f88[k] = amt;
					if (*g == 'G') {
						totals[*(int*) (g + 0x65)] += amt * *(float*) (e + 0x1c);
					}
					k++;
				}
				for (j = 1; j < 4; j++) {
					sum = gm_QueryEntitySum(
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x178) +
								 *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
						j
					);
					want = totals[j];
					if (sum < want) {
						want = (want * 9) / 8;
						cm_SendLogAction((int) "Fernh\xe4ndler");
						cm_RequestMoveCredits(
							*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
									 *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
							-1,
							j,
							want
						);
						cm_RequestMoveCredits(
							-1,
							*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
									 *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
							gm_ActiveTownIndex,
							((double) want * 1.03)
						);
						cm_SendTraceEnd((int) "Fernh\xe4ndler");
					}
					else if (sum > want * 2) {
						want = sum - (want * 9) / 8;
						cm_SendLogAction((int) "Fernh\xe4ndler");
						cm_RequestMoveCredits(
							*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
									 *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
							-1,
							gm_ActiveTownIndex,
							want
						);
						cm_RequestMoveCredits(
							-1,
							*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
									 *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
							j,
							((double) want * 1.03)
						);
						cm_SendTraceEnd((int) "Fernh\xe4ndler");
					}
				}
				lim = m.slots[0];
				if (lim == -1) {
					lim = m.slots[3];
				}
				m.type = 0x0b;
				m.state = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
								   *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c);
				m.f0c = *(int*) (o->home_building.s32 + 1);
				m.p28 = (*(int*) (&gm_ClockTimestampNow));
				m.p2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
				m.p30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
				m.p34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
				m.flag2 = 1;
				m.f58 = *(int*) (item + 2);
				m.f5c = lim;
				m.f60 = o->entity_id.s32;
				if (ai_MeisterTradeAbortFlag == 0) {
					cm_SendCopyEntityData((void*) &m);
					ai_DispatchedTradeCount++;
				}
			}
		}
		return 1;
	}
	return 0;
}

int ai_SupplyReqLen;
int ai_GoodsPlanCount;
AI_MEISTERREQTABLES ai_MeisterReqTables;
AI_GOODSPLANBUFFER ai_GoodsPlanBuffer;
