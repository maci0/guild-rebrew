#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
typedef void (* Cb5a80d0a)(int a0, int a1, int a2, int a3);
typedef void (* Cb5a80d0b)(int a0, int a1, int a2, int a3);

int gm_CanEnterGebaeude(unsigned char* a0);
void sv_ResetSelectionState(void);
void sv_ClearObjectSelection(void);
int init_AllocateGebaeudeSceneSlot(unsigned char* a0);
int main_RunFrameLoop(int a0, int a1);
void init_LoadGebaeudeScene(int a0);
int gm_QueryEntities(int a0, int a1, int a2, int a3, int a4);
int d3_SelectSceneContext(int a0, int a1);
void d3_InitUniverse(int a0);
void d3_SetupInteriorScene(int a0, unsigned char* a1);
int gm_GetBuildingTypeCategory(int a0);
void d3_SetNodePosition(char* p, int* v);
void d3_SetObjectRotation(int a0, int a1);
void d2_RunDefaultBuildingInterior(int a0);
void* evt_FindScriptById(int a1);
void evt_RequestScriptExit(void* p);
void evt_WaitForScriptExit(int a0);
void d3_CleanupBuildingScene(int a0);
void d2_RunSchmiedeInteriorHud(int a0);
void d2_RunHolzfaellerInteriorHud(int a0);
void d3_HideSubtreeEntries(int a0);
void d2_RunSteinbruchInteriorHud(int a0);
void d2_RunRaeuberInteriorHud(int a0);
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x58cdd0: addresses read from its body (D18) */
#define ADDR_6752A8 0x620220
#define ADDR_1043378 0xfe8278
#else
#define ADDR_6752A8 0x6752a8
#define ADDR_1043378 0x1043378
#endif
#if defined(REBREW_GOLD)
#define FLOOR_MODE_ADDRESS 0x6f35ca
#define FLOOR_FLAGS_OFFSET 0x1c70
#define INTERIOR_RESET_ADDRESS 0x6237d0
#else
#define FLOOR_MODE_ADDRESS 0x77666a
#define FLOOR_FLAGS_OFFSET 0x8036
#define INTERIOR_RESET_ADDRESS 0x6a2520
#endif

