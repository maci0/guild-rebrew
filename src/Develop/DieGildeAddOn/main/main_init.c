/* clang-format off */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/lobbycommands.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/Error/error.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/Msx/msx.h"
#if defined(REBREW_GOLD)
#define d2_RenderAllElements d2_RenderAllElements_project_decl
#endif
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#if defined(REBREW_GOLD)
#undef d2_RenderAllElements
#endif
#include "Develop/Units/d2.v1/client_dialog_state.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/client_sprites.h"
#endif
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#else
#include "Develop/Units/d2.v1/d2_win.h"
#endif
#include "Develop/Units/d3/client_scene_loader.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_animation.h"
#endif
#include "Develop/Units/d3/d3_object.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/dd_vesa/dd_vesa.h"
#endif
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/net/net.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

/* Shared globals */
#if defined(REBREW_GOLD)
Chan_14cc460* d2_MenuMusicTrack;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int main_MessageHook;
#endif
extern HWND main_GameWindow;
extern char main_AppInstance[];
extern char main_WindowActivated;
extern int main_WindowMinimized;
extern int main_ScreenWidth;
extern int main_ScreenHeight;
#pragma data_seg(".data")
int cut_PendingCutscenesReady = 1;
int gm_DebugSetupLogFlag = 1;
int main_ReservedDebugFlag = 1;
int main_MultiplayerSyncGateFlag = 1;
int ai_TickEnabled = 1;
int gm_PopulationTickEnabled = 1;
int he_ActionsTickEnabled = 1;
#if defined(REBREW_GOLD)
int main_RenderElementsEnabled = 1;
#else
int main_D2TickEnabled = 1;
#endif
signed char gm_SelectedMissionIndex = -2;
int main_AmbientSoundEnabled = 1;
char main_GfxPath[260] = "\\project\\gfx\\";
char main_GamePath[260] = "\\project\\game\\";
char main_MoviePath[260] = "\\project\\movie\\";
unsigned char gm_PlayerCount = 1;
int gm_ActiveMissionEntityId = -1;
int d3_ViewportLeft_2 = 0;
int d3_ViewportTop_2 = 0;
int d3_ViewportRight_2 = 694;
int d3_ViewportBottom_2 = 600;
int gm_BaseGameSpeedStep = 100;
char main_CitiesDataPath[128] = "gamedata/cities";
int d2_HistoryMessageBoxForm = -1;
#pragma data_seg()
unsigned char gm_ClientModeFlags = 0;
int gm_DifficultyLevel = 0;
char* d3snd_SystemSampleBank = 0;
int d3snd_RainSampleBank = 0;
int d3snd_ThunderSampleBank = 0;
int d3snd_BookSampleBank = 0;
int d3snd_DoorRoomSampleBank = 0;
int d3snd_CartSampleBank = 0;
int main_MenuMusicTrack = 0;
int main_IntroMovieHandle = 0;
/* No code names these 4 bytes of .bss in any client. */
int main_InitUnused1 = 0;
int main_MessageHook = 0;
int main_NetworkModeGateFlag = 0;
int main_IniTextureDivider = 0;
int gm_TradeRouteInitGateFlag = 0;
int main_SkipMenuQuickStartFlag = 0;
int he_Event0x85Enabled = 0;
/* No code names these 4 bytes of .bss in any client. */
int main_InitUnused2 = 0;
int gm_BonusStartEnabled = 0;
int main_PostInitMenuFlag = 0;
int gm_AllEntitiesControllable = 0;
int cut_CombatCutsceneLightingActive = 0;
int main_DebugHotkeysEnabled = 0;
int gm_CachedDebugMode = 0;
/* No code names these 4 bytes of .bss in any client. */
int main_InitUnused3 = 0;
int main_MenuSaveToolMode = 0;
int main_SoundEnabledInitFlag = 0;
char* am_MethodInitScriptBuffer = 0;
int ahm_ReloadProtoParam = 0;
int ahm_ReloadProtoFlag = 0;
char main_CmdLineScenario[260] = {0};
int main_ShowIntroFlag = 0;
int msx_MusicEnabled = 0;
int d3snd_SoundEnabled = 0;
int main_FrameSkipRenderFlag = 0;
int main_WindowMinimized = 0;
HWND main_GameWindow = 0;
char main_WindowActivated = 0;
unsigned int main_PlayerTurnIndex = 0;
int nt_NetSyncFlags = 0;
int gm_TurnTickCounter = 0;
int main_ExitGameLoopFlag = 0;
int main_QuitAppFlag = 0;
int main_PendingGfxApply = 0;
int main_RoundEndRequested = 0;
char gm_InWorldHud = 0;
char gm_RoundSkipPromptFlag = 0;
char main_PauseMenuOpen = 0;
int d2_RoundSummaryPendingFlag = 0;
int main_QuitRequested = 0;
unsigned short gm_LocalPlayerSlot = 0;
int main_ScreensaverWasActive = 0;
int gm_RoundSummaryShown = 0;
int gm_GameSessionRunning = 0;
int cm_SaveRequestSlot = 0;
char cm_SaveRequestTitle[64] = {0};
extern char main_GameVersionText[256];
extern int main_MenuSaveToolMode;
extern int main_FrameLoopDepth;
extern int main_BaseFrameLoopDepth;
extern int main_ExitGameLoopFlag;
extern int main_PendingGfxApply;
extern int main_QuitRequested;
extern pos14_7f4c00 gm_SyncGameTime;
extern char io_GameIniPath[];
extern char io_LastKeyScancode;
extern int io_RightButtonReleased;
extern int io_LeftButtonPressed;
extern char d2_FormsPath[256];
extern int d2_MainHwnd;
extern char d2_MenuPlayerSetup[140];
extern char d2_SelectedPlayerName[];
extern char d2_RadioGroups[];
extern int d2_RadioGroupItems[1];
extern int d2_DirtyMinX;
extern int d2_DirtyMaxY;
extern int d2_CurrentElementId;
extern int d2_SuppressOverlay;
#if !defined(REBREW_GOLD)
extern Win_1015f40 d2_Windows[0x60];
#endif
extern struct NT_SESSION_INFO nt_LocalSessionInfo;
extern short nt_ServerPort;
extern int d3e_EventHandlerResolver;
extern char g_7e25a0[];

#if defined(REBREW_GOLD)
extern unsigned char d3_HardwareRendering;
extern char* d2_GoldUiDrawingSurface;
extern char g_75e760[];

typedef struct {
	int image;
	int window;
	char pad8[0x2ac - 8];
} Screen;

extern Screen g_fb1024[];

typedef struct screen_size {
	int width;
	int height;
} ScreenSize;

extern ScreenSize main_ScreenSizes[3];

typedef struct {
	int width;
	int height;
	int bpp;
	int mode;
	int use_d3d;
	int f_14;
	int poly_count;
	int texture_count;
	int f_20;
	int hicolor_texture_count;
	int f_28;
	int texture_format;
	int f_30;
	int f_34;
	int f_38;
	int texture_divider;
	int shadow_bpp;
	float x;
	float y;
	float view_width;
	float view_height;
	float near_plane;
	float far_plane;
	float focal_length;
} D3_WINDOW_GFX_CONFIG;
/* SIZE 0x60 */

typedef struct Sprite Sprite;
#else
extern char d2_WindowElementIdView[];
extern char* d3snd_SystemSampleBank;
extern unsigned int d3_AnimCacheBudget;

typedef struct {
	int image;
	int window;
	char pad8[0x2bc - 8];
} Screen;

extern Page_1038144 d2_FormPageWindows[];

typedef struct D3_WINDOW_GFX_CONFIG {
	int w2;
	int h2;
	int fmt;
	int count;
	int ms;
	int swap;
	int depth;
	int flags;
	int refresh;
	int dxt;
	int a50;
	int a54;
	int a58;
	int a5c;
	int a60;
	float x;
	float y;
	float a6c;
	float a70;
	float f74;
	float f78;
	float f7c;
} D3_WINDOW_GFX_CONFIG;
#endif

/* Shared prototypes */
void gm_AddTime(char*, int, int, int);
void d3_SelectSceneContext(int, int);
void d3snd_Shutdown(void);
void d3snd_FreeSoundSources(void);
void d3sndw_Shutdown(void);
void txt_ReleaseTextBanks(void);
void ahm_FreeAlchemyPrototypes(void);
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define cm_InitCommandQueuePool cm_InitCommandQueue
#endif
void cm_InitCommandQueuePool(void);
void main_ShutdownClientSubsystems(void);
void main_CenterDialogWindows(int);
void d2_CenterDialogWindows(int);
void main_ExitToFrameHandler(void*);
void main_RunGameLoop(int skipBuildingInit);
void InitializeLogAndErrorHandler(void*, void*, int, int);
void m_init(int);
void vfs_init(char*, int);
void tb_StartTimer(int, int);
void m_ShutdownAllocator(void);
void main_PumpWindowMessages(void);
char d3_CreateGraphicsDevice(HWND, void*, unsigned char, unsigned char);
void ReportMessage(const char*);
char d3_Init(void*, HWND, int);
void io_InitDirectInput(HWND, int, int);
void d2_InitOverlayState(void);
float eval_ObjektPreis2Credits(int, int);
void main_PreloadSound(char*);
void hmt_CreateBinaryFile(void);
void gm_LoadHistoricalTable(void);
void gm_LoadCityMap(char*);
int d2_GetWindowListItem(int, int, int);
void d2_SetOverlayAnimation(int, int);
void d2_SetFormVisibility(int, int);
void d2_ClearBackdropResource(void);
void d3_SetViewport(float, float, float, float, int, int, int, int, int);
void d2_ClearSurface(int);
void d2_SetBackdropResource(int);
void d2_PositionFormWindows(int, int);
void d2_CenterForm(int, int);
int d2_CreateButtonRow(int, int, int*, int, int, int, int);
int d2_OpenMessageBox(int, int);
int nt_ListenForServerAnnouncements(int, int, char*, int);
int d2_ClearWindowChildren(int, int);
int d2_CreateRadioGroup(int n, ...);
void d2_UpdateRadioGroup(int);
int ls_LoadSavegameHeader(void*, char*);
char* strupr(char*);
int d2_FindResourceByName(char*);
int d2_SetElementFont(int, int);
void d2_CloseWindow(int);
void io_PopQueuedInputState(void);
void evt_ResetCurrentContextId(void);
void d3_ClearSceneState(void);
int main_GetLanguage(void);
void msx_SetFadeDuration(int);
void d2_SetSlotVisibility(int, int);
void gm_ResetHistoricalCursors(void);
int d2_ShowCreditsScreen(void);
void d2_ClearScreen(void);
#if defined(REBREW_GOLD)
void d2_PositionControl(int, short, int);
#else
void d2_PositionControl(int, int, int);
#endif
void nt_ConnectTcp(int, int);
void cm_ResetCommandQueue(void);
void gm_InitGameData(char*);
void msx_InitAIL(void);
int sb_Init(int, int, int, int, int);
void d3sndw_Init(int);
int sb_LoadSampleBank(char*, int);
void msx_InitDrivers(int, int, int);
void d3_ResetSceneContextIndices(void);
void ch_InitActionQueue(void);
void ahm_ReloadAlchemyPrototypes(int);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
void d2_ReleaseOverlaySprite(void*);
void evt_InitScriptEngine(void);
void txt_ResetHistoryTextBanks(void);
int io_AcquireKeyboard(int);
int io_AcquireMouse(int);
void d2_NoOp(void);
int main_SetScreensaverActive(void*);
int main_IsScreensaverActive(void);
void main_NoopCrashCallback(void);
void main_ShutdownEngine(void);
LRESULT CALLBACK main_WindowProc(HWND, UINT, WPARAM, LPARAM);
void main_FormatGameVersion(char*);
int d3_SelectDisplayMode(int, char*);
int d2_ChoosePlayerCount(void);
int d2_StartLocalSessionSetup(void);
int ls_LoadNetworkSaveHeader(void);
int d2_PromptNetworkHost(void);
int d2_ShowServerBrowser(int);
int d2_ShowNetworkLoadDialog(void);
int d2_ShowChooseNetworkDialog(void);
void d2_ShowAmountDialog(void);
int d2_AddMainMenuButton(int, int, int);
void main_LoadCitySelectionScene(char*, int);

