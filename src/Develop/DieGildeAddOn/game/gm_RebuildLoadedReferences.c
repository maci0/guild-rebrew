#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "game_data.h"
typedef struct {
	unsigned short id;
	char pad2[0x16a];
	int f16c;
	int f170;
	char pad174[8];
	int f17c;
	char pad180[4];
	int f184;
	char pad188[0x21c - 0x188];
} Ent525670;
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/DieGildeAddOn/game/event_deal.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#if defined(REBREW_GOLD)
extern char* lpObjektePROT;
extern unsigned short* lpObjekteINST;
extern char gm_InWorldHud;
#endif
extern int gm_LookupEntityRecordById(int);
extern int gm_StartFilteredEntitySearch(int, int, int);
extern int gm_ResolveEntityById(int*, int*, int*, int);
extern int gm_FindRecordById(int);
extern int he_StartHandlungSearch(int, int, int);
extern int gm_SearchTable67(int);
extern int cut_FindCutsceneById(int);
extern void d3_SelectSceneContext(int, int);
extern void d3_UpdateBuildStageMeshes(char*);
extern char *gm_CityEntity, *gm_MarketEntity;
extern char* gm_DuelistEquippedItems[8];
extern char he_EventDispatchHandlers[];
/* Relink the world state after a savegame was loaded: the ids stored in the
 * entity, object, action, deal and command tables are turned back into
 * pointers, the objects are chained to their parents again, and the actions
 * with scene state run their handler once. */