#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x58cdd0: paired native operands (D18) */
#define ADDR_6752AC 0x620224
#define ADDR_6752B0 0x620228
#define ADDR_6AADA0 0x654f18
#define ADDR_6AADA4 0x654f1c
#define ADDR_6AADA8 0x654f20
#define ADDR_6B89C0 0x661ce0
#define ADDR_1043695 0xfe8595
#else
#define ADDR_6752AC 0x6752ac
#define ADDR_6752B0 0x6752b0
#define ADDR_6AADA0 0x6aada0
#define ADDR_6AADA4 0x6aada4
#define ADDR_6AADA8 0x6aada8
#define ADDR_6B89C0 0x6b89c0
#define ADDR_1043695 0x1043695
#endif
/* ADDRESS: GOLDTL 0x005a80d0 */
/* ADDRESS: GOLDDE 0x0058cdd0 */
void d2_EnterGebaeudeInterior(unsigned char* building)
{
	unsigned char* buildingPtr;
	int n;
	int w;
	unsigned char* p;
	int id;
	int rec;
	int v10;
	int v11;
	int depth;
	struct {
		int s0;
		int s1;
		int s2;
		int pad;
		int s3;
		int s4;
		int s5;
	} saved;

	buildingPtr = building;
	id = -1;
	n = gm_CanEnterGebaeude(buildingPtr);
	if (n == 0) {
		*&d2_InsideBuildingActive = 0;
		return;
	}
	depth = main_FrameLoopDepth;
	building = (unsigned char*) *&d3_CurrentContextIndex;
	main_BaseFrameLoopDepth = depth + 1;
	*(int*) INTERIOR_RESET_ADDRESS = 0;
	sv_ResetSelectionState();
	sv_ClearObjectSelection();
	saved.s0 = *(int*) &d3_SavedCameraPos;
	saved.s1 = *(int*) &d3_SavedCameraPosY;
	saved.s2 = *(int*) &d3_SavedCameraPosZ;
	saved.s3 = *(int*) &d3_CameraTargetRotation;
	saved.s4 = *(int*) &d3_CameraTargetRotY;
	saved.s5 = *(int*) &d3_CameraTargetRotZ;
	*(int*) ADDR_6752A8 = *(int*) ADDR_6AADA0;
	*(int*) ADDR_6752AC = *(int*) ADDR_6AADA4;
	*(unsigned char*) ADDR_6752B0 = *(unsigned char*) ADDR_6AADA8;
	n = init_AllocateGebaeudeSceneSlot(buildingPtr);
	w = n * 0x3dc;
	*(int*) (w + ADDR_1043378) = *(int*) ADDR_1043378;
	if (n != 0) {
		sb_LoadBuildingVoiceBanks(buildingPtr);
		if (n == -1 || *(char*) (w + ADDR_1043695) != 0) {
			d2_SuppressOverlay = 1;
			main_RunFrameLoop(0, 0x603c7);
			main_RunFrameLoop(0, 0x603c7);
			init_LoadGebaeudeScene(*buildingPtr);
			d2_SuppressOverlay = 0;
		}
		*(int*) &d2_InteriorBuilding = (int) buildingPtr;
		*&evt_ActiveContextId = *(int*) (buildingPtr + 1);
		ch_RenderSceneId = *(int*) (buildingPtr + 1);
		p = (unsigned char*) gm_QueryEntities(*(int*) (buildingPtr + 0x5d), 2, 6, 0, 0xfd);
		if (p == 0) {
			p = (unsigned char*) gm_QueryEntities(*(int*) (buildingPtr + 0x5d), 2, 6, 4, 2);
		}
		ch_RenderSectorId = *(int*) (p + 2);
		d3_SelectSceneContext(n, 0);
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
		}
		d3_UpdateBuildingView((unsigned char*) *(int*) &d2_InteriorBuilding, *(unsigned short*) p);
		d3_SetupInteriorScene(*(int*) &d2_InteriorBuilding, p);
		if (*&d3_ActiveScene != 0) {
			v10 = *(int*) (*&d3_ActiveScene + 0x3c8);
			if (v10 != 0 && *(int*) (v10 + 0x210) != 0) {
				(*(Cb5a80d0a*) (v10 + 0x210))(*&d3_ActiveScene, 4, v10 + 0x214, 0);
			}
		}
		id = *&evt_LastGfxScriptId;
		if (*(unsigned short*) (buildingPtr + 0x27) != *&gm_LocalPlayerSlot) {
			v10 = gm_GetBuildingTypeCategory(*buildingPtr);
			rec = *(int*) &lpGebaeudePROT + *buildingPtr + *buildingPtr * 0x24c;
			if (v10 == 2) {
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
					v10 = *(int*) &d3_ActiveCamera + 0x120;
					d3_SetObjectRotation(*(int*) &d3_ActiveCamera, v10);
				}
			}
			else {
				if (*(char*) rec == 0x1c) {
					d3_SetNodePosition((char*) *(int*) &d3_ActiveCamera, (int*) (*(int*) &d3_ActiveCamera + 0x5c));
					v10 = *(int*) &d3_ActiveCamera + 0x90;
					d3_SetObjectRotation(*(int*) &d3_ActiveCamera, v10);
				}
				else if (CompareVector3WithinTolerance(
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
					v10 = *(int*) &d3_ActiveCamera + 0x120;
					d3_SetObjectRotation(*(int*) &d3_ActiveCamera, v10);
				}
			}
		}
		else {
			d3_SetNodePosition((char*) *(int*) &d3_ActiveCamera, (int*) (*(int*) &d3_ActiveCamera + 0x5c));
			v10 = *(int*) &d3_ActiveCamera + 0x90;
			v11 = *(int*) &d3_ActiveCamera;
			d3_SetObjectRotation(v11, v10);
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
	case 0x1f:
		d2_RunSteinbruchInteriorHud(*(int*) &d2_InteriorBuilding);
		break;
	case 0x1e:
		d2_RunHolzfaellerInteriorHud(*(int*) &d2_InteriorBuilding);
		d3_HideSubtreeEntries(*(int*) (buildingPtr + 0x71));
		break;
	case 0x20:
		d2_RunSchmiedeInteriorHud(*(int*) &d2_InteriorBuilding);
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
	if (n != -1) {
		*(int*) (w + ADDR_1043378) = 0;
		*(int*) ADDR_6B89C0 = 0;
	}
	sv_ResetSelectionState();
	sv_ClearObjectSelection();
	d3_CameraHorizontalIndex = 0;
	d3_CameraVerticalStep = 0;
	if (id != -1) {
		p = evt_FindScriptById(id);
		if (p != 0) {
			evt_RequestScriptExit(p);
			evt_WaitForScriptExit(*(int*) (p + 0x100));
		}
	}
	if (*&d3_ActiveScene != 0) {
		v10 = *(int*) (*&d3_ActiveScene + 0x3c8);
		if (v10 != 0 && *(int*) (v10 + 0x294) != 0) {
			(*(Cb5a80d0b*) (v10 + 0x294))(*&d3_ActiveScene, 5, v10 + 0x298, 0);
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
	*(int*) &d3_SavedCameraPos = saved.s0;
	*(int*) &d3_SavedCameraPosY = saved.s1;
	*(int*) &d3_SavedCameraPosZ = saved.s2;
	*(int*) &d3_CameraTargetRotation = saved.s3;
	*(int*) &d3_CameraTargetRotY = saved.s4;
	*(int*) &d3_CameraTargetRotZ = saved.s5;
}