#if defined(REBREW_GOLD)
void d3_FreeSlotBufferTables(void);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
unsigned char dd_RestoreAllSurfacesIfActive(void);
unsigned char main_ReturnTrue8000(void);
void d2_FlushDirtyRects(void);
int d2_LockSurface(char* s);
void d2_RenderAllElements(void);
int d2_UnlockSurface(void* obj);
void dd_PresentDrawingBuffer(void);
void msx_ReacquireAllWaveDrivers(int window, int message);
int msx_ReleaseAllDrivers(void);
char dd_EnumerateDisplayModes(int, int, HWND, int);
void txt_CompileTextResources(char*, int);
int txt_LoadTextDefinitionList(char*);
void d3snd_InitSoundSources(int);
void d3_InitSnowMipMaps(void);
void ai_InitGoodsAndContext(void);
int evt_GetLoadAndRunGfxScriptFunc(void);
int d2_AddElementToWindow(short, short, int, int);
int d2_CreateChildWindow(short, short, short, short, int, int);
int d2_AddStatusTextButton(int, int, int);
#else
void d3_ResetDeviceObjects(void);
void txt_OpenText(char*, int);
int txt_LoadTextFileDefinition(char*);
void d2_PositionWindow(int, int);
void d3snd_InitSources(int);
void d3_InitRenderVertexBuffers(void);
void ai_InitContextAndGoodsLists(void);
void evt_GetLoadAndRunGfxScriptFunc(void);
int d2_AddElementToWindow(int, int, int, int);
int d2_CreateChildWindow(int, int, int, int, int, int);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00537fe0 */
int __stdcall main_FilterMenuMessageHook(int arg0, int arg1, void* arg2)
{
	int x;
	int s;

	if (arg0 == 0) {
		x = GetAsyncKeyState(0x11);
		s = (short) x >> 15;
		if (*(int*) arg2 == 0x1b && s) {
			return 1;
		}
		if (*(int*) arg2 == 9 && (*(unsigned char*) ((char*) arg2 + 8) & 0x20)) {
			return 1;
		}
		if (*(int*) arg2 == 0x1b && (*(unsigned char*) ((char*) arg2 + 8) & 0x20)) {
			return 1;
		}
	}
	return CallNextHookEx((HHOOK) main_MessageHook, arg0, arg1, (int) arg2);
}
#endif

/* ADDRESS: GOLDDETL 0x0051f960 */
/* ADDRESS: GOLDDE 0x005315c0 */
void gm_AdvanceGameClock(void)
{
	int t;
	int h;
	int m;

	if ((gm_LastGameTimeHour < 0x17 && gm_GameTimeHour < 0x17) || (gm_ClientModeFlags & 0x80) != 0) {
		t = ((io_OptGameSpeed * 0.00625f + 0.5) * gm_BaseGameSpeedStep);
		h = t / 3600;
		m = (t - h * 3600) / 60;
		gm_AddTime((char*) &gm_SyncGameTime, h, m, t - (h * 60 + m) * 60);
	}
}

int __stdcall main_ToggleSiblingWindowCallback(int window, int enable)
{
	if (window != (int) main_GameWindow) {
		if (IsWindowVisible((HWND) window) != 0) {
			EnableWindow((HWND) window, enable);
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x005316a0 */
/* ADDRESS: GOLDDE 0x00531670 */
/* ADDRESS: GOLDTL 0x00538140 */
/* ADDRESS: GOLDDETL 0x0051fa10 */
void main_DestroyGameWindow(void)
{
	DestroyWindow(main_GameWindow);
	UnregisterClassA("Die Gilde", *(HINSTANCE*) main_AppInstance);
}

#if defined(REBREW_GOLD)
#define SHUTDOWN_FREE_BUFFERS d3_FreeSlotBufferTables
#else
#define SHUTDOWN_FREE_BUFFERS d3_FreeRenderVertexBuffers
#endif
/* ADDRESS: GOLDDETL 0x0051fa30 */
/* ADDRESS: GOLD 0x005316c0 */
/* ADDRESS: GOLDDE 0x00531690 */
void main_ShutdownSubsystems(void)
{
	main_WindowActivated = 0;
	d2_SuppressOverlay = 1;
	d2_ShutdownOverlayState();
	io_SaveIniSettings();
	vfs_ShutdownResources();
	d3_SelectSceneContext(0, 1);
	SHUTDOWN_FREE_BUFFERS();
	d3_Shutdown();
#if !defined(REBREW_GOLD)
	d3_ReleaseGraphicsInterfaces();
#endif
	io_ShutdownInput();
}
#undef SHUTDOWN_FREE_BUFFERS

/* The inventory entry also holds two more functions:
 * 0x538220 (47 bytes) and the window procedure at 0x538250. */
/* ADDRESS: GOLDTL 0x005381a0 */
/* ADDRESS: GOLDDETL 0x0051fa70 */
/* ADDRESS: GOLDDE 0x005316d0 */
void main_ShutdownGameModules(void)
{
	io_SaveIniSettings();
	gm_FreeHeadIconTable();
	main_ReleasePreloadedSampleBanks();
	evt_ShutdownScripts();
	main_CloseFrameRateTimer();
	if (d3snd_SoundEnabled != 0) {
		d3snd_Shutdown();
		d3snd_FreeSoundSources();
	}
	if (msx_MusicEnabled != 0) {
		msx_ShutdownDrivers();
	}
	if (d3snd_SoundEnabled != 0) {
		msx_ShutdownAIL();
		d3sndw_Shutdown();
	}
	io_SaveMessageFilterMask();
	txt_ReleaseTextBanks();
	gm_CleanupAllEntities();
	ls_FreeProdSettings();
	ahm_FreeAlchemyPrototypes();
	gm_FreeHistoricalTable();
	d3_DestroySceneSlotObjects();
	ch_ShutdownCharacters();
	cm_InitCommandQueuePool();
}

/* ADDRESS: GOLDTL 0x00538220 */
/* ADDRESS: GOLD 0x00531780 */
/* ADDRESS: GOLDDETL 0x0051faf0 */
/* ADDRESS: GOLDDE 0x00531750 */
void main_ShutdownEngine(void)
{
	main_ShutdownGameModules();
	main_ShutdownSubsystems();
	main_ShutdownClientSubsystems();
	main_DestroyGameWindow();
	if (*(int*) &main_IsWindowsNT != 0) {
		return;
	}
	if (*(int*) &main_ScreensaverWasActive == 0) {
		return;
	}
	main_SetScreensaverActive((void*) 1);
}

#if defined(REBREW_GOLDDETL)
/* The linker folded the two equal functions of the German T&L client into this one. */
#define d2_ReleaseQuadVertexBufferThunk d2_DestroyQuadVertexBuffer
#endif

#define WM_PRIVATE_7E7 0x7e7
#define WM_MOUSEHWHEEL_VALUE 0x20a
/* This SDK's winuser.h still has the Win16 value for WM_GETMINMAXINFO (0x24);
 * the reference binary switches on 0x14. */
#define WM_GETMINMAXINFO_VALUE 0x14
#define D3DERR_DEVICELOST_VALUE 0x88760869

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005317b0 */
/* ADDRESS: GOLDTL 0x00538250 */
/* ADDRESS: GOLDDETL 0x0051fb20 */
/* ADDRESS: GOLDDE 0x00531780 */
LRESULT CALLBACK main_WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int active;

	switch (uMsg) {
	case WM_DESTROY:
	case WM_CLOSE:
		PostQuitMessage(0);
		return 0;
	case WM_PAINT:
		ValidateRect(hWnd, 0);
		return 0;
	case WM_GETMINMAXINFO_VALUE:
		ValidateRect(hWnd, 0);
		if (d2_ScreenSurface == 0) {
			return 1;
		}
		if (d2_GoldUiDrawingSurface == 0) {
			return 1;
		}
		d2_BlitSurfaceToSurface(
			0,
			0,
			((int*) d2_ScreenSurface)[1],
			((int*) d2_ScreenSurface)[2],
			(int) d2_GoldUiDrawingSurface,
			0,
			0,
			d2_ScreenSurface
		);
		return 1;
	case WM_ACTIVATEAPP:
		if (wParam != 0) {
			if (main_WindowMinimized == 0) {
				goto exit0;
			}
			if (main_WindowActivated == 0) {
				goto cleared;
			}
			while (!dd_RestoreAllSurfacesIfActive()) {
			}
			while (d3_HardwareRendering && !main_ReturnTrue8000()) {
			}
			d2_FlushDirtyRects();
			if (d2_LockSurface((char*) d2_ScreenSurface)) {
				d2_BlitSurfaceToSurface(
					0,
					0,
					((int*) d2_ScreenSurface)[1],
					((int*) d2_ScreenSurface)[2],
					(int) d2_GoldUiDrawingSurface,
					0,
					0,
					d2_ScreenSurface
				);
				d2_RenderAllElements();
				d2_UnlockSurface((void*) d2_ScreenSurface);
				dd_PresentDrawingBuffer();
				d2_BlitSurfaceToSurface(
					0,
					0,
					((int*) d2_ScreenSurface)[1],
					((int*) d2_ScreenSurface)[2],
					(int) d2_GoldUiDrawingSurface,
					0,
					0,
					d2_ScreenSurface
				);
			}
			tb_TimerPaused = 0;
			msx_ReacquireAllWaveDrivers((int) hWnd, WM_PRIVATE_7E7);
			io_AcquireKeyboard(1);
			io_AcquireMouse(1);
		cleared:
			main_WindowMinimized = 0;
			return 0;
		}
		if (main_WindowMinimized == 1) {
			goto exit0;
		}
		active = main_WindowActivated;
		main_WindowMinimized = 1;
		if (active) {
			io_AcquireKeyboard(0);
			io_AcquireMouse(0);
			msx_ReleaseAllDrivers();
			tb_TimerPaused = 1;
		}
		SetWindowPos(hWnd, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
		return 0;
	case WM_MOUSEHWHEEL_VALUE:
		ValidateRect(hWnd, 0);
		return 1;
	case WM_POWERBROADCAST:
		if (wParam == 0) {
			return 0x424D5144;
		}
	default:
		return DefWindowProcA(hWnd, uMsg, wParam, lParam);
	case WM_PRIVATE_7E7:
		msx_ReacquireWaveDriver((int*) wParam, (int) hWnd, WM_PRIVATE_7E7);
		goto exit0;
	}
exit0:
	return 0;
}
#else
LRESULT CALLBACK main_WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int hr;
	int active;

	switch (uMsg) {
	case WM_DESTROY:
	case WM_CLOSE:
		PostQuitMessage(0);
		return 0;
	case WM_PAINT:
		ValidateRect(hWnd, 0);
		return 0;
	case WM_GETMINMAXINFO_VALUE:
		ValidateRect(hWnd, 0);
		if (d2_ScreenSurface) {
			d2_ClearSurface(d2_ScreenSurface);
		}
		return 1;
	case WM_ACTIVATEAPP:
		/* The two guard exits share one `return 0` epilogue in the target (0x538414) and the
		 * flag-clear exits share another (0x538386); gotos share the blocks directly instead of
		 * tail-merging or duplicating them. */
		if (wParam != 0) {
			if (!main_WindowMinimized) {
				goto exit0;
			}
			if (!main_WindowActivated) {
				goto cleared;
			}
			hr = d3_TestCooperativeLevel();
			if (hr == E_FAIL) {
				goto resume;
			}
			hr = d3_TestCooperativeLevel();
			if (hr == 0) {
				goto resume;
			}
			hr = d3_TestCooperativeLevel();
			if (hr == (int) D3DERR_DEVICELOST_VALUE) {
				goto teardown;
			}
			do {
				Sleep(250);
				hr = d3_TestCooperativeLevel();
			} while (hr != (int) D3DERR_DEVICELOST_VALUE);
		teardown:
			d3_ReleaseRenderVertexBuffers();
			d3_ReleaseBackBuffer();
			d2_OnLostRenderToSurface();
			d2_ReleaseQuadVertexBufferThunk();
			d3_ResetDeviceObjects();
			d2_RebuildQuadVertexBuffer();
			d2_ResetRenderToSurface();
			d3_AcquireBackBuffer();
			d3_CreateRenderVertexBuffers();
		resume:
			tb_TimerPaused = 0;
			msx_ReacquireAllWaveDrivers((int) hWnd, WM_PRIVATE_7E7);
			io_AcquireKeyboard(1);
			io_AcquireMouse(1);
		cleared:
			main_WindowMinimized = 0;
			return 0;
		}
		if (main_WindowMinimized == 1) {
			goto exit0;
		}
		active = main_WindowActivated;
		main_WindowMinimized = 1;
		if (active) {
			io_AcquireKeyboard(0);
			io_AcquireMouse(0);
			msx_ReleaseAllDrivers();
			tb_TimerPaused = 1;
		}
		/* HWND_BOTTOM (1), not HWND_TOP: the reference pushes the live
		 * `mov esi,1` value from the flag stores. */
		SetWindowPos(hWnd, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
		return 0;
	case WM_MOUSEHWHEEL_VALUE:
		ValidateRect(hWnd, 0);
		return 1;
	case WM_POWERBROADCAST:
		if (wParam == 0) {
			return 0x424D5144;
		}
	default:
		return DefWindowProcA(hWnd, uMsg, wParam, lParam);
	case WM_PRIVATE_7E7:
		msx_ReacquireWaveDriver((int*) wParam, (int) hWnd, WM_PRIVATE_7E7);
		goto exit0;
	}
exit0:
	return 0;
}
#endif

void d2_ShowEndRoundDialog(void)
{
	int h;
	int q;

	h = d2_LoadForm(0, 0, "Runde beenden");
	q = 0;
	d2_CenterDialogWindows(h);
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == 2) {
				q = 1;
			}
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowEndRoundDialog, 0x67fff) != 0);
	d2_DestroyForm(h);
	if (q != 0) {
		main_RoundEndRequested = 1;
		main_ExitToFrameHandler((void*) main_RunGameLoop);
	}
}

