#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
typedef void (*InteriorEnterCallback)(int scene, int event_code, int event_data, int a3);
typedef void (*InteriorExitCallback)(int scene, int event_code, int event_data, int a3);

int gm_CanEnterGebaeude(unsigned char* building);
void sv_ResetSelectionState(void);
void sv_ClearObjectSelection(void);
int init_AllocateGebaeudeSceneSlot(unsigned char* building);
int main_RunFrameLoop(int handler_fn, int flags);
void init_LoadGebaeudeScene(int prototype_index);
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
int d3_SelectSceneContext(int context_index, int force);
void d3_InitUniverse(int flags);
void d3_SetupInteriorScene(int building, unsigned char* unit);
int gm_GetBuildingTypeCategory(int building_type);
void d3_SetNodePosition(char* p, int* v);
void d3_SetObjectRotation(int object, int rotation);
void d2_RunDefaultBuildingInterior(int a0);
void* evt_FindScriptById(int script_id);
void evt_RequestScriptExit(void* p);
void evt_WaitForScriptExit(int script_id);
void d3_CleanupBuildingScene(int a0);
void d2_RunSchmiedeInteriorHud(int building);
void d2_RunHolzfaellerInteriorHud(int building);
void d3_HideSubtreeEntries(int slots);
void d2_RunSteinbruchInteriorHud(int building);
void d2_RunRaeuberInteriorHud(int building);
#include "Develop/DieGildeAddOn/game/game_data.h"
#define STEP_NAME_START ((int) ch_StepSampleName)
#define STEP_NAME_SUFFIX ((int) (ch_StepSampleName + 4))
#define STEP_NAME_TERMINATOR ((int) (ch_StepSampleName + 8))
#define FLOOR_MODE_ADDRESS ((int) &d3_TerrainDetailSetting)
#define INTERIOR_RESET_ADDRESS ((int) &d3_LastSceneScriptTick)
#define ACTIVE_SKY_ADDRESS ((int) &d3_ActiveSky)
#if defined(REBREW_GOLD)
#define SCENE_CONTEXT_STRIDE 0x3e0
#define FLOOR_FLAGS_OFFSET 0x1c70
void d3_SetFloorTextureResolution(unsigned int resolution);
#else
#define SCENE_CONTEXT_STRIDE 0x3dc
#define FLOOR_FLAGS_OFFSET 0x8036
#endif

