#include "Develop/DieGildeAddOn/game/hourly_weather.h"
#include "Develop/Units/net/net.h"
extern int main_FrameLoopDepth;
extern int main_BaseFrameLoopDepth;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_SceneOverlayModalCount;
extern int main_WindowMinimized;
extern int main_FrameLoopArg0;
extern int main_ExitGameLoopFlag;
extern int main_FrameSkipRenderFlag;
extern int d3snd_SoundEnabled;
extern int main_FrameHandlerStack[];
extern int main_LoopFlags;
extern int d2_InsideBuildingActive;
extern int d3_SelectionBoxActive;
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/Msx/msx.h"
extern unsigned short gm_GameTimeHour;
extern char gm_EntitySlotTable[];
extern int g_14a5544;
extern unsigned int cm_NextLocalTickDeadline;
extern volatile int gm_GameTicks;
extern char gm_InWorldHud;
extern char main_AdvanceDialogActive;
extern char str_MASTER_Function_already_registrated[];
extern int main_RenderSceneLayerFlag;
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern int d3_CurrentContextIndex;
extern int d3_ActiveCamera;
extern int d3_CurrentTick;
extern int d3_SceneCellTree;
extern int d2_VisitedBuilding;
extern int d2_InteriorBuilding;
extern int ch_RenderSceneId;
extern int ch_UpdateCharactersEnabled;
extern int d3_CurrentFloor;
extern int d3_ActiveRain;
extern int io_MiddleButtonHeld;
extern int d2_CurrentElementId;
extern char* d2_Controls;
extern int d2_HoveredSceneObject;
extern int sv_HoveredObjekt;
extern int d3_CameraPanActive;
extern int d3_ActiveCameraAnimation;
extern int d2_SuppressOverlay;
extern int tp_d2_ActiveHudSlot;
extern int d2_HoverTextEnabled;
extern int d2_SceneTooltipFormId;
extern int d2_HudThemeResourceId;
extern int main_RenderHudLayerFlag;
extern int cut_StartTick;
extern char io_LeftControlKeyDown;
extern char main_DemoRecordTriggerFlag;
extern int sv_SelectedBuilding;
extern int d3_Direct3DDevice8;
extern char d3_D3DViewport[];
extern char gm_ClientModeFlags;
extern unsigned char io_LastKeyScancode;
extern short io_PolledCursorState[];
extern short io_PolledCursorY;
extern int d2_MouseX;
extern int d2_MouseY;
extern int tp_d2_SelectedControl;
extern int io_LeftButtonClicked;
extern int sv_ActiveSceneDialogId;
extern int d2_HudClockRectSlot;
extern int gm_AllEntitiesControllable;
extern int main_RoundEndRequested;
extern char main_PauseMenuOpen;
extern int d2_HudPlayerTitleButtonId;
extern int d2_HudRankingButtonId;
extern int d2_HudInventoryButtonId;
extern int d2_HudPlayerStatsButtonId;
extern int d2_HudMsgFilterBtnId;
extern int d2_HudCityStatsButtonId;
extern int d2_HudFamilyTreeButtonId;
extern int d2_DialogButtonAction;
extern int main_FrameCounter;
extern int ai_SysMessageRoundFlag;
extern int g_14a5524;
extern int gm_ActiveMissionEntityId;
extern char main_HudOverlayTriggered;
extern char g_774988[];
extern unsigned int main_FrameCountdownTicks;
extern int g_14ac5e8;
extern int g_538060;
extern char g_5438c0[];
extern char gm_SyncGameTime[];
extern char str_empty[];
extern char str_GILDE_SAVEGAME_i[];
extern char str_AUTOSAVE[];
extern char str_QUICKSAVE[];
extern int CursorOsBypass;
extern int msx_AudioVolumeSettings;
extern float flt_inv_127;

extern void* memcpy(void*, const void*, unsigned int);

