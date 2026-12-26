/* clang-format off */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/ai_supply_candidate.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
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

/* External globals */
extern CRIME_GRID_CELL gm_CrimeGrid[9][8];
extern char d3_Universes[];
extern unsigned char g_entity_base[];
extern unsigned char* g_entity_ptr;
extern char* g_entity_type_table;
extern unsigned char g_slot_table[];
extern int* rd_SupermapSceneSource;

/* External function declarations */
int ai_GetMaxActiveTradeActions(void);
int ai_MeisterTradeAllgemein(void* besitzer, void* anfrage);
void ai_MeisterTradeFernEinkauf(void*, void*);
void ai_MeisterTradeFernEinkaufByRecipe(void*, void*);
void cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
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
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
float eval_ObjektPreis2Credits(int id, int pct);
int gm_AccumulateTyped2(void*);
int gm_CalcOwnerAndStockValue(void*, int);
int gm_CalculateGebaeudeValue(int, int);
int gm_CanEvaluateMaster(void* e);
int gm_CheckBuildingCategoryForItem(void*, int);
int gm_CheckEntityType(void* e);
char* gm_FindBuildingPrimarySlot(void*);
char* gm_FindCityItemHolder(int who);
void* gm_FindNextFilteredEntity(void);
char* gm_FindRecordById(int id);
char* gm_FindSlotById(int a, int b);
int gm_GetBuildingTechEffect(void*, int, int);
int gm_GetBuildingTypeCategory(int building_type);
int gm_GetEntityMood(void* e);
int gm_GetEntityRelation(int, int);
float gm_GetHireWage(void*, int, int, int);
int gm_GetMsgField(void* msg, void* pkt);
int gm_GetMsgObjektField(void* msg, int obj_id);
float gm_GetSeasonPrice(int id, unsigned char k);
int gm_GetStorageSlotCapacity(void* pkt, int item_id);
WEAPON_SPEC* gm_LookupWeaponSpec(int);
void* gm_NextEntityQueryMatch(void);
int gm_PosToStatsGrid(int, int*, int*);
void* gm_QueryEntities(int container_id, int arg_count, ...);
int gm_QueryEntitySum(int, char);
double gm_RandomFloat01(void);
unsigned short gm_RandomMod(int n);
void* gm_SearchTable67(int id);
char* gm_SetupEntityQuery(void*);
void* gm_StartFilteredEntitySearch(int arg_count, ...);
int gm_eval_SlotVoll(void* a, int b, int c);
void gv_AssignGraveyardField(void* o);
unsigned char* gv_FindLowestCostSlot(void* e, unsigned char lim);
int he_CountActiveTradeActions(void);
int he_HasNoActiveAction0x62(void* b);
void he_MessageBoxQuickjump(int a, int b, void* text, int c, int d, int e, int f, int g, int h);
void* he_StartHandlungSearch(int n, ...);
void* he_fn_Handlung(void);
float hp_GetProdSellPriceFactor(void* a);
int hp_PickWeightedProdItem(int);
int init_AllocateGebaeudeSceneSlot(void*);
void io_FormatTextBuffer(void* out, int id, ...);
int plt_CheckZoneAvailability(int, unsigned int, unsigned int, int);
char* plt_FindPlantInfo(int);

/* ================================================================ */
/* [1] ai_EvaluateMeister.c (0x0047de50) */
/* ================================================================ */
#pragma pack(push, 1)
/* SIZE 0x29 */
typedef struct {
	unsigned char office;
	char pad1[4];
	char name[0x22];
	unsigned short owner;
} Bld47de;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x24c];
} Office47de;
#pragma pack(pop)

/* SIZE 0x21c */
typedef struct {
	char pad0[0x21c];
} Ent47de;

/* SIZE 0x1bc */
typedef struct {
	unsigned short id;
	char pad2[0x2e];
	char name[0x13c];
	Bld47de* bld;
	char pad170[0x44];
	unsigned char flags;
	char pad1b5[3];
	int budget;
} Master47de;

/* SIZE 0xe */

extern Master47de* ai_EvaluatedMeister;
extern Ent47de* ai_EvaluatedMeisterOwner;

/* Module forward declarations */
struct WORKER_RECOVERY_UNIT;
void ai_EvaluateMeister(char* ent);
void ai_PlanResourceRestock(int building, char* pkt);
void ai_ClearUnusedPlannedStorage(OBJECT_INSTANCE* x);
void ai_UpdateMeisterBuilding(Master47de* master);
void ai_StartMeisterProduction(Master47de* master);
void ai_RunResourceMaster(ENTITY_SLOT* meister);
void ai_CalcMeisterWache(Master47de* master);
int ai_CalcAngriff(ENTITY_SLOT* attackerRec, int free_hits);
void ai_CalcMeisterDiebe(void* meister);
void ai_CalcMeisterRaeuber(void* master);
void ai_CalcMeisterBank(void* master);
void ai_CalcMeisterLager(void* meister);
void ai_PlanMasterProduction(void* master);
void ai_RunWorkshopMaster(void* master);
void ai_CollectBuildingGoodsPlan(void* entity, void* prod, void* craft);
void ai_CollectGoodsResources(void* a, void* b);
void ai_BuildFernTradeLists(void* actorArg, void* buildingPtr, int skipSell);
void ai_CalcProductionGoodProfit(void* good);
int ai_CanProduceGood(void* building, void* goods_plan, int stock_only);
int ai_PlanGoodIngredients(void* actor, void* goodsPlan);
void ai_PlanMeisterSupplies(void* entity, unsigned int unused, int budget);
void ai_ManageMeisterWorkers(void* meister);
void ai_TryHireWorker(void* e);
void ai_UpgradeMasterBuilding(void* actor);
void gm_TryAutoUpgradeBuildingSlots(void* building, void* owner, int chance);
void ai_RequestAusbauUpgrade(void* slot, void* entity, int chance);
void ai_CountProductionGoodsKinds(void* ca, void* cb, void* n);
void ai_CancelBlockedActions(void* workshop_entity, int action_kind);
void ai_DispatchMeisterAction(void* actionCtx_);
void ai_PostWorkerTraining(void* meister);
void ai_ArmMeisterWorkers(void* meister_entity, void* supply_slot);
void ai_MeisterCollectTrans(void* e);
void ai_RepairMeisterObjects(void* e);
int ai_MeisterTrade(void* besitzer, void* anfrage);

