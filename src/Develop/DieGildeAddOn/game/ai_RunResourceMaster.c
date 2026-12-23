#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>
/* g_100d0c0: 0x58-byte object records.  The four dwords at +4 select the
 * building instances; +0x54 carries the state flags. */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/plant_info.h"
#include "Develop/client_types.h"
#pragma pack(push, 1)
#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "production_goods.h"

/* g_7f4ca0: 0x21c-byte map records. */
typedef struct Ent {
	unsigned short id; /* 0x000 */
	unsigned char f2;  /* 0x002 */
	char pad3[5];
	unsigned char f8; /* 0x008 */
	char pad9[0x15c];
	unsigned char worker_role_id; /* 0x165 */
	char pad166[6];
	int f16c; /* 0x16c */
	char pad170[0xc];
	char* host; /* 0x17c */
	char pad180[4];
	int f184; /* 0x184 */
	char pad188[0x94];
} Ent;

/* g_868050: 0x24d-byte level records. */
typedef struct Lvl {
	unsigned char kind; /* 0x000 */
	char pad1[0x246];
	unsigned char level; /* 0x247 */
	char pad248[5];
} Lvl;

/* lpObjektePROT: 0x41-byte item definitions. */
typedef struct ItemDef {
	unsigned char kind; /* 0x00 */
	char pad1[0x25];
	unsigned short f26; /* 0x26 */
	char pad28[0xe];
	unsigned short f36; /* 0x36 */
	char pad38[9];
} ItemDef;

/* Scheduler state handed to ai_DispatchMeisterAction. */
typedef struct Msg {
	int kind;   /* 0x00 */
	char* self; /* 0x04 */
	char* rec;  /* 0x08 */
	char* p0c;  /* 0x0c */
	char* p10;  /* 0x10 */
	int want;   /* 0x14 */
	int avail;  /* 0x18 */
	int sent;   /* 0x1c */
	int total;  /* 0x20 */
} Msg;
#pragma pack(pop)

extern Ent gm_EntitySlotTable[];
extern unsigned char* lpGebaeudePROT;
extern char* lpObjektePROT;
extern char gm_EntityIdField[];
extern char gm_GameTime[];
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int ai_ProductionGoodsCount;
extern int ai_ResourceRequestCount;
extern LightState ai_MeisterDebugState;
extern int ai_MeisterHelperCount;

char* gm_QueryEntities(int, int, int, ...);
char* gm_NextEntityQueryMatch(void);
char* he_StartHandlungSearch(int, int, int, int, int);
void* gm_FindCityItemHolder(int);
void ai_CollectBuildingGoodsPlan(char*, char*, char*);
int ai_CanProduceGood(char*, int*, int);
void ai_PlanGoodIngredients(char*, int*);
void ai_ManageMeisterWorkers(char*);
void ai_BuyStallGoods(char*);
void gm_TryAutoUpgradeBuildingSlots(char*, char*, int);
void ai_RequestAusbauUpgrade(char*, char*, int);
void ai_CancelBlockedActions(char*, int);
void ai_DispatchMeisterAction(int*);
void ai_MeisterCollectTrans(char*);
void ai_MeisterTrade(char*, char*);
void ai_RequestProductionGoods(char*);
void cm_SendCopyEntityData(char*);
#include "Develop/DieGildeAddOn/game/he_action.h"
extern char d3_Universes[];
extern int ai_MeisterDebugProdCount;
extern char ai_MeisterDebugProdRecords[];
extern int* rd_SupermapSceneSource;
int cm_SendChainRecordLookup(
	int entity_id,
	char grid_x,
	char grid_y,
	int plant_type_id,
	char lookup_mode,
	int action_serial
);
void* gm_eval_SlotVoll(char*, int, int);
int init_AllocateGebaeudeSceneSlot(char*);
int hp_PickWeightedProdItem(int);
int plt_CheckZoneAvailability(int, int, int, int);
int gm_RandomMod(int);
typedef struct Master47de Master47de;

#if defined(REBREW_GOLD)
#define RESOURCE_SCENE_GRID ((int) d3_Universes + 0xac)
#define RESOURCE_SCENE_STRIDE 0x3e0
#define RESOURCE_COPY_COUNT ((int) &ai_MeisterDebugProdCount)
#define RESOURCE_COPY_BUFFER ((int) ai_MeisterDebugProdRecords)
#elif defined(REBREW_GOLDDETL)
#define RESOURCE_SCENE_GRID ((int) d3_Universes + 0xac)
#define RESOURCE_SCENE_STRIDE 0x3dc
#define RESOURCE_COPY_COUNT ((int) &ai_MeisterDebugProdCount)
#define RESOURCE_COPY_BUFFER ((int) ai_MeisterDebugProdRecords)
#else
#define RESOURCE_SCENE_GRID ((int) &rd_SupermapSceneSource)
#define RESOURCE_SCENE_STRIDE 0x3dc
#define RESOURCE_COPY_COUNT ((int) &ai_MeisterDebugState + 0x1c)
#define RESOURCE_COPY_BUFFER ((int) &ai_MeisterDebugState + 0x1a0)
#endif

