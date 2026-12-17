#include "../../DieGildeAddOn/game/client_game_tables.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/sound/sound.h"
extern int g_677508;
extern int d3_FloorGeometryDirty;
extern int d3_CurrentFloor;
extern int io_MouseLeftBound;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned char gm_ClientModeFlags;
extern unsigned char d3snd_AmbientEnabled;
extern char gm_InWorldHud;
extern int gm_TurnTickCounter;
extern int gm_GameTimeHour;
extern char str_empty[];
extern int gm_GameTime;
extern int main_FrameLoopDepth;
extern int main_BaseFrameLoopDepth;
extern int io_LeftButtonDoubleClicked;
extern int io_RightButtonHeld;
extern int sv_HoveredBuilding;
extern int d2_InfoPanelBuildBtnId;
extern int d2_SelectedBuilding;
extern int io_LeftButtonDragLock;
extern int io_LeftButtonClicked;
extern unsigned short d2_CursorStateId;
extern int CursorOsBypass;
extern char* gm_MarketEntity;
extern int d2_InsideBuildingActive;
extern int d2_EnteredBuildingEntity;
extern int d2_EnteredBuildingObjekt;
#include "Develop/DieGildeAddOn/game/entity_record.h"
int gm_GetSeason(char*);
void d3_ResetWorldSceneState(void);
void d3_BuildFloorGeometry(int* floor);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, ...);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
void d3_SnapCameraToEntity(int entity);
void gm_AdvanceGameClock(void);
void tb_SetCallbackPaused(int callback, int paused);
int main_RunFrameLoop(int handler_fn, int flags);
void lc_PlayerInJail(void);
void d3_UpdateCameraController(void);
EVT_SCRIPT_RECORD* evt_FindScriptById(int recordId);
int evt_RequestScriptExit(int script);
void gm_UpdateBuildingSmokeEffect(int building);
void d3_HandleCameraLevelKey(void);
void d3_FocusCameraOnEntity(int entity);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
int gm_CheckEntityType(void* entity_ptr);
void d2_EnterGebaeudeInterior(int building);
int gm_IsWarehouse(void* building);
void gm_RunGebaeudeVisit(int a, int b);
void d2_SetMouseTooltip(char* a);
void d2_ShowStatusBanner(char* a);
void sv_ResetSelectionState(void);
void io_SetMouseCursorPos(int x, int y);