/* ADDRESS: GOLDDETL 0x0046ce00 */
/* ADDRESS: GOLDDE 0x0047e990 */
void ai_EvaluateMeister(char* ent)
{
	Master47de* m = (Master47de*) ent;
	char buf[0x100];
	unsigned char k;

	if ((*(GAME_TIMESTAMP*) &gm_GameTime).hour < 6 ||
		((*(GAME_TIMESTAMP*) &gm_GameTime).hour == 6 && (*(GAME_TIMESTAMP*) &gm_GameTime).minute < 30)) {
		return;
	}
	if (gm_CanEvaluateMaster((char*) m) == 0) {
		return;
	}
	if (!(m->flags & 1)) {
		return;
	}
	if (m == (Master47de*) ai_CurrentMeisterBuilding) {
		sprintf(
			buf,
			"Evaluation von Meister %s in %s beginnt...",
			((Master47de*) ai_CurrentMeisterBuilding)->name,
			((Master47de*) ai_CurrentMeisterBuilding)->bld->name
		);
		sprintf(buf, "Aktuelles Budget: %li", ((Master47de*) ai_CurrentMeisterBuilding)->budget);
		sprintf(
			buf,
			"Tats\xe4"
			"chlich verf\xfcgbares Budget: %li",
			gm_AccumulateTyped2(&((Ent47de*) gm_EntitySlotTable)[m->bld->owner])
		);
	}
	if (m->bld->owner == m->id) {
		m->budget = gm_AccumulateTyped2(m);
	}
	if (m->bld == ((Bld47de*) d2_VisitedBuilding) || m->bld == ((Bld47de*) d2_InteriorBuilding)) {
		ai_MeisterDebugState.owner = (char*) m->bld;
		ai_EvaluatedMeister = m;
		ai_EvaluatedMeisterOwner = &((Ent47de*) gm_EntitySlotTable)[m->bld->owner];
		ai_EvaluatedMeisterBudget = m->budget;
	}
	if (gm_GetBuildingTypeCategory(m->bld->office) == 1 || gm_GetBuildingTypeCategory(m->bld->office) == 4) {
		k = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[m->bld->office].category;
		if (k == 0xe || k == 8 || k == 0x20) {
			ai_StartMeisterProduction(m);
		}
		else if (k == 0x1d) {
			ai_PlanMasterProduction(m);
		}
		else if (k == 0x1f) {
			ai_RunWorkshopMaster(m);
		}
		else {
			ai_UpdateMeisterBuilding(m);
		}
	}
	else if (gm_GetBuildingTypeCategory(m->bld->office) == 2) {
		ai_RunResourceMaster((ENTITY_SLOT*) m);
	}
	else {
		k = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[m->bld->office].category;
		if (k == 0x13) {
			ai_CalcMeisterWache(m);
		}
		else if (k == 4) {
			ai_CalcMeisterDiebe(m);
		}
		else if (k == 0x10) {
			ai_CalcMeisterRaeuber(m);
		}
		else if (k == 5) {
			ai_CalcMeisterBank(m);
		}
		else if (k == 9) {
			ai_CalcMeisterLager(m);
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

	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if ((ai_ResourceRequests[i].flags & 0x20) == 0 && (ai_ResourceRequests[i].flags & 0x200) == 0 &&
			ai_ResourceRequests[i].allocated == 0 &&
			ai_ResourceRequests[i].stock < gm_GetStorageSlotCapacity(pkt, ai_ResourceRequests[i].goods_id) / 4) {
			ratio = gm_GetSeasonPrice(ai_ResourceRequests[i].goods_id, gm_ActiveTownIndex) /
					eval_ObjektPreis2Credits(ai_ResourceRequests[i].goods_id, 100);
			if (ratio < 0.8f) {
				ai_ResourceRequests[i].supplier = 0;
				want = ((1.0f - ratio) * ai_ResourceRequests[i].capacity);
				ai_ResourceRequests[i].requested = want;
				if (want >= ai_ResourceRequests[i].capacity) {
					want = ai_ResourceRequests[i].capacity;
				}
				ai_ResourceRequests[i].requested = want;
				town = gm_FindCityItemHolder(ai_ResourceRequests[i].goods_id);
				if (town != 0) {
					w = gm_QueryEntities(((OBJECT_INSTANCE*) town)->children, 1, 0, ai_ResourceRequests[i].goods_id);
					if (w != 0) {
						if (gm_GetMsgField(town, w) -
								(int) ((unsigned int) (gm_GetStorageSlotCapacity(town, w->id) * w->unit) >> 2) >=
							5) {
							ai_ResourceRequests[i].supplier = gm_MarketEntity;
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

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].stock == 0 && (ai_ProductionGoodsPlans[i].flags & 8) == 0) {
			cm_RequestClearLagerslot(x->entity_id.s32, ai_ProductionGoodsPlans[i].goods_id);
		}
	}
}

/* ================================================================ */
/* [4] ai_UpdateMeisterBuilding.c (0x0047e270) */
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
	int x10;                   /* +0x10 */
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
	int found;

	bld = (Bld*) master;
	prod = (int) gm_QueryEntities(*(int*) (bld->building_context + 0x5d), 2, 6, 0, 0xff);
	if (!prod) {
		return;
	}
	craft = (int) gm_QueryEntities(*(int*) (bld->building_context + 0x5d), 2, 6, 0, 0x2a);
	if (!craft) {
		return;
	}
	ai_CollectBuildingGoodsPlan(bld, (void*) prod, (void*) craft);
	ai_ManageMeisterWorkers(bld);
	gm_TryAutoUpgradeBuildingSlots((void*) craft, bld, 0x4b);
	ai_RequestAusbauUpgrade((void*) craft, bld, 0x19);
	ai_UpgradeMasterBuilding(bld);
	found = 0;
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id != (int) bld->selected_goods_id) {
				continue;
			}
			if (ai_ProductionGoodsPlans[i].capacity >=
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 &&
				ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1)) {
				ai_ProductionGoodsPlans[i].flags |= 8;
				ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
				bld->selected_goods_id = ai_ProductionGoodsPlans[i].goods_id;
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
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id != (int) bld->selected_goods_id) {
				continue;
			}
			if (ai_ProductionGoodsPlans[i].capacity >=
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 &&
				ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1)) {
				ai_ProductionGoodsPlans[i].flags |= 8;
				ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
				bld->selected_goods_id = ai_ProductionGoodsPlans[i].goods_id;
				found = 1;
			}
			break;
		}
	}
	if (found) {
		goto done;
	}
	if (((ENTITY_SLOT*) gm_EntitySlotTable)[*(unsigned short*) (bld->building_context + 0x27)].entity_state.u8 == 6) {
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
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036) {
					break;
				}
				n = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id);
				if (n == 0) {
					break;
				}
				if (gm_eval_SlotVoll((void*) n, ai_ProductionGoodsPlans[i].goods_id, 1000000) >=
					((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 +
					 ai_ProductionGoodsPlans[i].stock)) {
					if (!ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1)) {
						if (ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 0)) {
							ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
							bld->selected_goods_id = ai_ProductionGoodsPlans[i].goods_id;
							sprintf(
								name,
								"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
								((char*) &(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id])) +
									1
							);
							found = 1;
						}
					}
					else {
						ai_ProductionGoodsPlans[i].flags |= 8;
						ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
						bld->selected_goods_id = ai_ProductionGoodsPlans[i].goods_id;
						sprintf(
							name,
							"Produktion von %s starten, da Humanplayer es so will.",
							((char*) &(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id])) + 1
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
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).kind == 0x17 ||
			 (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).kind == 0x25) &&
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
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).value_036) {
			continue;
		}
		n = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id);
		if (n == 0) {
			continue;
		}
		if (gm_eval_SlotVoll((void*) n, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) <
			((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).value_036 +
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
			((char*) &(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id])) + 1
		);
		goto done;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).kind == 0x17 ||
			 (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).kind == 0x25) &&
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
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).value_036) {
			continue;
		}
		n = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id);
		if (n == 0) {
			continue;
		}
		if (gm_eval_SlotVoll((void*) n, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) <
			((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).value_036 +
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
			((char*) &(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id])) + 1
		);
		goto done;
	}
	bld->selected_goods_id = 0;
