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
/* clang-format on */

/* External globals */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
extern unsigned char* lpGebaeudeINST;
extern unsigned short* lpObjekteINST;
#endif
extern CRIME_GRID_CELL gm_CrimeGrid[9][8];
extern char* cm_PacketDeltaBase;
extern char d3_Universes[];
extern float g_100b0e0;
extern int g_100b0f4;
extern char g_100b100[];
extern float g_100d0f4;
extern int g_100d10c;
extern int g_100e724;
extern int ai_WeaponGoodsId1;
extern int g_7f4c06;
extern unsigned char g_entity_base[];
extern unsigned char* g_entity_ptr;
extern char* g_entity_type_table;
extern unsigned char g_slot_table[];
extern char* gm_CityEntity;
extern pos14_7f4c00 gm_GameTime;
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
void ai_PlanResourceRestock(int building, void* pkt);
void ai_ClearUnusedPlannedStorage(void* x);
void ai_UpdateMeisterBuilding(Master47de* master);
void ai_StartMeisterProduction(Master47de* master);
void ai_RunResourceMaster(ENTITY_SLOT* meister);
void ai_CalcMeisterWache(Master47de* master);
int ai_CalcAngriff(ENTITY_SLOT* attackerRec, int free_hits);
void ai_CalcMeisterDiebe(ENTITY_SLOT* meister);
void ai_CalcMeisterRaeuber(Master47de* master);
void ai_CalcMeisterBank(Master47de* master);
void ai_CalcMeisterLager(char* meister);
void ai_StartGrabpflege(char* obj);
void ai_PlanMasterProduction(Master47de* master);
void ai_RunWorkshopMaster(Master47de* master);
void ai_CollectBuildingGoodsPlan(ENTITY_SLOT* entity, OBJECT_INSTANCE* prod, char* craft);
void ai_CollectGoodsResources(ENTITY_SLOT* a, char* b);
void ai_BuildFernTradeLists(void* actorArg, char* buildingPtr, int skipSell);
void ai_CalcProductionGoodProfit(PRODUCTION_GOODS_RECORD* good);
int ai_CanProduceGood(char* building, int* goods_plan, int stock_only);
int ai_PlanGoodIngredients(char* actor, int* goodsPlan);
void ai_PlanMeisterSupplies(ENTITY_RECORD* entity, unsigned int unused, int budget);
void ai_ManageMeisterWorkers(ENTITY_SLOT* meister);
void ai_TryHireWorker(ENTITY_SLOT* e);
void ai_UpgradeMasterBuilding(ENTITY_SLOT* actor);
void gm_TryAutoUpgradeBuildingSlots(char* building, ENTITY_SLOT* owner, int chance);
void ai_RequestAusbauUpgrade(char* slot, ENTITY_SLOT* entity, int chance);
void ai_CountProductionGoodsKinds(int* ca, int* cb, PRODUCTION_GOODS_RECORD* n);
void ai_CancelBlockedActions(ENTITY_SLOT* workshop_entity, int action_kind);
void ai_DispatchMeisterAction(int* actionCtx_);
void ai_PostWorkerTraining(struct WORKER_RECOVERY_UNIT* meister);
void ai_SendAction0x8f(char* e);
void ai_ArmMeisterWorkers(char* meister_entity, char* supply_slot);
void ai_MeisterCollectTrans(ENTITY_SLOT* e);
void ai_RepairMeisterObjects(ENTITY_SLOT* e);
int ai_MeisterTrade(ENTITY_SLOT* besitzer, OBJECT_INSTANCE* anfrage);

