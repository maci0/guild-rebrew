#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "game_data.h"
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
extern char d3_CurrentSeason;
extern char* d3snd_SystemSampleBank;
#pragma pack(push, 1)
typedef struct {
	unsigned char unknown00[0x243];
	unsigned int period;
	unsigned char unknown247[6];
} CONSTRUCTION_PROTOTYPE_VIEW;
#pragma pack(pop)
extern char* gm_CityEntity;
char d3_ComputeObjectBoundingSphere(int, int, void*, void*);
int d3_InflateObjectTree(int);
void d3_InflateObject(char*);
int sb_PlayVoice(int, int, int, int, int, int, int);
int evt_FindScriptById(int);
int evt_LoadGfxScript(char*);
void evt_CallScriptFunction(int, int, ...);
int evt_RequestScriptExit(int);
void evt_RunGfxScript(int);
void d3_VisitSceneObjects(int scene, int node, int flags, int callback, void* context);
char d3_DestroyObject(int);
void d3_SetSubtreeVisible(int, int);
void d3_SelectSceneContext(int, int);
void d3_RemoveSubTreeFromCellTree(int, int);
void d3_PopulateQuadtreeNode(int, int);
void d3_TransformPoint(char*, char*, float*);
int rd_ConnectBuildingToSupermap(int sceneObjectArg, int typeIdArg);
int cm_GetCommandStatus(int);
int cm_GetCommandResult(int);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
int cm_RequestAllocRaum(unsigned char, int, int, int);
int cm_RequestMoveCredits(int, int, char, int);
void cm_RequestChangeAttribute();
void cm_RequestChangeBits(int, int, int, int, int);
int cm_SendSetHE(int, char*);
void cm_RequestSysMessage(int, void*);
void cm_RequestDestroyBuilding(int);
void sim_PriorityUpdate(void*, int);
void gm_AddTime(void*, int, int, int);
int gm_CompareGameTime(int* first_time, int* second_time);
int gm_GetSeason(int);
void gm_ResolveEntityById(void*, int, int, int);
int gm_GetEntityTableEntry(int);
int gm_DebitCityTreasury(int);
void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind);
void d3_ApplySeasonTextureSet(int);
void d3_CreateEntityFlagPennant(void*);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void he_FreeAction(int);
void d3_UpdateBuildStageMeshes(int);
int d3_CountBuildStageMeshes();
int he_CreateGebaeudeSceneModel(void*, void*, void*, void*, void*);
void d3_ReleaseUnusedSceneObjects();
int lc_GetGebaeudeBauplatz(void*, int);
int gm_LookupEntityRecordById(int);
int io_FormatTextBuffer(char*, int, ...);
int __ftol(void);
int sprintf(char*, char*, ...);
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern void d3_AnimateBuildStage(char* obj, char* buildAction);
double sqrt(double);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x55a440: addresses read from its body (D18) */
#define ADDR_68149C ((int) "dummy_TUER")
#elif defined(REBREW_GOLD)
#define ADDR_68149C ((int) "dummy_TUER")
extern unsigned char* lpGebaeudeINST;
#else
#define ADDR_68149C ((int) "dummy_TUER")
#endif
#if defined(REBREW_GOLDDETL)
#define HAUSBAU_VISITOR ((int) lc_CollectVegetationObjects)
#define HAUSBAU_SCRIPT_A 0x6a7dd4
#define HAUSBAU_CALLBACK ((int) d3_AnimateBuildStage)
#define HAUSBAU_FORMAT 0x6a7d60
#define HAUSBAU_SCRIPT_B 0x6a7db8
#define HAUSBAU_SCRIPT_C 0x6a7da0
#define HAUSBAU_MESSAGE 0x6a7d8c
#define HAUSBAU_VOICE 0x6a7d7c
#define HAUSBAU_FINAL 0x6a7d68
#elif defined(REBREW_GOLD)
#define HAUSBAU_VISITOR ((int) lc_CollectVegetationObjects)
#define HAUSBAU_SCRIPT_A ((int) "SpecialEvents\\Hausbau.esc")
#define HAUSBAU_CALLBACK ((int) d3_AnimateBuildStage)
#define HAUSBAU_FORMAT ((int) "he_%i")
#define HAUSBAU_SCRIPT_B ((int) "SpecialEvents\\Hausbau_2.esc")
#define HAUSBAU_SCRIPT_C ((int) "Effekte/geb_bauen.esc")
#define HAUSBAU_MESSAGE ((int) "_NACHRICHTEN_HS_49")
#define HAUSBAU_VOICE ((int) "NeuesGebaeude_s")
#define HAUSBAU_FINAL ((int) "_NACHRICHTEN_HS_50")
#else
#define HAUSBAU_VISITOR ((int) lc_CollectVegetationObjects)
#define HAUSBAU_SCRIPT_A ((int) "SpecialEvents\\Hausbau.esc")
#define HAUSBAU_CALLBACK ((int) d3_AnimateBuildStage)
#define HAUSBAU_FORMAT ((int) "he_%i")
#define HAUSBAU_SCRIPT_B ((int) "SpecialEvents\\Hausbau_2.esc")
#define HAUSBAU_SCRIPT_C ((int) "Effekte/geb_bauen.esc")
#define HAUSBAU_MESSAGE ((int) "_NACHRICHTEN_HS_49")
#define HAUSBAU_VOICE ((int) "NeuesGebaeude_s")
#define HAUSBAU_FINAL ((int) "_NACHRICHTEN_HS_50")
#endif
/* ADDRESS: GOLDTL 0x005744c0 */
/* ADDRESS: GOLDDETL 0x0055a440 */
/* ADDRESS: GOLDDE 0x0056be30 */
void gm_HandleHausbau(char* action_record)
{
	int buildAction;
	int state_or_stage_result;
	unsigned char owner_kind_or_building_type;
	int stage_count_or_loop_cursor;
	int object_or_script_handle;
	int expanded_sphere_radius;
	int prototype_or_entity_id_cursor;
	unsigned char* neighbor_building_or_anchor;
	unsigned char* construction_building;
	float nearest_distance_or_sphere_radius;
	float candidate_distance;
	int command_id_or_scene_selection;
	int savedContext;
	float position_delta_or_sphere_center[4];
	int accumulated_work_minutes;
	char world_position_or_game_time[16];
	char lot_geometry[0x54];
	int lot_scene_objects[33];
	char object_name_or_message_payload[128];
	char messageText[0x200];

	buildAction = (int) action_record;
	savedContext = d3_CurrentContextIndex;
	construction_building = 0;
	if (((HE_ACTION_RECORD*) buildAction)->pending_command_id != -1 &&
		!cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->pending_command_id)) {
		return;
	}
	((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
	state_or_stage_result = ((HE_ACTION_RECORD*) buildAction)->action_state + 2;
	switch (state_or_stage_result) {
	case 2:
		if (gm_CompareGameTime((void*) (buildAction + 0x52), (void*) &gm_GameTime) > 0 ||
			!(((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2)) {
			break;
		}
		if (((HE_ACTION_RECORD*) buildAction)->f_ac.s32 != *(int*) ((int) gm_CityEntity + 4)) {
			state_or_stage_result = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) buildAction)->f_ac.s32);
			if (state_or_stage_result) {
				((HE_ACTION_RECORD*) buildAction)->f_cc.s32 = cm_RequestMoveCredits(
					-1,
					((HE_ACTION_RECORD*) buildAction)->f_ac.s32,
					(state_or_stage_result & 0xffffff00) | gm_ActiveTownIndex,
					((HE_ACTION_RECORD*) buildAction)->f_b4.s32
				);
				state_or_stage_result = gm_GetEntityTableEntry(state_or_stage_result);
				if (state_or_stage_result) {
					*(int*) (state_or_stage_result + 0x54) =
						*(int*) (state_or_stage_result + 0x54) + ((HE_ACTION_RECORD*) buildAction)->f_b4.s32;
				}
			}
			else {
			LfailB:
				((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
				return;
			}
		}
		else {
			((HE_ACTION_RECORD*) buildAction)->f_cc.s32 =
				gm_DebitCityTreasury(((HE_ACTION_RECORD*) buildAction)->f_b4.s32);
		}
		((HE_ACTION_RECORD*) buildAction)->pending_command_id =
			cm_SendSetHE(((HE_ACTION_RECORD*) buildAction)->action_state + 1, (void*) buildAction);
		return;

	case 3:
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
		if (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 4) {
			break;
		}
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32)) {
			break;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32) == 2) {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			return;
		}
		((HE_ACTION_RECORD*) buildAction)->pending_command_id =
			cm_SendSetHE(((HE_ACTION_RECORD*) buildAction)->action_state + 1, (void*) buildAction);
		return;

	case 4:
		if (!(((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2)) {
			break;
		}
		command_id_or_scene_selection = cm_RequestAllocRaum(
			(state_or_stage_result & 0xffffff00) | *(unsigned char*) (buildAction + 0xb0),
			((HE_ACTION_RECORD*) buildAction)->f_ac.s32,
			0,
			1
		);
		((HE_ACTION_RECORD*) buildAction)->f_cc.s32 = command_id_or_scene_selection;
		((HE_ACTION_RECORD*) buildAction)->pending_command_id =
			cm_SendSetHE(((HE_ACTION_RECORD*) buildAction)->action_state + 1, (void*) buildAction);
		return;

	case 5:
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
		if (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 4) {
			break;
		}
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32)) {
			break;
		}
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) buildAction)->f_cc.s32) == 2) {
			goto LfailB;
		}
		construction_building = (unsigned char*) cm_GetCommandResult(((HE_ACTION_RECORD*) buildAction)->f_cc.s32);
		if (construction_building) {
			((HE_ACTION_RECORD*) buildAction)->f_b8 = ((BUILDING_RECORD*) construction_building)->entity_id.s32;
			((HE_ACTION_RECORD*) buildAction)->f_10 = ((BUILDING_RECORD*) construction_building)->entity_id.s32;
		}
		else {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			return;
		}
		((HE_ACTION_RECORD*) buildAction)->pending_command_id =
			cm_SendSetHE(((HE_ACTION_RECORD*) buildAction)->action_state + 1, (void*) buildAction);
		return;

	case 6:
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
		gm_ResolveEntityById(&construction_building, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		if (!construction_building) {
			((HE_ACTION_RECORD*) buildAction)->action_state = -1;
			return;
		}
		state_or_stage_result = he_CreateGebaeudeSceneModel(
			(void*) (buildAction + 0xe4),
			(void*) (buildAction + 0xd4),
			construction_building,
			(void*) (buildAction + 0xf0),
			(void*) buildAction
		);
		if (!state_or_stage_result) {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		d3_BindEntitySceneObject(
			((BUILDING_RECORD*) construction_building)->scene_object.s32,
			construction_building,
			2
		);
		state_or_stage_result = *construction_building;
		prototype_or_entity_id_cursor = (int) &((CONSTRUCTION_PROTOTYPE_VIEW*) lpGebaeudePROT)[state_or_stage_result];
		if (gm_AllEntitiesControllable) {
			((HE_ACTION_RECORD*) buildAction)->f_c4.s32 = d3_CountBuildStageMeshes(buildAction);
			((HE_ACTION_RECORD*) buildAction)->f_c0 = 10;
		}
		else {
			stage_count_or_loop_cursor = d3_CountBuildStageMeshes(buildAction);
			((HE_ACTION_RECORD*) buildAction)->f_c4.s32 = stage_count_or_loop_cursor;
			((HE_ACTION_RECORD*) buildAction)->f_c0 =
				((CONSTRUCTION_PROTOTYPE_VIEW*) prototype_or_entity_id_cursor)->period * 0x3fc /
				stage_count_or_loop_cursor;
		}
		((HE_ACTION_RECORD*) buildAction)->f_c8.s32 = 0;
		gm_AddTime((void*) (buildAction + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) buildAction)->action_state = ((HE_ACTION_RECORD*) buildAction)->action_state + 1;
		return;

	case 7:
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
		d3_SelectSceneContext(0, 1);
		gm_ResolveEntityById(&construction_building, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		if (!construction_building || !lc_GetGebaeudeBauplatz(lot_geometry, (int) construction_building)) {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		command_id_or_scene_selection = 0;
		nearest_distance_or_sphere_radius = 1e+35f;
		candidate_distance = 0.0f;
		stage_count_or_loop_cursor = 0;
		do {
			neighbor_building_or_anchor = &lpGebaeudeINST[stage_count_or_loop_cursor * 0xa9];
			if (neighbor_building_or_anchor != construction_building && *neighbor_building_or_anchor &&
				(object_or_script_handle = *(int*) (neighbor_building_or_anchor + 0x61)) != 0) {
				d3_TransformPoint(
					(char*) object_or_script_handle,
					(char*) (object_or_script_handle + 0x4c),
					position_delta_or_sphere_center
				);
				position_delta_or_sphere_center[0] =
					position_delta_or_sphere_center[0] - *(float*) (lot_geometry + 0x40);
				position_delta_or_sphere_center[1] =
					position_delta_or_sphere_center[1] - *(float*) (lot_geometry + 0x44);
				position_delta_or_sphere_center[2] =
					position_delta_or_sphere_center[2] - *(float*) (lot_geometry + 0x48);
				candidate_distance = sqrt(
					position_delta_or_sphere_center[2] * position_delta_or_sphere_center[2] +
					position_delta_or_sphere_center[1] * position_delta_or_sphere_center[1] +
					position_delta_or_sphere_center[0] * position_delta_or_sphere_center[0]
				);
				if (candidate_distance < nearest_distance_or_sphere_radius &&
					d3_FindSceneObject(
						*(int*) (&lpGebaeudeINST[stage_count_or_loop_cursor * 0xa9] + 0x61),
						0x100,
						0,
						ADDR_68149C
					)) {
					command_id_or_scene_selection = (int) &lpGebaeudeINST[stage_count_or_loop_cursor * 0xa9];
					nearest_distance_or_sphere_radius = candidate_distance;
				}
			}
			stage_count_or_loop_cursor++;
		} while (stage_count_or_loop_cursor < 0x100);
		if (!command_id_or_scene_selection) {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < 33; stage_count_or_loop_cursor++) {
			lot_scene_objects[stage_count_or_loop_cursor] = 0;
		}
		d3_VisitSceneObjects(d3_ActiveScene, *(int*) (lot_geometry + 0x50), 0x2c0, HAUSBAU_VISITOR, lot_scene_objects);
		((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0] = 0;
		for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < lot_scene_objects[32];
			 stage_count_or_loop_cursor++) {
			state_or_stage_result = lot_scene_objects[stage_count_or_loop_cursor];
			neighbor_building_or_anchor = (unsigned char*)
				d3_FindSceneObject(*(int*) (command_id_or_scene_selection + 0x61), 0x100, 0, ADDR_68149C);
			if (state_or_stage_result && *(int*) (state_or_stage_result + 0x218) != 1 && neighbor_building_or_anchor) {
				object_or_script_handle = evt_LoadGfxScript((char*) HAUSBAU_SCRIPT_A);
				if (object_or_script_handle) {
					evt_CallScriptFunction(
						object_or_script_handle,
						4,
						neighbor_building_or_anchor,
						state_or_stage_result,
						HAUSBAU_CALLBACK,
						buildAction
					);
					*(int*) (object_or_script_handle + 0x104) = 0;
					*(int*) (object_or_script_handle + 0xc8c) = 1;
					evt_RunGfxScript(object_or_script_handle);
				}
				((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0] = ((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0] + 1;
			}
		}
		*(pos14_7f4c00*) (buildAction + 0x52) = gm_GameTime;
		gm_AddTime((void*) (buildAction + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) buildAction)->action_state = ((HE_ACTION_RECORD*) buildAction)->action_state + 1;
		d3_SelectSceneContext(savedContext, 1);
		return;

	case 8:
		((HE_ACTION_RECORD*) buildAction)->pending_command_id = -1;
		gm_AddTime((void*) (buildAction + 0x52), 0, 0x14, 0);
		if (((HE_ACTION_RECORD*) buildAction)->f_d0.u8[0]) {
			break;
		}
		d3_SelectSceneContext(0, 1);
		gm_ResolveEntityById(&construction_building, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		if (!lc_GetGebaeudeBauplatz(lot_geometry, (int) construction_building)) {
			((HE_ACTION_RECORD*) buildAction)->pending_command_id = cm_SendSetHE(-1, (void*) buildAction);
			d3_SelectSceneContext(savedContext, 1);
			return;
		}
		command_id_or_scene_selection = *(int*) (lot_geometry + 0x50);
		for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < 33; stage_count_or_loop_cursor++) {
			lot_scene_objects[stage_count_or_loop_cursor] = 0;
		}
		d3_VisitSceneObjects(d3_ActiveScene, command_id_or_scene_selection, 0x2c0, HAUSBAU_VISITOR, lot_scene_objects);
		for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < lot_scene_objects[32];
			 stage_count_or_loop_cursor++) {
			if (d3_SceneCellTree) {
				d3_RemoveSubTreeFromCellTree(lot_scene_objects[stage_count_or_loop_cursor], d3_SceneCellTree);
			}
			d3_DestroyObject(lot_scene_objects[stage_count_or_loop_cursor]);
		}
		*(pos14_7f4c00*) (buildAction + 0x60) = gm_GameTime;
		*(pos14_7f4c00*) (buildAction + 0x52) = gm_GameTime;
		gm_AddTime((void*) (buildAction + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) buildAction)->action_state = ((HE_ACTION_RECORD*) buildAction)->action_state + 1;
		((HE_ACTION_RECORD*) buildAction)->f_b4.s32 = 0;
		d3_SelectSceneContext(savedContext, 1);
		return;

	case 9:
		state_or_stage_result = gm_CalcWorkMinutesBetween((void*) (buildAction + 0x60), (void*) &gm_GameTime);
		accumulated_work_minutes = state_or_stage_result;
		accumulated_work_minutes += ((HE_ACTION_RECORD*) buildAction)->f_b4.s32;
		if (accumulated_work_minutes < ((HE_ACTION_RECORD*) buildAction)->f_c0) {
			gm_AddTime((void*) (buildAction + 0x52), 0, 0x1e, 0);
			return;
		}
		*(pos14_7f4c00*) (buildAction + 0x60) = *(pos14_7f4c00*) (buildAction + 0x52);
		if (!construction_building) {
			gm_ResolveEntityById(&construction_building, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		}
		if (((HE_ACTION_RECORD*) buildAction)->f_bc == -1 && ((HE_ACTION_RECORD*) buildAction)->f_c8.s32 >= 2) {
			d3_SelectSceneContext(0, 1);
			command_id_or_scene_selection = 0;
			sprintf(object_name_or_message_payload, (char*) HAUSBAU_FORMAT, ((HE_ACTION_RECORD*) buildAction)->serial);
			state_or_stage_result =
				d3_FindSceneObject(command_id_or_scene_selection, 0x1c0, 0, object_name_or_message_payload);
			d3_TransformPoint(
				(char*) state_or_stage_result,
				(char*) (state_or_stage_result + 0x4c),
				(float*) world_position_or_game_time
			);
			nearest_distance_or_sphere_radius = 1e+35f;
			stage_count_or_loop_cursor = 0;
			do {
				neighbor_building_or_anchor = &lpGebaeudeINST[stage_count_or_loop_cursor * 0xa9];
				if (neighbor_building_or_anchor != construction_building && *neighbor_building_or_anchor &&
					(object_or_script_handle = *(int*) (neighbor_building_or_anchor + 0x61)) != 0) {
					d3_TransformPoint(
						(char*) object_or_script_handle,
						(char*) (object_or_script_handle + 0x4c),
						position_delta_or_sphere_center
					);
					position_delta_or_sphere_center[0] =
						position_delta_or_sphere_center[0] - *(float*) (world_position_or_game_time + 0);
					position_delta_or_sphere_center[1] =
						position_delta_or_sphere_center[1] - *(float*) (world_position_or_game_time + 4);
					position_delta_or_sphere_center[2] =
						position_delta_or_sphere_center[2] - *(float*) (world_position_or_game_time + 8);
					candidate_distance = sqrt(
						position_delta_or_sphere_center[2] * position_delta_or_sphere_center[2] +
						position_delta_or_sphere_center[1] * position_delta_or_sphere_center[1] +
						position_delta_or_sphere_center[0] * position_delta_or_sphere_center[0]
					);
					if (candidate_distance < nearest_distance_or_sphere_radius &&
						(object_or_script_handle = d3_FindSceneObject(
							 *(int*) (&lpGebaeudeINST[stage_count_or_loop_cursor * 0xa9] + 0x61),
							 0x100,
							 0,
							 ADDR_68149C
						 )) != 0) {
						command_id_or_scene_selection = object_or_script_handle;
						nearest_distance_or_sphere_radius = candidate_distance;
					}
				}
				stage_count_or_loop_cursor++;
			} while (stage_count_or_loop_cursor < 0x100);
			if (command_id_or_scene_selection && state_or_stage_result &&
				(object_or_script_handle = evt_LoadGfxScript((char*) HAUSBAU_SCRIPT_B)) != 0) {
				evt_CallScriptFunction(
					object_or_script_handle,
					3,
					state_or_stage_result,
					command_id_or_scene_selection,
					2
				);
				*(int*) (object_or_script_handle + 0xc8c) = 1;
				*(int*) (object_or_script_handle + 0x104) = 0;
				((HE_ACTION_RECORD*) buildAction)->f_bc = *(int*) (object_or_script_handle + 0x100);
				evt_RunGfxScript(object_or_script_handle);
			}
			d3_SelectSceneContext(savedContext, 1);
		}
		stage_count_or_loop_cursor = ((HE_ACTION_RECORD*) buildAction)->f_c0;
		((HE_ACTION_RECORD*) buildAction)->f_c8.s32 =
			((HE_ACTION_RECORD*) buildAction)->f_c8.s32 + accumulated_work_minutes / stage_count_or_loop_cursor;
		((HE_ACTION_RECORD*) buildAction)->f_b4.s32 = accumulated_work_minutes % stage_count_or_loop_cursor;
		gm_AddTime((void*) (buildAction + 0x52), 0, stage_count_or_loop_cursor, 0);
		if (d3_CurrentContextIndex == 0) {
			if (((HE_ACTION_RECORD*) buildAction)->f_c8.s32 <= ((HE_ACTION_RECORD*) buildAction)->f_c4.s32) {
				d3_UpdateBuildStageMeshes(buildAction);
			}
			if (((HE_ACTION_RECORD*) buildAction)->f_c8.s32 == 2 && (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2)) {
				for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < 31; stage_count_or_loop_cursor++) {
					((int*) object_name_or_message_payload)[stage_count_or_loop_cursor] = 0;
				}
				cm_RequestSysMessage(0xc, object_name_or_message_payload);
			}
		}
		if (((HE_ACTION_RECORD*) buildAction)->f_c8.s32 > ((HE_ACTION_RECORD*) buildAction)->f_c4.s32) {
			float sphere_radius;
			d3_SelectSceneContext(0, 1);
			if (((HE_ACTION_RECORD*) buildAction)->f_bc != -1) {
				state_or_stage_result = evt_FindScriptById(((HE_ACTION_RECORD*) buildAction)->f_bc);
				if (state_or_stage_result) {
					evt_RequestScriptExit(state_or_stage_result);
				}
				((HE_ACTION_RECORD*) buildAction)->f_bc = -1;
			}
			if (savedContext) {
				d3_InflateObjectTree(((BUILDING_RECORD*) construction_building)->scene_object.s32);
#if defined(REBREW_GOLD)
				*(unsigned char*) (((BUILDING_RECORD*) construction_building)->scene_object.s32 + 0x213) |= 4;
#else
				*(unsigned char*) (((BUILDING_RECORD*) construction_building)->scene_object.s32 + 0x217) |= 1;
#endif
			}
			d3_UpdateBuildStageMeshes(buildAction);
			if (((BUILDING_RECORD*) construction_building)->scene_object.s32) {
				state_or_stage_result = gm_GetSeason((int) &gm_GameTime);
				if (state_or_stage_result == 1) { /* NOLINT(bugprone-branch-clone): keep native season branches. */
					d3_CurrentSeason = (char) state_or_stage_result;
				}
				else if (state_or_stage_result == 0) {
					d3_CurrentSeason = 0;
				}
				else if (state_or_stage_result == 2) {
					d3_CurrentSeason = (char) state_or_stage_result;
				}
				else if (state_or_stage_result == 3) {
					d3_CurrentSeason = (char) state_or_stage_result;
				}
				d3_ApplySeasonTextureSet(((BUILDING_RECORD*) construction_building)->scene_object.s32);
			}
			if (d3_SceneCellTree) {
				d3_PopulateQuadtreeNode(((BUILDING_RECORD*) construction_building)->scene_object.s32, d3_SceneCellTree);
			}
			state_or_stage_result = ((BUILDING_RECORD*) construction_building)->scene_object.s32;
			if (state_or_stage_result && *(int*) (state_or_stage_result + 0x218) == 1) {
				d3_SetSubtreeVisible(state_or_stage_result, 1);
			}
			owner_kind_or_building_type =
				gm_SlotTableKindView[((BUILDING_RECORD*) construction_building)->slot_index.u16].kind;
			if (owner_kind_or_building_type == 6 || owner_kind_or_building_type == 5 ||
				owner_kind_or_building_type == 7) {
				d3_CreateEntityFlagPennant(construction_building);
			}
			d3_ReleaseUnusedSceneObjects();
#if defined(REBREW_GOLD)
			if (*(int*) (((BUILDING_RECORD*) construction_building)->scene_object.s32 + 0x1cc) == 0) {
				d3_InflateObject((char*) ((BUILDING_RECORD*) construction_building)->scene_object.s32);
			}
#endif
			if (*(int*) (((BUILDING_RECORD*) construction_building)->scene_object.s32 + 0x1ec)) {
				if (d3_ComputeObjectBoundingSphere(
						((BUILDING_RECORD*) construction_building)->scene_object.s32,
						(int) d3_ActiveCamera,
						position_delta_or_sphere_center,
						&sphere_radius
					)) {
					expanded_sphere_radius = (sphere_radius * 1.8);
					state_or_stage_result = evt_LoadGfxScript((char*) HAUSBAU_SCRIPT_C);
					if (state_or_stage_result) {
						evt_CallScriptFunction(
							state_or_stage_result,
							6,
							(int) position_delta_or_sphere_center[0],
							(int) position_delta_or_sphere_center[1],
							(int) position_delta_or_sphere_center[2],
							(int) sphere_radius,
							expanded_sphere_radius,
							((BUILDING_RECORD*) construction_building)->scene_object.s32
						);
						*(int*) (state_or_stage_result + 0x104) = 0;
					}
				}
			}
			rd_ConnectBuildingToSupermap(
				((BUILDING_RECORD*) construction_building)->scene_object.s32,
				*construction_building
			);
			if (((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2) {
				cm_RequestChangeBits(((BUILDING_RECORD*) construction_building)->entity_id.s32, 0x5a, 2, 0, 1);
				if (*construction_building >= 4 && *construction_building <= 7) {
					*(pos14_7f4c00*) world_position_or_game_time = gm_GameTime;
					cm_BeginPacketFieldDelta(
						construction_building,
						((BUILDING_RECORD*) construction_building)->entity_id.s32
					);
					cm_AppendPacketFieldDelta(1, 0xe, 0x69, world_position_or_game_time);
					cm_RequestChangeAttribute();
				}
				if (gm_SlotTableKindView[((BUILDING_RECORD*) construction_building)->slot_index.u16].kind == 6) {
					if (*construction_building >= 4 && *construction_building <= 7) {
						io_FormatTextBuffer(messageText, 0x1c2f, construction_building);
						he_MessageBoxQuickjump(
							(
								(ENTITY_RECORD*) gm_EntitySlotTable
							)[((BUILDING_RECORD*) construction_building)->slot_index.u16]
								.entity_id,
							((HE_ACTION_RECORD*) buildAction)->f_10,
							messageText,
							1,
							0x5f6,
							((BUILDING_RECORD*) construction_building)->entity_id.s32,
							-1,
							0,
							(char*) HAUSBAU_MESSAGE
						);
					}
					else {
						io_FormatTextBuffer(messageText, 0x1c27, construction_building);
						he_MessageBoxQuickjump(
							(
								(ENTITY_RECORD*) gm_EntitySlotTable
							)[((BUILDING_RECORD*) construction_building)->slot_index.u16]
								.entity_id,
							((HE_ACTION_RECORD*) buildAction)->f_10,
							messageText,
							0,
							0x5f6,
							((BUILDING_RECORD*) construction_building)->entity_id.s32,
							-1,
							0,
							(char*) HAUSBAU_MESSAGE
						);
					}
					sb_PlayVoice((int) d3snd_SystemSampleBank, HAUSBAU_VOICE, 1, 0x3f, 0x7f, 0, 0);
				}
				owner_kind_or_building_type =
					gm_SlotTableKindView[((BUILDING_RECORD*) construction_building)->slot_index.u16].kind;
				if (owner_kind_or_building_type == 6 || owner_kind_or_building_type == 5) {
					prototype_or_entity_id_cursor = (int) &((ENTITY_RECORD*) gm_EntitySlotTable)->entity_id;
					do {
						if ((*(char*) (prototype_or_entity_id_cursor - 2) == 6 ||
							 *(char*) (prototype_or_entity_id_cursor - 2) == 7) &&
							*(int*) prototype_or_entity_id_cursor !=
								((ENTITY_RECORD*)
									 gm_EntitySlotTable)[((BUILDING_RECORD*) construction_building)->slot_index.u16]
									.entity_id) {
							io_FormatTextBuffer(
								messageText,
								0x1c30,
								((BUILDING_RECORD*) construction_building)->slot_index.u16,
								(void*) (*construction_building * 0xe + 0x48e)
							);
							he_MessageBoxQuickjump(
								*(int*) prototype_or_entity_id_cursor,
								-1,
								messageText,
								0,
								0x607,
								((BUILDING_RECORD*) construction_building)->entity_id.s32,
								-1,
								0,
								(char*) HAUSBAU_FINAL
							);
						}
						prototype_or_entity_id_cursor += sizeof(ENTITY_RECORD);
					} while (prototype_or_entity_id_cursor <
							 (int) &((ENTITY_RECORD*) gm_EntitySlotTable)[960].entity_id);
				}
				for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < 31; stage_count_or_loop_cursor++) {
					((int*) object_name_or_message_payload)[stage_count_or_loop_cursor] = 0;
				}
				cm_RequestSysMessage(0xc, object_name_or_message_payload);
			}
			owner_kind_or_building_type = *construction_building;
			if (owner_kind_or_building_type >= 4 && owner_kind_or_building_type <= 7) {
				if (!((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) construction_building)->slot_index.u16]
						 .unk_170 ||
					*(unsigned char*) ((
						ENTITY_RECORD*
					) gm_EntitySlotTable)[((BUILDING_RECORD*) construction_building)->slot_index.u16]
							.unk_170 <= owner_kind_or_building_type) {
					((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) construction_building)->slot_index.u16]
						.unk_170 = (char*) construction_building;
				}
			}
			sim_PriorityUpdate(
				(void*) ((int) &((ENTITY_RECORD*)
									 gm_EntitySlotTable)[((BUILDING_RECORD*) construction_building)->slot_index.u16]),
				(int) construction_building
			);
			d3_SelectSceneContext(savedContext, 1);
			*(int*) (buildAction + 0x7c) = 0;
			he_FreeAction(buildAction);
			return;
		}
		break;

	case 0:
	case 1:
		gm_ResolveEntityById(&construction_building, 0, 0, ((HE_ACTION_RECORD*) buildAction)->f_b8);
		d3_SelectSceneContext(0, 1);
		if (((HE_ACTION_RECORD*) buildAction)->f_bc != -1) {
			state_or_stage_result = evt_FindScriptById(((HE_ACTION_RECORD*) buildAction)->f_bc);
			if (state_or_stage_result) {
				evt_RequestScriptExit(state_or_stage_result);
			}
			((HE_ACTION_RECORD*) buildAction)->f_bc = -1;
		}
		((HE_ACTION_RECORD*) buildAction)->f_c8.s32 = ((HE_ACTION_RECORD*) buildAction)->f_c4.s32 + 1;
		d3_UpdateBuildStageMeshes(buildAction);
		if ((((HE_ACTION_RECORD*) buildAction)->flags.u8 & 2) && construction_building) {
			cm_RequestDestroyBuilding(((BUILDING_RECORD*) construction_building)->entity_id.s32);
			for (stage_count_or_loop_cursor = 0; stage_count_or_loop_cursor < 31; stage_count_or_loop_cursor++) {
				((int*) object_name_or_message_payload)[stage_count_or_loop_cursor] = 0;
			}
			cm_RequestSysMessage(0xc, object_name_or_message_payload);
		}
		d3_SelectSceneContext(savedContext, 1);
		he_FreeAction(buildAction);
		return;
	}
	return;
}