done:
	ai_ClearUnusedPlannedStorage((OBJECT_INSTANCE*) craft);
	ai_PlanResourceRestock((int) bld, (char*) craft);
	if (ai_MeisterDebugState.owner == (char*) bld->building_context) {
		for (i = 0; ai_MeisterDebugState.tracked_count < 4 && i < ai_ProductionGoodsCount; i++) {
			*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.tracked[ai_MeisterDebugState.tracked_count] =
				ai_ProductionGoodsPlans[i];
			for (j = 0; j < 4; j++) {
				if (ai_ProductionGoodsPlans[i].building_indices[j] >= 0) {
					ai_MeisterDebugState.entries
						[ai_MeisterDebugState.entry_counts[ai_MeisterDebugState.tracked_count] +
						 ai_MeisterDebugState.tracked_count * 4] =
						ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]];
					ai_MeisterDebugState.entry_counts[ai_MeisterDebugState.tracked_count]++;
				}
			}
			ai_MeisterDebugState.tracked_count++;
		}
	}
	ai_CancelBlockedActions(bld, 4);
	put.eligible_worker_count = 0;
	for (i = 0; i < 768; i++) {
		if (((ENTITY_SLOT*) gm_EntitySlotTable)[i].health.u8 > 0 &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_index.u16 != 0xffff &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_state.u8 != 0xa &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[i].home_building.s32 == bld->building_context &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[i].role_id.u8 != 0 &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[i].character_instance.s32 != 0 &&
			*(int*) (((ENTITY_SLOT*) gm_EntitySlotTable)[i].character_instance.s32 + 0x2c) ==
				*(int*) (((ENTITY_SLOT*) gm_EntitySlotTable)[i].home_building.s32 + 1)) {
			((void (*)(int, int, int, int)) he_AssignActionSlot)(
				bld->building_context,
				0,
				((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_index.u16,
				0
			);
			put.eligible_worker_count++;
		}
	}
	if (ai_MeisterDebugState.owner == (char*) bld->building_context) {
		ai_MeisterDebugState.helper_count = put.eligible_worker_count;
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
		ai_MeisterTrade(bld, (void*) craft);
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
			if (ai_MeisterDebugState.owner == (char*) bld->building_context &&
				ai_MeisterDebugState.dispatched_count < 4) {
				*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] =
					*(PRODUCTION_GOODS_RECORD*) put.goods_plan;
				ai_MeisterDebugState.dispatched_count++;
			}
		}
	}
	ai_MeisterCollectTrans(bld);
	ai_MeisterTrade(bld, (void*) craft);
}

/* ================================================================ */
/* [5] ai_StartMeisterProduction.c (0x0047ebc0) */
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
} Bld47ebc0;

typedef struct {
	char pad0[0x1c];
	union {
		int s32;
		unsigned char u8[4];
	} f_1c; /* +0x1c: the two requirement levels */
} Craft47ebc0;

typedef struct {
	int kind;                     /* +0x00: request kind */
	Bld47ebc0* bld;               /* +0x04: owning building */
	PRODUCTION_GOODS_RECORD* rec; /* +0x08: goods plan record */
	Craft47ebc0* craft;           /* +0x0c: crafting slot */
	int x10;                      /* +0x10 */
	int flags;                    /* +0x14: flagged record count */
	int count;                    /* +0x18: scanned record count */
	int x1c;                      /* +0x1c */
	int x20;                      /* +0x20 */
} Req47ebc0;                      /* 0x24 */

/* Starts the production of the current goods if any producer in the building
 * table can run it in the current town. */