/* ================================================================ */
/* [13] ai_StartGrabpflege.c (0x004831f0) */
/* ================================================================ */
#define GRABPFLEGE_OWNER_FIELD ((int) gm_EntityIdField)
#define GRABPFLEGE_TABLE_END ((int) (gm_EntityIdField + 0x65578))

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

	mode = gm_GameTime.b;
	if ((short) mode != 7 && (short) mode != 0xc && (short) mode != 0x12) {
		((ENTITY_SLOT*) obj)->f_1b4.s32 &= ~0x800;
		return;
	}
	if (((ENTITY_SLOT*) obj)->f_1b4.s32 & 0x800) {
		return;
	}
	((ENTITY_SLOT*) obj)->f_1b4.s32 |= 0x800;
	if (he_StartHandlungSearch(2, 0, 0x8d, 3, *(int*) ((char*) ((ENTITY_SLOT*) obj)->home_building.s32 + 1)) != 0) {
		return;
	}
	e = (char*) gv_FindLowestCostSlot((char*) ((ENTITY_SLOT*) obj)->home_building.s32, (gm_RandomMod(0x40) + 0x80));
	if (e == 0) {
		return;
	}
	found = 0;
	p = (ENTITY_RECORD*) gm_EntitySlotTable;
	while (found == 0) {
		if ((int) &p->unk_17c >= GRABPFLEGE_TABLE_END) {
			break;
		}
		if (p->entity_index != 0xffff) {
			parent = p->home_building_ptr;
			if (parent == (char*) ((ENTITY_SLOT*) obj)->home_building.s32) {
				if (p->role_flags[0] != 0) {
					q = *(char**) p->unk_17c;
					if (q == 0 || *(unsigned char*) q == 4 || *(unsigned char*) q == 0x8c) {
						r = *(char**) (p->unk_17c + 8);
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
			((HE_MESSAGE_HEADER*) s)->f_8.s32 = *(int*) (c->slot_index.u16 * 0x21c + GRABPFLEGE_OWNER_FIELD);
			((HE_MESSAGE_HEADER*) s)->f_c.s32 = c->entity_id.s32;
			((HE_MESSAGE_HEADER*) s)->game_time = gm_GameTime.a;
			((HE_MESSAGE_HEADER*) s)->game_time_hour.s32 = gm_GameTime.b;
			((HE_MESSAGE_HEADER*) s)->game_time_slice = gm_GameTime.c;
			((HE_MESSAGE_HEADER*) s)->game_time_tail.u16 = gm_GameTime.d;
			s[0x36] = 1;
			*(int*) (s + 0x5c) = *(int*) e;
			s[0x60] = gm_GetEntitySlotIndex((int) c->f_65.p, e);
			((HE_MESSAGE_HEADER*) s)->f_38 = *(int*) (found + 4);
			cm_SendCopyEntityData((int) s);
		}
	}
}

#undef GRABPFLEGE_OWNER_FIELD
#undef GRABPFLEGE_TABLE_END

/* ================================================================ */
/* [14] gm_UpdateWorkerArrival.c (0x004833a0) */
/* ================================================================ */
typedef struct Ent4833a0 {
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
} Ent4833a0;
/* SIZE 0x21c */

/* ADDRESS: GOLDTL 0x004833a0 */
/* ADDRESS: GOLDDETL 0x00472350 */
/* ADDRESS: GOLDDE 0x00483ee0 */
void ai_ClearWorkerAiFlag(Ent4833a0* entity)
{
	Ent4833a0* found;
	int i;

	found = 0;
	if ((*(short*) &gm_GameTimeHour) != 7 && (*(short*) &gm_GameTimeHour) != 0xc &&
		(*(short*) &gm_GameTimeHour) != 0x12) {
		entity->flags &= ~0x1000;
		return;
	}
	if (entity->flags & 0x1000) {
		return;
	}
	entity->flags |= 0x1000;
	for (i = 0; found == 0 && i < 768; i++) {
		if (((Ent4833a0*) gm_EntitySlotTable)[i].id != 0xffff &&
			((Ent4833a0*) gm_EntitySlotTable)[i].home == entity->home &&
			((Ent4833a0*) gm_EntitySlotTable)[i].role == 0x1c && ((Ent4833a0*) gm_EntitySlotTable)[i].kind == 0x14 &&
			(((Ent4833a0*) gm_EntitySlotTable)[i].flags & 1) && ((Ent4833a0*) gm_EntitySlotTable)[i].job &&
			*(int*) (((Ent4833a0*) gm_EntitySlotTable)[i].job + 0x2c) ==
				*(int*) (((Ent4833a0*) gm_EntitySlotTable)[i].home + 1)) {
			found = &((Ent4833a0*) gm_EntitySlotTable)[i];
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
	ai_CollectBuildingGoodsPlan((ENTITY_SLOT*) e, (OBJECT_INSTANCE*) rec0, (char*) rec1);
	ai_TryHireWorker((ENTITY_SLOT*) e);
	gm_TryAutoUpgradeBuildingSlots((char*) rec1, (ENTITY_SLOT*) e, 0x4b);
	ai_RequestAusbauUpgrade((char*) rec1, (ENTITY_SLOT*) e, 0x19);
	ai_UpgradeMasterBuilding((ENTITY_SLOT*) e);
	ai_FlagWorkerTrainingNeeded((int) e);
	ai_SendAction0x8f((char*) e);
	ai_ClearWorkerAiFlag((Ent4833a0*) e);
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == e->f_1bc) {
				if (ai_ProductionGoodsPlans[i].capacity >= PROT(ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[i]);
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
					ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[i]);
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
						(res = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id)) != 0 &&
						gm_eval_SlotVoll((void*) res, ai_ProductionGoodsPlans[i].goods_id, 1000000) >=
							PROT(ai_ProductionGoodsPlans[i].goods_id).value_036 + ai_ProductionGoodsPlans[i].stock) {
						if (ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[i], 1) == 0) {
							if (ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[i], 0) != 0) {
								ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[i]);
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
							ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[i]);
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
		r = gm_RandomMod(0x20);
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
			ai_ProductionGoodsPlans[order[i]].capacity >= PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 &&
			(res = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id)) != 0 &&
			gm_eval_SlotVoll((void*) res, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) >=
				PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 + ai_ProductionGoodsPlans[order[i]].stock &&
			ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[order[i]], 1) != 0) {
			ai_ProductionGoodsPlans[order[i]].flags |= 8;
			ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[order[i]]);
			e->f_1bc = (unsigned short) ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(msg, "Produktion von %s starten", (char*) &PROT(ai_ProductionGoodsPlans[order[i]].goods_id) + 1);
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
			ai_ProductionGoodsPlans[order[i]].capacity >= PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 &&
			(res = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[order[i]].goods_id)) != 0 &&
			gm_eval_SlotVoll((void*) res, ai_ProductionGoodsPlans[order[i]].goods_id, 1000000) >=
				PROT(ai_ProductionGoodsPlans[order[i]].goods_id).value_036 + ai_ProductionGoodsPlans[order[i]].stock &&
			ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[order[i]], 0) != 0) {
			ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[order[i]]);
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
	ai_ClearUnusedPlannedStorage((void*) rec1);
	ai_PlanResourceRestock((int) e, (void*) rec1);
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
	if (ai_MeisterDebugState.owner == e->home_building.p) {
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
	ai_CancelBlockedActions((ENTITY_SLOT*) e, 4);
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
			((void (*)(int, int, int, int))
				 he_AssignActionSlot)(e->home_building.s32, 0, *(unsigned short*) &gm_EntitySlotTable[i * 0x21c], 0);
			arg.available_slot_count++;
		}
	}
	if (ai_MeisterDebugState.owner == e->home_building.p) {
		ai_MeisterDebugState.helper_count = arg.available_slot_count;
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
		ai_MeisterCollectTrans((ENTITY_SLOT*) e);
		ai_MeisterTrade((ENTITY_SLOT*) e, (OBJECT_INSTANCE*) rec1);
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
				ai_DispatchMeisterAction((int*) &arg);
				if (ai_MeisterDebugState.owner == e->home_building.p && ai_MeisterDebugState.dispatched_count < 4) {
					*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] =
						*arg.goods_plan;
					ai_MeisterDebugState.dispatched_count++;
				}
			}
		}
		else if ((ai_ProductionGoodsPlans[i].flags & 8) != 0) {
			arg.action_type = 4;
			arg.goods_plan = &ai_ProductionGoodsPlans[i];
			ai_DispatchMeisterAction((int*) &arg);
			if (ai_MeisterDebugState.owner == e->home_building.p && ai_MeisterDebugState.dispatched_count < 4) {
				*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] =
					*arg.goods_plan;
				ai_MeisterDebugState.dispatched_count++;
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

extern char* lpObjektePROT; /* entity type table, entry stride 0x41 */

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
	return ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[n], stock_only);
}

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
	ai_CollectBuildingGoodsPlan((ENTITY_SLOT*) e, (OBJECT_INSTANCE*) rec, (char*) stk);
	ai_ManageMeisterWorkers((ENTITY_SLOT*) e);
	gm_TryAutoUpgradeBuildingSlots((char*) stk, (ENTITY_SLOT*) e, 0x4b);
	ai_RequestAusbauUpgrade((char*) stk, (ENTITY_SLOT*) e, 0x19);
	ai_UpgradeMasterBuilding((ENTITY_SLOT*) e);

	found = 0;
	if (gm_GameTimeHour != 8 && gm_GameTimeHour != 0xd) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (ai_ProductionGoodsPlans[i].goods_id == e->item) {
				if (ai_ProductionGoodsPlans[i].capacity >= PROTO(ai_ProductionGoodsPlans[i].goods_id).value_036 &&
					ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[i]);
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
					ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[i], 1) != 0) {
					ai_ProductionGoodsPlans[i].flags |= 8;
					ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[i]);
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
					if (ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[i], 1) == 0) {
						if (ai_CanProduceGood((char*) e, (int*) &ai_ProductionGoodsPlans[i], 0) != 0) {
							ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[i]);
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
						ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[i]);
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
		r = gm_RandomMod(0x20);
		t = order[i];
		order[i] = order[r];
		order[r] = t;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (can_start(e, stk, order[i], 1) != 0) {
			ai_ProductionGoodsPlans[order[i]].flags |= 8;
			ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[order[i]]);
			e->item = ai_ProductionGoodsPlans[order[i]].goods_id;
			sprintf(msg, "Produktion von %s starten", type_entry(ai_ProductionGoodsPlans[order[i]].goods_id) + 1);
			goto after_start;
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (can_start(e, stk, order[i], 0) != 0) {
			ai_PlanGoodIngredients((char*) e, (int*) &ai_ProductionGoodsPlans[order[i]]);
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
	ai_ClearUnusedPlannedStorage((void*) stk);
	ai_PlanResourceRestock((int) e, (void*) stk);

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

	ai_CancelBlockedActions((ENTITY_SLOT*) e, 4);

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
					ai_DispatchMeisterAction((int*) &plan);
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
				ai_DispatchMeisterAction((int*) &plan);
				if (ai_MeisterDebugState.owner == (char*) e->root && ai_MeisterDebugState.dispatched_count < 4) {
					*(PRODUCTION_GOODS_RECORD*) ai_MeisterDebugState.dispatched[ai_MeisterDebugState.dispatched_count] =
						*(PRODUCTION_GOODS_RECORD*) plan.entry;
					ai_MeisterDebugState.dispatched_count++;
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

int gm_CalcEntityInventoryStats(void*, void*);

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

	ai_ProductionGoodsCount = 0;
	goodsSlot = gm_QueryEntities(prod->children, 1, 5);
	while (goodsSlot != 0) {
		if (((OBJECT_INSTANCE*) goodsSlot)->quantity > 1 && ai_ProductionGoodsCount < 0x20) {
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].goods_id = ((OBJECT_INSTANCE*) goodsSlot)->type.u16;
			for (j = 0; j < 4; j++) {
				ai_ProductionGoodsPlans[ai_ProductionGoodsCount].building_indices[j] = -1;
			}
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_1 = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_2 = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].value = -1.0e10f;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].amount = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].stock = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].capacity = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].unk_44 = 0;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].plan_index = 0x21;
			ai_ProductionGoodsPlans[ai_ProductionGoodsCount].flags = 0;
			ai_ProductionGoodsCount++;
		}
		goodsSlot = gm_NextEntityQueryMatch();
	}

	ai_ResourceRequestCount = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		for (j = 0; j < 4; j++) {
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].ingredient_ids[j] != 0) {
				for (k = 0; k < ai_ResourceRequestCount; k++) {
					if (ai_ResourceRequests[k].goods_id ==
						((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].ingredient_ids[j]) {
						ai_ProductionGoodsPlans[i].building_indices[j] = k;
						break;
					}
				}
				if (ai_ProductionGoodsPlans[i].building_indices[j] == -1) {
					if (ai_ResourceRequestCount >= 0x80) {
						return;
					}
					ai_ResourceRequests[ai_ResourceRequestCount].goods_id =
						((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].ingredient_ids[j];
					ai_ResourceRequests[ai_ResourceRequestCount].parent_index = -1;
					ai_ResourceRequests[ai_ResourceRequestCount].supplier = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].unk_10 = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].requested = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].unk_18 = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].price = -1.0e10f;
					ai_ResourceRequests[ai_ResourceRequestCount].allocated = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].stock = 0;
					ai_ResourceRequests[ai_ResourceRequestCount].state_30 = 0x21;
					ai_ResourceRequests[ai_ResourceRequestCount].flags = 0;
					ai_ProductionGoodsPlans[i].building_indices[j] = ai_ResourceRequestCount;
					ai_ResourceRequestCount++;
				}
			}
		}
	}

	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 0xe || kind == 8 || kind == 0x20) {
		for (i = 0; i < ai_ResourceRequestCount; i++) {
			if (ai_ResourceRequests[i].goods_id == 0x1c7 || ai_ResourceRequests[i].goods_id == 0x1c4 ||
				ai_ResourceRequests[i].goods_id == 0x1c5 || ai_ResourceRequests[i].goods_id == 0x1c6 ||
				ai_ResourceRequests[i].goods_id == 0x2af || ai_ResourceRequests[i].goods_id == 0x2b0) {
				ai_ResourceRequests[i].flags |= 0x24;
				for (k = 0; k < ai_ProductionGoodsCount; k++) {
					if (ai_ProductionGoodsPlans[k].goods_id == ai_ResourceRequests[i].goods_id) {
						ai_ProductionGoodsPlans[k].flags |= 0x24;
						break;
					}
				}
				if (k < ai_ProductionGoodsCount) {
					goto next_resource;
				}
				if (k >= ai_ProductionGoodsCount) {
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].goods_id = ai_ResourceRequests[i].goods_id;
					for (j = 0; j < 4; j++) {
						ai_ProductionGoodsPlans[ai_ProductionGoodsCount].building_indices[j] = -1;
					}
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_1 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_2 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].value = -1.0e10f;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].amount = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].stock = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].capacity = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].unk_44 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].plan_index = 0x21;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].flags = 0x24;
					ai_ProductionGoodsCount = ai_ProductionGoodsCount + 1;
					goto next_resource;
				}
			}
			if (ai_ResourceRequests[i].goods_id == 0x1c1 || ai_ResourceRequests[i].goods_id == 0x1c2 ||
				ai_ResourceRequests[i].goods_id == 0x1c3) {
				ai_ResourceRequests[i].flags |= 0x204;
				for (k = 0; k < ai_ProductionGoodsCount; k++) {
					if (ai_ProductionGoodsPlans[k].goods_id == ai_ResourceRequests[i].goods_id) {
						ai_ProductionGoodsPlans[k].flags |= 0x204;
						break;
					}
				}
				if (k >= ai_ProductionGoodsCount) {
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].goods_id = ai_ResourceRequests[i].goods_id;
					for (j = 0; j < 4; j++) {
						ai_ProductionGoodsPlans[ai_ProductionGoodsCount].building_indices[j] = -1;
					}
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_1 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_2 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].value = -1.0e10f;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].amount = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].stock = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].capacity = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].unk_44 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].plan_index = 0x21;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].flags = 0x204;
					ai_ProductionGoodsCount = ai_ProductionGoodsCount + 1;
				next_resource:;
				}
			}
		}
	}

	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 0x1d || kind == 0x1f) {
		for (i = 0; i < ai_ResourceRequestCount; i++) {
			if (ai_ResourceRequests[i].goods_id == 0x225 || ai_ResourceRequests[i].goods_id == 0x226 ||
				ai_ResourceRequests[i].goods_id == 0x227 || ai_ResourceRequests[i].goods_id == 0x293 ||
				ai_ResourceRequests[i].goods_id == 0x294 || ai_ResourceRequests[i].goods_id == 0x295) {
				ai_ResourceRequests[i].flags |= 0x404;
				for (k = 0; k < ai_ProductionGoodsCount; k++) {
					if (ai_ProductionGoodsPlans[k].goods_id == ai_ResourceRequests[i].goods_id) {
						ai_ProductionGoodsPlans[k].flags |= 0x404;
						break;
					}
				}
				if (k >= ai_ProductionGoodsCount) {
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].goods_id = ai_ResourceRequests[i].goods_id;
					for (j = 0; j < 4; j++) {
						ai_ProductionGoodsPlans[ai_ProductionGoodsCount].building_indices[j] = -1;
					}
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_1 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].min_2 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].value = -1.0e10f;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].amount = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].stock = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].capacity = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].unk_44 = 0;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].plan_index = 0x21;
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].flags = 0x404;
					ai_ProductionGoodsCount = ai_ProductionGoodsCount + 1;
				}
			}
		}
	}

	for (i = 0; i < ai_ResourceRequestCount; i++) {
		for (k = 0; k < ai_ProductionGoodsCount; k++) {
			if (ai_ResourceRequests[i].goods_id == ai_ProductionGoodsPlans[k].goods_id) {
				ai_ResourceRequests[i].parent_index = k;
				break;
			}
		}
	}

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		goodsSlot = gm_QueryEntities(((OBJECT_INSTANCE*) craft)->children, 1, 0, ai_ProductionGoodsPlans[i].goods_id);
		if (goodsSlot == 0) {
			ai_ProductionGoodsPlans[i].stock = 0;
		}
		else {
			ai_ProductionGoodsPlans[i].stock = gm_GetMsgField(craft, goodsSlot);
		}
		ai_ProductionGoodsPlans[i].capacity = gm_eval_SlotVoll(craft, ai_ProductionGoodsPlans[i].goods_id, 0xf4240);
	}

	for (i = 0; i < ai_ResourceRequestCount; i++) {
		goodsSlot = gm_QueryEntities(((OBJECT_INSTANCE*) craft)->children, 1, 0, ai_ResourceRequests[i].goods_id);
		if (goodsSlot == 0) {
			ai_ResourceRequests[i].stock = 0;
		}
		else {
			ai_ResourceRequests[i].stock = gm_GetMsgField(craft, goodsSlot);
			if (ai_ResourceRequests[i].stock == 0) {
				cm_RequestClearLagerslot(((OBJECT_INSTANCE*) craft)->entity_id.s32, ai_ResourceRequests[i].goods_id);
			}
		}
		ai_ResourceRequests[i].capacity = gm_eval_SlotVoll(craft, ai_ResourceRequests[i].goods_id, 0xf4240);
	}

	for (action = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (entity->home_building.p + 1)); action != 0;
		 action = he_fn_Handlung()) {
		actor = gm_FindRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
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
			for (j = 0; j < ai_ProductionGoodsCount; j++) {
				if (id == ai_ProductionGoodsPlans[j].goods_id) {
					ai_ProductionGoodsPlans[j].amount += st.quantities[i];
				}
			}
			for (j = 0; j < ai_ResourceRequestCount; j++) {
				if (id == ai_ResourceRequests[j].goods_id) {
					ai_ResourceRequests[j].allocated += st.quantities[i];
				}
			}
		}
		for (j = 0; j < 3; j++) {
			if (((unsigned short*) (action + 0xd6))[j] != 0) {
				for (i = 0; i < ai_ProductionGoodsCount; i++) {
					if (((unsigned short*) (action + 0xd6))[j] == ai_ProductionGoodsPlans[i].goods_id) {
						ai_ProductionGoodsPlans[i].amount += ((int*) (action + 0xdc))[j];
					}
				}
				for (i = 0; i < ai_ResourceRequestCount; i++) {
					if (((unsigned short*) (action + 0xd6))[j] == ai_ResourceRequests[i].goods_id) {
						ai_ResourceRequests[i].allocated += ((int*) (action + 0xdc))[j];
					}
				}
			}
		}
	}

	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 8 || kind == 0xe) {
		for (action = he_StartHandlungSearch(2, 0, 0x14, 3, *(int*) (entity->home_building.p + 1)); action != 0;
			 action = he_fn_Handlung()) {
			for (i = 0; i < ai_ResourceRequestCount; i++) {
				if (ai_ResourceRequests[i].goods_id != (int) *(unsigned short*) (action + 0xae)) {
					continue;
				}
				ai_ResourceRequests[i].allocated =
					(((float) gm_GetBuildingTechEffect(entity->home_building.p, 0xb, 1) * 0.01f + 1.0f) * 7.5f +
					 (float) ai_ResourceRequests[i].allocated);
			}
		}
	}

	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 8) {
		for (action = he_StartHandlungSearch(2, 0, 0x15, 3, *(int*) (entity->home_building.p + 1)); action != 0;
			 action = he_fn_Handlung()) {
			for (i = 0; i < ai_ResourceRequestCount; i++) {
				if (ai_ResourceRequests[i].goods_id != (int) *(unsigned short*) (action + 0xae)) {
					continue;
				}
				ai_ResourceRequests[i].allocated =
					(((float) gm_GetBuildingTechEffect(entity->home_building.p, 0xb, 1) * 0.01f + 1.0f) * 7.5f +
					 (float) ai_ResourceRequests[i].allocated);
			}
		}
	}

	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity->home_building.p].category;
	if (kind == 0x1d || kind == 0x1f) {
		for (action = he_StartHandlungSearch(2, 0, 0x8c, 3, *(int*) (entity->home_building.p + 1)); action != 0;
			 action = he_fn_Handlung()) {
			for (i = 0; i < ai_ResourceRequestCount; i++) {
				if (ai_ResourceRequests[i].goods_id != (int) ((HE_ACTION_RECORD*) action)->f_ac.u16) {
					continue;
				}
				ai_ResourceRequests[i].allocated =
					(((float) gm_GetBuildingTechEffect(entity->home_building.p, 0xb, 1) * 0.01f + 1.0f) * 7.5f +
					 (float) ai_ResourceRequests[i].allocated);
			}
		}
	}

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		ai_CalcProductionGoodProfit(&ai_ProductionGoodsPlans[i]);
	}

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		for (j = i; j < ai_ProductionGoodsCount; j++) {
			if (ai_ProductionGoodsPlans[i].slope < ai_ProductionGoodsPlans[j].slope) {
				tmp = ai_ProductionGoodsPlans[i];
				ai_ProductionGoodsPlans[i] = ai_ProductionGoodsPlans[j];
				ai_ProductionGoodsPlans[j] = tmp;
			}
		}
	}

	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if (ai_ResourceRequests[i].parent_index != -1) {
			for (j = 0; j < ai_ProductionGoodsCount; j++) {
				if (ai_ResourceRequests[i].goods_id == ai_ProductionGoodsPlans[j].goods_id) {
					ai_ResourceRequests[i].flags |= 0x40;
					ai_ProductionGoodsPlans[j].flags |= 0x40;
					ai_ResourceRequests[i].parent_index = j;
				}
			}
		}
	}

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		ai_ProductionGoodsPlans[i].plan_index = i;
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

	for (j = 0; ai_WeaponGoodsIds[j] != 0; j++) {
		for (i = 0; i < ai_ResourceRequestCount; i++) {
			if (ai_ResourceRequests[i].goods_id == ai_WeaponGoodsIds[j]) {
				break;
			}
		}
		if (i >= ai_ResourceRequestCount) {
			ai_ResourceRequests[ai_ResourceRequestCount].goods_id = ai_WeaponGoodsIds[j];
			ai_ResourceRequests[ai_ResourceRequestCount].parent_index = -1;
			ai_ResourceRequests[ai_ResourceRequestCount].supplier = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].unk_10 = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].requested = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].unk_18 = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].price =
				gm_GetSeasonPrice(ai_WeaponGoodsIds[j], gm_ActiveTownIndex);
			ai_ResourceRequests[ai_ResourceRequestCount].allocated = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].stock = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].state_30 = 0x81;
			ai_ResourceRequests[ai_ResourceRequestCount].flags = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].stock = gm_GetMsgObjektField(b, ai_WeaponGoodsIds[j]);
			ai_ResourceRequests[ai_ResourceRequestCount].capacity = gm_eval_SlotVoll(b, ai_WeaponGoodsIds[j], 1000000);
			ai_ResourceRequestCount++;
		}
	}
	for (j = 0; ai_ArmorGoodsIds[j] != 0; j++) {
		for (i = 0; i < ai_ResourceRequestCount; i++) {
			if (ai_ResourceRequests[i].goods_id == ai_ArmorGoodsIds[j]) {
				break;
			}
		}
		if (i >= ai_ResourceRequestCount) {
			ai_ResourceRequests[ai_ResourceRequestCount].goods_id = ai_ArmorGoodsIds[j];
			ai_ResourceRequests[ai_ResourceRequestCount].parent_index = -1;
			ai_ResourceRequests[ai_ResourceRequestCount].supplier = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].unk_10 = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].requested = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].unk_18 = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].price =
				gm_GetSeasonPrice(ai_WeaponGoodsIds[j], gm_ActiveTownIndex);
			ai_ResourceRequests[ai_ResourceRequestCount].allocated = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].stock = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].state_30 = 0x81;
			ai_ResourceRequests[ai_ResourceRequestCount].flags = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].stock = gm_GetMsgObjektField(b, ai_ArmorGoodsIds[j]);
			ai_ResourceRequests[ai_ResourceRequestCount].capacity = gm_eval_SlotVoll(b, ai_ArmorGoodsIds[j], 1000000);
			ai_ResourceRequestCount++;
		}
	}
	for (e = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (a->home_building.p + 1)); e != 0; e = he_fn_Handlung()) {
		r = gm_FindRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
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
				for (i = 0; i < ai_ResourceRequestCount; i++) {
					if (id == ai_ResourceRequests[i].goods_id) {
						ai_ResourceRequests[i].allocated += st.quantities[k];
					}
				}
			}
		}
		for (m = 0; m < 3; m++) {
			if (((unsigned short*) (e + 0xd6))[m] != 0) {
				for (i = 0; i < ai_ResourceRequestCount; i++) {
					if (((unsigned short*) (e + 0xd6))[m] == ai_ResourceRequests[i].goods_id) {
						ai_ResourceRequests[i].allocated += ((int*) (e + 0xdc))[m];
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
#define ai_ThiefSellEntries ((AI_THIEF_SELL_ENTRY*) ai_ProductionGoodsPlans)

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
	ai_ProductionGoodsCount = 0;
	ai_ResourceRequestCount = 0;
	if (!skipSell) {
		ent = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x47);
		while (ent) {
			cont = gm_QueryEntities(ent->object_list_head.s32, 2, 0, 0x1db, 6);
			if (cont) {
				for (slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5); slot;
					 slot = gm_NextEntityQueryMatch()) {
					obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
					if (obj && *(int*) (obj + 4)) {
						season_price_or_sell_margin =
							gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c);
						base_price_or_buy_margin = eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100) -
												   season_price_or_sell_margin;
						for (idx = 0; idx < ai_ResourceRequestCount; idx++) {
							if (ai_ResourceRequests[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
								break;
							}
						}
						if (idx < ai_ResourceRequestCount &&
							base_price_or_buy_margin < ai_ResourceRequests[idx].margin) {
							continue;
						}
						if (idx >= 0x80) {
							continue;
						}
						ai_ResourceRequests[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
						ai_ResourceRequests[idx].parent_index = -1;
						ai_ResourceRequests[idx].supplier = (char*) ent;
						ai_ResourceRequests[idx].container = cont;
						ai_ResourceRequests[idx].unk_10 = 0;
						ai_ResourceRequests[idx].requested = 0;
						ai_ResourceRequests[idx].unk_18 = 0;
						ai_ResourceRequests[idx].price = season_price_or_sell_margin;
						ai_ResourceRequests[idx].margin = base_price_or_buy_margin;
						ai_ResourceRequests[idx].allocated = 0;
						ai_ResourceRequests[idx].state_30 = 0x81;
						ai_ResourceRequests[idx].flags = 0x80;
						ai_ResourceRequests[idx].stock =
							gm_GetMsgObjektField((void*) building, ((OBJECT_INSTANCE*) slot)->type.u16);
						ai_ResourceRequests[idx].capacity =
							gm_eval_SlotVoll((void*) building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
						ai_ResourceRequests[idx].unk_34 = 0;
						ai_ResourceRequests[idx].unk_38 =
							gm_GetMsgObjektField((void*) (int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (idx == ai_ResourceRequestCount) {
							ai_ResourceRequestCount++;
						}
						for (q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5); q && q != slot;
							 q = gm_NextEntityQueryMatch()) {
						}
					}
				}
				cont2 = gm_QueryEntities(ent->object_list_head.s32, 2, 0, 0x1db, 6);
				if (cont2) {
					for (slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont2)->children, 1, 5); slot;
						 slot = gm_NextEntityQueryMatch()) {
						obj = gm_FindSlotById(ent->f_65.s32, ((OBJECT_INSTANCE*) slot)->type.u16);
						if (obj && *(int*) (obj + 4)) {
							base_price_or_buy_margin =
								eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100);
							season_price_or_sell_margin =
								gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, ent->f_65.c) -
								base_price_or_buy_margin;
							for (idx = 0; idx < ai_ProductionGoodsCount; idx++) {
								if (ai_ThiefSellEntries[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
									break;
								}
							}
							if (idx < ai_ProductionGoodsCount &&
								season_price_or_sell_margin < ai_ThiefSellEntries[idx].unit_margin) {
								continue;
							}
							if (ai_ProductionGoodsCount < 0x20) {
								ai_ThiefSellEntries[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
								for (j = 0; j < 4; j++) {
									ai_ProductionGoodsPlans[idx].building_indices[j] = -1;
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
								if (idx == ai_ProductionGoodsCount) {
									ai_ProductionGoodsCount++;
								}
								for (q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5); q && q != slot;
									 q = gm_NextEntityQueryMatch()) {
								}
							}
						}
					}
				}
			}
			ent = (BUILDING_RECORD*) gm_FindNextFilteredEntity();
		}
	}
	for (i = 0, ent = (BUILDING_RECORD*) lpGebaeudeINST; i < 0x100;
		 i++, ent = (BUILDING_RECORD*) (lpGebaeudeINST + i * 0xa9)) {
		if (gm_GetBuildingTypeCategory(ent->type.u8) != 2) {
			continue;
		}
		cont = gm_QueryEntities(ent->object_list_head.s32, 2, 0, 0x2a, 6);
		if (!cont) {
			continue;
		}
		for (slot = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5); slot;
			 slot = gm_NextEntityQueryMatch()) {
			obj = gm_FindSlotById((unsigned char) gm_ActiveTownIndex, ((OBJECT_INSTANCE*) slot)->type.u16);
			if (obj && *(int*) (obj + 4)) {
				season_price_or_sell_margin =
					gm_GetSeasonPrice(((OBJECT_INSTANCE*) slot)->type.u16, gm_ActiveTownIndex) *
					(float) ent->goods_price_percent * 0.01f;
				base_price_or_buy_margin =
					eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) slot)->type.u16, 100) - season_price_or_sell_margin;
				for (idx = 0; idx < ai_ResourceRequestCount; idx++) {
					if (ai_ResourceRequests[idx].goods_id == ((OBJECT_INSTANCE*) slot)->type.u16) {
						break;
					}
				}
				if (idx < ai_ResourceRequestCount && base_price_or_buy_margin < ai_ResourceRequests[idx].margin) {
					continue;
				}
				if (idx >= 0x80) {
					continue;
				}
				ai_ResourceRequests[idx].goods_id = ((OBJECT_INSTANCE*) slot)->type.u16;
				ai_ResourceRequests[idx].parent_index = -1;
				ai_ResourceRequests[idx].supplier = (char*) ent;
				ai_ResourceRequests[idx].container = cont;
				ai_ResourceRequests[idx].unk_10 = 0;
				ai_ResourceRequests[idx].requested = 0;
				ai_ResourceRequests[idx].unk_18 = 0;
				ai_ResourceRequests[idx].price = season_price_or_sell_margin;
				ai_ResourceRequests[idx].margin = base_price_or_buy_margin;
				ai_ResourceRequests[idx].allocated = 0;
				ai_ResourceRequests[idx].state_30 = 0x81;
				ai_ResourceRequests[idx].flags = 0;
				ai_ResourceRequests[idx].stock =
					gm_GetMsgObjektField((void*) building, ((OBJECT_INSTANCE*) slot)->type.u16);
				ai_ResourceRequests[idx].capacity =
					gm_eval_SlotVoll((void*) building, ((OBJECT_INSTANCE*) slot)->type.u16, 1000000);
				ai_ResourceRequests[idx].unk_34 = 0;
				ai_ResourceRequests[idx].unk_38 =
					gm_GetMsgObjektField((void*) (int) cont, ((OBJECT_INSTANCE*) slot)->type.u16);
				if (idx == ai_ResourceRequestCount) {
					ai_ResourceRequestCount++;
				}
				for (q = gm_QueryEntities(((OBJECT_INSTANCE*) cont)->children, 1, 5); q && q != slot;
					 q = gm_NextEntityQueryMatch()) {
				}
			}
		}
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		for (j = 0; j < ai_ProductionGoodsCount; j++) {
			if (ai_ResourceRequests[i].goods_id == ai_ThiefSellEntries[j].goods_id) {
				break;
			}
		}
		if (j < ai_ProductionGoodsCount) {
			continue;
		}
		obj = gm_FindCityItemHolder(ai_ResourceRequests[i].goods_id);
		if (obj) {
			base_price_or_buy_margin = eval_ObjektPreis2Credits(ai_ResourceRequests[i].goods_id, 100);
			season_price_or_sell_margin =
				gm_GetSeasonPrice(ai_ResourceRequests[i].goods_id, gm_ActiveTownIndex) - base_price_or_buy_margin;
			if (ai_ProductionGoodsCount < 0x20) {
				ai_ThiefSellEntries[ai_ProductionGoodsCount].goods_id = ai_ResourceRequests[i].goods_id;
				for (j = 0; j < 4; j++) {
					ai_ProductionGoodsPlans[ai_ProductionGoodsCount].building_indices[j] = -1;
				}
				ai_ThiefSellEntries[ai_ProductionGoodsCount].building = gm_MarketEntity;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].container = obj;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].f44 = 0;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].f24 = 0;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].unit_margin = season_price_or_sell_margin;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].allocated_quantity = 0;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].rank_index = 0x21;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].f54 = 0;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].building_stock =
					gm_GetMsgObjektField((void*) building, ai_ResourceRequests[i].goods_id);
				ai_ThiefSellEntries[ai_ProductionGoodsCount].building_capacity =
					gm_eval_SlotVoll((void*) building, ai_ResourceRequests[i].goods_id, 1000000);
				ai_ThiefSellEntries[ai_ProductionGoodsCount].planned_quantity = 0;
				ai_ThiefSellEntries[ai_ProductionGoodsCount].container_quantity =
					gm_eval_SlotVoll((void*) (int) obj, ai_ResourceRequests[i].goods_id, 1000000);
				ai_ProductionGoodsCount++;
			}
		}
		else {
			ai_ResourceRequests[i].margin = -1000000.0f;
		}
	}
	rec = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (actor->home_building.p + 1));
	while (rec) {
		recs2 = gm_FindRecordById(*(int*) (rec + 0xac));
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
					for (i = 0; i < ai_ProductionGoodsCount; i++) {
						if (sid == ai_ThiefSellEntries[i].goods_id) {
							ai_ThiefSellEntries[i].allocated_quantity += rb.vals[k];
						}
					}
					for (i = 0; i < ai_ResourceRequestCount; i++) {
						if (sid == ai_ResourceRequests[i].goods_id) {
							ai_ResourceRequests[i].allocated += rb.vals[k];
						}
					}
				}
			}
			for (j = 0; j < 3; j++) {
				if (((unsigned short*) (rec + 0xd6))[j] != 0) {
					for (i = 0; i < ai_ProductionGoodsCount; i++) {
						if (((unsigned short*) (rec + 0xd6))[j] == ai_ThiefSellEntries[i].goods_id) {
							ai_ThiefSellEntries[i].allocated_quantity += ((int*) (rec + 0xdc))[j];
						}
					}
					for (i = 0; i < ai_ResourceRequestCount; i++) {
						if (((unsigned short*) (rec + 0xd6))[j] == ai_ResourceRequests[i].goods_id) {
							ai_ResourceRequests[i].allocated += ((int*) (rec + 0xdc))[j];
						}
					}
				}
			}
		}
		rec = he_fn_Handlung();
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		for (j = 0; j < ai_ProductionGoodsCount; j++) {
			if (ai_ResourceRequests[i].goods_id == ai_ThiefSellEntries[j].goods_id) {
				ai_ResourceRequests[i].unk_34 =
					ai_ResourceRequests[i].capacity < ai_ThiefSellEntries[j].container_quantity
						? ai_ResourceRequests[i].capacity
						: ai_ThiefSellEntries[j].container_quantity;
				ai_ResourceRequests[i].unk_34 =
					ai_ResourceRequests[i].unk_34 < actor->ai_spending_budget / 4 / ai_ResourceRequests[i].price
						? ai_ResourceRequests[i].unk_34
						: actor->ai_spending_budget / 4 / ai_ResourceRequests[i].price;
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		ai_ThiefSellEntries[i].planned_quantity =
			ai_ThiefSellEntries[i].container_quantity < ai_ThiefSellEntries[i].building_stock
				? ai_ThiefSellEntries[i].container_quantity
				: ai_ThiefSellEntries[i].building_stock;
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		for (j = i; j < ai_ResourceRequestCount; j++) {
			if (ai_ResourceRequests[i].unk_34 * ai_ResourceRequests[i].margin <
				ai_ResourceRequests[j].unk_34 * ai_ResourceRequests[j].margin) {
				ta = ai_ResourceRequests[i];
				ai_ResourceRequests[i] = ai_ResourceRequests[j];
				ai_ResourceRequests[j] = ta;
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		for (j = i; j < ai_ProductionGoodsCount; j++) {
			if (ai_ThiefSellEntries[i].planned_quantity * ai_ThiefSellEntries[i].unit_margin <
				ai_ThiefSellEntries[j].planned_quantity * ai_ThiefSellEntries[j].unit_margin) {
				tb = ai_ThiefSellEntries[i];
				ai_ThiefSellEntries[i] = ai_ThiefSellEntries[j];
				ai_ThiefSellEntries[j] = tb;
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		ai_ThiefSellEntries[i].rank_index = i;
	}
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		ai_ResourceRequests[i].state_30 = i;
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
				ingredient = &ai_ResourceRequests[good->building_indices[i]];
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
		resource_request = &ai_ResourceRequests[goods_plan[ingredient_index + 1]];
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
							(int*) (ai_ProductionGoodsPlans + resource_request->parent_index),
							0
						)) {
						return 0;
					}
				}
				else {
					gm_CollectItemSuppliers(resource_request->goods_id);
					found = 0;
					for (supplier_index = 0; !found && supplier_index < gm_ItemSupplierCount; supplier_index++) {
						if (ai_SupplyCandidates[supplier_index].entity != *(char**) (building + 0x16c) &&
							gm_GetBuildingTypeCategory((unsigned char) *ai_SupplyCandidates[supplier_index].entity) !=
								2 &&
							ai_SupplyCandidates[supplier_index].holder_slot != 0) {
							supplier_limit = ai_SupplyCandidates[supplier_index].limit;
							required_amount =
								((OBJECT_PROTOTYPE*) lpObjektePROT)[goods_plan[0]].ingredient_amounts[ingredient_index];
							if (supplier_limit >= required_amount) {
								if (*(short*) (ai_SupplyCandidates[supplier_index].entity + 0x27) ==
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
			resource_request = &ai_ResourceRequests[goodsPlan[1 + ingredient]];
			resource_request->state_30 =
				resource_request->state_30 < goodsPlan[18] ? resource_request->state_30 : goodsPlan[18];
			resource_request->flags |= 2;
			if (ai_IsParentStockGood(resource_request->goods_id)) {
				parent_plan_index = resource_request->parent_index;
				t = ai_ProductionGoodsPlans[parent_plan_index].stock;
				n = ai_ProductionGoodsPlans[parent_plan_index].amount;
				scale = ai_ProductionGoodsPlans[parent_plan_index].capacity;
				if ((t + n) * 4 < scale) {
					t = resource_request->stock + resource_request->allocated;
					if (t < ((OBJECT_PROTOTYPE*) g_item_def_table)[goodsPlan[0]].ingredient_amounts[ingredient] * 4) {
						resource_request->flags |= 0x10;
					}
				}
			}
			else if (resource_request->parent_index != -1) {
				ai_ProductionGoodsPlans[resource_request->parent_index].plan_index =
					ai_ProductionGoodsPlans[resource_request->parent_index].plan_index < goodsPlan[18]
						? ai_ProductionGoodsPlans[resource_request->parent_index].plan_index
						: goodsPlan[18];
				ai_ProductionGoodsPlans[resource_request->parent_index].flags |= 2;
				t = ai_ProductionGoodsPlans[resource_request->parent_index].stock;
				n = ai_ProductionGoodsPlans[resource_request->parent_index].amount;
				scale = ai_ProductionGoodsPlans[resource_request->parent_index].capacity;
				if ((t + n) * 4 < scale) {
					if (scale >
						*(unsigned short*) (g_item_def_table +
											ai_ProductionGoodsPlans[resource_request->parent_index].goods_id * 0x41 +
											0x36)) {
						ai_ProductionGoodsPlans[resource_request->parent_index].flags |= 8;
					}
					ai_PlanGoodIngredients(actor, (int*) &ai_ProductionGoodsPlans[resource_request->parent_index]);
				}
			}
			else {
				t = resource_request->stock;
				if (t + resource_request->allocated <
					((OBJECT_PROTOTYPE*) g_item_def_table)[goodsPlan[0]].ingredient_amounts[ingredient] * 4) {
					gm_CollectItemSuppliers(resource_request->goods_id);
					supplier_index = 0;
					while (1) {
						int limit;
						float fl;
						float affordable_quantity;

						if (supplier_index >= gm_ItemSupplierCount) {
							break;
						}
						if (ai_SupplyCandidates[supplier_index].entity == *(char**) (actor + 0x16c)) {
							goto next_rec;
						}
						if (gm_GetBuildingTypeCategory((unsigned char) *ai_SupplyCandidates[supplier_index].entity) ==
							2) {
							goto next_rec;
						}
						if (ai_SupplyCandidates[supplier_index].holder_slot == 0) {
							goto next_rec;
						}
						limit = ai_SupplyCandidates[supplier_index].limit;
						w = ((OBJECT_PROTOTYPE*) g_item_def_table)[goodsPlan[0]].ingredient_amounts[ingredient];
						if (limit < w) {
							goto next_rec;
						}
						{
							resource_request->supplier = ai_SupplyCandidates[supplier_index].entity;
							if (*(short*) (ai_SupplyCandidates[supplier_index].entity + 0x27) ==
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
								w = ((OBJECT_PROTOTYPE*) g_item_def_table)[goodsPlan[0]].ingredient_amounts[ingredient];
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
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].home_building_ptr == entity->home_building_ptr &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].role_flags[0] != 0) {
			q = gm_QueryEntities((int) ((ENTITY_RECORD*) gm_EntitySlotTable)[i].object_list, 1, 4, 0xc);
			if (q == 0) {
				for (k = 0; k < ai_ResourceRequestCount; k++) {
					if (ai_ResourceRequests[k].goods_id == ai_WeaponGoodsIds[0]) {
						ai_ResourceRequests[k].requested++;
						ai_ResourceRequests[k].flags |= 2;
						break;
					}
				}
			}
			else {
				found = 0;
				j = 0;
				while (!found) {
					if (ai_WeaponGoodsIds[j] == 0 || ai_WeaponGoodsIds[j + 1] == 0) {
						break;
					}
					ai_WeaponGoodsIds[j] = q->type.u16;
					if (ai_WeaponGoodsIds[j] != 0) {
						for (k = 0; !found && k < ai_ResourceRequestCount; k++) {
							if (ai_ResourceRequests[k].goods_id == ai_WeaponGoodsIds[j + 1]) {
								ai_ResourceRequests[k].requested++;
								ai_ResourceRequests[k].flags |= 2;
								found = 1;
							}
						}
					}
					j++;
				}
				if (!found) {
					j = 0;
					while (!found) {
						if (ai_ArmorGoodsIds[j] == 0 || ai_ArmorGoodsIds[j + 1] == 0) {
							break;
						}
						ai_ArmorGoodsIds[j] = q->type.u16;
						if (ai_ArmorGoodsIds[j] != 0) {
							for (k = 0; !found && k < ai_ResourceRequestCount; k++) {
								if (ai_ResourceRequests[k].goods_id == ai_ArmorGoodsIds[j + 1]) {
									ai_ResourceRequests[k].requested++;
									ai_ResourceRequests[k].flags |= 2;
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
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if (ai_ResourceRequests[i].requested != 0) {
			found = 0;
			k = 0;
			while (!found) {
				if (ai_WeaponGoodsIds[k] == 0) {
					break;
				}
				if (ai_ResourceRequests[i].goods_id == ai_WeaponGoodsIds[k]) {
					ai_ResourceRequests[i].requested -= ai_ResourceRequests[i].stock + ai_ResourceRequests[i].allocated;
					ai_ResourceRequests[i].requested = MAX(ai_ResourceRequests[i].requested, 0);
					found = 1;
				}
				k++;
			}
			if (!found) {
				k = 0;
				while (!found) {
					if (ai_ArmorGoodsIds[k] == 0) {
						break;
					}
					if (ai_ResourceRequests[i].goods_id == ai_ArmorGoodsIds[k]) {
						ai_ResourceRequests[i].requested -=
							ai_ResourceRequests[i].stock + ai_ResourceRequests[i].allocated;
						ai_ResourceRequests[i].requested = MAX(ai_ResourceRequests[i].requested, 0);
						found = 1;
					}
					k++;
				}
			}
			if (ai_ResourceRequests[i].requested != 0) {
				gm_CollectItemSuppliers(ai_ResourceRequests[i].goods_id);
				found = 0;
				for (k = 0; !found && k < gm_ItemSupplierCount; k++) {
					if (ai_SupplyCandidates[k].holder_slot != 0 && ai_SupplyCandidates[k].limit >= 1) {
						ai_ResourceRequests[i].supplier = ai_SupplyCandidates[k].entity;
					}
				}
			}
			if (ai_ResourceRequests[i].supplier == 0) {
				ai_ResourceRequests[i].requested = 0;
			}
		}
	}
	sum = 0;
	for (k = 0; ai_WeaponGoodsIds[k] != 0; k++) {
		for (i = 0; i < ai_ResourceRequestCount; i++) {
			if (ai_WeaponGoodsIds[k] == ai_ResourceRequests[i].goods_id && ai_ResourceRequests[i].requested != 0) {
				while (ai_ResourceRequests[i].requested > 0 &&
					   ai_ResourceRequests[i].requested * ai_ResourceRequests[i].price + (float) sum > (float) budget) {
					ai_ResourceRequests[i].requested--;
				}
				sum = (ai_ResourceRequests[i].requested * ai_ResourceRequests[i].price + sum);
			}
		}
	}
	for (k = 0; ai_ArmorGoodsIds[k] != 0; k++) {
		for (i = 0; i < ai_ResourceRequestCount; i++) {
			if (ai_ArmorGoodsIds[k] == ai_ResourceRequests[i].goods_id && ai_ResourceRequests[i].requested != 0) {
				while (ai_ResourceRequests[i].requested > 0 &&
					   ai_ResourceRequests[i].requested * ai_ResourceRequests[i].price + (float) sum > (float) budget) {
					ai_ResourceRequests[i].requested--;
				}
				sum = (ai_ResourceRequests[i].requested * ai_ResourceRequests[i].price + sum);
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
typedef struct Ent487000 {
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
} Ent487000;
/* SIZE 0x21c */

/* Offers a building slot to the local player: counts the records and work slots bound to the
 * entity's owner, then reports the pending offer or asks for a new builder. */
#define ADDR_7F4E0C ((int) gm_EntitySlotTable + 0x16c)
#define ADDR_85A20C ((int) gm_EntitySlotTable + 0x6556c)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)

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
	Ent487000* e;

	if ((*(short*) &(*(int*) &gm_GameTimeHour)) != 7 && (*(short*) &(*(int*) &gm_GameTimeHour)) != 0xc &&
		(*(short*) &(*(int*) &gm_GameTimeHour)) != 0x12) {
		meister->f_1b4.u32 &= 0xffffffbf;
		return;
	}
	if (meister->f_1b4.u32 & 0x40) {
		return;
	}
	meister->f_1b4.u32 |= 0x40;
	if ((*(unsigned char*) ((char*) ADDR_7F4CA0 + *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c + 2) ==
			 6 ||
		 *(unsigned char*) ((char*) ADDR_7F4CA0 + *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c + 2) ==
			 7) &&
		!(meister->f_1b4.u32 & 2)) {
		return;
	}
	ent = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) (meister->home_building.p)];
	for (p = 0; p < 0x300; p++) {
		e = &((Ent487000*) gm_EntitySlotTable)[p];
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
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
			*(int*) (gm_EntityIdField + *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (meister->home_building.p + 1);
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		msg[0x36] = 2;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
		*(int*) (msg + 0x58) = e->entity_id;
		cm_SendCopyEntityData(msg);
	}
	n = 0;
	for (q = ADDR_7F4E0C; q < ADDR_85A20C; q += 0x21c) {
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
	slot = he_StartHandlungSearch(2, 0, 6, 3, *(int*) (meister->home_building.p + 1));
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
	if (n >= (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p].capacity_231 +
			  ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p].capacity_232)) {
		return;
	}
	rec = (char*) ADDR_7F4CA0 + *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c;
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
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
		*(int*) (gm_EntityIdField + *(unsigned short*) (meister->home_building.p + 0x27) * 0x21c);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (meister->home_building.p + 1);
	((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	*(int*) (msg + 0x5c) = 1;
	gm_CheckEntityType((unsigned char*) meister->home_building.p);
	*(int*) (msg + 0x8c) = -1;
	msg[0x59] = 1;
	msg[0x58] = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) (meister->home_building.p)].role_230;
	cm_SendCopyEntityData(msg);
	meister->ai_spending_budget -= tick;
}

#undef ADDR_7F4E0C
#undef ADDR_85A20C
#undef ADDR_7F4CA0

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

	k = (*(short*) &gm_GameTimeHour);
	if (k != 7 && k != 12 && k != 18) {
		e->f_1b4.s32 &= ~0x40;
		return;
	}
	if (e->f_1b4.s32 & 0x40) {
		return;
	}
	o = (BUILDING_RECORD*) e->home_building.p;
	e->f_1b4.s32 |= 0x40;
	kind = ((ENTITY_RECORD*) gm_EntitySlotTable)[o->slot_index.u16].entity_state;
	if ((kind == 6 || kind == 7) && !(e->f_1b4.s32 & 2)) {
		return;
	}
	n = 0;
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].home_building_ptr == ((char*) o) &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].role_flags[0] != 0) {
			n++;
		}
	}
	if (n >= ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[o->type.u8].capacity_232 +
				 ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[o->type.u8].capacity_231) {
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
/* [26] ai_BuyStallGoods.c (0x00487470) */
/* ================================================================ */
static const float flt_0_005 = 0.005f;
/* Picks a trade partner for the selected market stall and sends the offer. The stall's candidate
 * list belongs to the entity table row of the current shop. The first pass prefers a partner not
 * already locked out by the guild filter; the fallback pass only accepts the first free one. */
#if defined(REBREW_GOLD)
#define ENTITY_TABLE_BASE ((int) gm_EntitySlotTable)
#elif defined(REBREW_GOLDDETL)
#define ENTITY_TABLE_BASE ((int) gm_EntitySlotTable)
#else
#define ENTITY_TABLE_BASE ((int) gm_EntitySlotTable)
#endif

/* ADDRESS: GOLDDETL 0x00476420 */
/* ADDRESS: GOLDTL 0x00487470 */
/* ADDRESS: GOLDDE 0x00487fb0 */
void ai_UpgradeMasterBuilding(ENTITY_SLOT* actor)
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
	if ((short) (*(int*) &gm_GameTimeHour) != 7 && (short) (*(int*) &gm_GameTimeHour) != 0xc &&
		(short) (*(int*) &gm_GameTimeHour) != 0x12) {
		actor->f_1b4.s32 &= ~0x400;
		return;
	}
	if (actor->f_1b4.s32 & 0x400) {
		return;
	}
	p = (char*) actor->home_building.s32;
	actor->f_1b4.s32 |= 0x400;
	kind = ((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (p + 0x27)].entity_state;
	if (kind != 6 && kind != 7) {
		return;
	}
	if (!(actor->f_1b4.s32 & 8)) {
		return;
	}
	if (gm_GetEntityMood((unsigned char*) p) < gm_RandomMod(0x14) + 0x4b) {
		amountf = (float) gm_CalculateGebaeudeValue(actor->home_building.s32, 100) * flt_0_005 * flt_0_005;
		if (128.0f > amountf) {
			amountf = 128.0f;
		}
		if ((float) actor->ai_spending_budget * 0.75f > amountf) {
			memset(pkt1, 0, 0xf8);
			p = actor->home_building.p;
			pkt1[4] = 0x1c;
			slot = *(unsigned short*) (p + 0x27);
			((HE_MESSAGE_HEADER*) pkt1)->f_c.s32 = -1;
			pkt1[0x36] = 1;
			((HE_MESSAGE_HEADER*) pkt1)->f_8.s32 = ((ENTITY_RECORD*) ENTITY_TABLE_BASE)[slot].entity_id;
			*(int*) (pkt1 + 0x58) = *(int*) (p + 1);
			*(int*) (pkt1 + 0x5c) = 100 - p[0x5c];
			cm_SendLogAction((int) "renovieren");
			p = actor->home_building.p;
			cm_RequestMoveCredits(
				-1,
				((ENTITY_RECORD*) ENTITY_TABLE_BASE)[*(unsigned short*) (p + 0x27)].entity_id,
				gm_ActiveTownIndex,
				amountf
			);
			cm_SendCopyEntityData(pkt1);
			cm_SendTraceEnd((int) "renovieren");
			slot = *(unsigned short*) (actor->home_building.p + 0x27);
			other = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (gm_EntitySlotTable + 0x21c * slot));
			if (other != 0) {
				other->f_44 = ((float) other->f_44 + amountf);
			}
			actor->ai_spending_budget = ((float) actor->ai_spending_budget - amountf);
		}
	}
	id = *(unsigned char*) actor->home_building.p;
	row = (BUILDING_PROTOTYPE*) (lpGebaeudePROT + id + (id * 0x24c));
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
					if (cand != 0xfd && gm_QueryEntities(*(int*) (actor->home_building.s32 + 0x5d), 2, 6, 0, id) == 0) {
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
				if (cand == 0xfd && gm_QueryEntities(*(int*) (actor->home_building.s32 + 0x5d), 2, 6, 0, id) == 0) {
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
	p = gm_QueryEntities(*(int*) (actor->home_building.s32 + 0x5d), 1, 0, cand);
	if (p != 0) {
		amount = eval_ObjektPreis2Credits(found, 100);
		if (actor->ai_spending_budget > amount * 3) {
			memset(pkt2, 0, 0xf8);
			building = (BUILDING_RECORD*) actor->home_building.p;
			pkt2[4] = 2;
			((HE_MESSAGE_HEADER*) pkt2)->f_8.s32 =
				((ENTITY_RECORD*) ENTITY_TABLE_BASE)[building->owner_slot_index.u16].entity_id;
			((HE_MESSAGE_HEADER*) pkt2)->f_c.s32 = building->entity_id.s32;
			((HE_MESSAGE_HEADER*) pkt2)->game_time = *(int*) &gm_GameTime;
			((HE_MESSAGE_HEADER*) pkt2)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
			((HE_MESSAGE_HEADER*) pkt2)->game_time_slice = gm_GameTimeSliceDword;
			((HE_MESSAGE_HEADER*) pkt2)->game_time_tail.u16 = gm_GameTimeTailWord;
			pkt2[0x36] = 1;
			*(int*) (pkt2 + 0x5c) = *(int*) (p + 2);
			*(unsigned short*) (pkt2 + 0x58) = found;
			*(int*) (pkt2 + 0x64) = 1;
			slot = building->owner_slot_index.u16;
			other = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (gm_EntitySlotTable + 0x21c * slot));
			if (other != 0) {
				other->f_40 = other->f_40 + amount;
			}
			cm_SendLogAction((int) "upgrade_meister_ai");
			building = (BUILDING_RECORD*) actor->home_building.p;
			cm_RequestMoveCredits(
				-1,
				((ENTITY_RECORD*) ENTITY_TABLE_BASE)[building->owner_slot_index.u16].entity_id,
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

#undef ENTITY_TABLE_BASE

/* ================================================================ */
/* [27] gm_TryAutoUpgradeBuildingSlots.c (0x00487970) */
/* ================================================================ */
/* SIZE 0x21c */
typedef struct Ent487970 {
	int id;
	int handle;
	char pad8[0x21c - 8];
} Ent487970;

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
void gm_TryAutoUpgradeBuildingSlots(char* building, ENTITY_SLOT* owner, int chance)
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
	for (it = he_StartHandlungSearch(2, 0, 0x12, 3, *(int*) (owner->home_building.p + 1)); it != 0;
		 it = he_fn_Handlung()) {
		x += it->f_b0;
		y += it->f_b4.s32;
	}
	h = (BUILDING_RECORD*) owner->home_building.p;
	r = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[h->type.u8];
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
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = ((Ent487970*) gm_EntitySlotTable)[h->slot_index.u16].handle;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = h->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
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
		((Ent487970*) gm_EntitySlotTable)[*(unsigned short*) (owner->home_building.p + 0x27)].handle,
		(*(char*) &gm_ActiveTownIndex),
		0x1f40
	);
	switch (main_GetLanguage()) {
	/* NOLINTNEXTLINE(bugprone-branch-clone) */
	case 0:
		if (n == 1) {
			io_FormatTextBuffer(buf, 0x1bbc, owner->entity_index.u16, owner->home_building.p);
		}
		else {
			io_FormatTextBuffer(buf, 0x1bbd, owner->entity_index.u16, owner->home_building.p, n);
		}
		break;
	case 1:
		if (n == 1) {
			io_FormatTextBuffer(buf, 0x1bbc, owner->entity_index.u16, owner->home_building.p);
		}
		else {
			io_FormatTextBuffer(buf, 0x1bbd, owner->entity_index.u16, owner->home_building.p, n);
		}
		break;
	}
	h = (BUILDING_RECORD*) owner->home_building.p;
	he_MessageBoxQuickjump(
		((Ent487970*) gm_EntitySlotTable)[h->slot_index.u16].handle,
		((Ent487970*) gm_EntitySlotTable)[h->slot_index.u16].handle,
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
	if (he_StartHandlungSearch(2, 0, 0x13, 3, *(int*) (entity->home_building.p + 1)) != 0) {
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
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
		*(int*) (gm_EntityIdField + *(unsigned short*) (entity->home_building.p + 0x27) * 0x21c);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (entity->home_building.p + 1);
	msg[0x36] = 1;
	*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
	*(int*) (msg + 0x58) = *(int*) (slot + 2);
	*(int*) (msg + 0x5c) = 1;
	*(int*) (msg + 0x64) = 1;
	cm_SendLogAction((int) "AI-kapazit\xe4t");
	cm_SendCopyEntityData((int) msg);
	cm_RequestMoveCredits(
		-1,
		*(int*) (gm_EntityIdField + *(unsigned short*) (entity->home_building.p + 0x27) * 0x21c),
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
typedef struct Rec487d80 {
	char type;
	char rest[0x40];
} Rec487d80;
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
		s = &ai_ResourceRequests[n->building_indices[i]];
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
				(ai_ProductionGoodsPlans)[s->parent_index].flags |= 1;
			}
		}
		if (s->parent_index != -1) {
			ai_CountProductionGoodsKinds(ca, cb, &(ai_ProductionGoodsPlans)[s->parent_index]);
		}
	}
}

/* ================================================================ */
/* [30] ai_CancelBlockedActions.c (0x00487e60) */
/* ================================================================ */
typedef struct Ent487e60 {
	unsigned short id;
	char pad2[0x17c - 2];
	char* host;
	char pad180[0x21c - 0x180];
} Ent487e60;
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

	for (blocked_action = he_StartHandlungSearch(2, 0, action_kind, 3, *(int*) (workshop_entity->home_building.p + 1));
		 blocked_action != 0;
		 blocked_action = he_fn_Handlung()) {
		found = 0;
		if (action_kind == 4) { /* NOLINT(bugprone-branch-clone): preserve the native action-kind branch order. */
			for (plan_index = 0; plan_index < ai_ProductionGoodsCount; plan_index++) {
				if (ai_ProductionGoodsPlans[plan_index].goods_id == blocked_action->f_ac.u16 &&
					!(ai_ProductionGoodsPlans[plan_index].flags & 8)) {
					found = 1;
				}
			}
		}
		else if (action_kind == 8) {
			for (plan_index = 0; plan_index < ai_ProductionGoodsCount; plan_index++) {
				if (ai_ProductionGoodsPlans[plan_index].goods_id == blocked_action->f_ac.u16 &&
					!(ai_ProductionGoodsPlans[plan_index].flags & 0x10)) {
					found = 1;
				}
			}
		}
		else if (action_kind == 3) {
			for (plan_index = 0; plan_index < ai_ProductionGoodsCount; plan_index++) {
				if (ai_ProductionGoodsPlans[plan_index].goods_id == blocked_action->f_ac.u16 &&
					!(ai_ProductionGoodsPlans[plan_index].flags & 8)) {
					found = 1;
				}
			}
		}
		if (found) {
			for (entity_slot_index = 0; entity_slot_index < 768; entity_slot_index++) {
				if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index].entity_index) != 0xffff &&
					(*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index].assigned_action) ==
						((char*) blocked_action)) {
					((void (*)(char* o, int a, int id, int b)) he_AssignActionSlot)(
						workshop_entity->home_building.p,
						0,
						(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index].entity_index),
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

#define WORKERS ((MEISTER_WORKER*) gm_EntitySlotTable)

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
	pos14_7f4c00 when; /* +0x28 */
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
		for (rec = he_StartHandlungSearch(2, 0, 0x28, 3, *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1)); rec != 0;
			 rec = he_fn_Handlung()) {
			v = (int) plt_FindRecordById((char*) base, *(int*) (rec + 0xb8));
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
				m.when = gm_GameTime;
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
		m.when = gm_GameTime;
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
		rec = gm_QueryEntities(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 2, 6, 0, 0xdd);
		memset(&m, 0, sizeof(m));
		m.kind = actionCtx[0];
		m.f_8 = WORKERS[*(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27)].handle;
		m.f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		m.target_count = 0;
		m.f_14 = 0;
		m.when = gm_GameTime;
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

		rec = gm_QueryEntities(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 1, 0, 0xfd);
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
		m.when = gm_GameTime;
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
	rec = he_StartHandlungSearch(2, 0, actionCtx[0], 3, *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1));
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
		m.when = gm_GameTime;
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
			v = (int) gm_QueryEntities(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 1, 0, 0x37);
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
typedef struct Ent4888a0 {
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
} Ent4888a0;
/* SIZE 0x21c */

/* ADDRESS: GOLD 0x004892f0 */
/* ADDRESS: GOLDTL 0x004888a0 */
/* ADDRESS: GOLDDETL 0x00477770 */
/* ADDRESS: GOLDDE 0x00489300 */
int ai_PickWorkersForTraining(Ent4888a0* meister)
{
	int found;
	int i;

	if (meister->state & 4) {
		return 0;
	}
	meister->state |= 4;
	found = 0;
	for (i = 0; !found && i < 768; i++) {
		if (((Ent4888a0*) gm_EntitySlotTable)[i].id != 0xffff &&
			((Ent4888a0*) gm_EntitySlotTable)[i].owner == meister->owner &&
			((Ent4888a0*) gm_EntitySlotTable)[i].alive != 0 && ((Ent4888a0*) gm_EntitySlotTable)[i].task == 0 &&
			(((Ent4888a0*) gm_EntitySlotTable)[i].state & 4) == 0) {
			if (((Ent4888a0*) gm_EntitySlotTable)[i].rest < 168.0f ||
				((Ent4888a0*) gm_EntitySlotTable)[i].food < 168.0f) {
				found = 1;
			}
		}
	}
	if (found && gm_RandomMod(0x80) < 0x20) {
		return 0;
	}
	if (!found &&
		(((Ent4888a0*) gm_EntitySlotTable)[i].rest < 252.0f || ((Ent4888a0*) gm_EntitySlotTable)[i].food < 252.0f) &&
		gm_RandomMod(0x80) > 0x60) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((Ent4888a0*) gm_EntitySlotTable)[i].id != 0xffff &&
			((Ent4888a0*) gm_EntitySlotTable)[i].owner == meister->owner &&
			((Ent4888a0*) gm_EntitySlotTable)[i].alive != 0 && ((Ent4888a0*) gm_EntitySlotTable)[i].task == 0 &&
			(((Ent4888a0*) gm_EntitySlotTable)[i].state & 4) == 0) {
			((Ent4888a0*) gm_EntitySlotTable)[i].flags |= 0x10;
		}
	}
	return 1;
}

/* ================================================================ */
/* [33] ai_FlagWorkerTrainingNeeded.c (0x00488a20) */
/* ================================================================ */
typedef struct Ent488a20 {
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
} Ent488a20;
/* SIZE 0x21c */

/* ADDRESS: GOLDTL 0x00488a20 */
/* ADDRESS: GOLDDETL 0x004778f0 */
/* ADDRESS: GOLDDE 0x00489480 */
int ai_FlagWorkerTrainingNeeded(Ent488a20* e)
{
	int found;
	int i;

	if (e->state & 4) {
		return 0;
	}
	e->state |= 4;
	found = 0;
	for (i = 0; !found && i < 768; i++) {
		if (((Ent488a20*) gm_EntitySlotTable)[i].id != 0xffff &&
			((Ent488a20*) gm_EntitySlotTable)[i].owner == e->owner && ((Ent488a20*) gm_EntitySlotTable)[i].alive != 0 &&
			(((Ent488a20*) gm_EntitySlotTable)[i].job == 0 || *((Ent488a20*) gm_EntitySlotTable)[i].job == 4 ||
			 *((Ent488a20*) gm_EntitySlotTable)[i].job == 0x8c) &&
			(((Ent488a20*) gm_EntitySlotTable)[i].state & 4) == 0) {
			if (((Ent488a20*) gm_EntitySlotTable)[i].b81 < 168.0f ||
				((Ent488a20*) gm_EntitySlotTable)[i].b82 < 168.0f ||
				((Ent488a20*) gm_EntitySlotTable)[i].b84 < 168.0f) {
				found = 1;
			}
		}
	}
	if (found && gm_RandomMod(0x80) < 0x60) {
		return 0;
	}
	if (!found &&
		(((Ent488a20*) gm_EntitySlotTable)[i].b81 < 252.0f || ((Ent488a20*) gm_EntitySlotTable)[i].b82 < 252.0f ||
		 ((Ent488a20*) gm_EntitySlotTable)[i].b84 < 252.0f) &&
		gm_RandomMod(0x80) > 0x20) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((Ent488a20*) gm_EntitySlotTable)[i].id != 0xffff &&
			((Ent488a20*) gm_EntitySlotTable)[i].owner == e->owner && ((Ent488a20*) gm_EntitySlotTable)[i].alive != 0 &&
			(((Ent488a20*) gm_EntitySlotTable)[i].job == 0 || *((Ent488a20*) gm_EntitySlotTable)[i].job == 4 ||
			 *((Ent488a20*) gm_EntitySlotTable)[i].job == 0x8c) &&
			(((Ent488a20*) gm_EntitySlotTable)[i].state & 4) == 0) {
			((Ent488a20*) gm_EntitySlotTable)[i].flags |= 0x10;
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
	pos14_7f4c00 pos;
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
		if (((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].id != 0xffff &&
			((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].owner == meister->info &&
			((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].active &&
			((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].job != 0 &&
			*((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].job == 0x16) {
			cnt--;
		}
	}
	if (cnt <= 0) {
		return;
	}
	race = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) meister->info];
	if (((char) race->category) == 4) {
		res = gm_QueryEntities(*(int*) (meister->info + 0x5d), 2, 6, 0, 0x60);
	}
	else if (((char) race->category) == 0x13) {
		res = gm_QueryEntities(*(int*) (meister->info + 0x5d), 2, 6, 0, 0x145);
	}
	else {
		res = 0;
	}
	memset(&msg, 0, sizeof(msg));
	msg.type = 0x16;
	msg.seed = ((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[*(unsigned short*) (meister->info + 0x27)].seed;
	msg.id = *(int*) (meister->info + 1);
	msg.pos = (*&gm_GameTime);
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
		if (((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].id != 0xffff &&
			((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].owner == meister->info &&
			((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].active &&
			(((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].flags & 0x10)) {
			if (((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].job != 0) {
				if (*((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].job == 0x16) {
					((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].flags &= ~0x10;
				}
			}
			else if (
				((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].aux != 0 &&
				((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].aux->id ==
					*(int*) (((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].owner + 1)
			) {
				if (((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].b83 <
					((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].b82) {
					msg.target = ((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].seed;
					msg.mode = 3;
					cm_SendCopyEntityData(&msg);
					cnt--;
				}
				else {
					msg.target = ((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].seed;
					msg.mode = 2;
					cm_SendCopyEntityData(&msg);
					cnt--;
				}
				((WORKER_RECOVERY_ENTITY*) gm_EntitySlotTable)[i].flags2 |= 4;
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
	rec = (ENTITY_RECORD*) gm_EntitySlotTable;
	do {
		if (rec->entity_index != 0xffff && *(int*) &rec->home_building_ptr == ((ENTITY_SLOT*) e)->home_building.s32 &&
			rec->role_flags[0] != 0 && (q = *(char**) rec->unk_17c) != 0 && *(unsigned char*) q == 0x8f) {
			cnt--;
		}
		rec++;
	} while ((int) &rec->home_building_ptr < ((int) g_entity_base + 0x16c));
	if (cnt <= 0) {
		return;
	}
	q = ((ENTITY_SLOT*) e)->home_building.p;
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) q].category != 0x1d) {
		return;
	}
	r = gm_QueryEntities(*(int*) (q + 0x5d), 2, 6, 0, 0x211);
	if (r == 0) {
		return;
	}
	memset(s, 0, 0xf8);
	q = ((ENTITY_SLOT*) e)->home_building.p;
	s[4] = 0x8f;
	((HE_MESSAGE_HEADER*) s)->f_8.s32 = *(int*) (*(unsigned short*) (q + 0x27) * 0x21c + gm_EntityIdField);
	((HE_MESSAGE_HEADER*) s)->f_c.s32 = *(int*) (q + 1);
	{
		*(pos14_7f4c00*) (s + 0x28) = gm_GameTime;
		s[0x36] = 1;
	}
	*(int*) (s + 0x60) = r->entity_id.s32;
#if defined(REBREW_GOLD)
	p = ((char*) gm_EntitySlotTable);
#elif defined(REBREW_GOLDDETL)
	p = gm_EntitySlotTable;
#else
	p = gm_EntitySlotTable;
#endif
	do {
		if ((int) (p + 0x17c) >= ((int) g_entity_base + 0x17c)) {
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
			cm_SendCopyEntityData((int) s);
			cnt--;
			*(int*) (p + 0x1c8) |= 4;
		}
		else if (*(unsigned char*) (p + 0x82) < *(unsigned char*) (p + 0x84)) {
			*(int*) (s + 0x58) = *(int*) (p + 4);
			*(int*) (s + 0x5c) = 2;
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			cm_SendCopyEntityData((int) s);
			cnt--;
			*(int*) (p + 0x1c8) |= 4;
		}
		else {
			*(int*) (s + 0x58) = *(int*) (p + 4);
			*(int*) (s + 0x5c) = 4;
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			cm_SendCopyEntityData((int) s);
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
		worker = (ENTITY_SLOT*) (gm_EntitySlotTable + worker_slot_index * 0x21c);
		if (worker->entity_index.u16 == 0xffff ||
			worker->home_building.p != ((ENTITY_SLOT*) meister_entity)->home_building.p || worker->role_id.c == 0 ||
			worker->character_instance.p == 0 ||
			*(int*) (worker->character_instance.p + 0x2c) != *(int*) (worker->home_building.p + 1)) {
			continue;
		}
		selected_request = 0;
		worker_item = (OBJECT_INSTANCE*) gm_QueryEntities(worker->linked_list_head, 1, 4, 0xc);
		if (worker_item == 0) {
			return;
		}
		request_match_found = 0;
		for (request_row_cursor = (char*) &g_100b100, equipment_id_cursor = (char*) &ai_WeaponGoodsId1;
			 !request_match_found;
			 equipment_id_cursor += 4, request_row_cursor += 0x40) {
			if (*(int*) (equipment_id_cursor - 4) == 0 || *(int*) equipment_id_cursor == 0) {
				break;
			}
			worker_item_type = worker_item->type.u16;
			*(int*) (equipment_id_cursor - 4) = worker_item_type;
			if (worker_item_type != 0) {
				for (request_index = 0; !request_match_found && request_index < ai_ResourceRequestCount;
					 request_index++) {
					if (*(int*) ((int) &ai_ResourceRequests + request_index * 0x40) == *(int*) equipment_id_cursor) {
						selected_request = request_row_cursor;
						request_match_found = 1;
					}
				}
			}
		}
		if (!request_match_found) {
			for (request_row_cursor = (char*) &g_100b100, equipment_id_cursor = (char*) &g_100e724;
				 !request_match_found;
				 equipment_id_cursor += 4, request_row_cursor += 0x40) {
				if (*(int*) (equipment_id_cursor - 4) == 0 || *(int*) equipment_id_cursor == 0) {
					break;
				}
				worker_item_type = worker_item->type.u16;
				*(int*) (equipment_id_cursor - 4) = worker_item_type;
				if (worker_item_type != 0) {
					for (request_index = 0; !request_match_found && request_index < ai_ResourceRequestCount;
						 request_index++) {
						if (*(int*) ((int) &ai_ResourceRequests + request_index * 0x40) ==
							*(int*) equipment_id_cursor) {
							selected_request = request_row_cursor;
							request_match_found = 1;
						}
					}
				}
			}
		}
		if (selected_request != 0 && *(int*) (selected_request + 0x28) != 0 &&
			gm_LookupWeaponSpec(*(int*) selected_request) != 0 &&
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
typedef struct BuildingRow489250 {
	unsigned char kind;
	char fields[0x246];
	unsigned char capacity;
	char tail[5];
} BuildingRow489250;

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

	if (((unsigned short) (*(int*) &gm_GameTimeHour) % 2) != 0) {
		flags = e->f_1b4.s32;
		if (flags & 0x80) {
			return;
		}
		e->f_1b4.s32 = flags | 0x80;
		sprintf(
			buf,
			"ai_MeisterCollectTrans(): Check um %li:%li Uhr",
			*(unsigned short*) &(*(int*) &gm_GameTimeHour),
			g_7f4c06
		);
		count = 0;
		n136 = 0;
		slot = (char*) lpObjekteINST;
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
				u = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (e->home_building.p + 1));
				while (u != 0) {
					if (u->f_ac.s32 == *(int*) (slot + 2)) {
						goto next;
					}
					u = he_fn_Handlung();
				}
				u = he_StartHandlungSearch(2, 0, 0xf, 2, *(unsigned short*) (e->home_building.p + 0x27));
				while (u != 0) {
					if (u->f_ac.s32 == *(int*) (slot + 2)) {
						goto next;
					}
					u = he_fn_Handlung();
				}
				id = *(int*) (slot + 6);
				found = 0;
				while (found == 0 && id != -1) {
					if (!gm_ResolveEntityById((void**) &found, (void**) &out2, 0, id)) {
						id = -1;
					}
					else if (out2 != 0) {
						id = out2->parent_entity_id.s32;
					}
				}
				if (found != 0) {
					if (found != e->home_building.p) {
						memset(pkt, 0, 0xf8);
						pkt[4] = 0xf;
						type = *(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c);
						pkt[0x36] = 2;
						((HE_MESSAGE_HEADER*) pkt)->game_time = *(int*) &gm_GameTime;
						((HE_MESSAGE_HEADER*) pkt)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
						((HE_MESSAGE_HEADER*) pkt)->game_time_slice = gm_GameTimeSliceDword;
						memcpy(&tailWord, &gm_GameTimeTailWord, sizeof(tailWord));
						((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = type;
						((HE_MESSAGE_HEADER*) pkt)->game_time_tail.u16 = tailWord;
						memset(&missing, -1, sizeof(missing));
						id = *(int*) (slot + 2);
						((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = missing;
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
		row = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[type];
		if (row->category == 9) {
			if (count - n136 == 0) {
				t = eval_ObjektPreis2Credits(0x134, 100);
				cm_RequestMoveCredits(
					-1,
					*(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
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
					*(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
					gm_ActiveTownIndex,
					t
				);
				cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x136, 1, gm_ActiveTownIndex, 0);
				sprintf(
					buf,
					"ai_MeisterCollectTrans(): Um %li:%li Uhr zus\xe4tzlichen Transporter f\xfcr %s gekauft",
					*(unsigned short*) &(*(int*) &gm_GameTimeHour),
					g_7f4c06,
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
					*(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
					gm_ActiveTownIndex,
					t
				);
				cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, id, 1, gm_ActiveTownIndex, 0);
				sprintf(
					buf,
					"ai_MeisterCollectTrans(): Um %li:%li Uhr zus\xe4tzlichen Transporter f\xfcr %s gekauft",
					*(unsigned short*) &(*(int*) &gm_GameTimeHour),
					g_7f4c06,
					e->home_building.p + 5
				);
				e->f_1c8.s32 |= 8;
				return;
			}
		}
		if (count == 0) {
			if (*((char*) gm_SlotTableKindView + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 6 ||
				*((char*) gm_SlotTableKindView + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 7) {
				if (!(e->f_1b4.s32 & 4)) {
					return;
				}
			}
			t = eval_ObjektPreis2Credits(0x134, 100);
			cm_RequestMoveCredits(
				-1,
				*(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
				gm_ActiveTownIndex,
				t
			);
			cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x134, 1, gm_ActiveTownIndex, 0);
			sprintf(buf, "ai_MeisterCollectTrans(): Transporter f\xfcr %s gekauft", e->home_building.p + 5);
			return;
		}
		if (*((char*) gm_SlotTableKindView + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 6 ||
			*((char*) gm_SlotTableKindView + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c) == 7) {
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
			*(int*) (gm_EntityIdField + *(unsigned short*) (e->home_building.p + 0x27) * 0x21c),
			gm_ActiveTownIndex,
			t
		);
		cm_SendSellObjekt(*(int*) (e->home_building.p + 1), -1, 0x135, 1, gm_ActiveTownIndex, 0);
		sprintf(
			buf,
			"ai_MeisterCollectTrans(): Um %li:%li Uhr zus\xe4tzlichen Transporter f\xfcr %s gekauft",
			*(unsigned short*) &(*(int*) &gm_GameTimeHour),
			g_7f4c06,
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
} SIM_CLOCK_489920;
#pragma pack(pop)

void gm_AddTime(void* clock, int arg2, int arg3, int arg4);

/* ADDRESS: GOLD 0x0048a370 */
/* ADDRESS: GOLDTL 0x00489920 */
/* ADDRESS: GOLDDETL 0x004787f0 */
/* ADDRESS: GOLDDE 0x0048a380 */
void ai_RepairMeisterObjects(ENTITY_SLOT* e)
{
	BUILDING_RECORD* o;
	OBJECT_INSTANCE* q;

	if (gm_CanEvaluateMaster((char*) e) == 0) {
		return;
	}
	if ((e->f_1b4.u8 & 1) == 0) {
		return;
	}
	o = (BUILDING_RECORD*) e->home_building.p;
	q = gm_QueryEntities(o->object_list_head.s32, 3, 6, 4, 0x1d, 3, o->slot_index.u16);
	if (q == 0) {
		return;
	}
	do {
		if ((unsigned char) q->f_12.c < (gm_RandomMod(0x20) & 0xffff) + 0x28) {
			char s[0xf8];
			memset(s, 0, sizeof(s));
			o = (BUILDING_RECORD*) e->home_building.p;
			s[4] = 0x10;
			((HE_MESSAGE_HEADER*) s)->f_8.s32 = *(int*) (o->slot_index.u16 * 0x21c + ((int) &gm_GameTime + 0xa4));
			((HE_MESSAGE_HEADER*) s)->f_c.s32 = o->entity_id.s32;

			s[0x36] = 1;
			*(pos14_7f4c00*) (s + 0x28) = gm_GameTime;
			gm_AddTime((SIM_CLOCK_489920*) (s + 0x28), 0, 0, 10);
			*(int*) (s + 0x58) = q->entity_id.s32;
			*(int*) (s + 0x64) = 5;
			*(int*) (s + 0x84) = 0;
			*(int*) (s + 0x5c) = 100 - q->f_12.u8;
			cm_SendCopyEntityData((int) s);
		}
		q = gm_NextEntityQueryMatch();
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

static const float flt_1_0 = 1.0f;

int gm_CollectBuildingStock(void* o, void* out, int producers);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define PRODUCERS ((Prod*) ai_ResourceRequests)
#define TOWN_STOCK ((Town*) ai_ProductionGoodsPlans)
#define ENTITIES ((ENTITY_SLOT*) gm_EntitySlotTable)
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
		return ai_MeisterTradeAllgemein((char*) besitzer, (char*) anfrage);
	}

	/* 0x002d-0x00b0: producer records holding more than a third of demand */
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if (!(PRODUCERS[i].flags & 6) && (PRODUCERS[i].flags & 8)) {
			if (PRODUCERS[i].qty28 > gm_GetStorageSlotCapacity((char*) anfrage, PRODUCERS[i].object_id) / 3) {
				if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[HOME->type.u8].category == 0x16) {
					PRODUCERS[i].sell_quantity = PRODUCERS[i].qty28 / 2;
				}
				else {
					PRODUCERS[i].sell_quantity = PRODUCERS[i].qty28;
				}
			}
		}
	}

	/* 0x00b0-0x00c0: building busy flag; the pricing pass runs once */
	if (((*(int*) &gm_GameTimeHour) & 0xffff) % 2) {
		if (!(besitzer->f_1b4.s32 & 0x200)) {
			/* 0x00c0-0x0247: sell town stock on a good price */
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				if ((TOWN_STOCK[i].flags54 & 6) ||
					((TOWN_STOCK[i].flags54 & 8) && TOWN_STOCK[i].available_quantity <= 3)) {
					continue;
				}
				if (ENTITIES[HOME->slot_index.u16].entity_state.u8 == 6) {
					preis_faktor = hp_GetProdSellPriceFactor((char*) HOME);
					if (preis_faktor <= gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex) /
											eval_ObjektPreis2Credits(TOWN_STOCK[i].object_id, 100)) {
						TOWN_STOCK[i].sell_quantity = TOWN_STOCK[i].available_quantity;
						if ((char*) besitzer == ai_CurrentMeisterBuilding) {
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
										gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex)) < flt_1_0 &&
						((float (*)(void)) gm_RandomFloat01)() * 1.25f + 0.25 >= preis_faktor) {
						TOWN_STOCK[i].sell_quantity = TOWN_STOCK[i].available_quantity;
						if ((char*) besitzer == ai_CurrentMeisterBuilding) {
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
				for (i = 0; anzahl_einheiten < 0x7d00 && i < ai_ProductionGoodsCount; i++) {
					if (!(TOWN_STOCK[i].flags54 & 6)) {
						int preis;

						preis = (int) gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex);
						j = MAX(0x7d00 / preis, 1);
						TOWN_STOCK[i].sell_quantity = MIN(j, TOWN_STOCK[i].available_quantity);
						anzahl_einheiten += j * preis;
						if ((char*) besitzer == ai_CurrentMeisterBuilding) {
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
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				if (!(TOWN_STOCK[i].flags54 & 6)) {
					if (TOWN_STOCK[i].available_quantity >
						gm_GetStorageSlotCapacity((char*) anfrage, TOWN_STOCK[i].object_id) * 3 / 4) {
						TOWN_STOCK[i].sell_quantity = MAX(TOWN_STOCK[i].available_quantity / 4, 5);
						TOWN_STOCK[i].sell_quantity =
							MIN(TOWN_STOCK[i].sell_quantity, TOWN_STOCK[i].available_quantity);
						if ((char*) besitzer == ai_CurrentMeisterBuilding) {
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
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if (PRODUCERS[i].flags & 6) {
			objekt_b = gm_QueryEntities(anfrage->children, 1, 0, PRODUCERS[i].object_id);
			if (objekt_b) {
				anzahl_einheiten = 4;
				if (objekt_b->f_1c.s32 != 4) {
					cm_BeginPacketFieldDelta((char*) objekt_b, objekt_b->entity_id.s32);
					cm_AppendPacketFieldDelta(
						4,
						1,
						(char*) &objekt_b->f_1c - cm_PacketDeltaBase,
						(char*) &anzahl_einheiten
					);
					cm_RequestChangeAttribute();
				}
			}
		}
	}

	/* 0x0503-0x05ac: clear the marks of produced goods */
	type = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[HOME->type.u8].category;
	if (type == 0xd || type == 0xb || type == 0xc) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (!(TOWN_STOCK[i].flags54 & 6)) {
				objekt_b = gm_QueryEntities(anfrage->children, 1, 0, TOWN_STOCK[i].object_id);
				if (objekt_b) {
					if (objekt_b->f_1c.s32) {
						anzahl_einheiten = 0;
						cm_BeginPacketFieldDelta((char*) objekt_b, objekt_b->entity_id.s32);
						cm_AppendPacketFieldDelta(
							4,
							1,
							(char*) &objekt_b->f_1c - cm_PacketDeltaBase,
							(char*) &anzahl_einheiten
						);
						cm_RequestChangeAttribute();
					}
				}
			}
		}
	}

	/* 0x05ac: every cart of the building */
	objekt_b = gm_QueryEntities(HOME->object_list_head.s32, 3, 6, 4, 0x1d, 3, HOME->slot_index.u16);
	while (objekt_b) {
		if (objekt_b->f_1c.s32 == HOME->entity_id.s32) {
			if (objekt_b->f_12.u8 < 0x21) {
				/* 0x0602-0x06b5: repair the cart */
				memset(&m, 0, sizeof(m));
				m.type = 0x10;
				m.state = ENTITIES[HOME->slot_index.u16].entity_id.s32;
				m.f0c = HOME->entity_id.s32;
				m.flag2 = 1;
				m.p28 = *(int*) &gm_GameTime;
				m.p2c = (*(int*) &gm_GameTimeHour);
				m.p30 = gm_GameTimeSliceDword;
				m.p34 = gm_GameTimeTailWord;
				gm_AddTime(&m.p28, 0, 0, 0xa);
				m.f58 = objekt_b->entity_id.s32;
				m.slots[0] = 5;
				*(int*) ((char*) &m + 0x84) = 0;
				m.f5c = 0x64 - objekt_b->f_12.u8;
				cm_SendCopyEntityData((int) &m);
				objekt_b = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
				continue;
			}

			/* 0x06b5-0x06e4: is the cart already in use? */
			handlung = he_StartHandlungSearch(2, 0, 0xb, 3, HOME->entity_id.s32);
			while (handlung && handlung->f_ac.s32 != objekt_b->entity_id.s32) {
				handlung = he_fn_Handlung();
			}
			if (!handlung) {
				/* 0x06e4-0x0780: prepare the cart stock and message */
				anzahl = 0;
				n = 0;
				memset(&m, 0, sizeof(m));
				if (he_CountActiveTradeActions() > ai_GetMaxActiveTradeActions()) {
					*(unsigned char*) ((char*) &m + 0x9d) = 1;
				}
				for (i = 0; i < 3; i++) {
					m.ids[i] = 0;
					m.slots[i] = -1;
					m.ids[3 + i] = 0;
					m.slots[3 + i] = -1;
				}
				gm_CalcEntityInventoryStats((char*) objekt_b, &s2);
				objekt_a = gm_QueryEntities(objekt_b->children, 1, 0, 0x1dd);
				if (!objekt_a) {
					objekt_a = gm_QueryEntities(objekt_b->children, 1, 0, 0x1dd);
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
						for (j = 0; !gefunden && j < ai_ProductionGoodsCount; j++) {
							if (s1.ids[i] == TOWN_STOCK[j].object_id) {
								gefunden = 1;
							}
						}
						for (j = 0; !gefunden && j < ai_ResourceRequestCount; j++) {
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
						for (j = 0; !gefunden && j < ai_ProductionGoodsCount; j++) {
							if (s3.ids[i] == TOWN_STOCK[j].object_id) {
								gefunden = 1;
							}
						}
						for (j = 0; !gefunden && j < ai_ResourceRequestCount; j++) {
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
				for (i = 0; anzahl < 3 && i < ai_ProductionGoodsCount; i++) {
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
				for (i = 0; anzahl < 3 && i < ai_ResourceRequestCount; i++) {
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
				for (i = 0; n < 3 && i < ai_ResourceRequestCount; i++) {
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
					if ((char*) besitzer == ai_CurrentMeisterBuilding) {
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
					m.p28 = *(int*) &gm_GameTime;
					m.p2c = (*(int*) &gm_GameTimeHour);
					m.p30 = gm_GameTimeSliceDword;
					m.p34 = gm_GameTimeTailWord;
					m.flag2 = 1;
					m.f58 = objekt_b->entity_id.s32;
					m.f5c = n;
					m.f60 = besitzer->entity_id.s32;
					if (!ai_MeisterTradeAbortFlag) {
						cm_SendCopyEntityData((int) &m);
						ai_DispatchedTradeCount++;
					}
				}
			}
		}

		/* 0x1755-0x1788: put the nested query back on this cart */
		if (gm_QueryEntities(HOME->object_list_head.s32, 3, 6, 4, 0x1d, 3, HOME->slot_index.u16) != objekt_b) {
			while ((OBJECT_INSTANCE*) gm_NextEntityQueryMatch() != objekt_b) {
				;
			}
		}
		objekt_b = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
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
