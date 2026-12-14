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
extern int msx_MusicEnabled;
extern int main_FrameHandlerStack[];
extern int main_LoopFlags;
extern int d2_InsideBuildingActive;
extern int d3_SelectionBoxActive;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/command/command.h"
extern unsigned short gm_GameTimeHour;
extern char gm_EntitySlotTable[];
extern int g_14a5544;
extern unsigned int cm_NextLocalTickDeadline;
extern volatile int gm_GameTicks;
extern char gm_InWorldHud;
extern char main_AdvanceDialogActive;
extern char str_MASTER_Function_already_registrated[];
extern int main_RenderSceneLayerFlag;
extern char gm_GameTime[];
extern int d3_CurrentContextIndex;
extern int d3_ActiveCamera;
extern int d3_CurrentTick;
extern int d3_SceneCellTree;
extern int d2_VisitedBuilding;
extern int d2_InteriorBuilding;
extern int ch_RenderSceneId;
extern int ch_UpdateCharactersEnabled;
extern int gm_AppliedWeatherHour;
extern int d3_CurrentFloor;
extern int d3_ActiveRain;
extern int io_MiddleButtonHeld;
extern int d2_CurrentElementId;
extern char *d2_Controls;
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
extern char g_14cf71d;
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

extern void *memcpy(void *, const void *, unsigned int);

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
extern void d2_RenderAllElements(int);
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
extern void SetMasterVolume(int);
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
extern void d2_RunMessageBox(int, int);
extern void d2_HandleMissionTurnEnd();
extern int sprintf(char* buf, const char* fmt, ...);
extern void ls_SaveNetworkGame(char*, char*);
extern void cm_SaveGameAndWait(int, char*);