/* ADDRESS: GOLD 0x0047f6f0 */
/* ADDRESS: GOLDTL 0x0047ebc0 */
/* ADDRESS: GOLDDETL 0x0046db70 */
/* ADDRESS: GOLDDE 0x0047f700 */
void ai_StartMeisterProduction(Master47de* master)
{
	Bld47ebc0* bld;
	int prod;
	Craft47ebc0* craft;
	int i;
	int j;
	int r;
	int t;
	int found;
	int gate;
	int res;
	Req47ebc0 put;
	int order[0x20];
	char name[0x100];

	bld = (Bld47ebc0*) master;
	found = 0;
	prod = (int) gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0xff);
	if (prod == 0) {
		return;
	}
	craft = (Craft47ebc0*) gm_QueryEntities(*(int*) (bld->x16c + 0x5d), 2, 6, 0, 0x2a);
	if (craft == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan(bld, (void*) prod, craft);
	ai_ManageMeisterWorkers(bld);
	gm_TryAutoUpgradeBuildingSlots(craft, bld, 0x4b);
	ai_RequestAusbauUpgrade(craft, bld, 0x19);
	ai_UpgradeMasterBuilding(bld);
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == bld->id) {
				if (ai_ProductionGoodsPlans[i].capacity >=
						(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 &&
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
				if (ai_ProductionGoodsPlans[i].capacity >=
						(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 &&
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
						ai_ProductionGoodsPlans[i].capacity >=
							(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 &&
						(res = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id)) != 0 &&
						gm_eval_SlotVoll((void*) res, ai_ProductionGoodsPlans[i].goods_id, 1000000) >=
							(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 +
								ai_ProductionGoodsPlans[i].stock) {
						if (ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 1) == 0) {
							if (ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[i], 0) != 0) {
								ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[i]);
								bld->id = (unsigned short) ai_ProductionGoodsPlans[i].goods_id;
								sprintf(
									name,
									"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
									(char*) &(
										((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]
									) + 1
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
								(char*) &(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]) + 1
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
	for (i = 0; i < ai_ProductionGoodsCount;) {                      /* ready goods */
		if ((ai_ProductionGoodsPlans[order[i]].flags & 0x20) != 0 || /* 1f */
			(ai_ProductionGoodsPlans[order[i]].flags & 0x200) != 0) {
			i++;
			continue;
		}
		if (((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).kind == 0x17 ||
			 (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).kind == 0x25) &&
			ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			i++;
			continue;
		}
		{
			{
				if (/* 1c */ craft->f_1c.u8[0] >= ai_ProductionGoodsPlans[order[i]].min_1 &&
					craft->f_1c.u8[1] >= ai_ProductionGoodsPlans[order[i]].min_2 &&
					ai_ProductionGoodsPlans[order[i]].capacity >=
						(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).value_036 &&
					(res = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id)) != 0 &&
					gm_eval_SlotVoll((void*) res, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) >=
						(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).value_036 +
							ai_ProductionGoodsPlans[order[i]].stock &&
					ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[order[i]], 1) != 0) {
					ai_ProductionGoodsPlans[order[i]].flags |= 8;
					ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[order[i]]);
					bld->id = (unsigned short) ai_ProductionGoodsPlans[order[i]].goods_id;
					sprintf(
						name,
						"Produktion von %s starten",
						(char*) &(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]) + 1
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
		if (((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).kind == 0x17 ||
			 (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).kind == 0x25) &&
			ai_ProductionGoodsPlans[order[i]].stock >= 5) {
			i++; /* 2b */
			continue;
		}
		{
			{
				if (/* 2c */ craft->f_1c.u8[0] >= ai_ProductionGoodsPlans[order[i]].min_1 &&
					craft->f_1c.u8[1] >= ai_ProductionGoodsPlans[order[i]].min_2 &&
					ai_ProductionGoodsPlans[order[i]].capacity >=
						(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).value_036 &&
					(res = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id)) != 0 &&
					gm_eval_SlotVoll((void*) res, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) >=
						(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]).value_036 +
							ai_ProductionGoodsPlans[order[i]].stock &&
					ai_CanProduceGood(bld, &ai_ProductionGoodsPlans[order[i]], 0) != 0) {
					ai_PlanGoodIngredients(bld, &ai_ProductionGoodsPlans[order[i]]);
					bld->id = (unsigned short) ai_ProductionGoodsPlans[order[i]].goods_id;
					sprintf(
						name,
						"Produktion von %s starten obwohl Rohstoffe fehlen",
						(char*) &(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[order[i]].goods_id]) + 1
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
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			for (j = 0; j < 4; j++) {
				if (ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]].stock <
					(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).ingredient_amounts[j]) {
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
	if (ai_MeisterDebugState.owner == (char*) bld->x16c) {
		for (i = 0; ai_MeisterDebugState.tracked_count < 4 && i < ai_ProductionGoodsCount; i++) {
			*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.tracked[ai_MeisterDebugState.tracked_count] =
				ai_ProductionGoodsPlans[i];
			for (j = 0; j < 4; j++) {
				if (ai_ProductionGoodsPlans[i].building_indices[j] >= 0) {
					ai_MeisterDebugState.entries
						[ai_MeisterDebugState.tracked_count * 4 +
						 ai_MeisterDebugState.entry_counts[ai_MeisterDebugState.tracked_count]] =
						ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]];
					ai_MeisterDebugState.entry_counts[ai_MeisterDebugState.tracked_count]++;
				}
			}
			ai_MeisterDebugState.tracked_count++;
		}
	}
	ai_CancelBlockedActions(bld, 4);
	put.count = 0;
	for (i = 0; i < 0x300; i++) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].health > 0 &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type != 0xa &&
			(int) ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_16c == bld->x16c &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].active != 0 &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_184 != 0 &&
			*(int*) ((char*) ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_184 + 0x2c) ==
				*(int*) ((char*) ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_16c + 1) &&
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].assigned_action == 0 ||
			 (*(unsigned char*) ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].assigned_action != 0x14 &&
			  *(unsigned char*) ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].assigned_action != 0x15))) {
			he_AssignActionSlot(
				(struct BUILDING_RECORD*) bld->x16c,
				0,
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index,
				0
			);
			put.count++;
		}
	}
	if (ai_MeisterDebugState.owner == (char*) bld->x16c) {
		ai_MeisterDebugState.helper_count = put.count;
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
		ai_MeisterTrade(bld, craft);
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
				if (ai_MeisterDebugState.owner == (char*) bld->x16c && ai_MeisterDebugState.dispatched_count < 4) {
					*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] =
						*put.rec;
					ai_MeisterDebugState.dispatched_count++;
				}
			}
			else if ((ai_ProductionGoodsPlans[i].flags & 0x200) != 0) {
				put.kind = 0x15;
				put.rec = &ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction(&put);
				if (ai_MeisterDebugState.owner == (char*) bld->x16c && ai_MeisterDebugState.dispatched_count < 4) {
					*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] =
						*put.rec;
					ai_MeisterDebugState.dispatched_count++;
				}
			}
		}
		else if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			put.kind = 4;
			put.rec = &ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction(&put);
			if (ai_MeisterDebugState.owner == (char*) bld->x16c && ai_MeisterDebugState.dispatched_count < 4) {
				*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] =
					*put.rec;
				ai_MeisterDebugState.dispatched_count++;
			}
		}
	}
	ai_MeisterCollectTrans(bld);
	ai_MeisterTrade(bld, craft);
}