extern void main_PumpWindowMessages();
extern void io_PopQueuedInputState();
extern void io_ClearInputState();
extern char* cut_FindCutsceneById(int);
extern void d2_ShowStatusBanner(char*);
extern void d2_ProcessMouseInput();
extern void d2_UpdateBuildingCameraAndUi(unsigned int);
extern void ReportClientMessage(const char*);
extern void d2_UpdateActionPopupFocus();
extern void he_RunQueuedActions();
/* takes Quad4* stamp; void* keeps this header-free view; caller passes gm_SyncGameTime */
extern void cm_RequestUpdateGameTime(void*);
extern int cut_UpdateCutscenes();
extern void cm_PollCommandQueue();
extern int cm_ExecCommand();
extern void ProcessActiveContexts();
extern void main_FrameLoopNoop();
extern void d3_UpdateDaylightPhase(char*);
/* takes (Cell*, char*, int); void* keeps this header-free view; caller passes d3_SceneCellTree */
extern void d3_UpdateFrustumCellVisibility(void*, char*, int);
extern void d3_UpdateCameraAnimAndSunRays();
extern void d3_RenderDefaultFrame();
extern void d3_UpdateBuildingSceneScripts(unsigned char*);
extern void d2_UpdateBuildingWorkerSlots(char*);
extern void ch_UpdatePendingPositions();
extern void ch_Update();
extern void ch_UpdateCharacterObjectPositions();
extern void gm_UpdateWeatherWave();
extern void d3_UpdateCannonProjectiles();
extern void d3_UpdateWeatherAndSkyBlend(void);
extern void d3snd_UpdateRainSoundTier();
extern void gm_UpdateAmbientAudio();
extern void d3snd_UpdateVoiceQueue();
extern void msx_StopOutdoorTrackOnSeason();
extern void d3_UpdateLightningAndThunder();
/* takes Lines*; void* keeps this header-free view; caller passes d3_ActiveRain */
extern void d3_RenderRainLines(void*);
extern void d3_UpdateSelectionBoxCharacters();
extern void d3_UpdateCharacterBoxSelection();
extern void d3_DrawSelectionBox();
extern void d3snd_UpdateSoundSources();
extern void d3snd_UpdateAmbientSources();
extern void sb_UpdateVoices();
extern void sv_UpdateSceneHover();
extern void d2_SetMouseTooltip();
extern void d2_SetOverlayAnimation(int, int);
extern void sv_HandleObjects();
extern void sv_UpdateObjectSelection();
extern void d2_UpdateHoverTooltip();
extern void d2_UpdateSceneTooltip();
extern void d2_RefreshTownView(unsigned char, int);
#if defined(REBREW_GOLD)
extern void d2_RenderAllElements();
#else
extern void d2_RenderAllElements(int);
#endif
extern void d2_DrawElapsedTimer();
extern void d2_RenderHoverTooltips();
extern void d2_DrawBuildingUpgradeLabels();
extern void d2_DrawBuildingItemLabels();
extern void d2_DrawCameraPanArrows();
extern void d2_DrawCameraScrollArrows();
extern void d2_DrawMouseTooltip();
extern void d2_DrawStatusBannerText();
extern void d2_UpdateMouseCursorOffset();
/* takes (int, Snd*, char*); void* keeps this header-free view; caller passes 0, 0, 0 */
extern void d2_FlushQueuedQuads(int, void*, char*);
extern void d2_ResetDrawState();
extern void d2_SweepFadeOverlays();
extern void io_PollMouseInput();
extern void d2_UpdateViewportCenter(int);
extern void d3_PresentFrame();
extern void d2_RunPauseOptionsMenu();
extern void d2_UpdateQuickChatOverlay();
extern void d2_RunChatConsole();
extern void main_RunAdvanceGameDialog();
extern void d2_RunWorldHudLoop(void);
extern void main_ExitToFrameHandler(int);
extern void d2_PauseGameLoop();
extern void main_HandleHotkeyAction();
extern void main_ProcessGameHotkeys();
extern void d2_ShowPrivilegien();
extern void d2_RunPlayerRankingDialog();
extern void d2_ShowInventoryDialog();
extern void d2_OpenPlayerStats();
extern void d2_RunMessageFilterDialog();
extern void d2_RunStadtStatistikDialog();
extern void d2_RunStammbaumDialog(int, int, int, int);
/* takes TIMER_CALLBACK; void* keeps this header-free view; caller passes &g_538060 */
extern void tb_SetCallbackPaused(void*, int);
extern int d2_RunMessageBox(int parent, int flags);
extern void d2_HandleMissionTurnEnd();
extern int sprintf(char* buf, const char* fmt, ...);
extern void ls_SaveNetworkGame(char*, char*);
extern void cm_SaveGameAndWait(int, char*);
#if defined(REBREW_GOLD)
extern int d2_ScreenSurface;
extern int g_624584;
extern short g_f8a674;
extern short g_f8a676;
extern int main_DrainWindowMessages(void);
extern void d2_UpdateHoverSlotDialogs(void);
extern void d2_FlushDirtyRects(void);
extern void fcn_00414590(void*);
extern void d3_UpdateControllableBoxHighlights(void);
extern void d3_UpdateSelectionBoxHighlights(void);
extern void d3_DrawDragSelectionBox(void);
extern int d2_LockSurface(char*);
extern int d3_UnlockSurfaceHandle(void*);
extern void fcn_00522f50(int, int);
extern void d2_DrawAllSprites(void);
extern void d2_TickFadeOverlays(void);
extern void d2_RenderFloatingMessages(void);
extern void d2_DrawHoverTooltip(void);
extern void dd_PresentDrawingBuffer(void);
extern void fcn_0052fe40(void);
extern void d2_RunCompareDialog(void);
extern void d2_ShowInventoryPanel(void);
extern void d2_ShowTutorialOptionsDialog(void);
#endif

