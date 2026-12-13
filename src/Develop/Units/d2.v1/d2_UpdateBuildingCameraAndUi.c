#include "Develop/Units/d3/d3_object.h"
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern int io_RightButtonReleased;
extern char io_LastKeyScancode;
extern float d3_CameraTargetPos;
extern int d2_CurrentElementId;
int d3_ActiveCameraAnimation = 0;
extern char* d3_ActiveCamera;
extern float d3_SavedCameraPos[3];
extern float d3_CameraTargetRotation[3];
extern int* d2_SelectedItem;
extern char* d2_SelectedBuilding;
extern int d2_SelectedPerson;
extern unsigned char gm_EntityBlockedField[];
extern char* g_item_def_table;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int main_FrameLoopDepth;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int main_BaseFrameLoopDepth;
extern int d2_CameraUiFrameLoopDepth;
extern char* d2_ActiveCameraSceneObject;
extern int sv_SelectedInteriorItem;
extern char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern char* sv_SelectedBuilding;
extern int d2_BuildingUiRefreshNeeded;
extern int d2_SelectedEntityUiFlags;
extern int d2_ScratchEntityUiFlags;
extern int sv_SelectedPersonCount;
extern char sv_SelectionGuardFlag;
extern char* d2_BldgUiCachedTargetEntity;
extern char* d2_BldgUiCachedSelectedBldg;
extern char* d3snd_SystemSampleBank;
extern int d3snd_DoorRoomSampleBank;
extern unsigned char** tp_d2_ActiveHudSlot;
extern char d2_UiActionModalActive;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int main_FrameHandlerStack[];
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	int value_000;
	char pad04[0x2f4 - 0x04];
} D2_CONTROL_TL;
#endif
void io_ClearInputState(void);
void io_ClearMouseAndKeyState(void);
void io_ClearInputButtonFlags(unsigned char mask);
void sb_PlayVoice(char*, char*, int, int, int, int, int);
void d3_FreeObjectAnimation(void*);
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);
void gm_UpdateAmbientAnimals(void);
int* gm_SetupEntityQuery(char*);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void sv_ResetSelectionState(void);
void d2_HighlightSelectedControl(int);
void d2_StepTutorialStateMachine(void);
void gm_ChangeBuildingRoom(int, int);

#ifdef REBREW_GOLDDE
#define D2_BUILDING_FRAME_HANDLER 0x57f660
#elif defined(REBREW_GOLD)
#define D2_BUILDING_FRAME_HANDLER 0x591600
#else
#define D2_BUILDING_FRAME_HANDLER 0x59a340
#endif