#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005309d0 */
int main_RunFrameLoop(int a0, unsigned int flags)
{
	int result;
	float t;
	int z;
	char s[260];
	char buf[260];
	int i;
	int f;
	char* p;
	int addr;
	volatile int* roundEndRequested;
	main_LoopFlags = flags;
	main_PumpWindowMessages();
	io_PopQueuedInputState();
	if (a0 != 0) {
		if (*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) != a0) {
			io_ClearInputState();
		}
		if (gm_LocalPlayerSlot != 0xffff) {
			if ((gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 2] == 6 ||
				 gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 2] == 7) &&
				gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 8] == 0 &&
				main_FrameLoopDepth > main_BaseFrameLoopDepth) {
				p = (char*) cut_FindCutsceneById(*(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 540 + 0x20c));
				if (p != 0 && p[8] == 8 && !(flags & 0x10000)) {
					d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
					d2_ShowStatusBanner(g_14a5544);
				}
			}
		}
	}
	if (main_WindowMinimized != 0) {
		return 1;
	}
	if (flags & 4) {
		d2_ProcessMouseInput();
	}
	if (main_WindowMinimized != 0) {
		d2_SceneOverlayModalCount = 1;
	}
	if (d2_DialogCloseRequested == 0 && (flags & 0x100) && !(flags & 0x100000)) {
		d2_UpdateBuildingCameraAndUi(flags);
	}

	if (a0 != 0) {
		if (*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) == a0) {
			result = 1;
		}
		else if (d2_DialogCloseRequested != 0) {
			result = 0;
		}
		else {
			result = 1;
			addr = (int) main_FrameHandlerStack;
			for (; addr < (int) ((char*) main_FrameHandlerStack + 0x400); addr += 8) {
				if (*(int*) addr == a0) {
					ReportClientMessage(str_MASTER_Function_already_registrated);
					result = 0;
					break;
				}
			}
			if (result != 0) {
				main_FrameLoopDepth++;
				*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) = a0;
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
			d2_UpdateActionPopupFocus();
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
			main_FrameLoopNoop();
		}
		if (d2_SceneOverlayModalCount == 0 && (flags & 0x40) && main_RenderSceneLayerFlag != 0) {
			if (!(flags & 0x10000) && (flags & 0x40000)) {
				d3_UpdateDaylightPhase(gm_GameTime);
			}
			if (d3_CurrentContextIndex == 0) {
				d3_UpdateFrustumCellVisibility(d3_SceneCellTree, d3_ActiveCamera, d3_CurrentTick);
			}
			d3_UpdateCameraAnimAndSunRays();
			d3_RenderDefaultFrame();
		}
	}
	i = d2_VisitedBuilding;
	if (i == 0) {
		i = d2_InteriorBuilding;
	}
	z = flags & 0x8000;
	if (z == 0 && gm_InWorldHud != 0) {
		ch_CollectContextCharacters(i);
	}
	if (i != 0 && !(flags & 0x10000)) {
		d3_UpdateBuildingSceneScripts(i);
		d2_UpdateBuildingWorkerSlots(i);
		ch_RenderSceneId = *(int*) (i + 1);
	}
	else {
		ch_RenderSceneId = -1;
	}
	if (gm_InWorldHud != 0) {
		gm_UpdateWeatherWave();
		d3_UpdateCannonProjectiles();
	}
	if (ch_UpdateCharactersEnabled != 0) {
		ch_UpdatePendingPositions();
		ch_Update();
		ch_UpdateCharacterObjectPositions();
	}
	i = flags & 0x4000;
	if (i != 0 && ((*(unsigned int*) &gm_GameTimeHour) & 0xffff) != (unsigned int) gm_AppliedWeatherHour) {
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
		if (d3_CurrentFloor != 0 && i != 0 && (flags & 0x40)) {
			d3_UpdateLightningAndThunder();
		}
		if (d2_SceneOverlayModalCount == 0) {
			if ((flags & 0x10000) && d3_ActiveRain != 0) {
				d3_RenderRainLines(d3_ActiveRain);
			}
			if (d2_SceneOverlayModalCount == 0 && d3_SelectionBoxActive != 0) {
				if (z != 0) {
					d3_UpdateSelectionBoxCharacters();
				}
				else {
					d3_UpdateCharacterBoxSelection();
				}
				d3_DrawSelectionBox();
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
		if (z == 0) {
			sv_UpdateSceneHover();
		}
		f = flags & 0x10;
		if (f == 0) {
			if (io_MiddleButtonHeld == 0) {
				if (d2_CurrentElementId == -1 || !(*(char*) (d2_Controls + d2_CurrentElementId * 748 + 0x1c0) & 0x40)) {
					d2_SetMouseTooltip(str_empty);
				}
				d2_HoveredSceneObject = 0;
				sv_HoveredObjekt = 0;
				if (z == 0) {
					d2_SetOverlayAnimation(0, 0);
				}
			}
		}
		if (io_MiddleButtonHeld == 0) {
			if (f != 0) {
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
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80)) {
		f = flags & 0x1000;
		if (d2_HudThemeResourceId != -1 && (flags & 0x100) && main_RenderHudLayerFlag != 0) {
			d2_RefreshTownView(2, flags);
		}
		d2_RenderAllElements((~flags >> 6) & 1);
		if (cut_StartTick != 0) {
			d2_DrawElapsedTimer();
		}
		d2_FlushQueuedQuads(0, 0, 0);

		d2_ResetDrawState();
	}
	else if (d2_InsideBuildingActive != 0) {
		d2_SweepFadeOverlays();
	}
	io_PollMouseInput();
	if (CursorOsBypass != 0) {
		*(short*) &d2_MouseX = (short) io_PolledCursorState[0];
		*(short*) &d2_MouseY = io_PolledCursorY;
	}
	d2_UpdateViewportCenter(flags);
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80)) {
		if (cut_StartTick != 0) {
			d2_DrawElapsedTimer();
		}
		f = flags & 0x1000;
		if (f != 0 && main_FrameLoopDepth == main_BaseFrameLoopDepth && tp_d2_ActiveHudSlot == 0) {
			d2_RenderHoverTooltips();
			if (g_14cf71d != 0) {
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
		if (f != 0 && io_MiddleButtonHeld == 0 && d3_CameraPanActive == 0 && d3_ActiveCameraAnimation == 0 &&
			d3_SelectionBoxActive == 0 && d2_SuppressOverlay == 0 && tp_d2_ActiveHudSlot == 0) {
			d2_DrawMouseTooltip();
		}
		d2_DrawStatusBannerText();
		d2_UpdateMouseCursorOffset();
		d2_FlushQueuedQuads(0, 0, 0);
		d3_PresentFrame();
	}
	if (io_LastKeyScancode == 1 && (flags & 0x2000)) {
		t = (float) (msx_AudioVolumeSettings & 0xff) * flt_inv_127;
		SetMasterVolume((int) (((float) *((unsigned char*) &msx_AudioVolumeSettings + 2) * t) * 0.33333334f));
		sb_SetMasterVolume((int) (((float) *((unsigned char*) &msx_AudioVolumeSettings + 1) * t) * 0.33333334f));
		d2_RunPauseOptionsMenu();
		t = (float) (msx_AudioVolumeSettings & 0xff) * flt_inv_127;
		SetMasterVolume((int) ((float) *((unsigned char*) &msx_AudioVolumeSettings + 2) * t));
		sb_SetMasterVolume((int) ((float) *((unsigned char*) &msx_AudioVolumeSettings + 1) * t));
	}
	d2_UpdateQuickChatOverlay();
	if (gm_InWorldHud != 0) {
		if ((gm_ClientModeFlags & 4) && tp_d2_SelectedControl == 0 && io_LastKeyScancode == 0x1c && (flags & 0x2000)) {
			d2_RunChatConsole();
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
						main_ExitToFrameHandler(g_5438c0);
					}
				}
			}
			if (gm_InWorldHud != 0) {
				if (main_PauseMenuOpen == 0 && !(gm_ClientModeFlags & 4) && z == 0 && io_LastKeyScancode == 0x39) {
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
				i = d2_CurrentElementId;
				if (i == d2_HudPlayerTitleButtonId) {
					d2_ShowPrivilegien();
				}
				else if (i == d2_HudRankingButtonId) {
					d2_RunPlayerRankingDialog();
				}
				else if (i == d2_HudInventoryButtonId) {
					d2_ShowInventoryDialog();
				}
				else if (i == d2_HudPlayerStatsButtonId) {
					d2_OpenPlayerStats();
				}
				else if (i == d2_HudCityStatsButtonId) {
					d2_RunStadtStatistikDialog();
				}
				else if (i == d2_HudMsgFilterBtnId) {
					d2_RunMessageFilterDialog();
				}
				else if (i == d2_HudFamilyTreeButtonId) {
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
			i = d2_CurrentElementId;
			if (i == d2_HudPlayerTitleButtonId || i == d2_HudRankingButtonId || i == d2_HudInventoryButtonId ||
				i == d2_HudPlayerStatsButtonId || i == d2_HudCityStatsButtonId || i == d2_HudFamilyTreeButtonId) {
				d2_ShowStatusBanner(g_14a5544);
			}
		}
	}
	main_FrameCounter++;
	i = flags & 0x10000;
	if (i == 0) {
		roundEndRequested = &main_RoundEndRequested;
		if ((d2_DialogCloseRequested == 0 && d2_InsideBuildingActive == 0 && ai_SysMessageRoundFlag != 0 &&
			 *roundEndRequested == 0) ||
			(nt_ClientSocket == -1 && *(unsigned short*) &gm_GameTimeHour >= 0x17 && *roundEndRequested == 0)) {
			if (!((gm_ClientModeFlags & 0x80))) {
				main_RoundEndRequested = 1;
				tb_SetCallbackPaused(&g_538060, 1);
				main_LoopFlags |= 0x100000;
				d2_RunMessageBox(g_14a5524, 0xc4);
				main_ExitToFrameHandler(g_5438c0);
			}
		}
	}
	if (main_RoundEndRequested != 0 && d2_DialogCloseRequested == 0 &&
		*(int*) ((char*) main_FrameHandlerStack + main_FrameLoopDepth * 8) == (int) d2_RunWorldHudLoop) {
		d2_DialogCloseRequested = 1;
	}
	if (i == 0 && main_HudOverlayTriggered == 0 && gm_ActiveMissionEntityId != -1 && gm_InWorldHud != 0) {
		main_HudOverlayTriggered = 1;
		tb_SetCallbackPaused(&g_538060, 1);
		d2_HandleMissionTurnEnd(0x65fff);
		tb_SetCallbackPaused(&g_538060, 0);
		main_HudOverlayTriggered = 0;
	}
	if (g_774988[0] != 0 && !(main_LoopFlags & 0x200000)) {
		if (cm_SaveRequestSlot == 1) {
			memcpy(s, str_QUICKSAVE, 10);
		}
		else if (cm_SaveRequestSlot == 0) {
			memcpy(s, str_AUTOSAVE, 9);
		}
		else {
			sprintf(s, str_GILDE_SAVEGAME_i, cm_SaveRequestSlot);
		}
		i = 0;
		do {
			buf[i] = g_774988[i];
		} while (g_774988[i++] != 0);
		g_774988[0] = 0;
		ls_SaveNetworkGame(s, buf);
	}
	if (main_FrameCountdownTicks > 0 && !(main_LoopFlags & 0x200000)) {
		main_FrameCountdownTicks--;
		cm_SaveGameAndWait(flags, g_14ac5e8);
	}
	if (d2_SceneOverlayModalCount > 0) {
		d2_SceneOverlayModalCount--;
	}
	return result;
}

#else
/* ADDRESS: GOLDTL 0x005373e0 */
/* ADDRESS: GOLDDE 0x0051ed60 */
int main_RunFrameLoop(int a0, unsigned int flags)
{
	int result;
	float t;
	int z;
	char s[260];
	char buf[260];
	int i;
	int f;
	char *p;
	int addr;
	volatile int *roundEndRequested;

	z = 0;
	main_LoopFlags = flags;
	main_PumpWindowMessages();
	io_PopQueuedInputState();
	if (a0 != 0) {
		if (*(int *) ((char *) main_FrameHandlerStack + main_FrameLoopDepth * 8) != a0) {
			io_ClearInputState();
		}
		if (gm_LocalPlayerSlot != 0xffff) {
			if ((gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 2] == 6 ||
				gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 2] == 7) &&
				gm_EntitySlotTable[gm_LocalPlayerSlot * 540 + 8] == 0 &&
				main_FrameLoopDepth > main_BaseFrameLoopDepth) {
				p = (char *) cut_FindCutsceneById(
					*(int *) (gm_EntitySlotTable + gm_LocalPlayerSlot * 540 + 0x20c));
				if (p != 0 && p[8] == 8 && !(flags & 0x10000)) {
					d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
					d2_ShowStatusBanner(g_14a5544);
				}
			}
		}
	}
	if (flags & 4) {
		d2_ProcessMouseInput();
	}
	if (main_WindowMinimized != 0) {
		d2_SceneOverlayModalCount = 1;
	}
	if (d2_DialogCloseRequested == 0 && (flags & 0x100) && !(flags & 0x100000)) {
		d2_UpdateBuildingCameraAndUi(flags);
	}
	main_FrameLoopArg0 = a0;
	if (a0 != 0) {
		if (*(int *) ((char *) main_FrameHandlerStack + main_FrameLoopDepth * 8) == a0) {
			result = 1;
		} else if (d2_DialogCloseRequested != 0) {
			result = 0;
		} else {
			result = 1;
			for (addr = (int) main_FrameHandlerStack; addr < (int) main_FrameHandlerStack + 0x400; addr += 8) {
				if (*(int *) addr == a0) {
					ReportClientMessage(str_MASTER_Function_already_registrated);
					result = 0;
					break;
				}
			}
			if (result != 0) {
				main_FrameLoopDepth++;
				*(int *) ((char *) main_FrameHandlerStack + main_FrameLoopDepth * 8) = a0;
			}
		}
		if (d2_DialogCloseRequested != 0 && result != 0) {
			d2_DialogCloseRequested--;
			if (main_FrameLoopDepth != 0) {
				*(int *) ((char *) main_FrameHandlerStack + main_FrameLoopDepth * 8) = z;
				main_FrameLoopDepth--;
			}
			result = 0;
		}
	} else {
		result = 1;
	}
	if ((flags & 1) && main_ExitGameLoopFlag == 0) {
		if (flags & 0x100) {
			d2_UpdateActionPopupFocus();
		}
		he_RunQueuedActions();
		if (nt_ClientSocket == -1 && gm_GameTicks > cm_NextLocalTickDeadline && gm_InWorldHud != 0) {
			cm_RequestUpdateGameTime(gm_SyncGameTime);
		}
		if (!(flags & 0x10000) && gm_InWorldHud != 0 && d2_InsideBuildingActive == 0 &&
			cut_UpdateCutscenes() != 0 && main_AdvanceDialogActive != 0) {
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
			main_FrameLoopNoop();
		}
		if (d2_SceneOverlayModalCount == 0 && (flags & 0x40) && main_RenderSceneLayerFlag != 0) {
			if (!(flags & 0x10000) && (flags & 0x40000)) {
				d3_UpdateDaylightPhase(gm_GameTime);
			}
			if (d3_CurrentContextIndex == 0) {
				d3_UpdateFrustumCellVisibility(d3_SceneCellTree, d3_ActiveCamera, d3_CurrentTick);
			}
			d3_UpdateCameraAnimAndSunRays();
			d3_RenderDefaultFrame();
		}
	}
	i = d2_VisitedBuilding;
	if (i == 0) {
		i = d2_InteriorBuilding;
	}
	z = flags & 0x8000;
	if (z == 0 && gm_InWorldHud != 0) {
		ch_CollectContextCharacters(i);
	}
	if (i != 0 && !(flags & 0x10000)) {
		d3_UpdateBuildingSceneScripts(i);
		d2_UpdateBuildingWorkerSlots(i);
		ch_RenderSceneId = *(int *) (i + 1);
	} else {
		ch_RenderSceneId = -1;
	}
	if (ch_UpdateCharactersEnabled != 0) {
		ch_UpdatePendingPositions();
		ch_Update();
		ch_UpdateCharacterObjectPositions();
	}
	if (gm_InWorldHud != 0) {
		gm_UpdateWeatherWave();
		d3_UpdateCannonProjectiles();
	}
	p = (char *) (flags & 0x4000);
	if (p != 0 && (gm_GameTimeHour & 0xffff) != gm_AppliedWeatherHour) {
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
		if (d3_CurrentFloor != 0 && p != 0 && (flags & 0x40)) {
			d3_UpdateLightningAndThunder();
		}
		if (d2_SceneOverlayModalCount == 0) {
			if ((flags & 0x10000) && d3_ActiveRain != 0) {
				d3_RenderRainLines(d3_ActiveRain);
			}
			if (d2_SceneOverlayModalCount == 0 && d3_SelectionBoxActive != 0) {
				if (z != 0) {
					d3_UpdateSelectionBoxCharacters();
				} else {
					d3_UpdateCharacterBoxSelection();
				}
				d3_DrawSelectionBox();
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
		if (z == 0) {
			sv_UpdateSceneHover();
		}
		f = flags & 0x10;
		if (f == 0) {
			if (io_MiddleButtonHeld == 0) {
				if (d2_CurrentElementId == -1 ||
					!(*(char *) (d2_Controls + d2_CurrentElementId * 756 + 0x1d0) & 0x40)) {
					d2_SetMouseTooltip(str_empty);
				}
				d2_HoveredSceneObject = 0;
				sv_HoveredObjekt = 0;
				if (z == 0) {
					d2_SetOverlayAnimation(0, 0);
				}
			}
		}
		if (io_MiddleButtonHeld == 0) {
			if (f != 0) {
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
	if (d2_SceneOverlayModalCount == 0 && (flags & 0x80)) {
		f = flags & 0x1000;
		if (!(f != 0 && io_MiddleButtonHeld == 0 && d3_CameraPanActive == 0 && d3_ActiveCameraAnimation == 0 &&
			d3_SelectionBoxActive == 0 && d2_SuppressOverlay == 0 && tp_d2_ActiveHudSlot == 0)) {
			d2_HoverTextEnabled = 0;
		} else {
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
		if (f != 0 && main_FrameLoopDepth == main_BaseFrameLoopDepth && tp_d2_ActiveHudSlot == 0) {
			d2_RenderHoverTooltips();
			if (g_14cf71d != 0) {
				d2_DrawBuildingUpgradeLabels();
			} else if (main_DemoRecordTriggerFlag != 0) {
				d2_DrawBuildingItemLabels();
			}
		}
		if (flags & 0x80000) {
			d2_DrawCameraPanArrows();
		} else if ((flags & 8) && (sv_SelectedBuilding != 0 || d2_InteriorBuilding != 0)) {
			d2_DrawCameraScrollArrows();
		}
		if (f != 0 && io_MiddleButtonHeld == 0 && d3_CameraPanActive == 0 && d3_ActiveCameraAnimation == 0 &&
			d3_SelectionBoxActive == 0 && d2_SuppressOverlay == 0 && tp_d2_ActiveHudSlot == 0) {
			d2_DrawMouseTooltip();
		}
		d2_DrawStatusBannerText();
		d2_UpdateMouseCursorOffset();
		d2_FlushQueuedQuads(0, 0, 0);
		(*(void (__stdcall **) (int, int)) (*(int *) d3_Direct3DDevice8 + 0xa0))(d3_Direct3DDevice8, (int) d3_D3DViewport);
		d2_ResetDrawState();
	} else if (d2_InsideBuildingActive != 0) {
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
	if (io_LastKeyScancode == 1 && (flags & 0x2000)) {
		t = (float) (msx_AudioVolumeSettings & 0xff) * flt_inv_127;
		SetMasterVolume((int) (((float) *((unsigned char *) &msx_AudioVolumeSettings + 2) * t) * 0.33333334f));
		sb_SetMasterVolume((int) (((float) *((unsigned char *) &msx_AudioVolumeSettings + 1) * t) * 0.33333334f));
		d2_RunPauseOptionsMenu();
		t = (float) (msx_AudioVolumeSettings & 0xff) * flt_inv_127;
		SetMasterVolume((int) ((float) *((unsigned char *) &msx_AudioVolumeSettings + 2) * t));
		sb_SetMasterVolume((int) ((float) *((unsigned char *) &msx_AudioVolumeSettings + 1) * t));
	}
	d2_UpdateQuickChatOverlay();
	if (gm_InWorldHud != 0) {
		if ((gm_ClientModeFlags & 4) && tp_d2_SelectedControl == 0 && io_LastKeyScancode == 0x1c && (flags & 0x2000)) {
			d2_RunChatConsole();
		}
		if (gm_InWorldHud != 0) {
			if (io_LastKeyScancode == 0xcf || (io_LeftButtonClicked != 0 && sv_ActiveSceneDialogId == d2_HudClockRectSlot)) {
				if (!(flags & 0x10000) && main_AdvanceDialogActive == 0 && !(gm_ClientModeFlags & 4)) {
					if (gm_AllEntitiesControllable == 0) {
						main_RunAdvanceGameDialog();
					} else {
						main_RoundEndRequested = 1;
						main_ExitToFrameHandler(g_5438c0);
					}
				}
			}
			if (gm_InWorldHud != 0) {
				if (main_PauseMenuOpen == 0 && !(gm_ClientModeFlags & 4) && z == 0 && io_LastKeyScancode == 0x39) {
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
				i = d2_CurrentElementId;
				if (i == d2_HudPlayerTitleButtonId) {
					d2_ShowPrivilegien();
				} else if (i == d2_HudRankingButtonId) {
					d2_RunPlayerRankingDialog();
				} else if (i == d2_HudInventoryButtonId) {
					d2_ShowInventoryDialog();
				} else if (i == d2_HudPlayerStatsButtonId) {
					d2_OpenPlayerStats();
				} else if (i == d2_HudMsgFilterBtnId) {
					d2_RunMessageFilterDialog();
				} else if (i == d2_HudCityStatsButtonId) {
					d2_RunStadtStatistikDialog();
				} else if (i == d2_HudFamilyTreeButtonId) {
					d2_RunStammbaumDialog(*(int *) (gm_EntitySlotTable + gm_LocalPlayerSlot * 540 + 4),
						0x11, 0, 0x657c7);
				}
			}
		} else if (d2_DialogButtonAction != -1) {
			i = d2_CurrentElementId;
			if (i == d2_HudPlayerTitleButtonId || i == d2_HudRankingButtonId || i == d2_HudInventoryButtonId ||
				i == d2_HudPlayerStatsButtonId || i == d2_HudCityStatsButtonId || i == d2_HudFamilyTreeButtonId) {
				d2_ShowStatusBanner(g_14a5544);
			}
		}
	}
	main_FrameCounter++;
	i = flags & 0x10000;
	if (i == 0) {
		/* Native code reloads the request flag in each alternative. */
		roundEndRequested = &main_RoundEndRequested;
		if ((d2_DialogCloseRequested == 0 && d2_InsideBuildingActive == 0 && ai_SysMessageRoundFlag != 0 && *roundEndRequested == 0) ||
			(nt_ClientSocket == -1 && (unsigned short) gm_GameTimeHour >= 0x17 && *roundEndRequested == 0)) {
			if (!((gm_ClientModeFlags & 0x80))) {
				main_RoundEndRequested = 1;
				tb_SetCallbackPaused(&g_538060, 1);
				main_LoopFlags |= 0x100000;
				d2_RunMessageBox(g_14a5524, 0xc4);
				main_ExitToFrameHandler(g_5438c0);
			}
		}
	}
	if (main_RoundEndRequested != 0 && d2_DialogCloseRequested == 0 &&
		*(int *) ((char *) main_FrameHandlerStack + main_FrameLoopDepth * 8) == (int) d2_RunWorldHudLoop) {
		d2_DialogCloseRequested = 1;
	}
	if (i == 0 && main_HudOverlayTriggered == 0 && gm_ActiveMissionEntityId != -1 && gm_InWorldHud != 0) {
		main_HudOverlayTriggered = 1;
		tb_SetCallbackPaused(&g_538060, 1);
		d2_HandleMissionTurnEnd(0x65fff);
		tb_SetCallbackPaused(&g_538060, 0);
		main_HudOverlayTriggered = 0;
	}
	if (g_774988[0] != 0 && !(main_LoopFlags & 0x200000)) {
		if (cm_SaveRequestSlot == 1) {
			memcpy(s, str_QUICKSAVE, 10);
		} else if (cm_SaveRequestSlot == 0) {
			memcpy(s, str_AUTOSAVE, 9);
		} else {
			sprintf(s, str_GILDE_SAVEGAME_i, cm_SaveRequestSlot);
		}
		i = 0;
		do {
			buf[i] = g_774988[i];
		} while (g_774988[i++] != 0);
		g_774988[0] = 0;
		ls_SaveNetworkGame(s, buf);
	}
	if (main_FrameCountdownTicks > 0 && !(main_LoopFlags & 0x200000)) {
		main_FrameCountdownTicks--;
		cm_SaveGameAndWait(flags, g_14ac5e8);
	}
	if (d2_SceneOverlayModalCount > 0) {
		d2_SceneOverlayModalCount--;
	}
	return result;
}

#endif
