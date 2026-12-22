#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "game_data.h"
typedef struct {
	short id;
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
extern int g_773d8c;
extern char he_EventDispatchHandlers[];
/* Reload the whole world state after a new game starts.  Every master record
 * of the type table is released and reallocated, the entity list is relinked
 * from the owner chains of the loaded objects, every live game object runs its
 * per-kind reset handler, and the remaining reference tables are rebuilt. */
/* ADDRESS: GOLDTL 0x00525670 */
/* ADDRESS: GOLD 0x005206e0 */
/* ADDRESS: GOLDDETL 0x0050e940 */
/* ADDRESS: GOLDDE 0x005206b0 */
unsigned int gm_RebuildLoadedReferences(void)
{
	register int _dummy_reg_21 = 0;
	register int _dummy_reg_44 = 0;
	char* p;
	char* r;
	Ent525670* e;
	char* object_instance;
	char* rec;
	int existing_instance;
	int savedContext;
	int parent_entity_id;
	int child_cursor;
	int cleared_link;
	int resolved_entity_or_type_flag;
	int* q;
	int dynamic_entity;
	int saved_action_id;
	int object_index;
	int saved_scene_link;
	int resolved_record;
	int saved_reference_id;

	gm_CityEntity = (char*) gm_LookupEntityRecordById((int) gm_CityEntity);
	if (!gm_CityEntity) {
		goto ret_false;
	}
	else {
		gm_MarketEntity = (char*) gm_StartFilteredEntitySearch(1, 5, 10);
		if (ls_SaveVersion >= 0x10017) {
			for (p = (char*) 0x773db4; (int) p < 0x773dd4; p += 4) {
				*(int*) p = gm_LookupEntityRecordById(*(int*) p);
			}
		}
		p = (char*) ((char*) gm_EntitySlotTable + 0x170);
		do {
			e = (Ent525670*) (p - 0x170);
			if (((e->id) & 0xFFFF) != 0xffff) {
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
				saved_action_id = e->f17c;
				if (saved_action_id == -1) {
					e->f17c = 0;
				}
				else {
					e->f17c = he_StartHandlungSearch(1, 1, saved_action_id);
				}
				e->f184 = 0;
			}
		} while ((int) (p += 0x21c) < 0x85a210);
		object_index = 0;
	_loop_441:
		if (!(object_index < g_773d8c)) {
			goto _end_441;
		}
		object_instance = (char*) (int) lpObjekteINST + object_index * 0x43;
		if (*(char*) ((int) &((OBJECT_PROTOTYPE*) lpObjektePROT)[((OBJECT_INSTANCE*) object_instance)->type.u16]) ==
			0x1d) {
			*(unsigned int*) (object_instance + 0x24) = 0;
		}
		parent_entity_id = ((OBJECT_INSTANCE*) object_instance)->parent_entity_id.s32;
		if (parent_entity_id != -1) {
			if (gm_ResolveEntityById(
					&dynamic_entity,
					&existing_instance,
					&resolved_entity_or_type_flag,
					parent_entity_id
				)) {
				if (dynamic_entity) {
					child_cursor = ((BUILDING_RECORD*) dynamic_entity)->object_list_head.s32;
					if (!child_cursor) {
						((BUILDING_RECORD*) dynamic_entity)->object_list_head.s32 = (int) object_instance;
					}
					else {
						rec = (char*) child_cursor;
						child_cursor = *(int*) (child_cursor + 0x3f);
						if (child_cursor) {
							do {
								rec = (char*) child_cursor;
								child_cursor = *(int*) ((int) rec + 0x3f);
							} while (child_cursor);
						}
						*(int*) ((int) rec + 0x3f) = (int) object_instance;
					}
				}
				else if (existing_instance) {
					child_cursor = ((OBJECT_INSTANCE*) existing_instance)->children;
					if (!child_cursor) {
						((OBJECT_INSTANCE*) existing_instance)->children = (int) object_instance;
					}
					else {
						rec = (char*) child_cursor;
						child_cursor = *(int*) (child_cursor + 0x3f);
						if (child_cursor) {
							do {
								rec = (char*) (child_cursor);
								child_cursor = *(int*) ((int) rec + 0x3f);
							} while (child_cursor);
						}
						*(int*) ((int) rec + 0x3f) = (int) object_instance;
					}
				}
				else {
					child_cursor = *(int*) (resolved_entity_or_type_flag + 0x178);
					if (!child_cursor) {
						*(int*) (resolved_entity_or_type_flag + 0x178) = (int) object_instance;
					}
					else {
						rec = (char*) child_cursor;
						child_cursor = *(int*) (child_cursor + 0x3f);
						if (child_cursor) {
							do {
								rec = (char*) child_cursor;
								child_cursor = *(int*) ((int) rec + 0x3f);
							} while (child_cursor);
						}
						*(int*) ((int) rec + 0x3f) = (int) object_instance;
					}
				}
			}
		}
		object_index++;
		goto _loop_441;
	_end_441:;
		savedContext = d3_CurrentContextIndex;
		d3_SelectSceneContext(0, 0);
		for (r = (char*) 0x77e980; (int) r < 0x7d1980; r += 0x14c) {
			cleared_link = 0;
			if (!*(unsigned char*) r) {
				continue;
			}
			if (*(unsigned char*) r == 0x29 || *(unsigned char*) r == 0x2d || *(unsigned char*) r == 0x2f ||
				*(unsigned char*) r == 0x11 || *(unsigned char*) r == 0x25 || *(unsigned char*) r == 5 ||
				*(unsigned char*) r == 10 || *(unsigned char*) r == 0x26 || (8 & (*(unsigned char*) (r + 0x78)))) {
				saved_scene_link = *(int*) (r + 0x70);
				resolved_entity_or_type_flag = *(unsigned char*) r == 0x11;
				if (saved_scene_link) {
					*(int*) (r + 0x70) = cleared_link;
					gm_InWorldHud = 2;
					if (resolved_entity_or_type_flag) {
						*(unsigned char*) (r + 0xf0) &= 0xef;
					}
					(*(volatile void (**)(char*))(*(unsigned char*) r * 4 + he_EventDispatchHandlers))(r);
					*(int*) (r + 0x70) = saved_scene_link;
					gm_InWorldHud = 0;
				}
			}
			if (*(unsigned char*) r == 0xc) {
				continue;
			}
			if (*(unsigned char*) r == 0xd) {
				gm_ResolveEntityById(&resolved_entity_or_type_flag, 0, 0, *(int*) (r + 0xb8));
				if (resolved_entity_or_type_flag) {
					d3_UpdateBuildStageMeshes(r);
				}
				continue;
			}
			if (*(unsigned char*) r == 0xf) {
				resolved_record = gm_FindRecordById(*(int*) (r + 0x10));
				if (resolved_record) {
					*(char**) (resolved_record + 0x24) = r;
				}
				continue;
			}
			if (*(unsigned char*) r == 0x78) {
				*(int*) (r + 0xc8) = cleared_link;
				*(int*) (r + 0xcc) = cleared_link;
				continue;
			}
			if (*(unsigned char*) r == 0x76) {
				*(int*) (r + 0xb0) = cleared_link;
				continue;
			}
			if (*(unsigned char*) r == 0x14) {
				gm_CountBuildingWorkers(r);
				*(unsigned char*) (r + 0xac) = *(unsigned char*) (r + 0x14) + *(unsigned char*) (r + 0x18);
			}
		}
		d3_SelectSceneContext(savedContext, 0);
		for (q = (int*) 0x7d2020; (int) q < 0x7dc420; q += 0x29) {
			saved_action_id = *q;
			if (saved_action_id) {
				*q = he_StartHandlungSearch(1, 1, saved_action_id);
			}

			break;
		}
		for (rec = (char*) 0xfb5766; (int) rec < 0x1005766; rec += 10) {
			saved_reference_id = *(int*) rec;
			if (saved_reference_id) {
				if (*(rec - 5) == 1) {
					*(int*) rec = gm_LookupEntityRecordById(saved_reference_id);
				}
				if (*(rec - 5) == 3) {
					*(int*) rec = gm_FindRecordById(*(int*) rec);
				}
				if (*(rec - 5) == 2) {
					*(int*) rec = gm_SearchTable67(*(int*) rec);
				}
				if (*(rec - 5) == 9) {
					*(int*) rec = cut_FindCutsceneById(*(int*) rec);
				}
			}
			rec += 10;
		}
		gm_ResetWarehouseStock();
		return 1;
	ret_false:
		return 0;
	}
}
