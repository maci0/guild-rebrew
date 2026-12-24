/* AI: production pass of a Meister in a raw material building (type category 2). */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/plant_info.h"
#include "Develop/DieGildeAddOn/game/production_goods.h"
#include "Develop/client_types.h"

#include <string.h>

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

/* The 0xb00-byte debug block behind ai_MeisterDebugState. */
typedef struct {
	char* owner;                           /* +0x000 */
	char pad_4[0x10];                      /* +0x004 */
	int helper_count;                      /* +0x014 */
	int tracked_count;                     /* +0x018 */
	int dispatched_count;                  /* +0x01c */
	int entry_counts[8];                   /* +0x020 */
	PRODUCTION_GOODS_RECORD tracked[4];    /* +0x040 */
	PRODUCTION_GOODS_RECORD dispatched[4]; /* +0x1a0 */
	GOODS_PLAN_ENTRY entries[32];          /* +0x300 */
} MEISTER_DEBUG_BLOCK;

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

extern pos14_7f4c00 gm_GameTime;
extern LightState ai_MeisterDebugState;
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d3_Universes[];
extern int* rd_SupermapSceneSource;

OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
char* he_StartHandlungSearch(int, int, int, int, int);
void* gm_FindCityItemHolder(int);
void ai_CollectBuildingGoodsPlan(ENTITY_SLOT*, OBJECT_INSTANCE*, OBJECT_INSTANCE*);
int ai_CanProduceGood(ENTITY_SLOT*, PRODUCTION_GOODS_RECORD*, int);
void ai_PlanGoodIngredients(ENTITY_SLOT*, PRODUCTION_GOODS_RECORD*);
void ai_ManageMeisterWorkers(ENTITY_SLOT*);
void ai_BuyStallGoods(ENTITY_SLOT*);
void gm_TryAutoUpgradeBuildingSlots(OBJECT_INSTANCE*, ENTITY_SLOT*, int);
void ai_RequestAusbauUpgrade(OBJECT_INSTANCE*, ENTITY_SLOT*, int);
void ai_CancelBlockedActions(ENTITY_SLOT*, int);
void ai_DispatchMeisterAction(MEISTER_REQUEST*);
void ai_MeisterCollectTrans(ENTITY_SLOT*);
void ai_MeisterTrade(ENTITY_SLOT*, OBJECT_INSTANCE*);
void ai_RequestProductionGoods(OBJECT_INSTANCE*);
void cm_SendCopyEntityData(COPY_MESSAGE*);
#include "Develop/DieGildeAddOn/game/he_action.h"
int cm_SendChainRecordLookup(
	int entity_id,
	char grid_x,
	char grid_y,
	int plant_type_id,
	char lookup_mode,
	int action_serial
);
int gm_eval_SlotVoll(void*, int, int);
int init_AllocateGebaeudeSceneSlot(char*);
int hp_PickWeightedProdItem(int);
unsigned short gm_RandomMod(int);
char* plt_FindPlantInfo(int);
int plt_CheckZoneAvailability(int, unsigned int, unsigned int, int);