/* ================================================================ */
/* [6] ai_RunResourceMaster.c (0x0047f6b0) */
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

void cm_SendCopyEntityData(void*);

#if defined(REBREW_GOLD)
#define INTERIOR(slot) (*(INTERIOR_SCENE**) (d3_Universes + 0xac + (slot) * 0x3e0))
#elif defined(REBREW_GOLDDETL)
#define INTERIOR(slot) (*(INTERIOR_SCENE**) (d3_Universes + 0xac + (slot) * 0x3dc))
#else
#define INTERIOR(slot) (*(INTERIOR_SCENE**) ((char*) &rd_SupermapSceneSource + (slot) * 0x3dc))
#endif

/* ADDRESS: GOLDTL 0x0047f6b0 */
/* ADDRESS: GOLDDETL 0x0046e660 */
/* ADDRESS: GOLDDE 0x004801f0 */
void ai_RunResourceMaster(ENTITY_SLOT* meister)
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

	prod = gm_QueryEntities(((BUILDING_RECORD*) meister->home_building.p)->object_list_head.s32, 2, 6, 0, 0xff);
	if (prod == 0) {
		return;
	}
	craft = gm_QueryEntities(((BUILDING_RECORD*) meister->home_building.p)->object_list_head.s32, 2, 6, 0, 0x2a);
	if (craft == 0) {
		return;
	}
	store = gm_QueryEntities(((BUILDING_RECORD*) meister->home_building.p)->object_list_head.s32, 1, 0, 0xfe);
	if (store == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan(meister, prod, craft);

	/* A planned good that is an ingredient of another one is not made for itself. */
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		for (j = 0; j < 4; j++) {
			if (ai_ProductionGoodsPlans[i].building_indices[j] >= 0 &&
				ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]].parent_index >= 0) {
				ai_ProductionGoodsPlans[ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]]
											.parent_index]
					.flags |= 4;
				for (k = 0; k < ai_ResourceRequestCount; k++) {
					if (ai_ProductionGoodsPlans[ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]]
													.parent_index]
							.goods_id == ai_ResourceRequests[k].goods_id) {
						ai_ResourceRequests[k].flags |= 4;
					}
				}
			}
		}
	}

	ai_ManageMeisterWorkers(meister);
	gm_TryAutoUpgradeBuildingSlots(craft, meister, 10);
	ai_RequestAusbauUpgrade(craft, meister, 0x19);
	ai_UpgradeMasterBuilding(meister);

	/* Once per round: ask for the setup of the first raw material entry of quantity 1.
	 * item stays unset when this block is skipped, as in the native code: the test below
	 * then reads its stack slot, which still holds prod (GOLDTL 0x0047f950). */
	if ((meister->f_1c8.u8 & 0x10) == 0 &&
		(((BUILDING_PROTOTYPE*) lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8].category) !=
			0xb) {
		item = gm_QueryEntities(prod->children, 1, 4, 0x17);
		while (item != 0) {
			if (item->quantity == 1) {
				break;
			}
			item = gm_NextEntityQueryMatch();
		}
		if (item != 0) {
			COPY_MESSAGE message;

			memset(&message, 0, sizeof(message));
			message.type = 9;
			message.owner_entity_id =
				((ENTITY_SLOT*) gm_EntitySlotTable)[((BUILDING_RECORD*) meister->home_building.p)->slot_index.u16]
					.entity_id.s32;
			message.building_entity_id = ((BUILDING_RECORD*) meister->home_building.p)->entity_id.s32;
			message.f_10 = 0;
			message.f_14 = 0;
			message.time_a = gm_GameTime.a;
			message.time_b = gm_GameTime.b;
			message.time_c = gm_GameTime.c;
			message.time_d = gm_GameTime.d;
			message.f_36 = 1;
			message.f_58 = ((BUILDING_RECORD*) meister->home_building.p)->entity_id.s32;
			message.f_5c = prod->entity_id.s32;
			message.f_60 = store->entity_id.s32;
			cm_SendCopyEntityData(&message);
		}
		meister->f_1c8.s32 |= 0x10;
	}

	action_found = 0;
	action = he_StartHandlungSearch(2, 0, 9, 3, ((BUILDING_RECORD*) meister->home_building.p)->entity_id.s32);
	if (action != 0) {
		if (meister->f_17c.p != action) {
			he_AssignActionSlot(
				((BUILDING_RECORD*) meister->home_building.p),
				0,
				meister->entity_index.u16,
				(unsigned char*) action
			);
		}
		action_found = 1;
	}

	if (((ENTITY_SLOT*) gm_EntitySlotTable)[((BUILDING_RECORD*) meister->home_building.p)->slot_index.u16]
			.entity_state.u8 == 6) {
		wanted = hp_PickWeightedProdItem((int) ((BUILDING_RECORD*) meister->home_building.p));
		if (item != 0) {
			for (i = 0; i < 0x20; i++) {
				if (ai_ProductionGoodsPlans[i].goods_id == wanted) {
					if (craft->f_1c.u8[0] >= ai_ProductionGoodsPlans[i].min_1 &&
						craft->f_1c.u8[1] >= ai_ProductionGoodsPlans[i].min_2 &&
						ai_ProductionGoodsPlans[i].capacity >=
							(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 &&
						(holder = gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id)) != 0) {
						room = gm_eval_SlotVoll((void*) holder, ai_ProductionGoodsPlans[i].goods_id, 1000000);
						if (room >=
							(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 +
								ai_ProductionGoodsPlans[i].stock) {
							if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).kind ==
								0x17) {
								item = gm_QueryEntities(store->children, 1, 0, ai_ProductionGoodsPlans[i].goods_id);
								if (item == 0 ||
									item->quantity <
										(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id])
											.value_036) {
									break;
								}
							}
							else if (!ai_CanProduceGood(meister, &ai_ProductionGoodsPlans[i], 1)) {
								if (!ai_CanProduceGood(meister, &ai_ProductionGoodsPlans[i], 0)) {
									break;
								}
								ai_PlanGoodIngredients(meister, &ai_ProductionGoodsPlans[i]);
								goto planned;
							}
							ai_ProductionGoodsPlans[i].flags |= 8;
							ai_PlanGoodIngredients(meister, &ai_ProductionGoodsPlans[i]);
							goto planned;
						}
					}
					break;
				}
			}
		}
	}

	/* The first good that can be made at once. */
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].flags & 4) {
			continue;
		}
		if (craft->f_1c.u8[0] < ai_ProductionGoodsPlans[i].min_1) {
			continue;
		}
		if (craft->f_1c.u8[1] < ai_ProductionGoodsPlans[i].min_2) {
			continue;
		}
		if (ai_ProductionGoodsPlans[i].capacity <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036) {
			continue;
		}
		holder = gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id);
		if (holder == 0) {
			continue;
		}
		room = gm_eval_SlotVoll((void*) holder, ai_ProductionGoodsPlans[i].goods_id, 1000000);
		if (room < (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 +
					   ai_ProductionGoodsPlans[i].stock) {
			continue;
		}
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).kind == 0x17) {
			item = gm_QueryEntities(store->children, 1, 0, ai_ProductionGoodsPlans[i].goods_id);
			if (item == 0 ||
				item->quantity < (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036) {
				continue;
			}
		}
		else if (!ai_CanProduceGood(meister, &ai_ProductionGoodsPlans[i], 1)) {
			continue;
		}
		ai_ProductionGoodsPlans[i].flags |= 8;
		ai_PlanGoodIngredients(meister, &ai_ProductionGoodsPlans[i]);
		break;
	}

	/* Otherwise the first good that lacks ingredients. */
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].flags & 8) {
			break;
		}
		if (ai_ProductionGoodsPlans[i].flags & 4) {
			continue;
		}
		if (craft->f_1c.u8[0] < ai_ProductionGoodsPlans[i].min_1) {
			continue;
		}
		if (craft->f_1c.u8[1] < ai_ProductionGoodsPlans[i].min_2) {
			continue;
		}
		if (ai_ProductionGoodsPlans[i].capacity <
			(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036) {
			continue;
		}
		holder = gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id);
		if (holder == 0) {
			continue;
		}
		room = gm_eval_SlotVoll((void*) holder, ai_ProductionGoodsPlans[i].goods_id, 1000000);
		if (room < (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036 +
					   ai_ProductionGoodsPlans[i].stock) {
			continue;
		}
		if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).kind == 0x17) {
			ai_ProductionGoodsPlans[i].flags |= 0x10;
			break;
		}
		if (ai_CanProduceGood(meister, &ai_ProductionGoodsPlans[i], 0)) {
			ai_PlanGoodIngredients(meister, &ai_ProductionGoodsPlans[i]);
			break;
		}
	}