/* ADDRESS: GOLD 0x005309d0 */
/* ADDRESS: GOLDTL 0x005373e0 */
/* ADDRESS: GOLDDETL 0x0051ed60 */
/* ADDRESS: GOLDDE 0x005309a0 */
int main_RunFrameLoop(int handler_fn, unsigned int flags)
{
	int result;
	float master_volume_factor;
	int alternate_selection_mode;
	char save_name[260];
	char save_title[260];
	int active_building;
	int hud_button_id;
	int suppress_round_end;
	int title_index;
	int update_weather;
	int render_hover_labels;
	int handle_objects;
	char* cutscene;
	int handler_slot_address;
	volatile int* roundEndRequested;

	main_LoopFlags = flags;
#if defined(REBREW_GOLD)
	main_DrainWindowMessages();
#else
	main_PumpWindowMessages();
#endif
	io_PopQueuedInputState();
	if (handler_fn != 0) {
		if (*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) != handler_fn) {
			io_ClearInputState();
		}
		if (gm_LocalPlayerSlot != 0xffff) {
			if ((gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 2] == 6 ||
				 gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 2] == 7) &&
				gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 8] == 0 &&
				main_FrameLoopDepth > main_BaseFrameLoopDepth) {
				cutscene =
					(char*) cut_FindCutsceneById(*(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 540 + 0x20c));
				if (cutscene != 0 && cutscene[8] == 8 && !(flags & 0x10000)) {
					d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
					d2_ShowStatusBanner((char*) g_14a5544);
				}
			}
		}
	}
#if defined(REBREW_GOLD)
	if (main_WindowMinimized != 0) {
		return 1;
	}
	if (flags & 4) {
		d2_ProcessMouseInput();
		if (main_WindowMinimized != 0) {
			d2_SceneOverlayModalCount = 1;
		}
	}
#else
	if (flags & 4) {
		d2_ProcessMouseInput();
	}
	if (main_WindowMinimized != 0) {
		d2_SceneOverlayModalCount = 1;
	}
#endif
	if (d2_DialogCloseRequested == 0 && (flags & 0x100) && !(flags & 0x100000)) {
		d2_UpdateBuildingCameraAndUi(flags);
	}
#if !defined(REBREW_GOLD)
	main_FrameLoopArg0 = handler_fn;