/* ADDRESS: GOLDDETL 0x0051fd50 */
/* ADDRESS: GOLDDE 0x00531a00 */
void main_FormatGameVersion(char* out)
{
	char sep[2] = " ";
	char months[12][4] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
	char tok[3][0x10];
	char date[0x100];
	char* p;
	int i;

#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
	strcpy(date, "Oct  1 2003");
#elif defined(REBREW_GOLD)
	strcpy(date, "Jan  8 2004");
#else
	strcpy(date, "Jan  9 2004");
#endif
	i = 0;
	p = strtok(date, sep);
	while (p != 0) {
		strcpy(tok[i++], p);
		p = strtok(0, sep);
	}
	for (i = 0; i < 12; i++) {
		if (strcmp(tok[0], months[i]) == 0) {
			break;
		}
	}
	/* The German builds have no language switch here. */
#ifdef REBREW_GOLDDE
	sprintf(out, "Europa 1400 - Gold Edition - 2.06");
#elif defined(REBREW_GOLDDETL)
	sprintf(out, "Die Gilde - Gold Edition - 2.06");
#else
	if (main_GetLanguage() == 1) {
		sprintf(out, "Europa 1400 - Gold Edition - 2.06");
	}
	else {
		sprintf(out, "Die Gilde - Gold Edition - 2.06");
	}
#endif
}