/* ADDRESS: GOLDTL 0x0047f6b0 */
/* ADDRESS: GOLDDETL 0x0046e660 */
/* ADDRESS: GOLDDE 0x004801f0 */
void ai_RunResourceMaster(Master47de* master)
{
	register char* prod_slot;
	register char* craft_slot;
	register ENTITY_SLOT* meister;
	Msg st;
	int* p2;
	int i;
	OBJECT_INSTANCE* store_slot;
	int t;
	int trade_action_found;
	BUILDING_RECORD* h;
	char* q;
	int j;
	int n;
	int v;

	meister = (ENTITY_SLOT*) master;
	prod_slot = gm_QueryEntities(*(int*) (meister->home_building.p + 0x5d), 2, 6, 0, 0xff);
	if (prod_slot == 0) {
		return;
	}
	craft_slot = gm_QueryEntities(*(int*) (meister->home_building.p + 0x5d), 2, 6, 0, 0x2a);
	if (craft_slot == 0) {
		return;
	}
	store_slot = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (meister->home_building.p + 0x5d), 1, 0, 0xfe);
	if (store_slot == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan((char*) meister, prod_slot, craft_slot);

	if (ai_ProductionGoodsCount > 0) {
		p2 = &ai_ProductionGoodsPlans[0].building_indices[0];
		for (n = ai_ProductionGoodsCount; n != 0; n--) {
			q = (char*) p2;
			for (i = 4; i != 0; i--) {
				if (*(int*) q >= 0 && ai_ResourceRequests[*(int*) q].parent_index >= 0) {
					ai_ProductionGoodsPlans[ai_ResourceRequests[*(int*) q].parent_index].flags |= 4;
					for (j = 0; j < ai_ResourceRequestCount; j++) {
						if (ai_ProductionGoodsPlans[ai_ResourceRequests[*(int*) q].parent_index].goods_id ==
							ai_ResourceRequests[j].goods_id) {
							ai_ResourceRequests[j].flags |= 4;
						}
					}
				}
				q += 4;
			}
			p2 += 0x16;
		}
	}

	ai_ManageMeisterWorkers((char*) meister);
	gm_TryAutoUpgradeBuildingSlots(craft_slot, (char*) meister, 0xa);
	ai_RequestAusbauUpgrade(craft_slot, (char*) meister, 0x19);
	ai_BuyStallGoods((char*) meister);
	if ((meister->f_1c8.u8 & 0x10) == 0 &&
		((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) (meister->home_building.p)].category != 0xb) {
		q = gm_QueryEntities(((OBJECT_INSTANCE*) prod_slot)->children, 1, 4, 0x17);
		if (q != 0) {
			do {
				if (*(int*) (q + 0xe) == 1) {
					break;
				}
				q = gm_NextEntityQueryMatch();
			} while (q != 0);
			if (q == 0) {
				meister->f_1c8.s32 |= 0x10;
				goto done_m;
			}
			{
				char m[0xf8];
				memset(m, 0, sizeof(m));
				h = (BUILDING_RECORD*) meister->home_building.p;
				m[4] = 9;
				((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_EntityIdField + h->slot_index.u16 * 0x21c);
				((HE_MESSAGE_HEADER*) m)->f_c.s32 = h->entity_id.s32;
				((HE_MESSAGE_HEADER*) m)->f_10 = 0;
				((HE_MESSAGE_HEADER*) m)->f_14 = 0;
				((HE_MESSAGE_HEADER*) m)->game_time = *(int*) &gm_GameTime;
				((HE_MESSAGE_HEADER*) m)->game_time_hour.s32 = gm_GameTimeHour;
				((HE_MESSAGE_HEADER*) m)->game_time_slice = gm_GameTimeSliceDword;
				((HE_MESSAGE_HEADER*) m)->game_time_tail.s16 = gm_GameTimeTailWord;
				m[0x36] = 1;
				*(int*) (m + 0x58) = h->entity_id.s32;
				*(int*) (m + 0x5c) = ((OBJECT_INSTANCE*) prod_slot)->entity_id.s32;
				*(int*) (m + 0x60) = store_slot->entity_id.s32;
				cm_SendCopyEntityData(m);
			}
		}
		meister->f_1c8.s32 |= 0x10;
	done_m:;
	}
	else {
		q = prod_slot;
	}

	trade_action_found = 0;
	{
		char* trade_action;
		trade_action = he_StartHandlungSearch(2, 0, 9, 3, *(int*) (meister->home_building.p + 1));
		if (trade_action != 0) {
			if (meister->f_17c.s32 != (int) trade_action) {
				((void (*)(char*, int, int, int))
					 he_AssignActionSlot)(meister->home_building.p, 0, meister->entity_index.u16, (int) trade_action);
			}
			trade_action_found = 1;
		}
	}
	h = (BUILDING_RECORD*) meister->home_building.p;
	if (gm_EntitySlotTable[h->slot_index.u16].f2 == 6) {
		v = hp_PickWeightedProdItem((int) h);
		if (q != 0) {
			i = 0;
			q = (char*) &ai_ProductionGoodsPlans[0];
			for (; q < (char*) &ai_ProductionGoodsPlans[0x20]; i++) {
				if (*(int*) q == v) {
					goto found;
				}
				q += 0x58;
			}
		}
	}
	goto scan;

found:
	if ((int) ((OBJECT_INSTANCE*) craft_slot)->f_1c.u8[0] < ai_ProductionGoodsPlans[i].min_1) {
		goto scan;
	}
	v = ai_ProductionGoodsPlans[i].min_2;
	if ((int) ((OBJECT_INSTANCE*) craft_slot)->f_1c.u8[1] < v) {
		goto scan;
	}
	if (ai_ProductionGoodsPlans[i].capacity <
		(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036) {
		goto scan;
	}
	v = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id);
	if (v == 0) {
		goto scan;
	}
	t = (int) gm_eval_SlotVoll((char*) v, ai_ProductionGoodsPlans[i].goods_id, 0xf4240);
	if (t < (int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036 +
				ai_ProductionGoodsPlans[i].stock) {
		goto scan;
	}
	if (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].kind == 0x17) {
		q = gm_QueryEntities(store_slot->children, 1, 0, ai_ProductionGoodsPlans[i].goods_id);
		if (q == 0) {
			goto scan;
		}
		if (*(int*) (q + 0xe) <
			(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036) {
			goto scan;
		}
		v = ai_ProductionGoodsPlans[i].flags;
		v |= 8;
		ai_ProductionGoodsPlans[i].flags = v;
	}
	else if (ai_CanProduceGood((char*) meister, (int*) &ai_ProductionGoodsPlans[i], 1)) {
		v = ai_ProductionGoodsPlans[i].flags;
		v |= 8;
		ai_ProductionGoodsPlans[i].flags = v;
	}
	else if (!ai_CanProduceGood((char*) meister, (int*) &ai_ProductionGoodsPlans[i], 0)) {
		goto scan;
	}
	ai_PlanGoodIngredients((char*) meister, (int*) &ai_ProductionGoodsPlans[i]);
	goto planned;

scan:
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].flags & 4) {
			continue;
		}
		if ((int) ((OBJECT_INSTANCE*) craft_slot)->f_1c.u8[0] < ai_ProductionGoodsPlans[i].min_1) {
			continue;
		}
		if ((int) ((OBJECT_INSTANCE*) craft_slot)->f_1c.u8[1] < ai_ProductionGoodsPlans[i].min_2) {
			continue;
		}
		if (ai_ProductionGoodsPlans[i].capacity <
			(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036) {
			continue;
		}
		v = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id);
		if (v == 0) {
			continue;
		}
		t = (int) gm_eval_SlotVoll((char*) v, ai_ProductionGoodsPlans[i].goods_id, 0xf4240);
		v = (int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036;
		if (t < v + ai_ProductionGoodsPlans[i].stock) {
			continue;
		}
		if (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].kind == 0x17) {
			q = gm_QueryEntities(store_slot->children, 1, 0, ai_ProductionGoodsPlans[i].goods_id);
			if (q == 0) {
				continue;
			}
			if (*(int*) (q + 0xe) <
				(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036) {
				continue;
			}
			ai_ProductionGoodsPlans[i].flags |= 8;
			ai_PlanGoodIngredients((char*) meister, (int*) &ai_ProductionGoodsPlans[i]);
			goto after;
		}
		else if (ai_CanProduceGood((char*) meister, (int*) &ai_ProductionGoodsPlans[i], 1)) {
			ai_ProductionGoodsPlans[i].flags |= 8;
			ai_PlanGoodIngredients((char*) meister, (int*) &ai_ProductionGoodsPlans[i]);
			goto after;
		}
	}

after:
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (ai_ProductionGoodsPlans[i].flags & 8) {
			break;
		}
		if (ai_ProductionGoodsPlans[i].flags & 4) {
			continue;
		}
		if (ai_ProductionGoodsPlans[i].min_1 > (int) ((OBJECT_INSTANCE*) craft_slot)->f_1c.u8[0]) {
			continue;
		}
		if ((int) ((OBJECT_INSTANCE*) craft_slot)->f_1c.u8[1] < ai_ProductionGoodsPlans[i].min_2) {
			continue;
		}
		if (ai_ProductionGoodsPlans[i].capacity <
			(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036) {
			continue;
		}
		v = (int) gm_FindCityItemHolder(ai_ProductionGoodsPlans[i].goods_id);
		if (v == 0) {
			continue;
		}
		t = (int) gm_eval_SlotVoll((char*) v, ai_ProductionGoodsPlans[i].goods_id, 0xf4240);
		v = (int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036;
		if (t < v + ai_ProductionGoodsPlans[i].stock) {
			continue;
		}
		if (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].kind == 0x17) {
			ai_ProductionGoodsPlans[i].flags |= 0x10;
			break;
		}
		if (ai_CanProduceGood((char*) meister, (int*) &ai_ProductionGoodsPlans[i], 0)) {
			ai_PlanGoodIngredients((char*) meister, (int*) &ai_ProductionGoodsPlans[i]);
			break;
		}
	}

planned:
	p2 = &ai_ProductionGoodsPlans[0].flags;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((*p2 & 8) != 0) {
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].kind == 0x17) {
				if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) (meister->home_building.p)].category ==
					0xb) {
					*p2 |= 0x10;
				}
				else {
					q = gm_QueryEntities(store_slot->children, 1, 0, ai_ProductionGoodsPlans[i].goods_id);
					if (q == 0 ||
						*(int*) (q + 0xe) <
							(int) ((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id].value_036) {
						*p2 = (*p2 & ~8) | 0x10;
					}
				}
			}
			else {
				q = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[i].goods_id]
						.ingredient_amounts[0];
				for (j = 0; j != 4; j++) {
					if (ai_ResourceRequests[ai_ProductionGoodsPlans[i].building_indices[j]].stock <
						(int) *(unsigned short*) q) {
						*p2 &= ~8;
					}
					q += 2;
				}
			}
		}
		p2 += 0x16;
	}

	ai_CancelBlockedActions((char*) meister, 4);
	ai_CancelBlockedActions((char*) meister, 8);
	ai_CancelBlockedActions((char*) meister, 3);

	st.avail = 0;
	{
		Ent* worker_entity;

		v = meister->home_building.s32;
		n = 0;
		worker_entity = gm_EntitySlotTable;
		for (; worker_entity < &gm_EntitySlotTable[0x300]; worker_entity++) {
			if (worker_entity->f8 > 0 && worker_entity->id != 0xffff && worker_entity->f2 != 0xa &&
				worker_entity->f16c == v && worker_entity->worker_role_id != 0 && worker_entity->f184 != 0 &&
				*(int*) (worker_entity->f184 + 0x2c) == *(int*) ((char*) v + 1) &&
				(worker_entity->host == 0 || *(unsigned char*) worker_entity->host != 0x28) &&
				!(trade_action_found != 0 && (char*) meister == (char*) worker_entity)) {
				((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) v, 0, worker_entity->id, 0);
				n++;
			}
		}
	}
	st.avail = n;
	if ((char*) meister->home_building.s32 == ai_MeisterDebugState.owner) {
		ai_MeisterHelperCount = st.avail;
	}
	st.want = 0;
	{
		int* plan_flags_cursor;

		h = (BUILDING_RECORD*) lpGebaeudePROT;
		plan_flags_cursor = &ai_ProductionGoodsPlans[0].flags;
		for (n = ai_ProductionGoodsCount; n != 0; n--) {
			if (*plan_flags_cursor & 8) {
				st.want++;
			}
			if (*plan_flags_cursor & 0x10) {
				if (((BUILDING_PROTOTYPE*) h)[*(unsigned char*) (meister->home_building.p)].category != 0xb) {
					st.want++;
				}
			}
			plan_flags_cursor = (int*) ((char*) plan_flags_cursor + 0x58);
		}
	}
	if (st.want >= st.avail) {
		st.want = st.avail;
	}
	if (st.avail == 0 || st.want == 0) {
		ai_MeisterCollectTrans((char*) meister);
		ai_MeisterTrade((char*) meister, craft_slot);
		return;
	}

	st.p10 = (char*) store_slot;
	st.p0c = craft_slot;
	st.self = (char*) meister;
	st.total = 0;
	st.sent = 0;
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) (meister->home_building.p)].category != 0xb) {
		goto ltail;
	}
	if ((unsigned short) gm_GameTimeHour % 2 != 0) {
		if ((meister->f_1b4.s32 & 0x20) != 0) {
			goto ltail;
		}
	}
	else {
		meister->f_1b4.s32 &= ~0x20;
		goto ltail;
	}
	v = init_AllocateGebaeudeSceneSlot(meister->home_building.p);
	p2 = *(char**) (RESOURCE_SCENE_GRID + v * RESOURCE_SCENE_STRIDE);
	if (p2 == 0) {
		return;
	}
	n = *(int*) (meister->home_building.p + 0x71);
	{
		int plantable_kind;
		unsigned short random_plan_index;
		char* plant_info;

		for (i = 0; i < 8; i++) {
			if (strstr((char*) p2 + 0x7e24 + i * 0x40, "PFLANZBAR") != 0) {
				plantable_kind = i;
			}
		}
		for (i = 0; i < ai_ProductionGoodsCount * 4; i++) {
			random_plan_index = gm_RandomMod(ai_ProductionGoodsCount);
			t = random_plan_index;
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[t].goods_id].kind == 0x17) {
				break;
			}
		}
		if (((OBJECT_PROTOTYPE*) lpObjektePROT)[ai_ProductionGoodsPlans[t].goods_id].kind != 0x17) {
			goto lflag;
		}
		plant_info = plt_FindPlantInfo(ai_ProductionGoodsPlans[t].goods_id);
		v = 0;
		for (i = 0; v < 4 && i < *p2; i++) {
			for (j = 0; v < 4 && j < *p2; j++) {
				if ((int) *(unsigned char*) (*(int*) ((char*) p2 + 0x14) + i * *p2 + j) != plantable_kind) {
					continue;
				}
				if (plt_CheckZoneAvailability(n, j, i, ((PLANT_INFO_VIEW*) plant_info)->footprint_width.u8) == 0) {
					continue;
				}
				cm_SendChainRecordLookup(
					*(int*) (meister->home_building.p + 1),
					j,
					i,
					((PLANT_INFO_VIEW*) plant_info)->id,
					0,
					-1
				);
				v++;
			}
		}
	}