#endif
	if (handler_fn != 0) {
		if (*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) == handler_fn) {
			result = 1;
		}
		else if (d2_DialogCloseRequested != 0) {
			result = 0;
		}
		else {
			result = 1;
			for (handler_slot_address = (int) main_FrameHandlerStack;
				 handler_slot_address < (int) main_FrameHandlerStack + 0x400;
				 handler_slot_address += 8) {
				if (*(int*) handler_slot_address == handler_fn) {
					ReportClientMessage(str_MASTER_Function_already_registrated);
					result = 0;
					break;
				}
			}
			if (result != 0) {
				main_FrameLoopDepth++;
				*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) = handler_fn;
			}
		}
		if (d2_DialogCloseRequested != 0 && result != 0) {
			d2_DialogCloseRequested--;
			if (main_FrameLoopDepth != 0) {
				*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) = 0;
				main_FrameLoopDepth--;
			}
			result = 0;
		}
	}
	else {
		result = 1;
	}
	if ((flags & 1) && main_ExitGameLoopFlag == 0) {
		if (flags & 0x100) {
#if defined(REBREW_GOLD)
			d2_UpdateHoverSlotDialogs();
#else
			d2_UpdateActionPopupFocus();
#endif
		}
		he_RunQueuedActions();
		if (nt_ClientSocket == -1 && gm_GameTicks > cm_NextLocalTickDeadline && gm_InWorldHud != 0) {
			cm_RequestUpdateGameTime(gm_SyncGameTime);
		}
		if (!(flags & 0x10000) && gm_InWorldHud != 0 && d2_InsideBuildingActive == 0 && cut_UpdateCutscenes() != 0 &&
			main_AdvanceDialogActive != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	if (flags & 0x20000) {
		if (gm_GameTicks > cm_NextLocalTickDeadline) {
			cm_FlushCommandQueue();
			cm_PollCommandQueue();
			cm_ExecCommand();
			cm_NextLocalTickDeadline = gm_GameTicks + 7;
		}
	}
	if (result == 0 || d2_InsideBuildingActive != 0) {
		d2_SceneOverlayModalCount++;
	}
	if (flags & 0x200) {
		ProcessActiveContexts();
	}
	if (d2_SceneOverlayModalCount == 0) {
		if (flags & 0x80) {
#if defined(REBREW_GOLD)
			d2_FlushDirtyRects();
#else
			main_FrameLoopNoop();
#endif
		}
		if (d2_SceneOverlayModalCount == 0 && (flags & 0x40) && main_RenderSceneLayerFlag != 0) {
			if (!(flags & 0x10000) && (flags & 0x40000)) {
				d3_UpdateDaylightPhase((char*) &gm_GameTime);
			}
			if (d3_CurrentContextIndex == 0) {
				d3_UpdateFrustumCellVisibility((void*) d3_SceneCellTree, (char*) d3_ActiveCamera, d3_CurrentTick);
			}
			d3_UpdateCameraAnimAndSunRays();
			d3_RenderDefaultFrame();
		}
	}
	active_building = d2_VisitedBuilding;
	if (active_building == 0) {
		active_building = d2_InteriorBuilding;
	}
	alternate_selection_mode = flags & 0x8000;
	if (alternate_selection_mode == 0 && gm_InWorldHud != 0) {
		ch_CollectContextCharacters((char*) active_building);
	}
	if (active_building != 0 && !(flags & 0x10000)) {
		d3_UpdateBuildingSceneScripts((unsigned char*) active_building);
		d2_UpdateBuildingWorkerSlots((char*) active_building);
		ch_RenderSceneId = *(int*) (active_building + 1);
	}
	else {
		ch_RenderSceneId = -1;
	}
#if defined(REBREW_GOLD)
	if (gm_InWorldHud != 0) {
		gm_UpdateWeatherWave();
		d3_UpdateCannonProjectiles();
	}
#endif
	if (ch_UpdateCharactersEnabled != 0) {
		ch_UpdatePendingPositions();
		ch_Update();
		ch_UpdateCharacterObjectPositions();
	}
#if !defined(REBREW_GOLD)
	if (gm_InWorldHud != 0) {
		gm_UpdateWeatherWave();
		d3_UpdateCannonProjectiles();
	}
#endif
	update_weather = flags & 0x4000;
	if (update_weather != 0 && (gm_GameTime.b & 0xffff) != gm_HourlyWeatherSlots.applied_weather_hour) {
		d3_UpdateWeatherAndSkyBlend();
	}
	if (main_FrameSkipRenderFlag != 0) {
		d3snd_UpdateRainSoundTier();
	}
	if (d3snd_SoundEnabled != 0) {
		gm_UpdateAmbientAudio();
		d3snd_UpdateVoiceQueue();
	}
	if (msx_MusicEnabled != 0 && (flags & 0x40000)) {
		msx_StopOutdoorTrackOnSeason();
	}
	if (d2_SceneOverlayModalCount == 0) {
		if (d3_CurrentFloor != 0 && update_weather != 0 && (flags & 0x40)) {
			d3_UpdateLightningAndThunder();
		}
		if (d2_SceneOverlayModalCount == 0) {
			if ((flags & 0x10000) && d3_ActiveRain != 0) {
#if defined(REBREW_GOLD)
				fcn_00414590((void*) d3_ActiveRain);
#else
				d3_RenderRainLines((void*) d3_ActiveRain);
#endif
			}
			if (d2_SceneOverlayModalCount == 0 && d3_SelectionBoxActive != 0) {
#if defined(REBREW_GOLD)
				if (alternate_selection_mode != 0) {
					d3_UpdateControllableBoxHighlights();
				}
				else {
					d3_UpdateSelectionBoxHighlights();
				}
				d3_DrawDragSelectionBox();
#else
				if (alternate_selection_mode != 0) {
					d3_UpdateSelectionBoxCharacters();
				}
				else {
					d3_UpdateCharacterBoxSelection();
				}
				d3_DrawSelectionBox();
#endif
			}
		}
	}
	if (d3snd_SoundEnabled != 0) {
		d3snd_UpdateSoundSources();
		if (main_FrameSkipRenderFlag != 0) {
			d3snd_UpdateAmbientSources();
		}
		sb_UpdateVoices();
	}
	if (d2_DialogCloseRequested == 0 && !(flags & 0x100000)) {
		if (alternate_selection_mode == 0) {
			sv_UpdateSceneHover();
		}
		handle_objects = flags & 0x10;
		if (handle_objects == 0) {
			if (io_MiddleButtonHeld == 0) {
#if defined(REBREW_GOLD)
				if (d2_CurrentElementId == -1 || !(*(char*) (d2_Controls + d2_CurrentElementId * 748 + 0x1c0) & 0x40))
#else
				if (d2_CurrentElementId == -1 || !(*(char*) (d2_Controls + d2_CurrentElementId * 756 + 0x1d0) & 0x40))
#endif
				{
					d2_SetMouseTooltip(str_empty);
				}
				d2_HoveredSceneObject = 0;
				sv_HoveredObjekt = 0;
				if (alternate_selection_mode == 0) {
					d2_SetOverlayAnimation(0, 0);
				}
			}
		}
		if (io_MiddleButtonHeld == 0) {
			if (handle_objects != 0) {
				sv_HandleObjects();
			}
			if (flags & 0x20) {
				sv_UpdateObjectSelection();
				d2_UpdateHoverTooltip();
			}
		}
	}
	if (flags & 0x400) {
		d2_UpdateSceneTooltip();
	}
#if defined(REBREW_GOLD)
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80) && d2_LockSurface((char*) d2_ScreenSurface) != 0) {
		if (d2_HudThemeResourceId != -1 && (flags & 0x100) && main_RenderHudLayerFlag != 0) {
			fcn_00522f50(2, flags);
		}
		if (g_624584 != 0) {
			d2_RenderAllElements();
		}
		d3_UnlockSurfaceHandle((void*) d2_ScreenSurface);
		d2_DrawAllSprites();
	}
	else if (d2_InsideBuildingActive != 0) {
		d2_TickFadeOverlays();
	}
	io_PollMouseInput();
	if (CursorOsBypass != 0) {
		g_f8a674 = io_PolledCursorState[0];
		g_f8a676 = io_PolledCursorY;
	}
	d2_UpdateViewportCenter(flags);
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80)) {
		if (d2_LockSurface((char*) d2_ScreenSurface) != 0) {
			if (cut_StartTick != 0) {
				d2_DrawElapsedTimer();
			}
			render_hover_labels = flags & 0x1000;
			if (render_hover_labels != 0 && main_FrameLoopDepth == main_BaseFrameLoopDepth &&
				tp_d2_ActiveHudSlot == 0) {
				d2_RenderFloatingMessages();
				if (io_LeftControlKeyDown != 0) {
					d2_DrawBuildingUpgradeLabels();
				}
				else if (main_DemoRecordTriggerFlag != 0) {
					d2_DrawBuildingItemLabels();
				}
			}
			if (flags & 0x80000) {
				d2_DrawCameraPanArrows();
			}
			else if (sv_SelectedBuilding != 0 || d2_InteriorBuilding != 0) {
				d2_DrawCameraScrollArrows();
			}
			if (render_hover_labels != 0 && io_MiddleButtonHeld == 0 && d3_CameraPanActive == 0 &&
				d3_ActiveCameraAnimation == 0 && d3_SelectionBoxActive == 0 && d2_SuppressOverlay == 0 &&
				tp_d2_ActiveHudSlot == 0) {
				d2_DrawHoverTooltip();
			}
			d2_DrawStatusBannerText();
			d2_UpdateMouseCursorOffset();
			d3_UnlockSurfaceHandle((void*) d2_ScreenSurface);
		}
		dd_PresentDrawingBuffer();
	}