/* ADDRESS: GOLDTL 0x0059a340 */
/* ADDRESS: GOLDDETL 0x0057f660 */
void d2_RunWorldHudLoop(void)
{
	int season;
	int savedRight;
	int savedBottom;
	int savedLeft;
	int savedTop;
	int uiFlags;
	int entityTypeMatch;
	BUILDING_RECORD* building;
	int v9;
	int state;
	int i;
	char c;

	season = gm_GetSeason((char*) &gm_GameTime);
	g_677508 = -1;
	d3_ResetWorldSceneState();
	if (d3_FloorGeometryDirty) {
		d3_BuildFloorGeometry((int*) d3_CurrentFloor);
		d3_FloorGeometryDirty = 0;
	}
	savedRight = d2_MouseRightBoundary;
	savedBottom = d2_MouseBottomBoundary;
	savedLeft = io_MouseLeftBound;
	savedTop = d2_MouseTopBoundary;
	d3snd_AmbientEnabled = 1;
	gm_InWorldHud = 1;
	if (gm_ClientModeFlags & 4) {
		for (i = 0; i < 768; i++) {
			ENTITY_RECORD* rec = &((ENTITY_RECORD*) gm_EntitySlotTable)[i];
			if (rec->entity_index != 0xffff &&
				((ENTITY_SLOT*) rec)->f_54 ==
					*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x54) &&
				rec->entity_index != gm_LocalPlayerSlot && (c = rec->entity_state, c == 6 || c == 7 || c == 5) &&
				(unsigned int) rec->entity_id >
					*(unsigned int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x4)) {
				d2_ChooseWappen();
				break;
			}
		}
	}
	if ((gm_ClientModeFlags & 1) && gm_TurnTickCounter == 1) {
		building = gm_StartFilteredEntitySearch(1, 4, gm_LocalPlayerSlot);
		while (building) {
			if (((int) building) !=
				*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x170)) {
				d3_SnapCameraToEntity((int) building);
				break;
			}
			building = gm_FindNextFilteredEntity();
		}
	}
	snd_PlayMarketAmbient();
	state = 0;
	tb_SetCallbackPaused((int) gm_AdvanceGameClock, 0);
	v9 = main_RunFrameLoop((int) d2_RunWorldHudLoop, 0x67fff);
	while (v9) {
		main_BaseFrameLoopDepth = main_FrameLoopDepth;
		if (*(unsigned char*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].unk_198[0x19]) > 0) {
			lc_PlayerInJail();
		}
		d3_UpdateCameraController();

		if (state == 0) {
			if ((float) (gm_GameTimeHour & 0xffff) < *(float*) (season * 4 + (int) gm_BuildingOpenHours) ||
				*(float*) (season * 4 + (int) gm_BuildingCloseHours) <= (float) (gm_GameTimeHour & 0xffff)) {
				building = gm_StartFilteredEntitySearch(1, 6);
				while (building) {
					if (building->smoke_script_id != -1) {
						v9 = (int) evt_FindScriptById(building->smoke_script_id);
						if (v9) {
							evt_RequestScriptExit(v9);
						}
						building->smoke_script_id = -1;
					}
					building = gm_FindNextFilteredEntity();
				}
				state = 1;
			}
		}
		else if (state == 1) {
			if ((float) (gm_GameTimeHour & 0xffff) >= *(float*) (season * 4 + (int) gm_BuildingOpenHours) &&
				(float) (gm_GameTimeHour & 0xffff) < *(float*) (season * 4 + (int) gm_BuildingCloseHours)) {
				building = gm_StartFilteredEntitySearch(1, 6);
				while (building) {
					if (building->smoke_script_id == -1) {
						gm_UpdateBuildingSmokeEffect((int) building);
					}
					building = gm_FindNextFilteredEntity();
				}
				state = 2;
			}
		}
		else if (state == 2) {
			if ((float) (gm_GameTimeHour & 0xffff) < *(float*) (season * 4 + (int) gm_BuildingOpenHours) ||
				*(float*) (season * 4 + (int) gm_BuildingCloseHours) <= (float) (gm_GameTimeHour & 0xffff)) {
				building = gm_StartFilteredEntitySearch(1, 6);
				while (building) {
					if (building->smoke_script_id != -1) {
						v9 = (int) evt_FindScriptById(building->smoke_script_id);
						if (v9) {
							evt_RequestScriptExit(v9);
						}
						building->smoke_script_id = -1;
					}
					building = gm_FindNextFilteredEntity();
				}
				state = 3;
			}
		}
		d3_HandleCameraLevelKey();
		if (io_LeftButtonDoubleClicked && !io_RightButtonHeld && sv_HoveredBuilding && !d3_ActiveCameraAnimation) {
			d3_FocusCameraOnEntity(sv_HoveredBuilding);
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == d2_InfoPanelBuildBtnId) {
			d2_ShowBuildingMenu();
		}
		if (d2_SelectedBuilding) {
			uiFlags = ((int (*)(int a, int b, int c, int d))
						   gm_GetEntityUiFlags)(gm_LocalPlayerSlot, d2_SelectedBuilding, 0, 0);
			v9 = d2_SelectedBuilding;
			if (v9 && sv_HoveredBuilding == v9 &&
				(io_LeftButtonDragLock || (io_LeftButtonClicked && d2_CursorStateId == 0xb)) && (uiFlags & 1) &&
				!(*(unsigned char*) (v9 + 0x5a) & 1)) {
				entityTypeMatch = gm_CheckEntityType((void*) v9);
				if (entityTypeMatch && d2_DispatchTutorialEvent(0x1b, v9, 0, 0) == 1) {
					d2_EnterGebaeudeInterior(v9);
				}
				else if (
					!gm_IsWarehouse((void*) v9) &&
					d2_DispatchTutorialEvent(0x19, v9, 0, *(unsigned short*) (v9 + 0x29)) == 1
				) {
					gm_RunGebaeudeVisit(v9, *(unsigned short*) (v9 + 0x29));
				}
			}
		}
		if (gm_MarketEntity) {
			d2_HandleMarketSquareObjects((int) gm_MarketEntity);
		}
		if (d2_InsideBuildingActive) {
			v9 = d2_EnteredBuildingEntity;
			if (d2_EnteredBuildingObjekt) {
				*(unsigned short*) (v9 + 0x29) = *(unsigned short*) d2_EnteredBuildingObjekt;
				if (!(*(unsigned char*) (v9 + 0x5a) & 1)) {
					if (*(int*) (v9 + 0x61) && !gm_IsWarehouse((void*) v9)) {
						d3_SnapCameraToEntity(v9);
					}
					if (gm_CheckEntityType((void*) v9)) {
						d2_EnterGebaeudeInterior(v9);
						goto run_next_hud_frame;
					}
					if (!gm_IsWarehouse((void*) v9)) {
						gm_RunGebaeudeVisit(v9, *(unsigned short*) (v9 + 0x29));
						goto run_next_hud_frame;
					}
					if (gm_IsWarehouse((void*) v9)) {
						d3_FocusCameraOnEntity(v9);
						goto clear_interior_flag;
					}
					goto run_next_hud_frame;
				}
			}
			else {
				d3_FocusCameraOnEntity(v9);
			}
		clear_interior_flag:
			d2_InsideBuildingActive = 0;
		}
	run_next_hud_frame:
		v9 = main_RunFrameLoop((int) d2_RunWorldHudLoop, 0x67fff);
	}
	d3snd_AmbientEnabled = 0;
	gm_InWorldHud = 0;
	snd_StopMarketAmbient();
	d2_SetMouseTooltip(str_empty);
	d2_ShowStatusBanner(str_empty);
	sv_ResetSelectionState();
	d2_CursorStateId = 0;
	d2_SuppressOverlay = 0;
	CursorOsBypass = 1;
#ifdef REBREW_GOLD
	io_SetMouseCursorPos((short) d2_MouseX, (short) d2_MouseY);
#else
	io_SetMouseCursorPos(d2_MouseX, d2_MouseY);
#endif
	d2_MouseRightBoundary = savedRight;
	d2_MouseBottomBoundary = savedBottom;
	io_MouseLeftBound = savedLeft;
	d2_MouseTopBoundary = savedTop;
	main_RunFrameLoop(0, 0x67fff);
}