/* ADDRESS: GOLDTL 0x00533090 */
/* ADDRESS: GOLDDE 0x0051b980 */
void d2_UpdateBuildingCameraAndUi(unsigned int flags)
{
	char* p;
	char* q;
	char* e;
	char* d;
	char* v4;
	char* v5;
	int* ip;
	int i;
	int v2;

	d = 0;
	if (io_RightButtonReleased != 0 &&
		(*(int*) (main_FrameLoopDepth * 8 + (char*) main_FrameHandlerStack) != D2_BUILDING_FRAME_HANDLER ||
		 sv_SelectedPersonCount != 0 || d2_SelectedItem != 0 || d2_SelectedPerson != 0 || d2_SelectedBuilding != 0)) {
		sb_PlayVoice(d3snd_SystemSampleBank, "MausclickRechts_s_01", 1, 0x3f, 0x7f, 0, 0);
	}
	if (tp_d2_ActiveHudSlot) {
		if (io_RightButtonReleased == 0 && io_LastKeyScancode != 0x1c) {
			return;
		}
		if (*tp_d2_ActiveHudSlot != 0) {
			if (**tp_d2_ActiveHudSlot == 0x11 || **tp_d2_ActiveHudSlot == 0x26) {
				d2_UiActionModalActive = 1;
			}
			else if (**tp_d2_ActiveHudSlot == 0x69) {
				d2_UiActionModalActive = 1;
			}
			else if (**tp_d2_ActiveHudSlot == 0x87) {
				d2_StepTutorialStateMachine();
			}
			else {
				d2_HighlightSelectedControl(0);
			}
		}
		else {
			d2_HighlightSelectedControl(0);
		}
		io_ClearInputButtonFlags(0x10);
		if (io_LastKeyScancode != 0x1c) {
			return;
		}
		io_LastKeyScancode = 0;
		return;
	}
	if (io_RightButtonReleased != 0 && d2_CurrentElementId != -1) {
		i = 0;
		ip = (int*) 0x77e8c4;
		for (; (int) ip < 0x77e984; ip += 3, i += 1) {
			if (*ip != -1 && (ip - 1) != 0 &&
				d2_CurrentElementId == *(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[*ip])) {
				*(int*) (*(int*) (i * 0xc + 0x77e8c0) + 0x70) = -1;
				d2_UiActionModalActive = 0;
				io_ClearInputState();
				break;
			}
		}
	}
	if (flags & 0x800) {
		d2_HandleEntityChooser();
		gm_UpdateAmbientAnimals();
		if (io_RightButtonReleased && d2_SelectedBuilding) {
			if (*(int*) (main_FrameLoopDepth * 8 + (char*) main_FrameHandlerStack) != D2_BUILDING_FRAME_HANDLER) {
				goto after_reset;
			}
			sv_ResetSelectionState();
			goto done;
		after_reset:;
		}
		if (d2_VisitedBuilding != 0) {
			if (sv_SelectedInteriorItem && sv_SelectedPersonCount == 0 && sv_SelectionGuardFlag == 0) {
				sb_PlayVoice((char*) d3snd_DoorRoomSampleBank, "RaumWechseln_s", 1, 0x3f, 0x7f, 0, 0);
				*(unsigned short*) (d2_VisitedBuilding + 0x29) = *(unsigned short*) sv_SelectedInteriorItem;
				d2_DialogCloseRequested = (main_FrameLoopDepth - main_BaseFrameLoopDepth) + 1;
				d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
				d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
				d3_CameraHorizontalIndex = 0;
				d3_CameraVerticalStep = 0;
			}
		}
		else if (d2_InteriorBuilding != 0 && sv_SelectedBuilding != 0 && sv_SelectedInteriorItem != 0 &&
				 sv_SelectedPersonCount == 0 && sv_SelectionGuardFlag == 0) {
			d2_DialogCloseRequested = (main_FrameLoopDepth - main_BaseFrameLoopDepth) + 1;
			d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
			d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
			d3_CameraHorizontalIndex = 0;
			d3_CameraVerticalStep = 0;
		}
		if (io_RightButtonReleased &&
			(sv_SelectionGuardFlag != 0 ||
			 (d2_SelectedItem != 0 && g_item_def_table[*(unsigned short*) d2_SelectedItem * 0x41] == 0x1d))) {
			sv_ResetSelectionState();
			io_ClearInputButtonFlags(0x10);
		}
		if (d2_VisitedBuilding != 0) {
			if (d2_DispatchTutorialEvent(0x1a, (int) d2_VisitedBuilding, 0, *(unsigned short*) sv_SelectedBuilding) ==
				0) {
				io_ClearMouseAndKeyState();
			}
			else if (d2_InteriorBuilding != 0 && d2_DispatchTutorialEvent(0x1c, (int) d2_InteriorBuilding, 0, 0) == 0) {
				io_ClearMouseAndKeyState();
			}
		}
		else if (d2_InteriorBuilding != 0 && d2_DispatchTutorialEvent(0x1c, (int) d2_InteriorBuilding, 0, 0) == 0) {
			io_ClearMouseAndKeyState();
		}
		if (sv_SelectedPersonCount != 0 || sv_SelectionGuardFlag != 0 || io_RightButtonReleased == 0) {
			goto done;
		}
		v2 = 0;
		if (d3_ActiveCameraAnimation) {
			if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0) {
				goto done;
			}
			if (CompareVector3WithinTolerance(&d3_CameraTargetPos, d3_SavedCameraPos, 0.1f)) {
				d3_FreeObjectAnimation(d3_ActiveCamera);
				d3_ActiveCameraAnimation = 0;
				d3_CameraAnimating = 0;
				v2 = 1;
				d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
				d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
			}
			else {
				d3_FreeObjectAnimation(d3_ActiveCamera);
				d3_ActiveCameraAnimation = 0;
				d3_CameraAnimating = 0;
			}
		}
		if (main_FrameLoopDepth <= main_BaseFrameLoopDepth) {
			goto camera_close;
		}
		if (v2 == 0) {
			d2_DialogCloseRequested = 1;
			if (d2_CameraUiFrameLoopDepth < main_FrameLoopDepth - 1) {
				goto done;
			}
			if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
				d3_AnimateCameraToStoredTransform();
			}
			d2_CameraUiFrameLoopDepth = main_FrameLoopDepth - d2_DialogCloseRequested;
			goto camera_scene;
		}
	camera_close:
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0x84), d3_CameraTargetRotation, 0.1f) ||
			CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0x4c), d3_SavedCameraPos, 0.1f) || v2) {
			if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0 && sv_SelectedBuilding == 0) {
				if (main_FrameLoopDepth == main_BaseFrameLoopDepth && d2_SelectedItem) {
					sv_ResetSelectionState();
				}
				goto done;
			}
			v5 = 0;
			if (sv_SelectedBuilding != 0) {
				if (d2_VisitedBuilding != 0) {
					i = d2_DispatchTutorialEvent(
						0x1a,
						(int) d2_VisitedBuilding,
						0,
						*(unsigned short*) sv_SelectedBuilding
					);
					e = d2_VisitedBuilding;
					if (i == 1 && gm_EntityBlockedField[gm_LocalPlayerSlot * 0x21c] <= 0 && e != 0 &&
						*(unsigned short*) sv_SelectedBuilding == 0xf2) {
						v5 = (char*) gm_SetupEntityQuery(e);
					}
				}
				else if (d2_InteriorBuilding != 0) {
					i = d2_DispatchTutorialEvent(0x1c, (int) d2_InteriorBuilding, 0, 0);
					e = d2_InteriorBuilding;
					if (i == 1 && gm_EntityBlockedField[gm_LocalPlayerSlot * 0x21c] <= 0 && e != 0 &&
						*(unsigned short*) sv_SelectedBuilding == 0xf2) {
						v5 = (char*) gm_SetupEntityQuery(e);
					}
				}
				if (d2_VisitedBuilding != 0 && v5 != 0 && v5 != sv_SelectedBuilding) {
					gm_ChangeBuildingRoom(-1, *(unsigned short*) v5);
				}
				else {
					sv_SelectedBuilding = 0;
				}
			}
			else if (d2_InteriorBuilding != 0 || d2_VisitedBuilding != 0) {
				d2_InteriorBuilding = 0;
				d2_VisitedBuilding = 0;
				sv_SelectedBuilding = 0;
			}
			else {
				sv_SelectedBuilding = 0;
			}
			d2_DialogCloseRequested = 1;
			if (d2_VisitedBuilding != 0 && sv_SelectedBuilding == 0) {
				d2_VisitedBuilding = 0;
			}
			d3_SetNodePosition(d3_ActiveCamera, d3_SavedCameraPos);
			d3_SetObjectRotation(d3_ActiveCamera, d3_CameraTargetRotation);
			d3_CameraHorizontalIndex = 0;
			d3_CameraVerticalStep = 0;
			goto done;
		}
		if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
			d3_AnimateCameraToStoredTransform();
		}
	camera_scene:
		if (d2_ActiveCameraSceneObject != 0) {
			e = *(char**) (d2_ActiveCameraSceneObject + 0x1d4);
			if (e != 0 && *(int*) (e + 0x18c) != 0) {
				(*(void (**)(char*, int, char*, int))(e + 0x18c))(d2_ActiveCameraSceneObject, 3, e + 400, 0);
			}
			d2_ActiveCameraSceneObject = 0;
		}
		sv_ResetSelectionState();
	}
