#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h" /* NOLINT(readability-duplicate-include): declares OBJECT_PROTOTYPE for the native build. */
#include "Develop/DieGildeAddOn/game/plant_info.h"
#include "Develop/DieGildeAddOn/game/plant_record.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>
extern pos14_7f4c00 gm_GameTime;
extern unsigned char gm_ActiveTownIndex;
extern char gm_EntityIdField[];
extern unsigned char* lpGebaeudePROT;
extern char* lpObjektePROT;
extern void* vfs_RootDir;
extern int d3_CurrentContextIndex;
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
PLANT_RECORD* plt_FindRecordById(char*, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int cm_GetCommandStatus(unsigned int);
int init_AllocateGebaeudeSceneSlot(unsigned char*);
void he_FreeAction(void*);
#include "Develop/DieGildeAddOn/game/he_action.h"
char* evt_FindScriptById(int);
void evt_RequestScriptExit(char*);
EVT_SCRIPT_RECORD* evt_LoadScript(char*);
typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
int evt_CallScriptFunction(char*, int, ...);
void cm_SendChainRecordLookup(
	int entity_id,
	char grid_x,
	char grid_y,
	int plant_type_id,
	char lookup_mode,
	int action_serial
);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int cm_SendSellObjekt(int, int, unsigned int, int, char, int);
void cm_SendCopyEntityData(int);
void gm_AddTime(void*, int, int, int);
char* plt_FindPlantInfo(int);

/* ADDRESS: GOLDTL 0x00565ab0 */
/* ADDRESS: GOLDDETL 0x0054bc00 */
/* ADDRESS: GOLDDE 0x0055d5c0 */
void he_UpdateErnten(char* harvest_action)
{
	char* worker_script_target;
	char* plantInfo;
	BUILDING_RECORD* building;
	ENTITY_SLOT* worker;
	char* plant_map;
	char spname[0x40];
	char pkt[0xf8];
	char path[0x80];
	char erm[0x80];
	PLANT_RECORD* harvest_plant;

	building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) harvest_action)->f_ac.s32);
	if (building != 0) {
		plant_map = building->plant_map.p;
		harvest_plant = plt_FindRecordById(plant_map, ((HE_ACTION_RECORD*) harvest_action)->f_b8);
		worker = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) harvest_action)->f_b0);
		if (harvest_plant != 0) {
			if (worker != 0) {
				if (harvest_plant->f_10 == -1 || harvest_plant->f_10 == ((HE_ACTION_RECORD*) harvest_action)->serial) {
					worker_script_target = worker->character_instance.p;
					plantInfo = plt_FindPlantInfo(harvest_plant->f_a.u16);
					switch (((HE_ACTION_RECORD*) harvest_action)->action_state) {
					case 0:
						if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) harvest_action)->f_c0)) {
							return;
						}
						if (d3_CurrentContextIndex == init_AllocateGebaeudeSceneSlot((unsigned char*) building)) {
							void* found;
							char* ent =
								(char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) building->type.c];

							sprintf(erm, "Ernten_start_%s", plantInfo + 2);
							sprintf(
								path,
								"%slocations/%s/%s_%s.esc",
								"x:\\engine\\gfx\\scripts\\",
								ent + 1,
								erm,
								ent + 1
							);
							if (vfs_LookupPath(path, vfs_RootDir, (VFS_DIR**) &found)) {
								EVT_SCRIPT_RECORD* script = evt_LoadScript(path);

								if (script != 0) {
									sprintf(spname, "sp_%i", ((HE_ACTION_RECORD*) harvest_action)->f_b0);
									evt_CallScriptFunction(
										(char*) script,
										3,
										spname,
										harvest_plant->f_14,
										(int) harvest_plant->f_d.c /
											(int) ((PLANT_INFO_VIEW*) plantInfo)->growth_stage_divisor.u8
									);
									script->f_c94 = (int) worker_script_target;
									*(int*) (worker_script_target + 0x28) = script->f_100;
									((HE_ACTION_RECORD*) harvest_action)->f_b4.s32 = script->f_100;
								}
							}
						}
						else {
							((HE_ACTION_RECORD*) harvest_action)->f_c0 = -1;
						}
						*(pos14_7f4c00*) (harvest_action + 0x52) = gm_GameTime;
						gm_AddTime(harvest_action + 0x52, 0, 0, 1);
						((HE_ACTION_RECORD*) harvest_action)->action_state =
							((HE_ACTION_RECORD*) harvest_action)->action_state + 1;
						return;
					case 1:
						((HE_ACTION_RECORD*) harvest_action)->f_c0 = -1;
						{
							unsigned short type = harvest_plant->f_a.u16;
							char* def = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[type]);

							*(pos14_7f4c00*) (harvest_action + 0x52) = gm_GameTime;
							gm_AddTime(
								harvest_action + 0x52,
								0,
								((double) (harvest_plant->f_d.c * ((OBJECT_PROTOTYPE*) def)->value_022) * 0.25),
								0
							);
						}
						((HE_ACTION_RECORD*) harvest_action)->action_state =
							((HE_ACTION_RECORD*) harvest_action)->action_state + 1;
						return;
					case 2:
						if (((HE_ACTION_RECORD*) harvest_action)->f_b4.s32 != -1) {
							evt_RequestScriptExit(evt_FindScriptById(((HE_ACTION_RECORD*) harvest_action)->f_b4.s32));
						}
						if (d3_CurrentContextIndex == init_AllocateGebaeudeSceneSlot((unsigned char*) building)) {
							void* found;
							char* ent =
								(char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) building->type.c];

							sprintf(erm, "Ernten_end_%s", plantInfo + 2);
							sprintf(
								path,
								"%slocations/%s/%s_%s.esc",
								"x:\\engine\\gfx\\scripts\\",
								ent + 1,
								erm,
								ent + 1
							);
							if (vfs_LookupPath(path, vfs_RootDir, (VFS_DIR**) &found)) {
								EVT_SCRIPT_RECORD* script = evt_LoadScript(path);

								if (script != 0) {
									sprintf(spname, "sp_%i", ((HE_ACTION_RECORD*) harvest_action)->f_b0);
									evt_CallScriptFunction(
										(char*) script,
										3,
										spname,
										harvest_plant->f_14,
										(int) harvest_plant->f_d.c /
											(int) ((PLANT_INFO_VIEW*) plantInfo)->growth_stage_divisor.u8
									);
									script->f_c94 = (int) worker_script_target;
									*(int*) (worker_script_target + 0x28) = script->f_100;
									((HE_ACTION_RECORD*) harvest_action)->f_b4.s32 = script->f_100;
								}
							}
						}
						*(pos14_7f4c00*) (harvest_action + 0x52) = gm_GameTime;
						gm_AddTime(harvest_action + 0x52, 0, 10, 0);
						((HE_ACTION_RECORD*) harvest_action)->action_state =
							((HE_ACTION_RECORD*) harvest_action)->action_state + 1;
						return;
					case 3: {
						OBJECT_INSTANCE* rec;
						char* p;
						char* rec2;
						int k;

						cm_SendChainRecordLookup(
							((HE_ACTION_RECORD*) harvest_action)->f_ac.s32,
							harvest_plant->f_8.c,
							harvest_plant->f_9.c,
							0,
							0,
							-1
						);
						rec = gm_QueryEntities(building->object_list_head.s32, 2, 0, 0x2a, 6);
						if (rec != 0) {
							cm_SendSellObjekt(
								rec->entity_id.s32,
								-1,
								harvest_plant->f_a.u16,
								1 << (harvest_plant->f_d.u8 - 1),
								gm_ActiveTownIndex,
								0
							);
						}
						k = 0;
						p = plant_map + 0xd;
						for (;;) {
							if (*p != -1 && *(int*) (p - 0xd) != ((HE_ACTION_RECORD*) harvest_action)->f_b8 &&
								*p >= harvest_plant->f_d.c && harvest_plant->f_a.s16 == *(short*) (p - 3)) {
								if (harvest_plant->f_8.u8 < (unsigned char) p[-5] + 2 +
																((PLANT_INFO_VIEW*) plantInfo)->footprint_width.u8 &&
									(int) harvest_plant->f_8.u8 >
										((unsigned char) p[-5] - ((PLANT_INFO_VIEW*) plantInfo)->footprint_width.u8 -
										 2) &&
									harvest_plant->f_9.u8 < (unsigned char) p[-4] + 2 +
																((PLANT_INFO_VIEW*) plantInfo)->footprint_width.u8 &&
									(int) harvest_plant->f_9.u8 >
										((unsigned char) p[-4] - ((PLANT_INFO_VIEW*) plantInfo)->footprint_width.u8 -
										 2)) {
									rec2 = plant_map + k * 0x18;
									if (rec2 != 0) {
										int id;
										int first = *(int*) rec2;

										memset(pkt, 0, 0xf8);
										pkt[4] = 0x28;
										((HE_MESSAGE_HEADER*) pkt)->f_8.s32 =
											*(int*) (gm_EntityIdField + ((HE_ACTION_RECORD*) harvest_action)->house *
																			(int) sizeof(ENTITY_RECORD));
										id = building->entity_id.s32;
										((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = id;
										((HE_MESSAGE_HEADER*) pkt)->f_10 = 1;
										((HE_MESSAGE_HEADER*) pkt)->f_14 = 0;
										((HE_MESSAGE_HEADER*) pkt)->game_time = gm_GameTime.a;
										((HE_MESSAGE_HEADER*) pkt)->game_time_hour.s32 = gm_GameTime.b;
										((HE_MESSAGE_HEADER*) pkt)->game_time_slice = gm_GameTime.c;
										((HE_MESSAGE_HEADER*) pkt)->game_time_tail.s16 = gm_GameTime.d;
										pkt[0x36] = 1;
										*(int*) (pkt + 0x58) = id;
										*(int*) (pkt + 0x5c) = ((HE_ACTION_RECORD*) harvest_action)->f_b0;
										*(int*) (pkt + 0x64) = first;
										cm_SendCopyEntityData((int) pkt);
									}
									break;
								}
							}
							p += 0x18;
							k += 1;
							if (k >= 0x40) {
								break;
							}
						}
						((void (*)(char*, int, int, int))
							 he_AssignActionSlot)((char*) building, 0, worker->entity_index.u16, 0);
						he_FreeAction(harvest_action);
						return;
					}
					case -1:
					case -2:
						cm_SendChainRecordLookup(
							((HE_ACTION_RECORD*) harvest_action)->f_ac.s32,
							harvest_plant->f_8.c,
							harvest_plant->f_9.c,
							harvest_plant->f_a.u16,
							0,
							((HE_ACTION_RECORD*) harvest_action)->serial
						);
						he_FreeAction(harvest_action);
						return;
					default:
						return;
					}
				}
			}
		}
		if (worker != 0) {
			((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) building, 0, worker->entity_index.u16, 0);
		}
	}
	he_FreeAction(harvest_action);
}