#else
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80)) {
		render_hover_labels = flags & 0x1000;
		if (!(render_hover_labels != 0 && io_MiddleButtonHeld == 0 && d3_CameraPanActive == 0 &&
			  d3_ActiveCameraAnimation == 0 && d3_SelectionBoxActive == 0 && d2_SuppressOverlay == 0 &&
			  tp_d2_ActiveHudSlot == 0)) {
			d2_HoverTextEnabled = 0;
		}
		else {
			d2_HoverTextEnabled = 1;
			if (d2_SceneTooltipFormId != -1) {
				d2_HoverTextEnabled = 0;
			}
		}
		if (d2_HudThemeResourceId != -1 && (flags & 0x100) && main_RenderHudLayerFlag != 0) {
			d2_RefreshTownView(2, flags);
		}
		d2_RenderAllElements((~flags >> 6) & 1);
		if (cut_StartTick != 0) {
			d2_DrawElapsedTimer();
		}
		if (render_hover_labels != 0 && main_FrameLoopDepth == main_BaseFrameLoopDepth && tp_d2_ActiveHudSlot == 0) {
			d2_RenderHoverTooltips();
			if (io_LeftControlKeyDown != 0) {
				d2_DrawBuildingUpgradeLabels();
			}
			else if (main_DemoRecordTriggerFlag != 0) {
				d2_DrawBuildingItemLabels();
			}
		}
		if (flags & 0x80000) {
			d2_DrawCameraPanArrows();
		}
		else if ((flags & 8) && (sv_SelectedBuilding != 0 || d2_InteriorBuilding != 0)) {
			d2_DrawCameraScrollArrows();
		}
		if (render_hover_labels != 0 && io_MiddleButtonHeld == 0 && d3_CameraPanActive == 0 &&
			d3_ActiveCameraAnimation == 0 && d3_SelectionBoxActive == 0 && d2_SuppressOverlay == 0 &&
			tp_d2_ActiveHudSlot == 0) {
			d2_DrawMouseTooltip();
		}
		d2_DrawStatusBannerText();
		d2_UpdateMouseCursorOffset();
		d2_FlushQueuedQuads(0, 0, 0);
		(*(void(__stdcall**)(int, int))(*(int*) d3_Direct3DDevice8 + 0xa0))(d3_Direct3DDevice8, (int) d3_D3DViewport);
		d2_ResetDrawState();
	}
	else if (d2_InsideBuildingActive != 0) {
		d2_SweepFadeOverlays();
	}
	io_PollMouseInput();
	if (CursorOsBypass != 0) {
		d2_MouseX = io_PolledCursorState[0];
		d2_MouseY = io_PolledCursorY;
	}
	d2_UpdateViewportCenter(flags);
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80)) {
		d3_PresentFrame();
	}