planned:
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].flags & 8) {
			if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).kind == 0x17) {
				if ((((BUILDING_PROTOTYPE*) lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8]
						 .category) == 0xb) {
					ai_ProductionGoodsPlans[i].flags |= 0x10;
				}
				else {
					item = gm_QueryEntities(store->children, 1, 0, ai_ProductionGoodsPlans[i].goods_id);
					if (item == 0 ||
						item->quantity <
							(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).value_036) {
						ai_ProductionGoodsPlans[i].flags &= ~8;
						ai_ProductionGoodsPlans[i].flags |= 0x10;
					}
				}
			}
			else {
				for (j = 0; j < 4; j++) {
					if (ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]].stock <
						(((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id])
							.ingredient_amounts[j]) {
						ai_ProductionGoodsPlans[i].flags &= ~8;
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
		if (((ENTITY_SLOT*) gm_EntitySlotTable)[i].health.u8 > 0 &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_index.u16 != 0xffff &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_state.u8 != 0xa &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[i].home_building.p == meister->home_building.p &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[i].role_id.u8 != 0 &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[i].character_instance.p != 0 &&
			*(int*) (((ENTITY_SLOT*) gm_EntitySlotTable)[i].character_instance.p + 0x2c) ==
				((BUILDING_RECORD*) ((ENTITY_SLOT*) gm_EntitySlotTable)[i].home_building.p)->entity_id.s32 &&
			(((ENTITY_SLOT*) gm_EntitySlotTable)[i].f_17c.p == 0 ||
			 *(unsigned char*) ((ENTITY_SLOT*) gm_EntitySlotTable)[i].f_17c.p != 0x28) &&
			(!action_found || meister != &((ENTITY_SLOT*) gm_EntitySlotTable)[i])) {
			he_AssignActionSlot(
				((BUILDING_RECORD*) meister->home_building.p),
				0,
				((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_index.u16,
				0
			);
			request.workers++;
		}
	}
	if (ai_MeisterDebugState.owner == meister->home_building.p) {
		ai_MeisterDebugState.helper_count = request.workers;
	}
	request.jobs = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].flags & 8) {
			request.jobs++;
		}
		if ((ai_ProductionGoodsPlans[i].flags & 0x10) &&
			(((BUILDING_PROTOTYPE*) lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8].category) !=
				0xb) {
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
	if ((((BUILDING_PROTOTYPE*) lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8].category) ==
		0xb) {
		if ((unsigned short) gm_GameTime.b % 2 == 0) {
			meister->f_1b4.s32 &= ~0x20;
		}
		else if ((meister->f_1b4.s32 & 0x20) == 0) {
			scene = INTERIOR(init_AllocateGebaeudeSceneSlot(meister->home_building.p));
			if (scene == 0) {
				return;
			}
			plant_map = ((BUILDING_RECORD*) meister->home_building.p)->plant_map.s32;
			for (i = 0; i < 8; i++) {
				if (strstr(scene->layers[i], "PFLANZBAR")) {
					layer = i;
				}
			}
			for (i = 0; i < ai_ProductionGoodsCount * 4; i++) {
				room = gm_RandomMod(ai_ProductionGoodsCount);
				if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[room].goods_id]).kind == 0x17) {
					break;
				}
			}
			if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[room].goods_id]).kind == 0x17) {
				plant = (PLANT_INFO_VIEW*) plt_FindPlantInfo(ai_ProductionGoodsPlans[room].goods_id);
				planted = 0;
				for (i = 0; planted < 4 && i < scene->size; i++) {
					for (j = 0; planted < 4 && j < scene->size; j++) {
						if (scene->tiles[i * scene->size + j] == layer &&
							plt_CheckZoneAvailability(plant_map, j, i, plant->footprint_width.u8)) {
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

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((ai_ProductionGoodsPlans[i].flags & 0x10) &&
			(((BUILDING_PROTOTYPE*) lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8].category) !=
				0xb) {
			request.kind = 8;
			request.rec = &ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction(&request);
		}
		if (ai_ProductionGoodsPlans[i].flags & 8) {
			if ((((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]).kind == 0x17) {
				if ((((BUILDING_PROTOTYPE*) lpGebaeudePROT)[((BUILDING_RECORD*) meister->home_building.p)->type.u8]
						 .category) != 0xb) {
					request.kind = 3;
					request.rec = &ai_ProductionGoodsPlans[i];
					ai_DispatchMeisterAction(&request);
					if (ai_MeisterDebugState.owner == meister->home_building.p &&
						ai_MeisterDebugState.dispatched_count < 4) {
						*(
							 PRODUCTION_GOODS_RECORD*
						) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] = *request.rec;
						ai_MeisterDebugState.dispatched_count++;
					}
				}
				else {
					request.kind = 0x28;
					request.rec = &ai_ProductionGoodsPlans[i];
					ai_DispatchMeisterAction(&request);
					if (ai_MeisterDebugState.owner == meister->home_building.p &&
						ai_MeisterDebugState.dispatched_count < 4) {
						*(
							 PRODUCTION_GOODS_RECORD*
						) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] = *request.rec;
						ai_MeisterDebugState.dispatched_count++;
					}
				}
			}
			else {
				request.kind = 4;
				request.rec = &ai_ProductionGoodsPlans[i];
				ai_DispatchMeisterAction(&request);
				if (ai_MeisterDebugState.owner == meister->home_building.p &&
					ai_MeisterDebugState.dispatched_count < 4) {
					*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] =
						*request.rec;
					ai_MeisterDebugState.dispatched_count++;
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
#define ENTITY_TABLE g_slot_table
#define ENTITY_TABLE_BASE ((int) g_slot_table)
#else
#define ENTITY_TABLE gm_EntitySlotTable
#define ENTITY_TABLE_BASE ((int) gm_EntitySlotTable)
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
	pos14_7f4c00 when;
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
void ai_CalcMeisterWache(Master47de* master)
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

	res = gm_QueryEntities(*(int*) (((ENTITY_SLOT*) master)->home_building.s32 + 0x5d), 2, 6, 0, 0x2a);
	if (res != 0) {
		ai_ProductionGoodsCount = 0;
		ai_ResourceRequestCount = 0;
		ai_CollectGoodsResources((char*) master, res);
		ai_PlanMeisterSupplies(
			(char*) master,
			(unsigned int) res,
			*(int*) (((ENTITY_SLOT*) master)->home_building.s32 + 0x39)
		);
		ai_ArmMeisterWorkers((char*) master, res);
		ai_MeisterCollectTrans((char*) master);
		ai_MeisterTrade((char*) master, res);
	}
	ai_ManageMeisterWorkers((char*) master);
	gm_TryAutoUpgradeBuildingSlots(res, (char*) master, 10);
	ai_RequestAusbauUpgrade(res, (char*) master, 10);
	ai_UpgradeMasterBuilding((char*) master);
	ai_PickWorkersForTraining((char*) master);
	ai_PostWorkerTraining((char*) master);
	if (((unsigned short) gm_GameTime.b <= 6) ||
		((((ENTITY_SLOT*) master)->entity_id.s32 + (unsigned int) (unsigned short) gm_GameTime.b) % 3 != 0)) {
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
	if (ai_MeisterDebugState.owner == ((ENTITY_SLOT*) master)->home_building.s32) {
		ai_MeisterHelperCount = count;
		if (((ENTITY_SLOT*) master)->ai_target_entity_id != -1) {
			ai_MeisterAssignedEntityId = (int) gm_SearchTable67(((ENTITY_SLOT*) master)->ai_target_entity_id);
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
		action = (gm_RandomFloat01() > 0.85 && count >= 3 && gm_GameTime.a >= (7 - gm_DifficultyLevel))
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
		quarter = (char*) ((int) gm_CrimeGrid);
		coord_y = 8;
		row = quarter;
		coord_x = 8;
		for (; (int) row < (((int) gm_CrimeGrid) + 0xc0); row += 0x18) {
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
				gm_PosToStatsGrid(*(int*) (building + 0x61) + 0x4c, &coord_y, &coord_x) != 0 &&
				quarter == (char*) ((coord_y * 8 + coord_x) * 0x18 + ((int) gm_CrimeGrid))) {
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
			msg.when.a = gm_GameTime.a;
			msg.when.b = gm_GameTime.b;
			msg.when.c = gm_GameTime.c;
			msg.when.d = gm_GameTime.d;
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
		quarter = (char*) ((int) gm_CrimeGrid);
		coord_y = 8;
		row = quarter;
		coord_x = 8;
		for (; (int) row < (((int) gm_CrimeGrid) + 0xc0); row += 0x18) {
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
				gm_PosToStatsGrid(*(int*) (building + 0x61) + 0x4c, &coord_y, &coord_x) != 0 &&
				quarter == (char*) ((coord_y * 8 + coord_x) * 0x18 + ((int) gm_CrimeGrid))) {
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
			msg.when.a = gm_GameTime.a;
			msg.when.b = gm_GameTime.b;
			msg.when.c = gm_GameTime.c;
			msg.when.d = gm_GameTime.d;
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
		msg.when.a = gm_GameTime.a;
		msg.when.b = gm_GameTime.b;
		msg.when.c = gm_GameTime.c;
		msg.when.d = gm_GameTime.d;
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
	int a;
	int b;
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
		b = n;
		row = (unsigned short*) ((int) gm_CrimeGrid + 0x2);
		a = n;
#else
		a = n;
		row = (unsigned short*) ((int) gm_CrimeGrid + 0x2);
		b = n;
#endif
		for (; (int) row < ((int) gm_CrimeGrid + 0xc2); row += 12) {
			for (n = 8, pc = row; n != 0; n--, pc += 96) {
				/* pc walks the supply words; demand is pc[-1] */
				v = (float) pc[-1] * 0.125f + pc[0];
				/* native compares as !(fmax > v) (C3|C0 test), not the
				   NaN-safe <= form */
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
		for (p = (char*) g_entity_ptr; n != 0; n--, p += 0xa9) {
			if (*(unsigned char*) p == 0) {
				continue;
			}
			kind = (unsigned char*) g_entity_type_table + *(unsigned char*) p + *(unsigned char*) p * 0x24c;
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
			if (*(int*) (p + 0x61) != 0 && gm_PosToStatsGrid(*(int*) (p + 0x61) + 0x4c, &a, &b) != 0) {
				r = (b + a * 8) * 0x18;
				w = 1.0f - ((float) *(unsigned short*) ((char*) &gm_CrimeGrid[0] + r) * 0.125f +
							*(unsigned short*) (((int) gm_CrimeGrid + 0x2) + r)) /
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
	kind = (unsigned char*) g_entity_type_table + *(unsigned char*) cand + *(unsigned char*) cand * 0x24c;
	if (*kind != 0x13 && *kind != 4 && *kind != 0x10) {
	ret0:
		return 0;
	}
	for (q = gm_QueryEntities(*(int*) (attackerRec->home_building.p + 0x5d), 1, 0, 0xca); q != 0;
		 q = gm_NextEntityQueryMatch()) {
		if (*(int*) (q + 0x2a) == *(int*) (cand + 1)) {
			if (*(unsigned char*) (q + 0x37) < (gm_RandomMod(0x32) & 0xffff) + 0x32) {
				break;
			}
			if (free_hits >= 3) {
				for (t = he_StartHandlungSearch(2, 0, 0x40, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
					 t = he_fn_Handlung()) {
					if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
						break;
					}
				}
				if (t == 0) {
					for (t = he_StartHandlungSearch(2, 0, 0x3f, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
						 t = he_fn_Handlung()) {
						if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
							break;
						}
					}
				}
				if (t == 0) {
					for (t = he_StartHandlungSearch(2, 0, 0x49, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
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
					*(int*) (msg + 8) =
						*(int*) (gm_EntityIdField + *(unsigned short*) (attackerRec->home_building.p + 0x27) * 0x21c);
					*(int*) (msg + 0xc) = *(int*) (attackerRec->home_building.p + 1);
					*(int*) (msg + 0x28) = *(int*) &gm_GameTime;
					*(int*) (msg + 0x2c) = gm_GameTime.b;
					*(int*) (msg + 0x30) = gm_GameTime.c;
					*(short*) (msg + 0x34) = gm_GameTime.d;
					msg[0x36] = 1;
					*(int*) (msg + 0x58) = *(int*) (cand + 1);
					*(int*) (msg + 0x5c) = *(int*) (attackerRec->home_building.p + 1);
					n = free_hits < 8 ? free_hits : 8;
					i = 0;
					if (n > 0) {
						rec = gm_EntitySlotTable;
						do {
							if ((int) (rec + 0x165) >= ((int) g_entity_base + 0x165)) {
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
	for (t = he_StartHandlungSearch(2, 0, 0x40, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
		 t = he_fn_Handlung()) {
		if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
			break;
		}
	}
	if (t == 0) {
		for (t = he_StartHandlungSearch(2, 0, 0x3f, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
			 t = he_fn_Handlung()) {
			if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
				break;
			}
		}
		if (t == 0) {
			for (t = he_StartHandlungSearch(2, 0, 0x49, 3, *(int*) (attackerRec->home_building.p + 1)); t != 0;
				 t = he_fn_Handlung()) {
				if (*(int*) (t + 0xac) == *(int*) (cand + 1)) {
					break;
				}
			}
			if (t == 0) {
				sprintf(buf, "ai_CalcAngriff(): Meister %s spioniert bei '%s'", attackerName, cand + 5);
				memset(msg, 0, sizeof(msg));
				msg[4] = 0x40;
				*(int*) (msg + 8) =
					*(int*) (gm_EntityIdField + *(unsigned short*) (attackerRec->home_building.p + 0x27) * 0x21c);
				*(int*) (msg + 0xc) = *(int*) (attackerRec->home_building.p + 1);
				*(int*) (msg + 0x28) = *(int*) &gm_GameTime;
				*(int*) (msg + 0x2c) = gm_GameTime.b;
				*(int*) (msg + 0x30) = gm_GameTime.c;
				*(short*) (msg + 0x34) = gm_GameTime.d;
				msg[0x36] = 1;
				*(int*) (msg + 0x58) = *(int*) (cand + 1);
				*(int*) (msg + 0x5c) = *(int*) (attackerRec->home_building.p + 1);
				n = free_hits < 8 ? free_hits : 8;
				i = 0;
				if (n > 0) {
					rec = gm_EntitySlotTable;
					do {
						if ((int) (rec + 0x165) >= ((int) g_entity_base + 0x165)) {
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