#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x58cdd0: paired native operands (D18) */
#define CONTEXT_SKY_BASE 0xfe8278
#define NORMAL_STEP_NAME_START 0x654f18
#define NORMAL_STEP_NAME_SUFFIX 0x654f1c
#define NORMAL_STEP_NAME_TERMINATOR 0x654f20
#define CONTEXT_SLOT_FLAG_BASE 0xfe8595
#elif defined(REBREW_GOLD)
#define CONTEXT_SKY_BASE 0xfd7c58
#define NORMAL_STEP_NAME_START 0x62bc60
#define NORMAL_STEP_NAME_SUFFIX 0x62bc64
#define NORMAL_STEP_NAME_TERMINATOR 0x62bc68
#define CONTEXT_SLOT_FLAG_BASE 0xfd7f75
#else
#define CONTEXT_SKY_BASE 0x1043378
#define NORMAL_STEP_NAME_START 0x6aada0
#define NORMAL_STEP_NAME_SUFFIX 0x6aada4
#define NORMAL_STEP_NAME_TERMINATOR 0x6aada8
#define CONTEXT_SLOT_FLAG_BASE 0x1043695
#endif
/* ADDRESS: GOLDTL 0x005a80d0 */
/* ADDRESS: GOLDDETL 0x0058cdd0 */
/* ADDRESS: GOLDDE 0x0059ee40 */
void d2_EnterGebaeudeInterior(unsigned char* building)
{
	unsigned char* buildingPtr;
	int can_enter;
	int context_index;
	int context_offset;
	unsigned char* sector_unit;
	unsigned char* graphics_script;
	int graphics_script_id;
	int building_prototype;
	int scene_ui;
	int building_category;
	int rotation_vector;
	int camera;
	int frame_depth;
	struct {
		int position_x;
		int position_y;
		int position_z;
		int pad;
		int rotation_x;
		int rotation_y;
		int rotation_z;
	} saved;

	buildingPtr = building;
	graphics_script_id = -1;
	can_enter = gm_CanEnterGebaeude(buildingPtr);
	if (can_enter == 0) {
		*&d2_InsideBuildingActive = 0;
		return;
	}
	frame_depth = main_FrameLoopDepth;
	building = (unsigned char*) *&d3_CurrentContextIndex;
	main_BaseFrameLoopDepth = frame_depth + 1;
	*(int*) INTERIOR_RESET_ADDRESS = 0;
	sv_ResetSelectionState();
	sv_ClearObjectSelection();
	saved.position_x = *(int*) &d3_SavedCameraPos;
	saved.position_y = *(int*) &d3_SavedCameraPosY;
	saved.position_z = *(int*) &d3_SavedCameraPosZ;
	saved.rotation_x = *(int*) &d3_CameraTargetRotation;
	*(int*) STEP_NAME_START = *(int*) NORMAL_STEP_NAME_START;
	saved.rotation_z = *(int*) &d3_CameraTargetRotZ;
	*(int*) STEP_NAME_SUFFIX = *(int*) NORMAL_STEP_NAME_SUFFIX;
	saved.rotation_y = *(int*) &d3_CameraTargetRotY;
	*(unsigned char*) STEP_NAME_TERMINATOR = *(unsigned char*) NORMAL_STEP_NAME_TERMINATOR;
	context_index = init_AllocateGebaeudeSceneSlot(buildingPtr);
	context_offset = context_index * SCENE_CONTEXT_STRIDE;
	*(int*) (context_offset + CONTEXT_SKY_BASE) = *(int*) CONTEXT_SKY_BASE;
	if (context_index != 0) {
		sb_LoadBuildingVoiceBanks(buildingPtr);
		if (context_index == -1 || *(char*) (context_offset + CONTEXT_SLOT_FLAG_BASE) != 0) {
			d2_SuppressOverlay = 1;
			main_RunFrameLoop(0, 0x603c7);
			main_RunFrameLoop(0, 0x603c7);
			init_LoadGebaeudeScene(*buildingPtr);
			d2_SuppressOverlay = 0;
		}
		*(int*) &d2_InteriorBuilding = (int) buildingPtr;
		*&evt_ActiveContextId = *(int*) (buildingPtr + 1);
		ch_RenderSceneId = *(int*) (buildingPtr + 1);
		sector_unit = (unsigned char*) gm_QueryEntities(*(int*) (buildingPtr + 0x5d), 2, 6, 0, 0xfd);
		if (sector_unit == 0) {
			sector_unit = (unsigned char*) gm_QueryEntities(*(int*) (buildingPtr + 0x5d), 2, 6, 4, 2);
		}
		ch_RenderSectorId = *(int*) (sector_unit + 2);
		d3_SelectSceneContext(context_index, 0);
		d3_InitUniverse(3);
		if (*&d3_CurrentFloor != 0) {
			if (*(unsigned char*) FLOOR_MODE_ADDRESS == 2) {
				*(unsigned char*) (*&d3_CurrentFloor + FLOOR_FLAGS_OFFSET) =
					(*(unsigned char*) (*&d3_CurrentFloor + FLOOR_FLAGS_OFFSET) & 0xe7) | 4;
			}
			else {
				*(unsigned char*) (*&d3_CurrentFloor + FLOOR_FLAGS_OFFSET) =
					(*(unsigned char*) (*&d3_CurrentFloor + FLOOR_FLAGS_OFFSET) & 0xeb) | 8;
			}
#if defined(REBREW_GOLD)
			d3_SetFloorTextureResolution(0x40);
#endif
		}
		d3_UpdateBuildingView((unsigned char*) *(int*) &d2_InteriorBuilding, *(unsigned short*) sector_unit);
		d3_SetupInteriorScene(*(int*) &d2_InteriorBuilding, sector_unit);
		if (*&d3_ActiveScene != 0) {
			scene_ui = *(int*) (*&d3_ActiveScene + 0x3c8);
			if (scene_ui != 0 && *(int*) (scene_ui + 0x210) != 0) {
				(*(InteriorEnterCallback*) (scene_ui + 0x210))(*&d3_ActiveScene, 4, scene_ui + 0x214, 0);
			}
		}
		graphics_script_id = *&evt_LastGfxScriptId;
		if (*(unsigned short*) (buildingPtr + 0x27) != *&gm_LocalPlayerSlot) {
			building_category = gm_GetBuildingTypeCategory(*buildingPtr);
			building_prototype = *(int*) &lpGebaeudePROT + *buildingPtr + *buildingPtr * 0x24c;
			if (building_category == 2) {
				if (CompareVector3WithinTolerance(
						(float*) (*(int*) &d3_ActiveCamera + 0x114),
						(float*) &d3_ZeroVec4,
						0.1f
					) == 0 &&
					CompareVector3WithinTolerance(
						(float*) (*(int*) &d3_ActiveCamera + 0x120),
						(float*) &d3_ZeroVec4,
						0.1f
					) == 0) {
					d3_SetNodePosition((char*) *(int*) &d3_ActiveCamera, (int*) (*(int*) &d3_ActiveCamera + 0x114));
					rotation_vector = *(int*) &d3_ActiveCamera + 0x120;
					d3_SetObjectRotation(*(int*) &d3_ActiveCamera, rotation_vector);
				}
			}
			else {
				if (*(char*) building_prototype == 0x1c) {
					d3_SetNodePosition((char*) *(int*) &d3_ActiveCamera, (int*) (*(int*) &d3_ActiveCamera + 0x5c));
					rotation_vector = *(int*) &d3_ActiveCamera + 0x90;
					d3_SetObjectRotation(*(int*) &d3_ActiveCamera, rotation_vector);
				}
				else if (
					CompareVector3WithinTolerance(
						(float*) (*(int*) &d3_ActiveCamera + 0x114),
						(float*) &d3_ZeroVec4,
						0.1f
					) == 0 &&
					CompareVector3WithinTolerance(
						(float*) (*(int*) &d3_ActiveCamera + 0x120),
						(float*) &d3_ZeroVec4,
						0.1f
					) == 0
				) {
					d3_SetNodePosition((char*) *(int*) &d3_ActiveCamera, (int*) (*(int*) &d3_ActiveCamera + 0x114));
					rotation_vector = *(int*) &d3_ActiveCamera + 0x120;
					d3_SetObjectRotation(*(int*) &d3_ActiveCamera, rotation_vector);
				}
			}
		}
		else {
			d3_SetNodePosition((char*) *(int*) &d3_ActiveCamera, (int*) (*(int*) &d3_ActiveCamera + 0x5c));
			rotation_vector = *(int*) &d3_ActiveCamera + 0x90;
			camera = *(int*) &d3_ActiveCamera;
			d3_SetObjectRotation(camera, rotation_vector);
		}
		*(int*) &d3_SavedCameraPos = *(int*) (*(int*) &d3_ActiveCamera + 0x4c);
		*(int*) &d3_SavedCameraPosY = *(int*) (*(int*) &d3_ActiveCamera + 0x50);
		*(int*) &d3_SavedCameraPosZ = *(int*) (*(int*) &d3_ActiveCamera + 0x54);
		*(int*) &d3_CameraTargetRotation = *(int*) (*(int*) &d3_ActiveCamera + 0x84);
		*(int*) &d3_CameraTargetRotY = *(int*) (*(int*) &d3_ActiveCamera + 0x88);
		*(int*) &d3_CameraTargetRotZ = *(int*) (*(int*) &d3_ActiveCamera + 0x8c);
		d3_CameraHorizontalIndex = 0;
		d3_CameraVerticalStep = 0;
	}
	switch (*buildingPtr) {
	case 0x20:
		d2_RunSchmiedeInteriorHud(*(int*) &d2_InteriorBuilding);
		break;
	case 0x1e:
		d2_RunHolzfaellerInteriorHud(*(int*) &d2_InteriorBuilding);
		d3_HideSubtreeEntries(*(int*) (buildingPtr + 0x71));
		break;
	case 0x1f:
		d2_RunSteinbruchInteriorHud(*(int*) &d2_InteriorBuilding);
		break;
	case 0x27:
		d2_RunRaeuberInteriorHud(*(int*) &d2_InteriorBuilding);
		break;
	case 0x47:
		d2_RunKontorTradeHud(*(int*) &d2_InteriorBuilding);
		break;
	case 0x48:
	case 0x49:
	case 0x4a:
		d2_RunFriedhofActions(*(int*) &d2_InteriorBuilding);
		break;
	case 0x4e:
	case 0x4f:
	case 0x50:
		d2_RunZigeunerInteriorHud(*(int*) &d2_InteriorBuilding);
		break;
	default:
		d2_RunDefaultBuildingInterior(0);
		break;
	}
	if (context_index != -1) {
		*(int*) (context_offset + CONTEXT_SKY_BASE) = 0;
		*(int*) ACTIVE_SKY_ADDRESS = 0;
	}
	sv_ResetSelectionState();
	sv_ClearObjectSelection();
	d3_CameraHorizontalIndex = 0;
	d3_CameraVerticalStep = 0;
	if (graphics_script_id != -1) {
		graphics_script = evt_FindScriptById(graphics_script_id);
		if (graphics_script != 0) {
			evt_RequestScriptExit(graphics_script);
			evt_WaitForScriptExit(*(int*) (graphics_script + 0x100));
		}
	}
	if (*&d3_ActiveScene != 0) {
		scene_ui = *(int*) (*&d3_ActiveScene + 0x3c8);
		if (scene_ui != 0 && *(int*) (scene_ui + 0x294) != 0) {
			(*(InteriorExitCallback*) (scene_ui + 0x294))(*&d3_ActiveScene, 5, scene_ui + 0x298, 0);
		}
	}
	if (*&evt_LastGfxScriptId != -1) {
		evt_WaitForScriptExit(*&evt_LastGfxScriptId);
	}
	d3snd_FreeObjectSoundBanks();
	d3_CleanupBuildingScene(*(int*) &d2_InteriorBuilding);
	d3_DeinitUniverse(3);
	d3_SelectSceneContext((int) building, 0);
	*&d2_SelectedPerson = 0;
	*(int*) &d2_InteriorBuilding = 0;
	*&evt_ActiveContextId = 0;
	ch_RenderSceneId = -1;
	ch_RenderSectorId = -1;
	d3_ResetWorldSceneState();
	*(int*) &d3_SavedCameraPos = saved.position_x;
	*(int*) &d3_SavedCameraPosY = saved.position_y;
	*(int*) &d3_SavedCameraPosZ = saved.position_z;
	*(int*) &d3_CameraTargetRotation = saved.rotation_x;
	*(int*) &d3_CameraTargetRotY = saved.rotation_y;
	*(int*) &d3_CameraTargetRotZ = saved.rotation_z;
}