done:
	if (flags & 0x100) {
		d2_UpdateSelectionPanels();
	}
	v4 = d2_VisitedBuilding;
	if (v4 == 0 && d2_InteriorBuilding != 0) {
		v4 = d2_InteriorBuilding;
	}
	else if (v4 == 0) {
		v4 = d;
	}
	if ((flags & 8) && v4 != 0) {
		if (sv_SelectedBuilding == 0) {
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (unsigned char*) v4, 0, 0);
		}
		else {
			d2_ScratchEntityUiFlags =
				gm_GetEntityUiFlags(gm_LocalPlayerSlot, (unsigned char*) v4, (unsigned short*) sv_SelectedBuilding, 0);
		}
		if (*(unsigned short*) (v4 + 0x27) == gm_LocalPlayerSlot || (d2_ScratchEntityUiFlags & 0x1000)) {
			d3_UpdateCameraAtScreenEdges();
		}
	}
	if (d2_BldgUiCachedTargetEntity == v4 && d2_BldgUiCachedSelectedBldg == sv_SelectedBuilding &&
		d2_BuildingUiRefreshNeeded == 0) {
		return;
	}
	d2_SelectedEntityUiFlags =
		gm_GetEntityUiFlags(gm_LocalPlayerSlot, (unsigned char*) v4, (unsigned short*) sv_SelectedBuilding, 0);
	d2_ClearStatusTextSlots();
	d2_BldgUiCachedTargetEntity = v4;
	d2_BldgUiCachedSelectedBldg = sv_SelectedBuilding;
	d2_BuildingUiRefreshNeeded = 0;
}
unsigned char _dpad_7e35c0[1152];