/* ADDRESS: GOLDTL 0x00525670 */
/* ADDRESS: GOLD 0x005206e0 */
/* ADDRESS: GOLDDETL 0x0050e940 */
/* ADDRESS: GOLDDE 0x005206b0 */
unsigned int gm_RebuildLoadedReferences(void)
{
	int i;
	int dynamic_entity;
	int existing_instance;
	int savedContext;
	int saved_state;
	int record;
	Ent525670* e;
	OBJECT_INSTANCE* object;
	OBJECT_INSTANCE* child;
	HE_ACTION* action;

	gm_CityEntity = (char*) gm_LookupEntityRecordById((int) gm_CityEntity);
	if (!gm_CityEntity) {
		return 0;
	}
	gm_MarketEntity = (char*) gm_StartFilteredEntitySearch(1, 5, 10);
	if (ls_FileVersion >= 0x10017) {
		for (i = 0; i < 8; i++) {
			gm_DuelistEquippedItems[i] = (char*) gm_LookupEntityRecordById((int) gm_DuelistEquippedItems[i]);
		}
	}
	for (i = 0; i < 0x300; i++) {
		e = &((Ent525670*) gm_EntitySlotTable)[i];
		if (e->id != 0xffff) {
			if (e->f16c == -1) {
				e->f16c = 0;
			}
			else {
				gm_ResolveEntityById(&e->f16c, 0, 0, e->f16c);
			}
			if (e->f170 == -1) {
				e->f170 = 0;
			}
			else {
				gm_ResolveEntityById(&e->f170, 0, 0, e->f170);
			}
			if (e->f17c == -1) {
				e->f17c = 0;
			}
			else {
				e->f17c = he_StartHandlungSearch(1, 1, e->f17c);
			}
			e->f184 = 0;
		}
	}
	for (i = 0; i < gm_ActiveObjectCount; i++) {
		object = (OBJECT_INSTANCE*) ((char*) lpObjekteINST + i * 0x43);
		if (*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[object->type.u16] == 0x1d) {
			*(int*) ((char*) object + 0x24) = 0;
		}
		if (object->parent_entity_id.s32 != -1) {
			int static_entity;

			if (gm_ResolveEntityById(
					&dynamic_entity,
					&existing_instance,
					&static_entity,
					object->parent_entity_id.s32
				)) {
				if (dynamic_entity) {
					if (!((BUILDING_RECORD*) dynamic_entity)->object_list_head.s32) {
						((BUILDING_RECORD*) dynamic_entity)->object_list_head.s32 = (int) object;
					}
					else {
						child = (OBJECT_INSTANCE*) ((BUILDING_RECORD*) dynamic_entity)->object_list_head.s32;
						while (child->next) {
							child = (OBJECT_INSTANCE*) child->next;
						}
						child->next = (char*) object;
					}
				}
				else if (existing_instance) {
					if (!((OBJECT_INSTANCE*) existing_instance)->children) {
						((OBJECT_INSTANCE*) existing_instance)->children = (int) object;
					}
					else {
						child = (OBJECT_INSTANCE*) ((OBJECT_INSTANCE*) existing_instance)->children;
						while (child->next) {
							child = (OBJECT_INSTANCE*) child->next;
						}
						child->next = (char*) object;
					}
				}
				else {
					if (!*(int*) (static_entity + 0x178)) {
						*(int*) (static_entity + 0x178) = (int) object;
					}
					else {
						child = (OBJECT_INSTANCE*) *(int*) (static_entity + 0x178);
						while (child->next) {
							child = (OBJECT_INSTANCE*) child->next;
						}
						child->next = (char*) object;
					}
				}
			}
		}
	}
	savedContext = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	for (i = 0; i < 0x400; i++) {
		action = &he_ActionSlots[i];
		if (action->kind) {
			if (action->kind == 0x29 || action->kind == 0x2d || action->kind == 0x2f || action->kind == 0x11 ||
				action->kind == 0x25 || action->kind == 5 || action->kind == 10 || action->kind == 0x26 ||
				(action->flags & 8)) {
				saved_state = action->action_state;
				if (saved_state) {
					action->action_state = 0;
					gm_InWorldHud = 2;
					if (action->kind == 0x11) {
						*((unsigned char*) action + 0xf0) &= 0xef;
					}
					(*(volatile void (**)(char*))(action->kind * 4 + he_EventDispatchHandlers))((char*) action);
					gm_InWorldHud = 0;
					action->action_state = saved_state;
				}
			}
			if (action->kind == 0xc) {
			}
			else if (action->kind == 0xd) {
				int building;

				gm_ResolveEntityById(&building, 0, 0, *(int*) ((char*) action + 0xb8));
				if (building) {
					d3_UpdateBuildStageMeshes((char*) action);
				}
			}
			else if (action->kind == 0xf) {
				record = gm_FindRecordById(action->unk_10);
				if (record) {
					*(int*) (record + 0x24) = (int) action;
				}
			}
			else if (action->kind == 0x78) {
				*(int*) ((char*) action + 0xc8) = 0;
				*(int*) ((char*) action + 0xcc) = 0;
			}
			else if (action->kind == 0x76) {
				*(int*) ((char*) action + 0xb0) = 0;
			}
			else if (action->kind == 0x14) {
				gm_CountBuildingWorkers((char*) action);
				*((char*) action + 0xac) = *((char*) action + 0x14) + *((char*) action + 0x18);
			}
		}
	}
	d3_SelectSceneContext(savedContext, 0);
	for (i = 0; i < 0x100; i++) {
		if (he_EventDeals[i].id != 0) {
			he_EventDeals[i].id = he_StartHandlungSearch(1, 1, he_EventDeals[i].id);
		}
	}
	for (i = 0; i < 0x8000; i++) {
		if (cm_CommandStatusQueue[i].result != 0) {
			if (*((char*) &cm_CommandStatusQueue[i] + 1) == 1) {
				cm_CommandStatusQueue[i].result = gm_LookupEntityRecordById(cm_CommandStatusQueue[i].result);
			}
			if (*((char*) &cm_CommandStatusQueue[i] + 1) == 3) {
				cm_CommandStatusQueue[i].result = gm_FindRecordById(cm_CommandStatusQueue[i].result);
			}
			if (*((char*) &cm_CommandStatusQueue[i] + 1) == 2) {
				cm_CommandStatusQueue[i].result = gm_SearchTable67(cm_CommandStatusQueue[i].result);
			}
			if (*((char*) &cm_CommandStatusQueue[i] + 1) == 9) {
				cm_CommandStatusQueue[i].result = cut_FindCutsceneById(cm_CommandStatusQueue[i].result);
			}
		}
	}
	gm_ResetWarehouseStock();
	return 1;
}