/* ADDRESS: GOLDDETL 0x0051fea0 */
/* ADDRESS: GOLDDE 0x00531b50 */
int main_CheckExistingInstance(void** mutexOut)
{
	void* mutex;

	mutex = CreateMutexA(0, 1, "Die Gilde");
	if (mutex != 0) {
		*mutexOut = mutex;
		return GetLastError() == 0xb7;
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x005386b0 */
BOOL CloseHandleThunk(HANDLE h)
{
	return CloseHandle(h);
}

/* ADDRESS: GOLDDETL 0x0051fed0 */
/* ADDRESS: GOLD 0x00531be0 */
/* ADDRESS: GOLDDE 0x00531b80 */
int main_SetScreensaverActive(void* p)
{
	return SystemParametersInfoA(0x11, (UINT) p, 0, 2);
}

/* ADDRESS: GOLDDETL 0x0051fef0 */
int main_IsScreensaverActive(void)
{
	int v;

	v = 0;
	SystemParametersInfoA(0x10, 0, &v, 0);
	return v;
}

#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00538700 */
void main_NoopCrashCallback(void)
{
}
#endif

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define main_NoopCrashCallback d2_NoOp
#endif

/* ADDRESS: GOLD 0x00531c00 */
/* ADDRESS: GOLDTL 0x00538710 */
/* ADDRESS: GOLDDETL 0x0051ff10 */
/* ADDRESS: GOLDDE 0x00531ba0 */
int main_InitRuntime(void)
{
	char path[0x104];

	InitializeLogAndErrorHandler(
		(void*) main_ShutdownEngine,
		(void*) main_NoopCrashCallback,
		(int) main_GameWindow,
		0x10
	);
	m_init(0xbb80);
	tr_AllocTraceBuffer(0x80);
	sprintf(path, "%sgamedata\\Screenshots", main_GfxPath);
	CreateDirectoryA(path, 0);
	vfs_init(main_GfxPath, 0);
	tb_StartTimer(0xe, 0);
	return 1;
}

#if defined(REBREW_GOLD)
#undef main_NoopCrashCallback
#endif

/* ADDRESS: GOLDDETL 0x0051ff90 */
/* ADDRESS: GOLD 0x00531c80 */
/* ADDRESS: GOLDDE 0x00531c20 */
void main_ShutdownClientSubsystems(void)
{
	tb_ShutdownTimer();
	vfs_exit(1);
	tr_FreeStartupBuffer();
	m_ShutdownAllocator();
	ShutdownClientLogAndErrorHandler();
	ShutdownVideo();
}

/* ADDRESS: GOLDTL 0x005387c0 */
/* ADDRESS: GOLDDETL 0x0051ffc0 */
int d3_SelectDisplayMode(int count, char* list)
{
	int ids[5];
	int* p;
	int i;
	int found;

	found = -1;
	ids[0] = 0x17;
	ids[1] = 0x18;
	ids[2] = 0x19;
	ids[3] = 0x1a;
	ids[4] = 0;
	for (p = ids; *p != 0; p++) {
		for (i = 0; i < count; i++) {
			if (*(int*) (list + i * 0x10) == main_ScreenWidth && *(int*) (list + i * 0x10 + 4) == main_ScreenHeight) {
				if (found == -1) {
					found = i;
				}
				if (*p == *(int*) (list + i * 0x10 + 0xc)) {
					return i;
				}
			}
		}
	}
	return found;
}

#if defined(REBREW_GOLD)
/* Creates the game window and the DirectDraw device in the first supported
 * display mode, then opens the renderer, the input devices and the gfx file. */
/* ADDRESS: GOLD 0x00531cb0 */
/* ADDRESS: GOLDDE 0x00531c50 */
int main_CreateGameWindowAndDevice(int mode)
{
	D3_WINDOW_GFX_CONFIG g = {0, 0, 0x10, 1,    1,     0,      0x10000, 0x1000, 600,  8,        0x10,   0,
							  0, 0, 0,    0x20, 0x284, 456.0f, 78.0f,   50.0f,  4.0f, 12000.0f, 512.0f, 0.0f};
	RECT work;
	RECT rc;
	char text[MAX_PATH];
	int style;
	int exstyle;
	int dx;
	int dy;
	int w;
	int h;
	int mode_missing;

	io_LoadIniSettings();
	if (dd_EnumerateDisplayModes(mode, 0x10, main_GameWindow, *(int*) main_AppInstance) &&
		(dd_HasMode800x600 || dd_HasMode1024x768 || dd_HasMode1152x864)) {
		mode_missing = 0;
		if (main_ResolutionIndex == 0) {
			if (!dd_HasMode800x600) {
				mode_missing = 1;
			}
		}
		else if (main_ResolutionIndex == 1) {
			if (!dd_HasMode1024x768) {
				mode_missing = 1;
			}
		}
		else if (main_ResolutionIndex == 2) {
			if (!dd_HasMode1152x864) {
				mode_missing = 1;
			}
		}
		if (mode_missing) {
			if (dd_HasMode800x600) {
				main_ResolutionIndex = 0;
			}
			else if (dd_HasMode1024x768) {
				main_ResolutionIndex = 1;
			}
			else if (dd_HasMode1152x864) {
				main_ResolutionIndex = 2;
			}
			main_ScreenWidth = main_ScreenSizes[main_ResolutionIndex].width;
			main_ScreenHeight = main_ScreenSizes[main_ResolutionIndex].height;
		}
		d3_ViewportLeft_2 = 0;
		d3_ViewportTop_2 = 0;
		d3_ViewportRight_2 = main_ScreenWidth - 0x6a;
		d3_ViewportBottom_2 = main_ScreenHeight;
		SystemParametersInfoA(0x30, 0, &work, 0);
		w = work.right - work.left;
		h = work.bottom - work.top;
		rc.left = 0;
		rc.top = 0;
		rc.right = main_ScreenWidth;
		rc.bottom = main_ScreenHeight;
		exstyle = GetWindowLongA(main_GameWindow, -0x14);
		style = GetWindowLongA(main_GameWindow, -0x10);
		if (AdjustWindowRectEx(&rc, style, 0, exstyle)) {
			dx = rc.right - rc.left;
			dy = rc.bottom - rc.top;
		}
		if (mode == 3 || mode == 4) {
			SetWindowPos(main_GameWindow, HWND_TOPMOST, abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
		}
		else {
			SetWindowPos(main_GameWindow, HWND_TOP, abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
		}
		main_PumpWindowMessages();
		g.x = main_ScreenWidth;
		g.y = main_ScreenHeight;
		g.width = main_ScreenWidth;
		g.height = main_ScreenHeight;
		g.bpp = 0x10;
		g.mode = mode;
		g.use_d3d = 1;
		g.f_14 = 0;
		g.view_width = 0.0f;
		g.view_height = 0.0f;
		g.f_30 = 1;
		g.f_34 = 0;
		g.f_38 = 0;
		g.texture_divider = main_IniTextureDivider;
		g.shadow_bpp = 0x20;
		g.hicolor_texture_count = 4;
		g.f_28 = 0x20;
		g.texture_format = 0x31545844;
		g.poly_count = 0xfa00;
		g.texture_count = 0x1000;
		g.f_20 = 0;
		g.near_plane = 4.0f;
		g.far_plane = 12000.0f;
		d3_ModelDetailMode = 2;
		g.focal_length = 512.0 / (640.0 / (double) (unsigned int) main_ScreenWidth);
		((unsigned char*) d3_DefaultRenderStateFlags)[1] =
			(((unsigned char*) d3_DefaultRenderStateFlags)[1] & 0xf9) | 1;
		if (d3_Init(&g, main_GameWindow, *(int*) main_AppInstance)) {
			d3_CreateSceneCameras();
			while (ShowCursor(0) > 0)
				;
			if (g.mode == 3) {
				io_InitDirectInput(main_GameWindow, *(int*) main_AppInstance, 1);
				io_SetMouseSensitivity(0x50);
			}
			else {
				io_InitDirectInput(main_GameWindow, *(int*) main_AppInstance, 6);
			}
			gm_ApplyGameSettings();
			d3_SetTextureRootPath((int) "textures/");
			strcpy(d3_AnimationBaseDir, "animations/");
			d3_SetAnimDir((int) "objects/");
			strcpy(d3_GroupsPath, "groups/");
			strcpy(evt_ScriptPath, "scripts/");
			sprintf(d2_FormsPath, "forms\\");
			d3_ApplyGraphicsOptions();
			sprintf(text, "gilde_add_on_%s.gfx", main_IniLanguage);
			if (d2_Open((int) main_GameWindow, main_ScreenWidth, main_ScreenHeight, main_GamePath, text)) {
				d2_MainHwnd = (int) main_GameWindow;
				io_MouseRightBound = d2_ViewportWidth - 8;
				io_MouseBottomBound = d2_ScreenHeight;
				d2_InitOverlayState();
				main_PumpWindowMessages();
				return 1;
			}
		}
	}
	return 0;
}
#else
/* Creates the game window and the D3D8.1 device: work-area sizing, window
 * style round-trip, render-state defaults and the gfx file list. */
/* ADDRESS: GOLDTL 0x00538850 */
/* ADDRESS: GOLDDETL 0x00520050 */
int main_CreateGameWindowAndDevice(int topmost)
{
	D3_WINDOW_GFX_CONFIG g;
	RECT work;
	RECT rc;
	char text[MAX_PATH];
	int style;
	int exstyle;
	int dx;
	int dy;
	int w;
	int h;

	g.w2 = 0;
	g.h2 = 0;
	g.fmt = 0x10;
	g.count = 1;
	g.ms = 1;
	g.swap = 0x4000;
	g.depth = 0x1000;
	g.flags = 8;
	g.refresh = 0x18;
	g.dxt = 0;
	g.a50 = 0;
	g.a54 = 0;
	g.a58 = 0;
	g.a5c = 0;
	g.a60 = 0x20;
	g.x = 0.0f;
	g.y = 0.0f;
	g.a6c = 0.0f;
	g.a70 = 0.0f;
	g.f74 = 4.0f;
	g.f78 = 12000.0f;
	g.f7c = 640.0f;
	dx = 0;
	dy = 0;
	io_LoadIniSettings();
	d3_ViewportLeft_2 = 0;
	d3_ViewportTop_2 = 0;
	d3_ViewportRight_2 = main_ScreenWidth - 0x6a;
	d3_ViewportBottom_2 = main_ScreenHeight;
	SystemParametersInfoA(0x30, 0, &work, 0);
	w = work.right - work.left;
	h = work.bottom - work.top;
	rc.left = 0;
	rc.top = 0;
	rc.right = main_ScreenWidth;
	rc.bottom = main_ScreenHeight;
	exstyle = GetWindowLongA((HWND) main_GameWindow, -0x14);
	style = GetWindowLongA((HWND) main_GameWindow, -0x10);
	if (AdjustWindowRectEx(&rc, style, 0, exstyle)) {
		dx = rc.right - rc.left;
		dy = rc.bottom - rc.top;
	}
	if (topmost != 0) {
		SetWindowPos((HWND) main_GameWindow, HWND_TOP, abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
	}
	else {
		SetWindowPos((HWND) main_GameWindow, HWND_TOPMOST, abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
	}
	main_PumpWindowMessages();
	g.x = main_ScreenWidth;
	g.y = main_ScreenHeight;
	g.w2 = main_ScreenWidth;
	g.ms = (topmost == 1);
	g.h2 = main_ScreenHeight;
	g.a5c = main_IniTextureDivider;
	g.fmt = 0x10;
	g.count = 0;
	g.a6c = 0.0f;
	g.a70 = 0.0f;
	g.a50 = 1;
	g.a54 = 0;
	g.a58 = 0;
	g.a60 = 0x20;
	g.flags = 8;
	g.dxt = 0x31545844;
	g.swap = 0xfa00;
	g.depth = 0x1000;
	g.refresh = 0x20;
	g.f74 = 4.0f;
	g.f78 = 12000.0f;
	d3_ModelDetailMode = 2;
	g.f7c = (512.0 / (640.0 / (double) (unsigned int) main_ScreenWidth));
	d3_EnumerateDisplayAdapters(main_ScreenWidth, main_ScreenHeight, topmost == 1);
	if (!d3_CreateGraphicsDevice((HWND) main_GameWindow, (void*) d3_SelectDisplayMode, topmost == 1, 1)) {
		ReportMessage("D3D8.1 failed!");
		d3_ClearDisplayAdapterList();
		m_ShutdownAllocator();
		ShutdownClientLogAndErrorHandler();
		return 0;
	}
	d3_ClearDisplayAdapterList();
	if (!d3_Init(&g, (HWND) main_GameWindow, main_Instance)) {
		return 0;
	}
	d3_CreateSceneCameras();
	while (ShowCursor(0) > 0)
		;
	if (topmost == 0) {
		if (main_IsWindowsNT == 0) {
			main_ScreensaverWasActive = main_IsScreensaverActive();
			if (main_ScreensaverWasActive != 0) {
				main_SetScreensaverActive((void*) 0);
			}
		}
		io_InitDirectInput((HWND) main_GameWindow, main_Instance, 1);
		io_SetMouseSensitivity(0x50);
	}
	else {
		io_InitDirectInput((HWND) main_GameWindow, main_Instance, 6);
	}
	gm_ApplyGameSettings();
	d3_SetTextureRootPath((int) "textures/");
	strcpy(d3_AnimationBaseDir, "animations/");
	d3_SetObjectBasePath((int) "objects/");
	strcpy(d3_GroupsPath, "groups/");
	strcpy(evt_ScriptPath, "scripts/");
	sprintf(d2_FormsPath, "forms\\");
	d3_ApplyGraphicsOptions();
	sprintf(text, "gilde_add_on_%s.gfx", main_IniLanguage);
	if (!d2_Open((int) main_GameWindow, main_ScreenWidth, main_ScreenHeight, main_GamePath, text)) {
		return 0;
	}
	d2_MainHwnd = (int) main_GameWindow;
	io_MouseRightBound = d2_ViewportWidth - 8;
	io_MouseBottomBound = d2_ScreenHeight;
	d2_InitOverlayState();
	main_PumpWindowMessages();
	return 1;
}
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005321c0 */
/* ADDRESS: GOLDDE 0x00532160 */
int main_OpenEngine(void)
{
	char ini[0x104];
	char path[0x104];
	int n;
	int screen;
	unsigned char* fade;

	d2_SuppressOverlay = 1;
	if (main_SoundEnabledInitFlag != 0) {
		sprintf(path, "%s%s", main_GamePath, "die_gilde_add_on_text.def");
		txt_CompileTextResources(path, 0);
	}
	else {
		sprintf(path, "%s%s", main_GamePath, "die_gilde_add_on_text.def");
		if (txt_LoadTextDefinitionList(path) == 0) {
			ReportMessage("main_OpenEngine(): could not open txt-engine!");
		}
	}
	txt_ResetHistoryTextBanks();
	d2_ClearScreen();
	screen = d2_LoadForm(0, 0, "Misc\\Loading_main");
	d2_CenterWindowAxes(g_fb1024[screen].image, 3);
	d2_PositionControl(
		0,
		d2_ScreenHeight - d2_Windows[g_fb1024[screen].window].height - 0x30,
		d2_Windows[g_fb1024[screen].window].id
	);
	d2_CenterWindowAxes(g_fb1024[screen].window, 1);
#if defined(REBREW_GOLDDE)
	io_AppendText("$ADie Gilde - Gold Edition - Version 2.05$X");
#else
	io_AppendText((char*) 0x73, g_75e760);
#endif
	nt_ConnectTcp(0, 0);
	cm_ResetCommandQueue();
	main_ClearStartupBuffer();
	sprintf(path, "%sdata\\", main_GamePath);
	gm_InitGameData(path);
	gm_ResetSlot170Table();
	init_LoadCharacterNames();
	ls_FreeProdSettings();
	eval_ObjektPreis2Credits(0x1d5, 100);
	eval_ObjektPreis2Credits(0x1d7, 100);
	eval_ObjektPreis2Credits(0x1d4, 100);
	eval_ObjektPreis2Credits(0x1da, 100);
	eval_ObjektPreis2Credits(0x1d9, 100);
	eval_ObjektPreis2Credits(0x1d6, 100);
	eval_ObjektPreis2Credits(0x1d8, 100);
	if (d3snd_SoundEnabled != 0) {
		msx_InitAIL();
		if (sb_Init(10000000, 0x30, 2, 0x10, 44100) != 0) {
			d3snd_SoundEnabled = 0;
			msx_MusicEnabled = 0;
		}
		d3snd_InitSoundSources(0x40);
		d3sndw_Init(0x30);
		sprintf(path, "%ssfx\\", main_GamePath);
		sb_SetSampleBasePath(path);
		d3snd_SystemSampleBank = (char*) sb_LoadSampleBank("system.sbf", 0);
		sprintf(ini, "%s\\include_sfx.ini", main_IniDirPath);
		main_PreloadSound(ini);
	}
	if (msx_MusicEnabled != 0) {
		msx_InitDrivers(2, 0x10, 44100);
		sprintf(path, "%smsx\\", main_GamePath);
		SetTrackPath(path);
	}
	msx_ApplyAudioSettings();
	main_InitFrameRateTimer();
	d3_ResetSceneContextIndices();
	ch_InitActionQueue();
	d3_InitSnowMipMaps();
	ai_InitGoodsAndContext();
	ahm_ReloadAlchemyPrototypes(ahm_ReloadProtoParam_2);
	if (ahm_ReloadProtoFlag != 0) {
		hmt_CreateBinaryFile();
	}
	ahm_ReloadProtoFlag = 0;
	gm_LoadHistoricalTable();
	cut_InitCombatActionWeights();
	d2_DestroyForm(screen);
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 1);
	while ((*fade & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_ReleaseOverlaySprite(fade);
	n = 0x8c;
	/*
	 * The reference zero-fills with the hand-written block-fill prelude no
	 * msvc6 C spelling emits (archived docs/codegen-walls.md 6b).
	 */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (&d2_MenuPlayerSetup);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, offset d2_MenuPlayerSetup ; edi = destination
		mov ebx, n                         ; ebx = byte count
		xor eax, eax                       ; fill value 0
		lea ecx, [edi+edi*2]               ; ecx = 3 * destination
		and ecx, 3                         ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                       ; bytes left after the head
		jle short L1                       ; too short for the aligned path: do it all bytewise
		rep stosb                          ; fill one byte at a time
		mov ecx, ebx                       ; ecx = bytes after the head
		and ebx, 3                         ; ebx = tail bytes
		shr ecx, 2                         ; ecx = whole dwords
		rep stosd                          ; fill four bytes at a time
	L1:
		add ecx, ebx                       ; ecx = remaining bytes
		rep stosb                          ; fill one byte at a time
	}
	/* clang-format on */
#endif
	main_WindowActivated = 1;
	evt_InitScriptEngine();
	evt_RegisterCoreCommands();
	evt_RegisterSceneCommands();
	ch_RegisterScriptCommands();
	evt_RegisterSoundCommands();
	d3e_EventHandlerResolver = (int) evt_GetLoadAndRunGfxScriptFunc;
	d3_AnimCacheBudget = 0x400000;
	gm_ApplyGameSettings();
	main_PumpWindowMessages();
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00538d00 */
/* ADDRESS: GOLDDETL 0x00520500 */
int main_OpenEngine(void)
{
	char ini[0x104];
	char path[0x104];
	int n;
	int screen;
	unsigned char* fade;

	d2_SuppressOverlay = 1;
	if (main_SoundEnabledInitFlag != 0) {
		sprintf(path, "%s%s", main_GamePath, "die_gilde_add_on_text.def");
		txt_OpenText(path, 0);
	}
	else {
		sprintf(path, "%s%s", main_GamePath, "die_gilde_add_on_text.def");
		if (txt_LoadTextFileDefinition(path) == 0) {
			ReportMessage("main_OpenEngine(): could not open txt-engine!");
		}
	}
	txt_ResetHistoryTextBanks();
	d2_ClearScreen();
	screen = d2_LoadForm(0, 0, "Misc\\Loading_main");
	d2_PositionWindow(((Screen*) d2_FormPageWindows)[screen].image, 3);
	d2_PositionControl(
		0,
		d2_ScreenHeight - ((D2_WIN*) d2_Windows)[((Screen*) d2_FormPageWindows)[screen].window].height - 0x30,
		((D2_WIN*) d2_Windows)[((Screen*) d2_FormPageWindows)[screen].window].slot
	);
	d2_PositionWindow(((Screen*) d2_FormPageWindows)[screen].window, 1);
#if defined(REBREW_GOLDDETL)
	io_AppendText("$ADie Gilde - Gold Edition - Version 2.05$X");
#else
	io_AppendText((char*) 0x73, g_7e25a0);
#endif
	nt_ConnectTcp(0, 0);
	cm_ResetCommandQueue();
	main_ClearStartupBuffer();
	sprintf(path, "%sdata\\", main_GamePath);
	gm_InitGameData(path);
	gm_ResetSlot170Table();
	init_LoadCharacterNames();
	ls_FreeProdSettings();
	eval_ObjektPreis2Credits(0x1d5, 100);
	eval_ObjektPreis2Credits(0x1d7, 100);
	eval_ObjektPreis2Credits(0x1d4, 100);
	eval_ObjektPreis2Credits(0x1da, 100);
	eval_ObjektPreis2Credits(0x1d9, 100);
	eval_ObjektPreis2Credits(0x1d6, 100);
	eval_ObjektPreis2Credits(0x1d8, 100);
	if (d3snd_SoundEnabled != 0) {
		msx_InitAIL();
		if (sb_Init(10000000, 0x30, 2, 0x10, 44100) != 0) {
			d3snd_SoundEnabled = 0;
			msx_MusicEnabled = 0;
		}
		d3snd_InitSources(0x40);
		d3sndw_Init(0x30);
		sprintf(path, "%ssfx\\", main_GamePath);
		sb_SetSampleBasePath(path);
		(*(int*) &d3snd_SystemSampleBank) = sb_LoadSampleBank("system.sbf", 0);
		sprintf(ini, "%s\\include_sfx.ini", main_IniDirPath);
		main_PreloadSound(ini);
	}
	if (msx_MusicEnabled != 0) {
		msx_InitDrivers(2, 0x10, 44100);
		sprintf(path, "%smsx\\", main_GamePath);
		SetTrackPath(path);
	}
	msx_ApplyAudioSettings();
	main_InitFrameProfile();
	d3_ResetSceneContextIndices();
	ch_InitActionQueue();
	d3_InitRenderVertexBuffers();
	ai_InitContextAndGoodsLists();
	ahm_ReloadAlchemyPrototypes(ahm_ReloadProtoParam);
	if (ahm_ReloadProtoFlag != 0) {
		hmt_CreateBinaryFile();
	}
	ahm_ReloadProtoFlag = 0;
	gm_LoadHistoricalTable();
	cut_InitCombatActionWeights();
	d2_DestroyForm(screen);
	fade = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 1);
	while ((*fade & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_ReleaseOverlaySprite(fade);
	n = 0x8c;
	/*
	 * The reference zero-fills with the hand-written block-fill prelude no
	 * msvc6 C spelling emits (archived docs/codegen-walls.md 6b).
	 */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (&d2_MenuPlayerSetup);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, offset d2_MenuPlayerSetup ; edi = destination
		mov ebx, n                         ; ebx = byte count
		xor eax, eax                       ; fill value 0
		lea ecx, [edi+edi*2]               ; ecx = 3 * destination
		and ecx, 3                         ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                       ; bytes left after the head
		jle short L1                       ; too short for the aligned path: do it all bytewise
		rep stosb                          ; fill one byte at a time
		mov ecx, ebx                       ; ecx = bytes after the head
		and ebx, 3                         ; ebx = tail bytes
		shr ecx, 2                         ; ecx = whole dwords
		rep stosd                          ; fill four bytes at a time
	L1:
		add ecx, ebx                       ; ecx = remaining bytes
		rep stosb                          ; fill one byte at a time
	}
	/* clang-format on */
#endif
	(*(unsigned char*) &main_WindowActivated) = 1;
	evt_InitScriptEngine();
	evt_RegisterCoreCommands();
	evt_RegisterSceneCommands();
	ch_RegisterScriptCommands();
	evt_RegisterSoundCommands();
	d3e_EventHandlerResolver = (int) evt_GetLoadAndRunGfxScriptFunc;
	(*(int*) &d3_AnimCacheBudget) = 0x400000;
	gm_ApplyGameSettings();
	main_PumpWindowMessages();
	return 1;
}
#endif

#if defined(REBREW_GOLD)
#define g_7e25a0 ((char*) main_GameVersionText)
#define WINDOW_FULLSCREEN_MODE 3
#else
#define WINDOW_FULLSCREEN_MODE 0
#endif
/* ADDRESS: GOLDDETL 0x00520890 */
/* ADDRESS: GOLD 0x00532560 */
/* ADDRESS: GOLDDE 0x005324f0 */
int main_CreateWindow(HINSTANCE inst, int unused, int windowed)
{
	RECT work;
	WNDCLASSA wc;
	RECT client;
	char title[0x80];
	DWORD style;
	DWORD ex_style;
	int w;
	int h;
	int nw;
	int nh;

	memset(&wc, 0, sizeof(wc));
	wc.style = 0;
	wc.lpfnWndProc = main_WindowProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = inst;
	wc.hIcon = LoadIconA(inst, MAKEINTRESOURCE(0x65));
	wc.hCursor = LoadCursorA(0, IDC_ARROW);
	wc.hbrBackground = (HBRUSH) GetStockObject(BLACK_BRUSH);
	wc.lpszMenuName = 0;
	wc.lpszClassName = "Die Gilde";
	if (RegisterClassA(&wc) == 0) {
		return 0;
	}
	main_FormatGameVersion(g_7e25a0);
	sprintf(title, " %s", g_7e25a0);
	SystemParametersInfoA(SPI_GETWORKAREA, 0, &work, 0);
	w = work.right - work.left;
	h = work.bottom - work.top;
	if (windowed == WINDOW_FULLSCREEN_MODE) {
		style = WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN;
		ex_style = WS_EX_TOPMOST;
		work.top = 0;
		work.left = 0;
		w = work.right;
		h = work.bottom;
	}
	else {
		style = WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
		ex_style = 0;
	}
	main_GameWindow = CreateWindowExA(ex_style, "Die Gilde", title, style, work.left, work.top, w, h, 0, 0, inst, 0);
	if (main_GameWindow == 0) {
		return 0;
	}
	ShowWindow(main_GameWindow, SW_SHOW);
	UpdateWindow(main_GameWindow);
	SetFocus(main_GameWindow);
	if (windowed != WINDOW_FULLSCREEN_MODE) {
		GetClientRect(main_GameWindow, &client);
		nw = main_ScreenWidth - client.right + w;
		nh = main_ScreenHeight - client.bottom + h;
		MoveWindow(main_GameWindow, abs(w - nw) / 2, abs(h - nh) / 2, nw, nh, TRUE);
		SetWindowPos(main_GameWindow, HWND_TOP, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
	}
	else {
		SetWindowPos(
			main_GameWindow,
			HWND_TOPMOST,
			0,
			0,
			GetSystemMetrics(SM_CXSCREEN),
			GetSystemMetrics(SM_CYSCREEN),
			0
		);
	}
	return 1;
}
#if defined(REBREW_GOLD)
#undef g_7e25a0
#endif
#undef WINDOW_FULLSCREEN_MODE

/* ADDRESS: GOLDDETL 0x00520aa0 */
/* ADDRESS: GOLD 0x00532770 */
/* ADDRESS: GOLDDE 0x00532700 */
void main_LoadCitySelectionScene(char* name, int net)
{
	char path[0x104];

	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	gm_LoadCityMap(name);
	if (net != 0) {
		sprintf(path, "%s/%s.NET", main_CitiesDataPath, name);
	}
	else {
		sprintf(path, "%s/%s.CTY", main_CitiesDataPath, name);
	}
	(*(int*) &gm_GameTime) = 0;
	(*(short*) &gm_GameTimeHour) = 6;
	gm_GameTimeMinute = 0;
	ls_SaveGame(path, "city", 2);
	gm_KillAllSpieler();
	gm_ResetAllEntities();
	gm_CleanupObjectEntities();
	d3_ClearAllSceneContexts();
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	if (main_GetLanguage() == 0) {
		d3_LoadScene("scenes/*ChooseCity.ed3", 0, 0);
	}
	else {
		d3_LoadScene("scenes/*ChooseCity_Europa.ed3", 0, 0);
	}
}

#if defined(REBREW_GOLD)
#define COUNT_ACCEPT_ACTION 0
#define COUNT_INITIAL_VALUE (*(int*) &gm_PlayerCount & 0xff)
#else
#define COUNT_ACCEPT_ACTION 2
#define COUNT_INITIAL_VALUE ((unsigned char) (*(int*) &gm_PlayerCount))
#endif
/* ADDRESS: GOLDDETL 0x00520b80 */
/* ADDRESS: GOLD 0x00532850 */
/* ADDRESS: GOLDDE 0x005327e0 */
int d2_ChoosePlayerCount(void)
{
	int result;
	int h;
	int d;
	unsigned char mode;

	result = 0;
	h = d2_LoadForm(0, 0, "Menu\\CHOOSE_PLAYERCOUNT");
	d2_CenterDialogWindows(h);
	d = d2_GetWindowListItem(h, 0, 0);
	mode = *(unsigned char*) &(*(int*) &gm_PlayerCount);
	*(unsigned char*) &(*(int*) &gm_PlayerCount) = 2;
	if (mode >= 2) {
		*(unsigned char*) &(*(int*) &gm_PlayerCount) = mode;
	}
	d2_SetElementValue(d, 2, 8, COUNT_INITIAL_VALUE);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1ab5));
	d2_SetForm(h, 2);
	io_AppendText("%s$A%s", 0x7d, 0x7e);
	while (main_RunFrameLoop((int) d2_ChoosePlayerCount, 0x24087) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == COUNT_ACCEPT_ACTION) {
			*(unsigned char*) &(*(int*) &gm_PlayerCount) = (unsigned char) d2_GetControlValue(d);
			d2_SetFormVisibility(h, 0);
			result = 1;
			d2_DialogCloseRequested = 1;
		}
	}
	if (h != -1) {
		d2_DestroyForm(h);
	}
	return result;
}
#undef COUNT_ACCEPT_ACTION
#undef COUNT_INITIAL_VALUE

#ifdef REBREW_GOLD
/* The Gold linker folded equal functions. */
#define d2_ClearBackdropResource d2_NoOp
#endif

/* ADDRESS: GOLDDETL 0x00520c90 */
/* ADDRESS: GOLDDE 0x005328f0 */
int d2_StartLocalSessionSetup(void)
{
	if (d2_ChoosePlayerCount() != 0) {
		d2_ClearBackdropResource();
		if (d2_RunChooseCityDialog(1, 1) != 0) {
			sprintf(ls_NetworkSavePath, "%s/%s.net", main_CitiesDataPath, d2_SelectedPlayerName);
			strcpy(nt_IniHostName, "127.0.0.1");
			*(int*) &gm_ClientModeFlags |= 0x10;
			nt_LocalSessionInfo.player_count = gm_PlayerCount;
			nt_LocalSessionInfo.record_size = 0x6a;
			nt_LocalSessionInfo.a = 1;
			nt_LocalSessionInfo.b = 1;
			nt_LocalSessionInfo.server_port = nt_ServerPort;
			strcpy(nt_LocalSessionInfo.player_name, d2_SelectedPlayerName);
			d2_BrowserSelectedHost.info = nt_LocalSessionInfo;
			d2_BrowserSelectedHost.slot_state = 0x3f;
			d3_SetViewport(
				d3_ViewportRight_2 - d3_ViewportLeft_2,
				d3_ViewportBottom_2 - d3_ViewportTop_2,
				d3_ViewportLeft_2,
				d3_ViewportTop_2,
				*(int*) &d3_ViewportZNear,
				*(int*) &d3_ViewportZFar,
				*(int*) &d3_ProjectionDist,
				d2_ViewportWidth,
				d2_ScreenHeight
			);
			return 1;
		}
	}
	d2_ClearSurface(d2_ScreenSurface);
	d2_SetBackdropResource(0x797);
	return 0;
}

#ifdef REBREW_GOLD
#undef d2_ClearBackdropResource
#endif

/* Loads the network savegame header and publishes the net slot record (GOLD). */
/* ADDRESS: GOLD 0x00532ae0 */
/* ADDRESS: GOLDTL 0x00539600 */
/* ADDRESS: GOLDDETL 0x00520e00 */
/* ADDRESS: GOLDDE 0x00532a70 */
int ls_LoadNetworkSaveHeader(void)
{
	char saveHeader[0xfc];
	char networkSavePath[0x104];
	void* saveStream;
	unsigned int stringIndex;
	char copiedCharacter;

	if (d2_RunLoadNetworkGameDialog()) {
		sprintf(networkSavePath, "gamedata/network/%s.SAV", ls_NetworkSavePath);
		saveStream = vfs_Tfopen(networkSavePath, "rb", vfs_RootDir);
		if (saveStream != 0) {
			ls_LoadSavegameHeader(saveStream, saveHeader);
			gm_PlayerCount = saveHeader[0x31];
			memcpy(nt_IniHostName, "127.0.0.1", 10);
			*(int*) &gm_ClientModeFlags |= 0x50;
			nt_LocalSessionInfo.player_count = gm_PlayerCount;
			nt_LocalSessionInfo.record_size = 0x6a;
			nt_LocalSessionInfo.a = 1;
			nt_LocalSessionInfo.b = 4;
			nt_LocalSessionInfo.server_port = nt_ServerPort;
			stringIndex = 0;
			do {
				copiedCharacter = saveHeader[5 + stringIndex];
				nt_LocalSessionInfo.player_name[stringIndex] = copiedCharacter;
				stringIndex++;
			} while (copiedCharacter != 0);
			stringIndex = 0;
			do {
				copiedCharacter = ls_NetworkSavePath[stringIndex];
				nt_LocalSessionInfo.rest[stringIndex] = copiedCharacter;
				stringIndex++;
			} while (copiedCharacter != 0);
			memcpy(nt_LocalSessionInfo.rest + 0x20, saveHeader + 0x78, 0x20);
			d2_BrowserSelectedHost.info = nt_LocalSessionInfo;
			memset(&lb_SavedPlayerConfig, 0, sizeof(lb_SavedPlayerConfig));
			d2_BrowserSelectedHost.slot_state = 0x7f;
			lb_SavedPlayerConfig.flags = *(int*) (saveHeader + 0x60) & 0xff;
			lb_SavedPlayerConfig.difficulty = *(int*) (saveHeader + 0x6c) & 0xff;
			stringIndex = 0;
			do {
				copiedCharacter = saveHeader[0x40 + stringIndex];
				lb_SavedPlayerConfig.first_name[stringIndex] = copiedCharacter;
				stringIndex++;
			} while (copiedCharacter != 0);
			if (*(int*) saveHeader >= 0x10054) {
				stringIndex = 0;
				do {
					copiedCharacter = saveHeader[0x50 + stringIndex];
					lb_SavedPlayerConfig.last_name[stringIndex] = copiedCharacter;
					stringIndex++;
				} while (copiedCharacter != 0);
				lb_SavedPlayerConfig.map_or_speed = *(int*) (saveHeader + 0x63) & 0xff;
				lb_SavedPlayerConfig.start_year = *(int*) (saveHeader + 0x64);
			}
			CloseVfsStream(saveStream);
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00520fc0 */
/* ADDRESS: GOLDDE 0x00532c30 */
int d2_PromptNetworkHost(void)
{
	int ok;
	char buf[0x104];
	int result;
	int h;
	int e;

	result = 0;
	GetPrivateProfileStringA("Network", "Host", "127.0.0.1", buf, 0x104, io_GameIniPath);
	h = d2_LoadForm(0, 0, "Menu\\CHOOSENETWORK_IP");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x1cae));
	d2_SetForm(h, 0);
	e = d2_GetWindowListItem(h, 0, 0);
	d2_SetElementValue(e, buf);
	d2_SetForm(h, 1);
	ok = d2_GetWindowListItem(h, 1, io_AppendText((char*) (0x1cb0)));
	while (main_RunFrameLoop((int) d2_PromptNetworkHost, 0x24087) != 0) {
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if ((d2_DialogButtonAction != -1 || io_LastKeyScancode == 0x1c) &&
			(d2_CurrentElementId == ok || io_LastKeyScancode == 0x1c)) {
			result = 1;
			strcpy(buf, (char*) d2_GetControlValue(e));
			strcpy(nt_IniHostName, buf);
			WritePrivateProfileStringA("Network", "Host", buf, io_GameIniPath);
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
	return result;
}

/*
 * Network game browser: poll the advertised sessions, build one list row per
 * compatible host (name, map, players, ping) and drive the modal dialog.
 */
#if defined(REBREW_GOLD)
#define BROWSER_CONTROL_STRIDE 0x2ec
#define BROWSER_CONTROL_FLAGS 0x4c
#define BROWSER_CONTROL_KIND 0x1c0
#define BROWSER_WINDOW_STRIDE 0x3c4
#define BROWSER_WINDOW_FONT ((int) d2_Windows + 0x26c)
#define BROWSER_RADIO_SELECTION ((int) d2_RadioGroups + 0x8)
#else
#define BROWSER_CONTROL_STRIDE 0x2f4
#define BROWSER_CONTROL_FLAGS 0x5c
#define BROWSER_CONTROL_KIND 0x1d0
#define BROWSER_WINDOW_STRIDE 0x3cc
#define BROWSER_WINDOW_FONT ((int) d2_WindowElementIdView)
#define BROWSER_RADIO_SELECTION ((int) d2_RadioGroupItems)
#endif

/* One announced session, as nt_ListenForServerAnnouncements fills it. */
typedef struct BrowserHost {
	char address[0x16];         /* 0x00 */
	char name[0x20];            /* 0x16 */
	unsigned char player_limit; /* 0x36 */
	unsigned char player_count; /* 0x37 */
	char pad_38[2];             /* 0x38 */
	char save_name[0x20];       /* 0x3a */
	char player_ids[0x22];      /* 0x5a: unaligned ints */
	int size;                   /* 0x7c */
} BrowserHost;

/* The savegame header fields the browser reads. */
typedef struct BrowserSaveHeader {
	int version;                /* 0x00 */
	char pad_04[0x2d];          /* 0x04 */
	unsigned char player_count; /* 0x31 */
	char pad_32[0xe];           /* 0x32 */
	char first_name[0x10];      /* 0x40 */
	char last_name[0x10];       /* 0x50 */
	unsigned char flags;        /* 0x60 */
	char pad_61[2];             /* 0x61 */
	unsigned char map_or_speed; /* 0x63 */
	int start_year;             /* 0x64 */
	char pad_68[4];             /* 0x68 */
	unsigned char difficulty;   /* 0x6c */
	char pad_6d[0xb];           /* 0x6d */
	int player_ids[0x21];       /* 0x78 */
} BrowserSaveHeader;

/* ADDRESS: GOLDTL 0x00539930 */
/* ADDRESS: GOLDDETL 0x00521130 */
/* ADDRESS: GOLD 0x00532e10 */
/* ADDRESS: GOLDDE 0x00532da0 */
int d2_ShowServerBrowser(int load_saved_game)
{
	int server_row_controls[8][3];
	BrowserHost hosts[8];
	BrowserSaveHeader header1, header2;
	char path[260];
	char mapName[128];
	char crestName[128];
	char savePath[260];
	unsigned int last_refresh_tick;
	int host_confirmed;
	int refresh;
	int save_match;
	int dialog;
	int group;
	int buttons[4];
	int count;
	int row;
	int i;
	int element;
	int stream;
	int selection;

	host_confirmed = 0;
	refresh = 1;
	last_refresh_tick = gm_GameTicks;
	group = -1;
	dialog = d2_LoadForm(0, 0, "Menu\\SEARCH_NETWORK");
	d2_PositionFormWindows(dialog, 1);
	d2_CenterForm(dialog, 2);
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dialog, 1);
	io_AppendText((char*) (0x1ca5));
	d2_SetForm(dialog, 3);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		buttons,
		3,
		(int) txt_TextEntries[7357],
		(int) txt_TextEntries[7358],
		(int) txt_TextEntries[7359]
	);
	d2_SetElementEnabled(buttons[0], 0);
	while (main_RunFrameLoop((int) d2_ShowServerBrowser, 0x24087) != 0) {
		if (gm_GameTicks > last_refresh_tick + 0x5dc || refresh != 0) {
			int scan_message_dialog;
			save_match = 1;
			d2_SuppressOverlay = 1;
			scan_message_dialog = d2_OpenMessageBox((int) txt_TextEntries[7345], 0);
			count = nt_ListenForServerAnnouncements(0x3039, 3000, (char*) hosts, 8);
			d2_DestroyForm(scan_message_dialog);
			d2_SuppressOverlay = 0;
			d2_SetForm(dialog, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			if (group != -1) {
				d2_ClearRadioGroup(group);
			}
			group = d2_CreateRadioGroup(0);
			for (row = 0; row < count; row++) {
				server_row_controls[row][0] = -1;
				if (hosts[row].size == 0x3f && load_saved_game != 0) {
					continue;
				}
				if (hosts[row].size == 0x7f && load_saved_game == 0) {
					continue;
				}
				if (hosts[row].size == 0x3f) {
					strcpy(mapName, hosts[row].name);
				}
				else {
					sprintf(path, "Gamedata\\network\\%s.SAV", hosts[row].save_name);
					stream = (int) vfs_Tfopen(path, "rb", vfs_RootDir);
					if (stream != 0) {
						save_match = 1;
						ls_LoadSavegameHeader((void*) stream, (char*) &header1);
						for (i = 0; i < header1.player_count; i++) {
							if (((int*) hosts[row].player_ids)[i] != header1.player_ids[i]) {
								save_match = 0;
								break;
							}
						}
						CloseVfsStream((void*) stream);
					}
					else {
						save_match = 0;
					}
					strcpy(mapName, hosts[row].name);
				}
				if (save_match == 0) {
					server_row_controls[row][0] = -1;
					continue;
				}
				strupr(mapName);
				sprintf(crestName, "_STADTWAPPEN_%s", mapName);
				element = d2_FindResourceByName(crestName);
				if (element == -1) {
					element = d2_FindResourceByName("_STADTWAPPEN_BERLIN");
				}
				d2_SetForm(dialog, 2);
				element = d2_AddElementToWindow(8, row * 0x80, element, d2_CurrentWindowId);
				server_row_controls[row][0] = element;
				*(int*) (element * BROWSER_CONTROL_STRIDE + BROWSER_CONTROL_FLAGS + (int) d2_Controls) = 1;
				if (hosts[row].size == 0x3f && hosts[row].player_count >= hosts[row].player_limit) {
					d2_SetElementEnabled(element, 0);
				}
				*(int*) (element * BROWSER_CONTROL_STRIDE + BROWSER_CONTROL_KIND + (int) d2_Controls) = 3;
				d2_AddToRadioGroup(group, element);
				server_row_controls[row][1] =
					d2_CreateChildWindow(0x88, row * 0x80 + 0xc, 400, 0x78, 0x10, d2_CurrentWindowId);
				d2_SetElementFont(*(int*) (d2_CurrentWindowId * BROWSER_WINDOW_STRIDE + BROWSER_WINDOW_FONT), 0x53);
				io_AppendText((char*) (0x1cbc), hosts[row].address, hosts[row].name, hosts[row].player_limit);
			}
			refresh = 0;
			last_refresh_tick = gm_GameTicks;
		}
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == buttons[0]) {
				selection = *(int*) (group * 0x8c + BROWSER_RADIO_SELECTION);
				if (selection != -1) {
					strcpy(nt_IniHostName, hosts[selection].address);
					WritePrivateProfileStringA("Network", "Host", nt_IniHostName, io_GameIniPath);
					d2_DialogCloseRequested = 1;
					host_confirmed = 1;
					memcpy((void*) ((int) &d2_BrowserSelectedHost), &hosts[selection], 0x80);
					if (load_saved_game != 0 && hosts[selection].size == 0x7f) {
						strcpy(d2_SelectedPlayerName, hosts[selection].name);
						strcpy(ls_NetworkSavePath, hosts[selection].save_name);
						strcpy((char*) ((int) &nt_LocalSessionInfo + 0x2a), hosts[selection].save_name);
						*(int*) &gm_ClientModeFlags |= 0x40;
						sprintf(savePath, "Gamedata\\network\\%s.SAV", ls_NetworkSavePath);
						memset(&header2, 0, sizeof(header2));
						stream = (int) vfs_Tfopen(savePath, "rb", vfs_RootDir);
						if (stream != 0) {
							ls_LoadSavegameHeader((void*) stream, (char*) &header2);
							CloseVfsStream((void*) stream);
						}
						memset((void*) ((int) lb_SavedPlayerConfig.first_name), 0, 0x30);
						lb_SavedPlayerConfig.flags = header2.flags;
						lb_SavedPlayerConfig.difficulty = header2.difficulty;
						strcpy((char*) ((int) lb_SavedPlayerConfig.first_name), header2.first_name);
						if (header2.version >= 0x10054) {
							strcpy((char*) ((int) lb_SavedPlayerConfig.last_name), header2.last_name);
							lb_SavedPlayerConfig.map_or_speed = header2.map_or_speed;
							lb_SavedPlayerConfig.start_year = header2.start_year;
						}
					}
				}
			}
			else if (d2_CurrentElementId == buttons[1]) {
				refresh = 1;
			}
			else if (d2_CurrentElementId == buttons[2]) {
				d2_SetFormVisibility(dialog, 0);
				if (d2_PromptNetworkHost() != 0) {
					d2_DialogCloseRequested = 1;
					host_confirmed = 1;
				}
				d2_SetFormVisibility(dialog, 1);
			}
		}
		if (*(int*) (group * 0x8c + BROWSER_RADIO_SELECTION) != -1) {
			d2_SetElementEnabled(buttons[0], 1);
		}
		else {
			d2_SetElementEnabled(buttons[0], 0);
		}
	}
	if (group != -1) {
		d2_ClearRadioGroup(group);
	}
	d2_DestroyForm(dialog);
	return host_confirmed;
}

/* ADDRESS: GOLDDETL 0x00521820 */
/* ADDRESS: GOLDDE 0x00533470 */
int d2_ShowNetworkLoadDialog(void)
{
	int radio_group;
	int join_btn;
	int result;
	int dlg;
	int host_btn;

	result = 0;
	dlg = d2_LoadForm(0, 0, "Menu\\CHOOSENETWORK");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	io_AppendText((char*) (0x1ca5));
	host_btn = d2_GetWindowListItem(dlg, 0, io_AppendText((char*) (0x1ca9)));
	join_btn = d2_GetWindowListItem(dlg, 0, io_AppendText((char*) (0x1caa)));
	radio_group = d2_CreateRadioGroup(2, host_btn, join_btn);
	while (main_RunFrameLoop((int) d2_ShowNetworkLoadDialog, 0x24087) != 0) {
		d2_UpdateRadioGroup(radio_group);
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
			result = 0;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == host_btn) {
				d2_SetFormVisibility(dlg, 0);
				if (ls_LoadNetworkSaveHeader() != 0) {
					d2_DialogCloseRequested = 1;
					result = 1;
				}
				d2_SetFormVisibility(dlg, 1);
			}
			else if (d2_CurrentElementId == join_btn) {
				d2_SetFormVisibility(dlg, 0);
				if (d2_ShowServerBrowser(1) != 0) {
					d2_DialogCloseRequested = 1;
					result = 1;
				}
				d2_SetFormVisibility(dlg, 1);
			}
		}
	}
	d2_ClearRadioGroup(radio_group);
	d2_DestroyForm(dlg);
	return result;
}

/* ADDRESS: GOLDDETL 0x00521960 */
/* ADDRESS: GOLDDE 0x005335b0 */
int d2_ShowChooseNetworkDialog(void)
{
	int list;
	int b;
	int c;
	int result;
	int h;
	int a;

	result = 0;
	h = d2_LoadForm(0, 0, "Menu\\CHOOSENETWORK");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	io_AppendText((char*) (0x1ca5));
	a = d2_GetWindowListItem(h, 0, io_AppendText((char*) (0x1ca6)));
	b = d2_GetWindowListItem(h, 0, io_AppendText((char*) (0x1ca7)));
	c = d2_GetWindowListItem(h, 0, io_AppendText((char*) (0x1ca8)));
	list = d2_CreateRadioGroup(3, a, b, c);
	(*(unsigned char*) &gm_SelectedMissionIndex) = 0xfe;
	while (main_RunFrameLoop((int) d2_ShowChooseNetworkDialog, 0x24087) != 0) {
		d2_UpdateRadioGroup(list);
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
			result = 0;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == a) {
				(*(int*) &gm_ClientModeFlags) = 5;
				d2_SetFormVisibility(h, 0);
				if (d2_StartLocalSessionSetup() != 0) {
					d2_DialogCloseRequested = 1;
					result = 1;
				}
				d2_SetFormVisibility(h, 1);
			}
			else if (d2_CurrentElementId == b) {
				(*(int*) &gm_ClientModeFlags) = 5;
				d2_SetFormVisibility(h, 0);
				if (d2_ShowServerBrowser(0) != 0) {
					d2_DialogCloseRequested = 1;
					result = 1;
				}
				d2_SetFormVisibility(h, 1);
			}
			else if (d2_CurrentElementId == c) {
				(*(int*) &gm_ClientModeFlags) = 4;
				d2_SetFormVisibility(h, 0);
				if (d2_ShowNetworkLoadDialog() != 0) {
					d2_DialogCloseRequested = 1;
					result = 1;
				}
				d2_SetFormVisibility(h, 1);
			}
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}

/* ADDRESS: GOLDDETL 0x00521af0 */
/* ADDRESS: GOLDDE 0x00533740 */
void d2_ShowAmountDialog(void)
{
	int w;
	int t;

	d2_DirtyMinX = 0;
	d2_DirtyMaxX = 1;
	d2_DirtyMaxY = 1;
	d2_DirtyMinY = 2;
	w = d2_CreateWindow(0x20, 0x60, 0x26c, 0x190, 0x15);
	t = d2_GetWindowListItem(-1, w, io_AppendText("$3ABetrag:%m"));
	d2_SetElementValue(t, 0, 0x2710, 0);
	while (main_RunFrameLoop((int) d2_ShowAmountDialog, 0x24087) != 0) {
		if (io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_CloseWindow(w);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00521ba0 */
int d2_AddMainMenuButton(int index, int text, int windowId)
{
	int id;

	id = d2_AddWindowTextButton(0x20, index * 0x2b + 0xa, 0xbf, text, windowId);
	((D2_CONTROL_TL*) (d2_Controls))[id].value_06c = 1;
	d2_SetElementWidth(id, 0x12c);
	return id;
}
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00533860 */
/* ADDRESS: GOLDDE 0x005337f0 */
int d2_AddStatusTextButton(int buttonIndex, int textId, int windowId)
{
	int r;
	int off;

	r = d2_AddWindowTextButton(0x20, buttonIndex * 43 + 10, 0xbf, textId, windowId);
	off = r * 187 * 4;
	*(int*) ((char*) d2_Controls + off + 0x5c) = 1;
	d2_SetElementWidth(r, 0x12c);
	return r;
}

/* Frame pointer kept, as in the GoldTL body in main_Menue.c. */
#pragma optimize("y", off)

/* ADDRESS: GOLD 0x005338c0 */
/* ADDRESS: GOLDDE 0x00533850 */
void main_Menue(void)
{
	char selected_single_player_ini[260];
	char single_player_ini_path[260];
	char selected_network_ini[260];
	char network_ini_path[260];
	char city_names[2][96];
	DWORD(WINAPI * read_profile)(LPCSTR, LPCSTR, LPCSTR, LPSTR, DWORD, LPCSTR);
	char* fade_sprite;
	int menu_window_id;
	int check_text_button;
	int menu_button_ids[9];
	int tutorial_button;
	int credits_button;
	int setup_bytes_or_radio_group_id;
	int radio_group_id;
	int dialog_id;
	unsigned char restore_backdrop;

	menu_button_ids[8] = -1;
	menu_button_ids[0] = -1;
	menu_button_ids[1] = -1;
	menu_button_ids[4] = -1;
	check_text_button = -1;
	main_PumpWindowMessages();
	io_PopQueuedInputState();
	io_LastKeyScancode = 0;
	evt_ResetCurrentContextId();
	fade_sprite =
		(char*) d2_StartScreenFade(0, 0, (*(short*) &d2_ViewportWidth), (*(short*) &d2_ScreenHeight), "BLACK", 0, 1);
	while ((*(unsigned char*) fade_sprite & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_SuppressOverlay = 1;
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	if (main_GetLanguage() == 0) {
		d3_LoadScene("scenes/*ChooseCity.ed3", 0, 0);
	}
	else {
		d3_LoadScene("scenes/*ChooseCity_Europa.ed3", 0, 0);
	}
	main_PumpWindowMessages();
	d3_SelectSceneContext(1, 0);
	d3_ClearSceneState();
	if (!d3_LoadScene("scenes/*spielerauswahl.ed3", 0, 0)) {
		ReportMessage("main_Menue:Could not load 3D-scene...");
	}
	d3_SetViewport(
		(*(short*) &d2_ViewportWidth),
		(*(short*) &d2_ScreenHeight),
		0,
		0,
		*(int*) &d3_ViewportZNear,
		*(int*) &d3_ViewportZFar,
		*(int*) &d3_ProjectionDist,
		(*(short*) &d2_ViewportWidth),
		(*(short*) &d2_ScreenHeight)
	);
	main_BaseFrameLoopDepth = main_FrameLoopDepth + 1;
	*(int*) &gm_ClientModeFlags = 0;
	setup_bytes_or_radio_group_id = 0x8c;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (&d2_MenuPlayerSetup);
		int fill_len_ = (int) (setup_bytes_or_radio_group_id);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, offset d2_MenuPlayerSetup     ; edi = destination
		mov ebx, setup_bytes_or_radio_group_id ; ebx = byte count
		xor eax, eax                           ; fill value 0
		lea ecx, [edi+edi*2]                   ; ecx = 3 * destination
		and ecx, 3                             ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                           ; bytes left after the head
		jle short fill_done_menu               ; too short for the aligned path: do it all bytewise
		rep stosb                              ; fill one byte at a time
		mov ecx, ebx                           ; ecx = bytes after the head
		and ebx, 3                             ; ebx = tail bytes
		shr ecx, 2                             ; ecx = whole dwords
		rep stosd                              ; fill four bytes at a time
	fill_done_menu:
		add ecx, ebx                           ; ecx = remaining bytes
		rep stosb                              ; fill one byte at a time
	}
	/* clang-format on */
#endif
	d2_DirtyMaxX = (*(short*) &d2_ViewportWidth);
	d2_SuppressOverlay = 0;
	d2_DirtyMinX = 0;
	d2_DirtyMaxY = 0;
	d2_DirtyMinY = (*(short*) &d2_ScreenHeight);
	d2_ClearScreen();
	d2_SetBackdropResource(0x797);
	restore_backdrop = 0;
	dialog_id = d2_LoadForm(0, 0, "MENU\\MAIN_MENU");
	d2_CenterForm(dialog_id, 3);
	d2_SetForm(dialog_id, 0);
	menu_window_id = d2_CurrentWindowId;
	menu_button_ids[3] = d2_AddStatusTextButton(0, (int) txt_TextEntries[7267], menu_window_id);
	menu_button_ids[6] = d2_AddStatusTextButton(1, (int) txt_TextEntries[7260], menu_window_id);
	tutorial_button = d2_AddStatusTextButton(2, (int) txt_TextEntries[16153], menu_window_id);
	menu_button_ids[2] = d2_AddStatusTextButton(3, (int) txt_TextEntries[7268], menu_window_id);
	menu_button_ids[7] = d2_AddStatusTextButton(4, (int) txt_TextEntries[7262], menu_window_id);
	credits_button = d2_AddStatusTextButton(7, (int) txt_TextEntries[7269], menu_window_id);
	menu_button_ids[5] = d2_AddStatusTextButton(8, (int) txt_TextEntries[7270], menu_window_id);
	if (main_MenuSaveToolMode == 0) {
		menu_button_ids[8] = d2_AddStatusTextButton(5, (int) txt_TextEntries[7263], menu_window_id);
		menu_button_ids[0] = d2_AddStatusTextButton(6, (int) txt_TextEntries[7264], menu_window_id);
		radio_group_id = d2_CreateRadioGroup(
			9,
			menu_button_ids[3],
			menu_button_ids[6],
			tutorial_button,
			menu_button_ids[2],
			menu_button_ids[7],
			menu_button_ids[8],
			menu_button_ids[0],
			credits_button,
			menu_button_ids[5]
		);
	}
	else {
		menu_button_ids[1] = d2_AddStatusTextButton(4, (int) "Create Save with INI", menu_window_id);
		menu_button_ids[4] = d2_AddStatusTextButton(5, (int) "Create Save for Network", menu_window_id);
		check_text_button = d2_AddStatusTextButton(6, (int) "Check Textfile", menu_window_id);
		radio_group_id = d2_CreateRadioGroup(
			9,
			menu_button_ids[3],
			menu_button_ids[6],
			tutorial_button,
			menu_button_ids[2],
			menu_button_ids[7],
			menu_button_ids[1],
			menu_button_ids[4],
			credits_button,
			menu_button_ids[5]
		);
	}
	if (msx_MusicEnabled != 0) {
		switch (rand() % 3) {
		case 0:
			d2_MenuMusicTrack = (Chan_14cc460*) msx_StartTrack("cd1\\Rittersleut.mp3", 1);
			break;
		case 1:
			d2_MenuMusicTrack = (Chan_14cc460*) msx_StartTrack("cd1\\MauerUndTor.mp3", 1);
			break;
		case 2:
			d2_MenuMusicTrack = (Chan_14cc460*) msx_StartTrack("cd2\\KraeuterUndPhiolen.mp3", 1);
			break;
		}
	}
	d2_ReleaseOverlaySprite(fade_sprite);
	d2_StartScreenFade(0, 0, (*(short*) &d2_ViewportWidth), (*(short*) &d2_ScreenHeight), "BLACK", 0x5a, 10);
	io_LastKeyScancode = 0;
	msx_SetFadeDuration(2000);
	read_profile = GetPrivateProfileStringA;
	do {
		d2_UpdateRadioGroup(radio_group_id);
		if (restore_backdrop) {
			d2_SetBackdropResource(0x797);
			restore_backdrop = 0;
		}
		if (io_LeftButtonPressed != 0 && d2_CurrentElementId != -1) {
			if (d2_CurrentElementId == menu_button_ids[3]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_NoOp();
				gm_ResetHistoricalCursors();
				if (d2_StartSinglePlayerChooseCity()) {
					*(int*) &gm_ClientModeFlags |= 1;
					d2_DialogCloseRequested = 1;
				}
				else {
					goto reenable_menu_window;
				}
			}
			else if (d2_CurrentElementId == tutorial_button) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_ChooseTutorial()) {
					d2_InitDefaultMenueProfile();
					gm_PlayerCount = 1;
					strcpy(d2_SelectedPlayerName, "Tutorial");
					*(int*) &gm_ClientModeFlags = 0x89;
					d2_DialogCloseRequested = 1;
				}
				else {
				reenable_menu_window:
					d2_SetSlotVisibility(menu_window_id, 1);
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[1]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_OpenFileSelector(
						0x24087,
						1,
						(int) "$Z$[Load INI$]",
						(int) main_CitiesDataPath,
						(int) ".INI",
						selected_single_player_ini
					)) {
					sprintf(single_player_ini_path, "%s%s", main_GfxPath, selected_single_player_ini);
					read_profile("A - ALLGEMEIN", "Stadtname", "Unknown", city_names[0], 0x60, single_player_ini_path);
					main_LoadCitySelectionScene(city_names[0], 0);
				}
				goto reenable_menu_window;
			}
			else if (d2_CurrentElementId == menu_button_ids[4]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_OpenFileSelector(
						0x24087,
						1,
						(int) "$Z$[Load INI$]",
						(int) main_CitiesDataPath,
						(int) ".INI",
						selected_network_ini
					)) {
					sprintf(network_ini_path, "%s%s", main_GfxPath, selected_network_ini);
					read_profile("A - ALLGEMEIN", "Stadtname", "Unknown", city_names[1], 0x60, network_ini_path);
					main_LoadCitySelectionScene(city_names[1], 1);
				}
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[6]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_ShowLoadGameMenu()) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[2]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_ShowChooseNetworkDialog()) {
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_SetSlotVisibility(menu_window_id, 1);
					*(int*) &gm_ClientModeFlags = 0;
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[8]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ShowGraphicsOptions();
				d2_SetSlotVisibility(menu_window_id, 1);
				restore_backdrop = 1;
				if (main_PendingGfxApply != 0) {
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[0]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ShowSoundOptions();
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[7]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ShowGameOptions();
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[5]) {
				main_ExitGameLoopFlag = 1;
				main_QuitRequested = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == check_text_button) {
				d2_ShowAmountDialog();
			}
			else if (d2_CurrentElementId == credits_button) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (msx_MusicEnabled != 0) {
					msx_SetFadeDuration(1000);
					msx_StartTrack("cd2\\ZumGutenEnd.mp3", 1);
				}
				d2_ShowCreditsScreen();
				d2_SetSlotVisibility(menu_window_id, 1);
				if (msx_MusicEnabled != 0) {
					msx_SetFadeDuration(1000);
					msx_StartTrackInternal((Chan_14cc460*) d2_MenuMusicTrack, 1);
				}
			}
		}
		if (io_LastKeyScancode == 1) {
			main_QuitRequested = 1;
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) (void*) main_Menue, 0x24087) != 0);
	d2_ClearRadioGroup(radio_group_id);
	d2_DestroyForm(dialog_id);
	d2_ClearScreen();
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	d3_SelectSceneContext(1, 0);
	d3_ClearSceneState();
	msx_SetFadeDuration(1000);
	if (d2_MenuMusicTrack != 0) {
		msx_StopTrack((Chan_14cc460*) d2_MenuMusicTrack, 1);
		d2_SuppressOverlay = 1;
		while (*((char*) d2_MenuMusicTrack + 0x104)) {
			main_RunFrameLoop(0, main_LoopFlags);
		}
		Sleep(1000);
	}
	msx_SetFadeDuration(5000);
}
#else
/* Frame pointer kept: the reference restores esp from ebp and homes every
   local at [ebp-*] (FPO off). */
#pragma optimize("y", off)

enum {
	MENU_BUTTON_CHECK_TEXT,
	MENU_BUTTON_SOUND_OPTIONS,
	MENU_BUTTON_CREATE_SINGLE_SAVE,
	MENU_BUTTON_NETWORK,
	MENU_BUTTON_NEW_GAME,
	MENU_BUTTON_CREATE_NETWORK_SAVE,
	MENU_BUTTON_QUIT,
	MENU_BUTTON_LOAD_GAME,
	MENU_BUTTON_GAME_OPTIONS,
	MENU_BUTTON_GRAPHICS_OPTIONS,
	MENU_BUTTON_TUTORIAL,
	MENU_BUTTON_CREDITS,
	MENU_BUTTON_COUNT
};

/* ADDRESS: GOLDTL 0x0053a400 */
/* ADDRESS: GOLDDETL 0x00521c00 */
void main_Menue(void)
{
	char selected_single_player_ini[260];
	char single_player_ini_path[260];
	char selected_network_ini[260];
	char network_ini_path[260];
	char city_names[2][96];
	DWORD(WINAPI * read_profile)(LPCSTR, LPCSTR, LPCSTR, LPSTR, DWORD, LPCSTR);
	char* fade_sprite;
	int menu_window_id;
	int menu_button_ids[MENU_BUTTON_COUNT];
	int setup_bytes_or_radio_group_id;
	int dialog_id_or_music_track;
	unsigned char restore_backdrop;

	menu_button_ids[MENU_BUTTON_GRAPHICS_OPTIONS] = -1;
	menu_button_ids[MENU_BUTTON_SOUND_OPTIONS] = -1;
	menu_button_ids[MENU_BUTTON_CREATE_SINGLE_SAVE] = -1;
	menu_button_ids[MENU_BUTTON_CREATE_NETWORK_SAVE] = -1;
	menu_button_ids[MENU_BUTTON_CHECK_TEXT] = -1;
	main_PumpWindowMessages();
	io_PopQueuedInputState();
	*(unsigned char*) &io_LastKeyScancode = 0;
	evt_ResetCurrentContextId();
	fade_sprite = (char*) d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0, 1);
	while ((*(unsigned char*) fade_sprite & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	d2_SuppressOverlay = 1;
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	if (main_GetLanguage() == 0) {
		d3_LoadScene("scenes/*ChooseCity.ed3", 0, 0);
	}
	else {
		d3_LoadScene("scenes/*ChooseCity_Europa.ed3", 0, 0);
	}
	main_PumpWindowMessages();
	d3_SelectSceneContext(1, 0);
	d3_ClearSceneState();
	if (!d3_LoadScene("scenes/*spielerauswahl.ed3", 0, 0)) {
		ReportMessage("main_Menue:Could not load 3D-scene...");
	}
	d3_SetViewport(
		d2_ViewportWidth,
		d2_ScreenHeight,
		0,
		0,
		*(int*) &d3_ViewportZNear,
		*(int*) &d3_ViewportZFar,
		*(int*) &d3_ProjectionDist,
		d2_ViewportWidth,
		d2_ScreenHeight
	);
	main_BaseFrameLoopDepth = main_FrameLoopDepth + 1;
	*(int*) &gm_ClientModeFlags = 0;
	setup_bytes_or_radio_group_id = 0x8c;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (&d2_MenuPlayerSetup);
		int fill_len_ = (int) (setup_bytes_or_radio_group_id);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, offset d2_MenuPlayerSetup     ; edi = destination
		mov ebx, setup_bytes_or_radio_group_id ; ebx = byte count
		xor eax, eax                           ; fill value 0
		lea ecx, [edi+edi*2]                   ; ecx = 3 * destination
		and ecx, 3                             ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                           ; bytes left after the head
		jle short fill_done_menu               ; too short for the aligned path: do it all bytewise
		rep stosb                              ; fill one byte at a time
		mov ecx, ebx                           ; ecx = bytes after the head
		and ebx, 3                             ; ebx = tail bytes
		shr ecx, 2                             ; ecx = whole dwords
		rep stosd                              ; fill four bytes at a time
	fill_done_menu:
		add ecx, ebx                           ; ecx = remaining bytes
		rep stosb                              ; fill one byte at a time
	}
	/* clang-format on */
#endif
	d2_DirtyMaxX = d2_ViewportWidth;
	d2_SuppressOverlay = 0;
	d2_DirtyMinX = 0;
	d2_DirtyMaxY = 0;
	d2_DirtyMinY = d2_ScreenHeight;
	d2_ClearScreen();
	d2_SetBackdropResource(0x797);
	restore_backdrop = 0;
	dialog_id_or_music_track = d2_LoadForm(0, 0, "MENU\\MAIN_MENU");
	d2_CenterForm(dialog_id_or_music_track, 3);
	d2_SetForm(dialog_id_or_music_track, 0);
	menu_window_id = d2_CurrentWindowId;
	menu_button_ids[MENU_BUTTON_NEW_GAME] = d2_AddMainMenuButton(0, (int) txt_TextEntries[7267], menu_window_id);
	menu_button_ids[MENU_BUTTON_LOAD_GAME] = d2_AddMainMenuButton(1, (int) txt_TextEntries[7260], menu_window_id);
	menu_button_ids[MENU_BUTTON_TUTORIAL] = d2_AddMainMenuButton(2, (int) txt_TextEntries[16153], menu_window_id);
	menu_button_ids[MENU_BUTTON_NETWORK] = d2_AddMainMenuButton(3, (int) txt_TextEntries[7268], menu_window_id);
	menu_button_ids[MENU_BUTTON_GAME_OPTIONS] = d2_AddMainMenuButton(4, (int) txt_TextEntries[7262], menu_window_id);
	menu_button_ids[MENU_BUTTON_CREDITS] = d2_AddMainMenuButton(7, (int) txt_TextEntries[7269], menu_window_id);
	menu_button_ids[MENU_BUTTON_QUIT] = d2_AddMainMenuButton(8, (int) txt_TextEntries[7270], menu_window_id);
	if (main_MenuSaveToolMode == 0) {
		menu_button_ids[MENU_BUTTON_GRAPHICS_OPTIONS] =
			d2_AddMainMenuButton(5, (int) txt_TextEntries[7263], menu_window_id);
		menu_button_ids[MENU_BUTTON_SOUND_OPTIONS] =
			d2_AddMainMenuButton(6, (int) txt_TextEntries[7264], menu_window_id);
		setup_bytes_or_radio_group_id = d2_CreateRadioGroup(
			9,
			menu_button_ids[MENU_BUTTON_NEW_GAME],
			menu_button_ids[MENU_BUTTON_LOAD_GAME],
			menu_button_ids[MENU_BUTTON_TUTORIAL],
			menu_button_ids[MENU_BUTTON_NETWORK],
			menu_button_ids[MENU_BUTTON_GAME_OPTIONS],
			menu_button_ids[MENU_BUTTON_GRAPHICS_OPTIONS],
			menu_button_ids[MENU_BUTTON_SOUND_OPTIONS],
			menu_button_ids[MENU_BUTTON_CREDITS],
			menu_button_ids[MENU_BUTTON_QUIT]
		);
	}
	else {
		menu_button_ids[MENU_BUTTON_CREATE_SINGLE_SAVE] =
			d2_AddMainMenuButton(4, (int) "Create Save with INI", menu_window_id);
		menu_button_ids[MENU_BUTTON_CREATE_NETWORK_SAVE] =
			d2_AddMainMenuButton(5, (int) "Create Save for Network", menu_window_id);
		menu_button_ids[MENU_BUTTON_CHECK_TEXT] = d2_AddMainMenuButton(6, (int) "Check Textfile", menu_window_id);
		setup_bytes_or_radio_group_id = d2_CreateRadioGroup(
			9,
			menu_button_ids[MENU_BUTTON_NEW_GAME],
			menu_button_ids[MENU_BUTTON_LOAD_GAME],
			menu_button_ids[MENU_BUTTON_TUTORIAL],
			menu_button_ids[MENU_BUTTON_NETWORK],
			menu_button_ids[MENU_BUTTON_GAME_OPTIONS],
			menu_button_ids[MENU_BUTTON_CREATE_SINGLE_SAVE],
			menu_button_ids[MENU_BUTTON_CREATE_NETWORK_SAVE],
			menu_button_ids[MENU_BUTTON_CREDITS],
			menu_button_ids[MENU_BUTTON_QUIT]
		);
	}
	if (msx_MusicEnabled != 0) {
		switch (rand() % 3) {
		case 0:
			main_MenuMusicTrack = (int) msx_StartTrack("cd1\\Rittersleut.mp3", 1);
			break;
		case 1:
			main_MenuMusicTrack = (int) msx_StartTrack("cd1\\MauerUndTor.mp3", 1);
			break;
		case 2:
			main_MenuMusicTrack = (int) msx_StartTrack("cd2\\KraeuterUndPhiolen.mp3", 1);
			break;
		}
	}
	d2_ReleaseOverlaySprite((void*) fade_sprite);
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 10);
	*(unsigned char*) &io_LastKeyScancode = 0;
	msx_SetFadeDuration(2000);
	read_profile = GetPrivateProfileStringA;
	do {
		d2_UpdateRadioGroup(setup_bytes_or_radio_group_id);
		if (restore_backdrop) {
			d2_SetBackdropResource(0x797);
			restore_backdrop = 0;
		}
		if (io_LeftButtonPressed != 0 && d2_CurrentElementId != -1) {
			if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_NEW_GAME]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ClearBackdropResource();
				gm_ResetHistoricalCursors();
				if (d2_StartSinglePlayerChooseCity()) {
					*(int*) &gm_ClientModeFlags |= 1;
					d2_DialogCloseRequested = 1;
				}
				else {
					goto restore_menu_visibility;
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_TUTORIAL]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_ChooseTutorial()) {
					d2_InitDefaultMenueProfile();
					*&gm_PlayerCount = 1;
					strcpy(d2_SelectedPlayerName, "Tutorial");
					*(int*) &gm_ClientModeFlags = 0x89;
					d2_DialogCloseRequested = 1;
				}
				else {
				restore_menu_visibility:
					d2_SetSlotVisibility(menu_window_id, 1);
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_CREATE_SINGLE_SAVE]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_OpenFileSelector(
						0x24087,
						1,
						(int) "$Z$[Load INI$]",
						(int) main_CitiesDataPath,
						(int) ".INI",
						selected_single_player_ini
					)) {
					sprintf(single_player_ini_path, "%s%s", main_GfxPath, selected_single_player_ini);
					read_profile("A - ALLGEMEIN", "Stadtname", "Unknown", city_names[0], 0x60, single_player_ini_path);
					main_LoadCitySelectionScene(city_names[0], 0);
				}
				goto restore_menu_visibility;
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_CREATE_NETWORK_SAVE]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_OpenFileSelector(
						0x24087,
						1,
						(int) "$Z$[Load INI$]",
						(int) main_CitiesDataPath,
						(int) ".INI",
						selected_network_ini
					)) {
					sprintf(network_ini_path, "%s%s", main_GfxPath, selected_network_ini);
					read_profile("A - ALLGEMEIN", "Stadtname", "Unknown", city_names[1], 0x60, network_ini_path);
					main_LoadCitySelectionScene(city_names[1], 1);
				}
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_LOAD_GAME]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_ShowLoadGameMenu()) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_NETWORK]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (d2_ShowChooseNetworkDialog()) {
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_SetSlotVisibility(menu_window_id, 1);
					*(int*) &gm_ClientModeFlags = 0;
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_GRAPHICS_OPTIONS]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ShowGraphicsOptions();
				d2_SetSlotVisibility(menu_window_id, 1);
				restore_backdrop = 1;
				if (main_PendingGfxApply != 0) {
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_SOUND_OPTIONS]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ShowSoundOptions();
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_GAME_OPTIONS]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				d2_ShowGameOptions();
				d2_SetSlotVisibility(menu_window_id, 1);
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_QUIT]) {
				main_ExitGameLoopFlag = 1;
				main_QuitRequested = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_CHECK_TEXT]) {
				d2_ShowAmountDialog();
			}
			else if (d2_CurrentElementId == menu_button_ids[MENU_BUTTON_CREDITS]) {
				d2_SetSlotVisibility(menu_window_id, 0);
				if (msx_MusicEnabled != 0) {
					msx_SetFadeDuration(1000);
					msx_StartTrack("cd2\\ZumGutenEnd.mp3", 1);
				}
				d2_ShowCreditsScreen();
				d2_SetSlotVisibility(menu_window_id, 1);
				if (msx_MusicEnabled != 0) {
					msx_SetFadeDuration(1000);
					msx_StartTrackInternal((Chan_14cc460*) main_MenuMusicTrack, 1);
				}
			}
		}
		if (*(unsigned char*) &io_LastKeyScancode == 1) {
			main_QuitRequested = 1;
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) (void*) main_Menue, 0x24087) != 0);
	d2_ClearRadioGroup(setup_bytes_or_radio_group_id);
	d2_DestroyForm(dialog_id_or_music_track);
	d2_ClearScreen();
	d3_SelectSceneContext(0, 0);
	d3_ClearSceneState();
	d3_SelectSceneContext(1, 0);
	d3_ClearSceneState();
	msx_SetFadeDuration(1000);
	dialog_id_or_music_track = main_MenuMusicTrack;
	if (dialog_id_or_music_track != 0) {
		msx_StopTrack((Chan_14cc460*) dialog_id_or_music_track, 1);
		d2_SuppressOverlay = 1;
		while (*(char*) (main_MenuMusicTrack + 0x104)) {
			main_RunFrameLoop(0, main_LoopFlags);
		}
		Sleep(1000);
	}
	msx_SetFadeDuration(5000);
}
#endif