#endif
	if (io_LastKeyScancode == 1 && (flags & 0x2000)) {
		master_volume_factor = (float) (msx_AudioVolumeSettings & 0xff) * flt_inv_127;
		SetMasterVolume((int) (((float) *((unsigned char*) &msx_AudioVolumeSettings + 2) * master_volume_factor) *
							   0.33333334f));
		sb_SetMasterVolume((int) (((float) *((unsigned char*) &msx_AudioVolumeSettings + 1) * master_volume_factor) *
								  0.33333334f));
		d2_RunPauseOptionsMenu();
		master_volume_factor = (float) (msx_AudioVolumeSettings & 0xff) * flt_inv_127;
		SetMasterVolume((int) ((float) *((unsigned char*) &msx_AudioVolumeSettings + 2) * master_volume_factor));
		sb_SetMasterVolume((int) ((float) *((unsigned char*) &msx_AudioVolumeSettings + 1) * master_volume_factor));
	}
	d2_UpdateQuickChatOverlay();
	if (gm_InWorldHud != 0) {
		if ((gm_ClientModeFlags & 4) && tp_d2_SelectedControl == 0 && io_LastKeyScancode == 0x1c && (flags & 0x2000)) {
#if defined(REBREW_GOLD)
			fcn_0052fe40();
#else
			d2_RunChatConsole();
#endif
		}
		if (gm_InWorldHud != 0) {
			if (io_LastKeyScancode == 0xcf ||
				(io_LeftButtonClicked != 0 && sv_ActiveSceneDialogId == d2_HudClockRectSlot)) {
				if (!(flags & 0x10000) && main_AdvanceDialogActive == 0 && !(gm_ClientModeFlags & 4)) {
					if (gm_AllEntitiesControllable == 0) {
						main_RunAdvanceGameDialog();
					}
					else {
						main_RoundEndRequested = 1;
						main_ExitToFrameHandler((int) g_5438c0);
					}
				}
			}
			if (gm_InWorldHud != 0) {
				if (main_PauseMenuOpen == 0 && !(gm_ClientModeFlags & 4) && alternate_selection_mode == 0 &&
					io_LastKeyScancode == 0x39) {
					d2_PauseGameLoop();
				}
				if (gm_InWorldHud != 0 && !(flags & 0x300000)) {
					main_HandleHotkeyAction();
				}
			}
		}
	}
	if (d2_HudThemeResourceId != -1 && (flags & 0x2000) && !(flags & 0x100000) &&
		main_FrameLoopDepth == main_BaseFrameLoopDepth) {
		if (gm_InWorldHud != 0) {
			main_ProcessGameHotkeys();
		}
		if (gm_LocalPlayerSlot != 0xffff && (unsigned char) gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 8] > 0) {
			if (d2_DialogButtonAction != -1) {
				hud_button_id = d2_CurrentElementId;
				if (hud_button_id == d2_HudPlayerTitleButtonId) {
					d2_ShowPrivilegien();
				}
#if defined(REBREW_GOLD)
				else if (hud_button_id == d2_HudRankingButtonId) {
					d2_RunCompareDialog();
				}
				else if (hud_button_id == d2_HudInventoryButtonId) {
					d2_ShowInventoryPanel();
				}
				else if (hud_button_id == d2_HudPlayerStatsButtonId) {
					d2_OpenPlayerStats();
				}
				else if (hud_button_id == d2_HudCityStatsButtonId) {
					d2_RunStadtStatistikDialog();
				}
				else if (hud_button_id == d2_HudMsgFilterBtnId) {
					d2_ShowTutorialOptionsDialog();
				}
#else
				else if (hud_button_id == d2_HudRankingButtonId) {
					d2_RunPlayerRankingDialog();
				}
				else if (hud_button_id == d2_HudInventoryButtonId) {
					d2_ShowInventoryDialog();
				}
				else if (hud_button_id == d2_HudPlayerStatsButtonId) {
					d2_OpenPlayerStats();
				}
				else if (hud_button_id == d2_HudMsgFilterBtnId) {
					d2_RunMessageFilterDialog();
				}
				else if (hud_button_id == d2_HudCityStatsButtonId) {
					d2_RunStadtStatistikDialog();
				}
#endif
				else if (hud_button_id == d2_HudFamilyTreeButtonId) {
					d2_RunStammbaumDialog(
						*(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 540 + 4),
						0x11,
						0,
						0x657c7
					);
				}
			}
		}
		else if (d2_DialogButtonAction != -1) {
			hud_button_id = d2_CurrentElementId;
			if (hud_button_id == d2_HudPlayerTitleButtonId || hud_button_id == d2_HudRankingButtonId ||
				hud_button_id == d2_HudInventoryButtonId || hud_button_id == d2_HudPlayerStatsButtonId ||
				hud_button_id == d2_HudCityStatsButtonId || hud_button_id == d2_HudFamilyTreeButtonId) {
				d2_ShowStatusBanner((char*) g_14a5544);
			}
		}
	}
	main_FrameCounter++;
	suppress_round_end = flags & 0x10000;
	if (suppress_round_end == 0) {
		/* Native code reloads the request flag in each alternative. */
		roundEndRequested = &main_RoundEndRequested;
		if ((d2_DialogCloseRequested == 0 && d2_InsideBuildingActive == 0 && ai_SysMessageRoundFlag != 0 &&
			 *roundEndRequested == 0) ||
			(nt_ClientSocket == -1 && (unsigned short) gm_GameTimeHour >= 0x17 && *roundEndRequested == 0)) {
			if (!((gm_ClientModeFlags & 0x80))) {
				main_RoundEndRequested = 1;
				tb_SetCallbackPaused(&g_538060, 1);
				main_LoopFlags |= 0x100000;
				d2_RunMessageBox(g_14a5524, 0xc4);
				main_ExitToFrameHandler((int) g_5438c0);
			}
		}
	}
	if (main_RoundEndRequested != 0 && d2_DialogCloseRequested == 0 &&
		*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) == (int) d2_RunWorldHudLoop) {
		d2_DialogCloseRequested = 1;
	}
	if (suppress_round_end == 0 && main_HudOverlayTriggered == 0 && gm_ActiveMissionEntityId != -1 &&
		gm_InWorldHud != 0) {
		main_HudOverlayTriggered = 1;
		tb_SetCallbackPaused(&g_538060, 1);
		d2_HandleMissionTurnEnd(0x65fff);
		tb_SetCallbackPaused(&g_538060, 0);
		main_HudOverlayTriggered = 0;
	}
	if (g_774988[0] != 0 && !(main_LoopFlags & 0x200000)) {
		if (cm_SaveRequestSlot == 1) {
			memcpy(save_name, str_QUICKSAVE, 10);
		}
		else if (cm_SaveRequestSlot == 0) {
			memcpy(save_name, str_AUTOSAVE, 9);
		}
		else {
			sprintf(save_name, str_GILDE_SAVEGAME_i, cm_SaveRequestSlot);
		}
		title_index = 0;
		do {
			save_title[title_index] = g_774988[title_index];
		} while (g_774988[title_index++] != 0);
		g_774988[0] = 0;
		ls_SaveNetworkGame(save_name, save_title);
	}
	if (main_FrameCountdownTicks > 0 && !(main_LoopFlags & 0x200000)) {
		main_FrameCountdownTicks--;
		cm_SaveGameAndWait(flags, (char*) g_14ac5e8);
	}
	if (d2_SceneOverlayModalCount > 0) {
		d2_SceneOverlayModalCount--;
	}
	return result;
}