#define PLANS ai_ProductionGoodsPlans
#define REQUESTS ai_ResourceRequests
#define PROT(id) (((OBJECT_PROTOTYPE*) lpObjektePROT)[id])
#define ENTITIES ((ENTITY_SLOT*) gm_EntitySlotTable)
#define HOME ((BUILDING_RECORD*) meister->home_building.p)
#define HOME_CATEGORY (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[HOME->type.u8].category)
#define MEISTER_DEBUG (*(MEISTER_DEBUG_BLOCK*) &ai_MeisterDebugState)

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

	prod = gm_QueryEntities(HOME->object_list_head.s32, 2, 6, 0, 0xff);
	if (prod == 0) {
		return;
	}
	craft = gm_QueryEntities(HOME->object_list_head.s32, 2, 6, 0, 0x2a);
	if (craft == 0) {
		return;
	}
	store = gm_QueryEntities(HOME->object_list_head.s32, 1, 0, 0xfe);
	if (store == 0) {
		return;
	}
	ai_CollectBuildingGoodsPlan(meister, prod, craft);

	/* A planned good that is an ingredient of another one is not made for itself. */
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		for (j = 0; j < 4; j++) {
			if (PLANS[i].building_indices[j] >= 0 && REQUESTS[PLANS[i].building_indices[j]].parent_index >= 0) {
				PLANS[REQUESTS[PLANS[i].building_indices[j]].parent_index].flags |= 4;
				for (k = 0; k < ai_ResourceRequestCount; k++) {
					if (PLANS[REQUESTS[PLANS[i].building_indices[j]].parent_index].goods_id == REQUESTS[k].goods_id) {
						REQUESTS[k].flags |= 4;
					}
				}
			}
		}
	}

	ai_ManageMeisterWorkers(meister);
	gm_TryAutoUpgradeBuildingSlots(craft, meister, 10);
	ai_RequestAusbauUpgrade(craft, meister, 0x19);
	ai_BuyStallGoods(meister);

	/* Once per round: ask for the setup of the first raw material entry of quantity 1.
	 * item stays unset when this block is skipped, as in the native code: the test below
	 * then reads its stack slot, which still holds prod (GOLDTL 0x0047f950). */
	if ((meister->f_1c8.u8 & 0x10) == 0 && HOME_CATEGORY != 0xb) {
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
			message.owner_entity_id = ENTITIES[HOME->slot_index.u16].entity_id.s32;
			message.building_entity_id = HOME->entity_id.s32;
			message.f_10 = 0;
			message.f_14 = 0;
			message.time_a = gm_GameTime.a;
			message.time_b = gm_GameTime.b;
			message.time_c = gm_GameTime.c;
			message.time_d = gm_GameTime.d;
			message.f_36 = 1;
			message.f_58 = HOME->entity_id.s32;
			message.f_5c = prod->entity_id.s32;
			message.f_60 = store->entity_id.s32;
			cm_SendCopyEntityData(&message);
		}
		meister->f_1c8.s32 |= 0x10;
	}

	action_found = 0;
	action = he_StartHandlungSearch(2, 0, 9, 3, HOME->entity_id.s32);
	if (action != 0) {
		if (meister->f_17c.p != action) {
			he_AssignActionSlot(HOME, 0, meister->entity_index.u16, (unsigned char*) action);
		}
		action_found = 1;
	}

	if (ENTITIES[HOME->slot_index.u16].entity_state.u8 == 6) {
		wanted = hp_PickWeightedProdItem((int) HOME);
		if (item != 0) {
			for (i = 0; i < 0x20; i++) {
				if (PLANS[i].goods_id == wanted) {
					if (craft->f_1c.u8[0] >= PLANS[i].min_1 && craft->f_1c.u8[1] >= PLANS[i].min_2 &&
						PLANS[i].capacity >= PROT(PLANS[i].goods_id).value_036 &&
						(holder = gm_FindCityItemHolder(PLANS[i].goods_id)) != 0) {
						room = gm_eval_SlotVoll(holder, PLANS[i].goods_id, 1000000);
						if (room >= PROT(PLANS[i].goods_id).value_036 + PLANS[i].stock) {
							if (PROT(PLANS[i].goods_id).kind == 0x17) {
								item = gm_QueryEntities(store->children, 1, 0, PLANS[i].goods_id);
								if (item == 0 || item->quantity < PROT(PLANS[i].goods_id).value_036) {
									break;
								}
							}
							else if (!ai_CanProduceGood(meister, &PLANS[i], 1)) {
								if (!ai_CanProduceGood(meister, &PLANS[i], 0)) {
									break;
								}
								ai_PlanGoodIngredients(meister, &PLANS[i]);
								goto planned;
							}
							PLANS[i].flags |= 8;
							ai_PlanGoodIngredients(meister, &PLANS[i]);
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
		if (PLANS[i].flags & 4) {
			continue;
		}
		if (craft->f_1c.u8[0] < PLANS[i].min_1) {
			continue;
		}
		if (craft->f_1c.u8[1] < PLANS[i].min_2) {
			continue;
		}
		if (PLANS[i].capacity < PROT(PLANS[i].goods_id).value_036) {
			continue;
		}
		holder = gm_FindCityItemHolder(PLANS[i].goods_id);
		if (holder == 0) {
			continue;
		}
		room = gm_eval_SlotVoll(holder, PLANS[i].goods_id, 1000000);
		if (room < PROT(PLANS[i].goods_id).value_036 + PLANS[i].stock) {
			continue;
		}
		if (PROT(PLANS[i].goods_id).kind == 0x17) {
			item = gm_QueryEntities(store->children, 1, 0, PLANS[i].goods_id);
			if (item == 0 || item->quantity < PROT(PLANS[i].goods_id).value_036) {
				continue;
			}
		}
		else if (!ai_CanProduceGood(meister, &PLANS[i], 1)) {
			continue;
		}
		PLANS[i].flags |= 8;
		ai_PlanGoodIngredients(meister, &PLANS[i]);
		break;
	}

	/* Otherwise the first good that lacks ingredients. */
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (PLANS[i].flags & 8) {
			break;
		}
		if (PLANS[i].flags & 4) {
			continue;
		}
		if (craft->f_1c.u8[0] < PLANS[i].min_1) {
			continue;
		}
		if (craft->f_1c.u8[1] < PLANS[i].min_2) {
			continue;
		}
		if (PLANS[i].capacity < PROT(PLANS[i].goods_id).value_036) {
			continue;
		}
		holder = gm_FindCityItemHolder(PLANS[i].goods_id);
		if (holder == 0) {
			continue;
		}
		room = gm_eval_SlotVoll(holder, PLANS[i].goods_id, 1000000);
		if (room < PROT(PLANS[i].goods_id).value_036 + PLANS[i].stock) {
			continue;
		}
		if (PROT(PLANS[i].goods_id).kind == 0x17) {
			PLANS[i].flags |= 0x10;
			break;
		}
		if (ai_CanProduceGood(meister, &PLANS[i], 0)) {
			ai_PlanGoodIngredients(meister, &PLANS[i]);
			break;
		}
	}

planned:
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (PLANS[i].flags & 8) {
			if (PROT(PLANS[i].goods_id).kind == 0x17) {
				if (HOME_CATEGORY == 0xb) {
					PLANS[i].flags |= 0x10;
				}
				else {
					item = gm_QueryEntities(store->children, 1, 0, PLANS[i].goods_id);
					if (item == 0 || item->quantity < PROT(PLANS[i].goods_id).value_036) {
						PLANS[i].flags &= ~8;
						PLANS[i].flags |= 0x10;
					}
				}
			}
			else {
				for (j = 0; j < 4; j++) {
					if (REQUESTS[PLANS[i].building_indices[j]].stock < PROT(PLANS[i].goods_id).ingredient_amounts[j]) {
						PLANS[i].flags &= ~8;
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
		if (ENTITIES[i].health.u8 > 0 && ENTITIES[i].entity_index.u16 != 0xffff && ENTITIES[i].entity_state.u8 != 0xa &&
			ENTITIES[i].home_building.p == meister->home_building.p && ENTITIES[i].role_id.u8 != 0 &&
			ENTITIES[i].character_instance.p != 0 &&
			*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
				((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32 &&
			(ENTITIES[i].f_17c.p == 0 || *(unsigned char*) ENTITIES[i].f_17c.p != 0x28) &&
			(!action_found || meister != &ENTITIES[i])) {
			he_AssignActionSlot(HOME, 0, ENTITIES[i].entity_index.u16, 0);
			request.workers++;
		}
	}
	if (MEISTER_DEBUG.owner == meister->home_building.p) {
		MEISTER_DEBUG.helper_count = request.workers;
	}
	request.jobs = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if (PLANS[i].flags & 8) {
			request.jobs++;
		}
		if ((PLANS[i].flags & 0x10) && HOME_CATEGORY != 0xb) {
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
	if (HOME_CATEGORY == 0xb) {
		if ((unsigned short) gm_GameTime.b % 2 == 0) {
			meister->f_1b4.s32 &= ~0x20;
		}
		else if ((meister->f_1b4.s32 & 0x20) == 0) {
			scene = INTERIOR(init_AllocateGebaeudeSceneSlot(meister->home_building.p));
			if (scene == 0) {
				return;
			}
			plant_map = HOME->plant_map.s32;
			for (i = 0; i < 8; i++) {
				if (strstr(scene->layers[i], "PFLANZBAR")) {
					layer = i;
				}
			}
			for (i = 0; i < ai_ProductionGoodsCount * 4; i++) {
				room = gm_RandomMod(ai_ProductionGoodsCount);
				if (PROT(PLANS[room].goods_id).kind == 0x17) {
					break;
				}
			}
			if (PROT(PLANS[room].goods_id).kind == 0x17) {
				plant = (PLANT_INFO_VIEW*) plt_FindPlantInfo(PLANS[room].goods_id);
				planted = 0;
				for (i = 0; planted < 4 && i < scene->size; i++) {
					for (j = 0; planted < 4 && j < scene->size; j++) {
						if (scene->tiles[i * scene->size + j] == layer &&
							plt_CheckZoneAvailability(plant_map, j, i, plant->footprint_width.u8)) {
							cm_SendChainRecordLookup(HOME->entity_id.s32, j, i, plant->id, 0, -1);
							planted++;
						}
					}
				}
			}
			meister->f_1b4.s32 |= 0x20;
		}
	}

	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		if ((PLANS[i].flags & 0x10) && HOME_CATEGORY != 0xb) {
			request.kind = 8;
			request.rec = &PLANS[i];
			ai_DispatchMeisterAction(&request);
		}
		if (PLANS[i].flags & 8) {
			if (PROT(PLANS[i].goods_id).kind == 0x17) {
				if (HOME_CATEGORY != 0xb) {
					request.kind = 3;
					request.rec = &PLANS[i];
					ai_DispatchMeisterAction(&request);
					if (MEISTER_DEBUG.owner == meister->home_building.p && MEISTER_DEBUG.dispatched_count < 4) {
						MEISTER_DEBUG.dispatched[MEISTER_DEBUG.dispatched_count] = *request.rec;
						MEISTER_DEBUG.dispatched_count++;
					}
				}
				else {
					request.kind = 0x28;
					request.rec = &PLANS[i];
					ai_DispatchMeisterAction(&request);
					if (MEISTER_DEBUG.owner == meister->home_building.p && MEISTER_DEBUG.dispatched_count < 4) {
						MEISTER_DEBUG.dispatched[MEISTER_DEBUG.dispatched_count] = *request.rec;
						MEISTER_DEBUG.dispatched_count++;
					}
				}
			}
			else {
				request.kind = 4;
				request.rec = &PLANS[i];
				ai_DispatchMeisterAction(&request);
				if (MEISTER_DEBUG.owner == meister->home_building.p && MEISTER_DEBUG.dispatched_count < 4) {
					MEISTER_DEBUG.dispatched[MEISTER_DEBUG.dispatched_count] = *request.rec;
					MEISTER_DEBUG.dispatched_count++;
				}
			}
		}
	}
	ai_RequestProductionGoods(craft);
	ai_MeisterCollectTrans(meister);
	ai_MeisterTrade(meister, craft);
}