lflag:
	meister->f_1b4.s32 |= 0x20;

ltail:
	{
		char* rec;

		rec = (char*) &ai_ProductionGoodsPlans[0];
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (((PRODUCTION_GOODS_RECORD*) rec)->flags & 0x10) {
				if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) (meister->home_building.p)].category !=
					0xb) {
					st.kind = 8;
					st.rec = rec;
					ai_DispatchMeisterAction((int*) &st);
				}
			}
			if (((PRODUCTION_GOODS_RECORD*) rec)->flags & 8) {
				st.rec = rec;
				if (((OBJECT_PROTOTYPE*) lpObjektePROT)[((PRODUCTION_GOODS_RECORD*) rec)->goods_id].kind == 0x17) {
					if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) (meister->home_building.p)].category !=
						0xb) {
						st.kind = 3;
					}
					else {
						st.kind = 0x28;
						ai_DispatchMeisterAction((int*) &st);
						if (ai_MeisterDebugState.owner == (char*) meister->home_building.s32 &&
							ai_MeisterDebugProdCount < 4) {
							*(PRODUCTION_GOODS_RECORD*) (RESOURCE_COPY_BUFFER + ai_MeisterDebugProdCount * 0x58) =
								*(PRODUCTION_GOODS_RECORD*) st.rec;
							ai_MeisterDebugProdCount = ai_MeisterDebugProdCount + 1;
						}
						goto next_rec;
					}
				}
				else {
					st.kind = 4;
				}
				ai_DispatchMeisterAction((int*) &st);
				if ((char*) meister->home_building.s32 == ai_MeisterDebugState.owner && ai_MeisterDebugProdCount < 4) {
					*(PRODUCTION_GOODS_RECORD*) (RESOURCE_COPY_BUFFER + ai_MeisterDebugProdCount * 0x58) =
						*(PRODUCTION_GOODS_RECORD*) st.rec;
					ai_MeisterDebugProdCount = ai_MeisterDebugProdCount + 1;
				}
			}
		next_rec:
			rec += 0x58;
		}
	}

	ai_RequestProductionGoods(craft_slot);
	ai_MeisterCollectTrans((char*) meister);
	ai_MeisterTrade((char*) meister, craft_slot);
	return;
}
