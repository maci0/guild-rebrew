/* clang-format off */
#include <stdio.h>
#include "Units/units_storage.h"
#include "Units/d3/d3_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#endif
#include "Develop/DieGildeAddOn/command/lobbycommands.h"
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/character_stat_record.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/cutscene.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_tables.h"
#include "Develop/DieGildeAddOn/game/hourly_weather.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/tax_slots.h"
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
#include "Develop/Units/d2.v1/d2_gauge_calls.h"
#endif
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_window.h"
#else
#include "Develop/Units/d2.v1/d2_win.h"
#endif
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/client_scene_loader.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_animation.h"
#endif
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
#ifndef REBREW_GOLD
#include "Develop/Units/d3/d3_object_view.h"
#endif
#if defined(REBREW_GOLD)
#include "Develop/Units/dd_vesa/dd_vesa.h"
#endif
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/net/net.h"
#include "Develop/Units/net/nt_connection.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

/* Shared globals */
char d3_GroupsPath[256];
#if defined(REBREW_GOLD)
Chan_14cc460* d2_MenuMusicTrack;
extern unsigned char d3_HardwareRendering;
int ahm_ReloadProtoParam_2;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int main_MessageHook;
#endif
extern HWND main_GameWindow;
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
int d2_SceneLoadProgressLastPct = 0;
int gm_BookSceneModelId = 0;

/* Local types */

typedef struct screen_size {
	int width;
	int height;
} ScreenSize;

#if defined(REBREW_GOLD)
typedef struct {
	int image;
	int window;
	char pad8[0x2ac - 8];
} Screen;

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

struct control {
	char prefix[0x4c];
	int value;
	char padding[0x6c];
	char label[0x100];
	int color;
	int flags;
	char tail[0x128];
};
#else
typedef struct {
	int image;
	int window;
	char pad8[0x2bc - 8];
} Screen;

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

/* SIZE 0x10: record copied from g_6a3bb4 */
typedef struct {
	int w[4];
} CIVIC_BLK16;

/* SIZE 0x208 */
typedef struct {
	char pad0[0x48];
	int x48;
	char pad4c[0x204 - 0x4c];
	struct Figure* owner;
} Model;

/* SIZE 0x241 */
typedef struct Figure {
	char pad0[0x2c];
	int active;
	char pad30[4];
	Model* model;
	char pad38[0x1a0 - 0x38];
	float speed;
	char pad1a4[0x23c - 0x1a4];
	int target;
	unsigned char state;
} Figure;

typedef struct {
	float a;
	float b;
	float c;
} Vec3;

/* SIZE 0x2c */
typedef struct {
	int slots[6];
	int talents[5];
} ParentSelection;

typedef void (*VirtFn)(int, int, int, int);

typedef struct {
	char b[5];
} Stats5;

typedef struct {
	short w[3];
} Name6_53e020;

typedef struct {
	char b[5];
} Name5_53e020;

/* SIZE 0x10 */
struct vec4 {
	float x;
	float y;
	float z;
	float w;
};

typedef struct {
	char unknown00[9];
	char name[0x100];
	char path[0x107];
} CITY_MAP_FILE_SLOT;

/* SIZE 0x2bc */
struct dlgslot {
	int ctl;
	char pad[0x2b8];
};

/* SIZE 0x3cc */
struct ctlinfo {
	int y;
	char pad4[0x268];
	int h;
	char pad270[0x15c];
};

typedef struct rec5 {
	char b[5];
} Rec5;

/* Shared externs */

extern int main_FrameLoopDepth;
extern int main_BaseFrameLoopDepth;
extern char d2_FormsPath[256];
extern int d2_CurrentElementId;
extern int d2_SuppressOverlay;
extern int d3e_EventHandlerResolver;
extern ScreenSize main_ScreenSizes[3];

extern char* d2_CurrentWindow;
extern float d3_UnitAxisVectors[3];
extern unsigned char hst_HistoryTextActive;
extern char* sv_ClickedObjekt;

extern int d2_GroundplanDirtyFlag;
extern int cut_SkipMode;
extern int d3snd_FootstepSampleBank;
extern char d3_FloorFogClampEnabled;
extern char* SonnenstrahlenObjekt;
extern int d2_InfoPanelFormId;
extern int hst_DueHistoryScrollActive;
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];
extern unsigned short* gm_CityEntity;
extern unsigned char ls_SaveSlotIndex;
extern int d2_SceneOverlayModalCount;
extern int cm_SessionQuitEntityId;
extern float msx_MasterFadeTarget;

#if defined(REBREW_GOLD)
extern char* d2_GoldUiDrawingSurface;
#else
extern unsigned int d3_AnimCacheBudget;
#endif

/* Shared prototypes */
void gm_AddTime(void*, int, int, int);
int d3_SelectSceneContext(int, int);
void d3snd_Shutdown(void);
void d3snd_FreeSoundSources(void);
void d3sndw_Shutdown(void);
void txt_ReleaseTextBanks(void);
void ahm_FreeAlchemyPrototypes(void);
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
void cm_InitCommandQueue(void);
#else
void cm_InitCommandQueuePool(void);
#endif
void main_ShutdownClientSubsystems(void);
void main_CenterDialogWindows(int);
void d2_CenterDialogWindows(int);
int main_ExitToFrameHandler(void*);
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
int main_PreloadSound(char*);
void hmt_CreateBinaryFile(void);
void gm_LoadHistoricalTable(void);
void gm_LoadCityMap(char*);
void d2_SetOverlayAnimation(int, int);
int d2_SetFormVisibility(int, int);
void d2_ClearBackdropResource(void);
void d3_SetViewport(float, float, float, float, int, int, int, int, int);
void d2_ClearSurface(int);
void d2_SetBackdropResource(int);
void d2_PositionFormWindows(int, int);
void d2_CenterForm(int, int);
void d2_CreateButtonRow(int, int, int*, int, ...);
int d2_OpenMessageBox(int, int);
int nt_ListenForServerAnnouncements(int, int, char*, int);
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
void d2_PositionControl(short, short, int);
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
int d2_CreateElement(int x, int y, int resourceId);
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

/* Chargen & gameplay forward declarations */
void* gm_StartFilteredEntitySearch(int, ...);
void* gm_QueryEntities(int, int, ...);
void gm_AssignBuildingOwner(char* e, int a, int b);
int gm_FindHeadIconIndex(const char* name);
CharacterStatRecord gm_GetStatRecord(int);
unsigned char gm_GetRangeStatId(int, int);
unsigned short gm_RandomMod(int);

void d3_UpdateEntityStageMeshes(char* e, char* q, int a);
void d3_TransformPoint(char*, float*, float*);
void d3_TransformDirection(char*, char*, float*);
void d3_InvalidateSubTreeFlags(Model*, int);
void d3_ClearSceneObjectCache(void);
void d3_InitSkyLayer(char*);
void d3_BlendSceneLightingPreset(int, int, float, int);
void d3_FreeObjectAnimation(void*);
void d3_AnimateObjectTransform(char*, Vec3*, Vec3*, int, int);
void d3_DestroySkyLayer(void);
void d3_ApplyObjectAnimation(char*, char*, int);
void d3_SetNodePosition(char*, int*);
void d3_UpdateObjectLighting(char*);
char d3_SetObjectVisible(char*, char);
char* d3_FindSceneObjectAtScreenPoint(float, float, int, int);
int d3_ClearSlotAnimation(char*, char*);
char* d3_SpawnCityMarkerObject(char* name);

void ch_PreloadCharacterMotions(Figure*, int, char*);
void RegisterStatusText(Model*, int, int);
void ch_SetVisible(void* obj, int value);
void ch_SetToDummy(void* obj, void* dev);
int ch_DestroyCharacter(char*);
char* ch_CreateAction(void*, int, ...);

void* evt_LoadGfxScript(char* script);
void evt_CallScriptFunction(void* obj, int argc, ...);
void* evt_FindScriptById(int);
int evt_RequestScriptExit(void*);

int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
void cm_BeginCommandSync(void);
void cm_EndCommandSync(void);
int cm_AreQueuedCommandsDone(void);
void cm_StepCommandQueue(void);

int cut_PlayEventScript(const char* name);
void cut_WaitForScript(int a);

void d2_InitWindowBounds(int index);
void d2_SetElementEnabled(int idx, int flag);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int d2_RunChooseMissionDialog(void);
int d2_RunChooseCharacterIntroDialog(void);
int d2_RunChooseHistoryMenu(void);
int d2_ShowChooseProfessionDialog(int flags);
int d2_RunParentProfessionSelection(void);
int d2_RunChoosePlayerDialog(int flags, int is_mission);

int vfs_ListFilesByExtension(char*, char*, CITY_MAP_FILE_SLOT*);
int txt_FindEntryIndex(char*);

void d2_LoadingScreenTimerCallback(void);
void he_TickEventDeals(void);
int d3_AcquireModel(char*, char*);
void gm_AdvanceGameClock(void);
void d2_SetMouseTooltip(void*);
void d2_ShowStatusBanner(void*);
void evt_CloseAllScripts(void);
void d3_ReleaseModelIfUsed(int);
void d3snd_StopTrackedVoices(void);
void d3snd_StopAllObjectSounds(void);
void hst_ResetHistoryState(void);
void gm_ClearMissionJobs(void);
void gm_ClearMissionTable(void);
void he_FreeAllActions(void);
void he_ShutdownEventSystem(void);
void d2_DestroyAllHudPanels(void);
void d3_DestroySnowEffect(int);
void d3_DestroyRain(int);
void d3_DestroySunRayObject(char*);
void d3_ClearAllSceneContexts(void);
void gm_FreeAmbientAnimalSlots(void);
int gm_CheckStatLevel(int, int);
int he_RegisterApEvent(int, char*, int, int);
int gm_HasActiveSpecialObject(void*, int);
void cm_RequestChangeBits(int, int, int, int, int);
void gm_BuildDealSummary(int, void*);
int gm_GetBuildingTechEffect(int, int, int);
void* gm_FindNextFilteredEntity(void);
int he_SumEventValuesForSubject(int);
int gm_GetSeason(int*);
void sv_WaitForNetworkSync(int);
void d2_DestroyScrollPerga(void);
void* cm_RequestSysMessage(int, void*);
HE_ACTION_RECORD* he_StartHandlungSearch(int, ...);
void cm_SendCopyEntityData(void*);
void cm_SendLogAction(int);
void cm_SendTraceEnd(int);
void cm_RequestMoveCredits(int, int, char, int);
void d2_ToggleActionPopupBar(int);
int d2_CreateScrollPerga(void);
int d2_GetFormWindow(int, int);
void d2_AddWindowScrollButtons(int, int, int, int, int);
void cm_RequestKillSpieler(int, int);
int he_SumEventCostsForSubject(int);
void d3_ResetWorldSceneState(void);
void d2_UpdateHudVisibility(int);
void d2_RestoreHudPanels(void);
int gm_AccumulateTyped2(void*);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int ai_IsEntityTurnActive(void*);
int gm_GetEntityMood(void*);
int gm_CalculateGebaeudeValue(void*, int);
int gm_CanEvaluateMaster(void*);
void ch_CancelActionQueue(void*);
void amt_NotifyLowRankEligibility(void*);
void msx_FadeMasterVolumeIfTrackActive(float, int);
int gm_CalcBuildingRoundBalance(void*, int, int*);
void he_FreeAction(HE_ACTION*);
void d3_SetObjectRotation(char*, void*);
void gm_PackGameTime(void*, void*);
int gm_CalcEntityTaxSlots(unsigned short, int*, int);
void sb_PlayVoice(char*, char*, int, int, int, int, int);
void d2_UpdateScrollPerga(void);
int gm_CheckAndCollectEntityDebt(void*, int);
void gm_ResetDynastySlot(int);
float gm_CalcActionCompletionTime(int, int*);
void gm_ModifyHealth(int, int);
void gm_UpdateEntityAgingAndTraining(int);
int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
void cm_RequestFreeEntity(int);
void cm_SendSetGebBesitzer(int, int, int);
void gm_AdjustGebaeudeCondition(char*, int);
unsigned char* gm_FindBuildingOwner(unsigned char*);
unsigned char* ahm_GetWorkshopOwner(unsigned char*);
BUILDING_RECORD* gm_SearchTable67(int);
void gm_HasGuildHall(int);
int gm_CollectBuildingObjectSlots(unsigned char*, void*);
void* sim_StartEntityQueryByType(unsigned char*);
unsigned char* gm_FindBuildingPrimarySlot(unsigned char*);
int init_SpawnBuildingCharacter(int, int, int, int, int);
int gm_SumQueryEntryValues(int, char);
int gm_GetEntityRelation(int, int);
void gm_ReplenishOfficeCandidates(void);
int hst_ShowDueHistoryScroll(int);
void plt_UpdatePlantStages(void*);
int d3snd_QueueSound(int, int, char*, int, int);
void cut_ResetEventSlots(int*);
char cut_RunPendingCutscenes(int);
int srv_FormatStatEntity(void*);
int amt_UpdateAllOffices(void);
int gm_UpdateAllTitles(void);
void gm_UpdateEconomyStats(void);
void gm_GetDisasterState(void*);
void gm_InitDisasterState(int, int, int, float);
void gm_UpdateDisasterState(void);
int gm_UpdateBuildingSubsidies(void);
int gm_AdvanceRoundCounters(int);
int init_AllocateGebaeudeSceneSlot(unsigned char*);
int d2_ShowModalMessageBox(void*, int);
void gm_ApplyHourlyEntityUpdates(void);
void gm_UpdateOwnerBuildings(unsigned int);
static int CheckGameDisc(void);
int ai_PrivilegeAction33AlwaysAllowed(void);
int gm_AlwaysAllowSpecialObjectUse(void);
void main_PlayOutroMovie(void);
int he_DispatchFlaggedEvents(void);
void he_TickApEvents(void);
void ai_SpawnRoundImmigrants(void);
void he_RunDailyActionMaintenance(void);
int gm_RunRoundPostActionsNoop(void);
void* cm_GetCommandResult(int);
int cm_RequestAllocSpieler(int, int, int, short, int, unsigned char, int, int);
void gm_SelectEntityHeadSet(int);
void* gm_AllocMissionJob(int, int, ...);
void srv_InitBuildingTypeTable(void);
void nt_InitBroadcastSocket(int);
int d2_RunNetLobbySetup(void);
void d2_ShowLoadingScreen(void);
void d2_SetProgressPercent(int, int);
void gm_InitGameSession(void);
void gm_CreateSetupFamily(void);
void gm_ShutdownGameRuntime(void);
void main_FadeOutToBlack(void);
void init_AllocateKind0bSceneSlot(void);
void gm_InitCityAndTradeState(unsigned char);
void init_LocalData(void);
void gm_RestockTownMarket(unsigned char);
void gm_InitStartingBuildingsAndWorkers(void);
void gm_UpdateWeatherAndSky(void*, int);
void gm_BeginPlayerTurn(void);
void he_PostSimPersonal(void);
void he_RestartMarktSupervisor(void);
void he_RestartAction0xa6(void);
void he_ClearActivePlayerActions(void);
void d2_RunWorldHudLoop(void);
int cm_RequestUpdateGameTime(void*);
void d2_RunRoundSummaryDialog(void);
int amt_ProcessOfficeElections(void);
void amt_SyncAllOfficeSlots(void);
int cm_EnqueueStagedPacket(void*);
void gm_RunRoundUpdate(void);
int gm_ConvertUnitsToAmount(int, int);
void ls_LoadNetworkGame(void*);
void ls_StartNetworkGame(void*);
void d2_LoadCityMapImage(void);
void d2_InitDefaultBookmarks(void);
void d3_RebuildWorldScene(void);
void d3_RebuildSceneQuadtree(void);
void gm_ApplyGameSettings(void);
int gm_FindRecordById(int);
void init_LoadObjektScene(int);
void init_LoadGebaeudeScene(int);
void d2_EnterBuildingObjekt(char*, int, char*);
void main_RundenBeginn(void);
void main_InitComMovieState(void);
int PlayVideo(int);
void ShutdownVideo(void);
void hst_SetHistoryScrollModeFlag(unsigned char v);
void main_SetLanguageByName(char* language);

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

/* ADDRESS: GOLDDETL 0x0051f960 */
/* ADDRESS: GOLDDE 0x005315c0 */
void gm_AdvanceGameClock(void)
{
	int t;
	int h;
	int m;

	if (((*(unsigned short*) ((char*) &app_RuntimeRecords.gm_SyncGameTime + 0x4)) < 0x17 &&
		 (*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) < 0x17) ||
		(gm_ClientModeFlags & 0x80) != 0) {
		t = ((io_GameOptions.io_OptGameSpeed * 0.00625f + 0.5) * gm_BaseGameSpeedStep);
		h = t / 3600;
		m = (t - h * 3600) / 60;
		gm_AddTime((char*) &app_RuntimeRecords.gm_SyncGameTime, h, m, t - (h * 60 + m) * 60);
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
	UnregisterClassA("Die Gilde", *(HINSTANCE*) app_RuntimeRecords.main_AppInstance);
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
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	cm_InitCommandQueue();
#else
	cm_InitCommandQueuePool();
#endif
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
	if (*(int*) &d2_NewGameSlots.main_IsWindowsNT != 0) {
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
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == 2) {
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

/* ADDRESS: GOLDTL 0x00538700 */
void main_NoopCrashCallback(void)
{
}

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
	if (dd_EnumerateDisplayModes(mode, 0x10, main_GameWindow, *(int*) app_RuntimeRecords.main_AppInstance) &&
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
		if (d3_Init(&g, main_GameWindow, *(int*) app_RuntimeRecords.main_AppInstance)) {
			d3_CreateSceneCameras();
			while (ShowCursor(0) > 0)
				;
			if (g.mode == 3) {
				io_InitDirectInput(main_GameWindow, *(int*) app_RuntimeRecords.main_AppInstance, 1);
				io_SetMouseSensitivity(0x50);
			}
			else {
				io_InitDirectInput(main_GameWindow, *(int*) app_RuntimeRecords.main_AppInstance, 6);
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
				d2_PathTables.d2_MainHwnd = (int) main_GameWindow;
				io_MouseRightBound = d2_ViewportWidth - 8;
				io_MouseBottomBound = (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight));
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
	if (!d3_Init(&g, (HWND) main_GameWindow, (*(int*) (&app_RuntimeRecords.main_AppInstance)))) {
		return 0;
	}
	d3_CreateSceneCameras();
	while (ShowCursor(0) > 0)
		;
	if (topmost == 0) {
		if (d2_NewGameSlots.main_IsWindowsNT == 0) {
			main_ScreensaverWasActive = main_IsScreensaverActive();
			if (main_ScreensaverWasActive != 0) {
				main_SetScreensaverActive((void*) 0);
			}
		}
		io_InitDirectInput((HWND) main_GameWindow, (*(int*) (&app_RuntimeRecords.main_AppInstance)), 1);
		io_SetMouseSensitivity(0x50);
	}
	else {
		io_InitDirectInput((HWND) main_GameWindow, (*(int*) (&app_RuntimeRecords.main_AppInstance)), 6);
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
	d2_PathTables.d2_MainHwnd = (int) main_GameWindow;
	io_MouseRightBound = d2_ViewportWidth - 8;
	io_MouseBottomBound = (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight));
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
	d2_CenterWindowAxes(((Screen*) ((char*) d2_TemplatePool.d2_Forms + 0x4))[screen].image, 3);
	d2_PositionControl(
		0,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) -
			((GOLD_GUI_WINDOW*)
				 d2_FramePool.d2_Windows)[((Screen*) ((char*) d2_TemplatePool.d2_Forms + 0x4))[screen].window]
				.height -
			0x30,
		(
			(GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows
		)[((Screen*) ((char*) d2_TemplatePool.d2_Forms + 0x4))[screen].window]
			.id
	);
	d2_CenterWindowAxes(((Screen*) ((char*) d2_TemplatePool.d2_Forms + 0x4))[screen].window, 1);
#if defined(REBREW_GOLDDE)
	io_AppendText("$ADie Gilde - Gold Edition - Version 2.05$X");
#else
	io_AppendText((char*) 0x73, main_ConnEntries.g_7e25a0);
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
		sprintf(ini, "%s\\include_sfx.ini", app_RuntimeRecords.main_IniDirPath);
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
	fade = d2_StartScreenFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		"BLACK",
		0x5a,
		1
	);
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
		mov edi, offset d2_NewGameSlots ; edi = destination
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
	d2_PositionWindow(((Screen*) ((Page_1038144*) ((char*) d2_TemplatePool.d2_Forms + 0x4)))[screen].image, 3);
	d2_PositionControl(
		0,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) -
			((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))
				[((Screen*) ((Page_1038144*) ((char*) d2_TemplatePool.d2_Forms + 0x4)))[screen].window]
					.height -
			0x30,
		(
			(D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows)
		)[((Screen*) ((Page_1038144*) ((char*) d2_TemplatePool.d2_Forms + 0x4)))[screen].window]
			.slot
	);
	d2_PositionWindow(((Screen*) ((Page_1038144*) ((char*) d2_TemplatePool.d2_Forms + 0x4)))[screen].window, 1);
#if defined(REBREW_GOLDDETL)
	io_AppendText("$ADie Gilde - Gold Edition - Version 2.05$X");
#else
	io_AppendText((char*) 0x73, main_ConnEntries.g_7e25a0);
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
		sprintf(ini, "%s\\include_sfx.ini", app_RuntimeRecords.main_IniDirPath);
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
	fade = d2_StartScreenFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		"BLACK",
		0x5a,
		1
	);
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
		mov edi, offset d2_NewGameSlots ; edi = destination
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
#define WINDOW_VERSION_BUF main_ConnEntries.g_7e25a0
#define WINDOW_FULLSCREEN_MODE 3
#else
#define WINDOW_VERSION_BUF main_ConnEntries.g_7e25a0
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
	main_FormatGameVersion(WINDOW_VERSION_BUF);
	sprintf(title, " %s", WINDOW_VERSION_BUF);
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
#undef WINDOW_VERSION_BUF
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
	(*(int*) &gm_ClockTimestampNow) = 0;
	(*(short*) ((char*) &gm_ClockTimestampNow + 0x4)) = 6;
	(*(int*) ((char*) &gm_ClockTimestampNow + 0x6)) = 0;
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
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == COUNT_ACCEPT_ACTION) {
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
			sprintf(
				io_SaveRegistry.ls_NetworkSavePath,
				"%s/%s.net",
				main_CitiesDataPath,
				app_RuntimeRecords.d2_SelectedPlayerName
			);
			strcpy(app_RuntimeRecords.nt_IniHostName, "127.0.0.1");
			*(int*) &gm_ClientModeFlags |= 0x10;
			main_ConnEntries.nt_LocalSessionInfo.player_count = gm_PlayerCount;
			main_ConnEntries.nt_LocalSessionInfo.record_size = 0x6a;
			main_ConnEntries.nt_LocalSessionInfo.a = 1;
			main_ConnEntries.nt_LocalSessionInfo.b = 1;
			main_ConnEntries.nt_LocalSessionInfo.server_port = d2_NewGameSlots.nt_ServerPort;
			strcpy(main_ConnEntries.nt_LocalSessionInfo.player_name, app_RuntimeRecords.d2_SelectedPlayerName);
			lobbycommands_MainState.d2_BrowserSelectedHost.info = main_ConnEntries.nt_LocalSessionInfo;
			lobbycommands_MainState.d2_BrowserSelectedHost.slot_state = 0x3f;
			d3_SetViewport(
				d3_ViewportRight_2 - d3_ViewportLeft_2,
				d3_ViewportBottom_2 - d3_ViewportTop_2,
				d3_ViewportLeft_2,
				d3_ViewportTop_2,
				*(int*) &d3_SceneCtxData.d3_ViewportZNear,
				*(int*) &d3_ViewportZFar,
				*(int*) &d3_FrameDepthBuffers.d3_ProjectionDist,
				d2_ViewportWidth,
				(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))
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
		sprintf(networkSavePath, "gamedata/network/%s.SAV", io_SaveRegistry.ls_NetworkSavePath);
		saveStream = vfs_Tfopen(networkSavePath, "rb", vfs_RootDir);
		if (saveStream != 0) {
			ls_LoadSavegameHeader(saveStream, saveHeader);
			gm_PlayerCount = saveHeader[0x31];
			memcpy(app_RuntimeRecords.nt_IniHostName, "127.0.0.1", 10);
			*(int*) &gm_ClientModeFlags |= 0x50;
			main_ConnEntries.nt_LocalSessionInfo.player_count = gm_PlayerCount;
			main_ConnEntries.nt_LocalSessionInfo.record_size = 0x6a;
			main_ConnEntries.nt_LocalSessionInfo.a = 1;
			main_ConnEntries.nt_LocalSessionInfo.b = 4;
			main_ConnEntries.nt_LocalSessionInfo.server_port = d2_NewGameSlots.nt_ServerPort;
			stringIndex = 0;
			do {
				copiedCharacter = saveHeader[5 + stringIndex];
				main_ConnEntries.nt_LocalSessionInfo.player_name[stringIndex] = copiedCharacter;
				stringIndex++;
			} while (copiedCharacter != 0);
			stringIndex = 0;
			do {
				copiedCharacter = io_SaveRegistry.ls_NetworkSavePath[stringIndex];
				main_ConnEntries.nt_LocalSessionInfo.rest[stringIndex] = copiedCharacter;
				stringIndex++;
			} while (copiedCharacter != 0);
			memcpy(main_ConnEntries.nt_LocalSessionInfo.rest + 0x20, saveHeader + 0x78, 0x20);
			lobbycommands_MainState.d2_BrowserSelectedHost.info = main_ConnEntries.nt_LocalSessionInfo;
			memset(
				&lobbycommands_MainState.lb_SavedPlayerConfig,
				0,
				sizeof(lobbycommands_MainState.lb_SavedPlayerConfig)
			);
			lobbycommands_MainState.d2_BrowserSelectedHost.slot_state = 0x7f;
			lobbycommands_MainState.lb_SavedPlayerConfig.flags = *(int*) (saveHeader + 0x60) & 0xff;
			lobbycommands_MainState.lb_SavedPlayerConfig.difficulty = *(int*) (saveHeader + 0x6c) & 0xff;
			stringIndex = 0;
			do {
				copiedCharacter = saveHeader[0x40 + stringIndex];
				lobbycommands_MainState.lb_SavedPlayerConfig.first_name[stringIndex] = copiedCharacter;
				stringIndex++;
			} while (copiedCharacter != 0);
			if (*(int*) saveHeader >= 0x10054) {
				stringIndex = 0;
				do {
					copiedCharacter = saveHeader[0x50 + stringIndex];
					lobbycommands_MainState.lb_SavedPlayerConfig.last_name[stringIndex] = copiedCharacter;
					stringIndex++;
				} while (copiedCharacter != 0);
				lobbycommands_MainState.lb_SavedPlayerConfig.map_or_speed = *(int*) (saveHeader + 0x63) & 0xff;
				lobbycommands_MainState.lb_SavedPlayerConfig.start_year = *(int*) (saveHeader + 0x64);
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
	GetPrivateProfileStringA("Network", "Host", "127.0.0.1", buf, 0x104, io_SaveRegistry.io_GameIniPath);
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
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if ((d2_MouseInputTables.d2_DialogButtonAction != -1 || io_LastKeyCode == 0x1c) &&
			(d2_CurrentElementId == ok || io_LastKeyCode == 0x1c)) {
			result = 1;
			strcpy(buf, (char*) d2_GetControlValue(e));
			strcpy(app_RuntimeRecords.nt_IniHostName, buf);
			WritePrivateProfileStringA("Network", "Host", buf, io_SaveRegistry.io_GameIniPath);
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
#define BROWSER_WINDOW_FONT ((int) ((Win_1015f40*) (&d2_FramePool.d2_Windows)) + 0x26c)
#define BROWSER_RADIO_SELECTION ((int) d2_FramePool.d2_RadioGroups + 0x8)
#else
#define BROWSER_CONTROL_STRIDE 0x2f4
#define BROWSER_CONTROL_FLAGS 0x5c
#define BROWSER_CONTROL_KIND 0x1d0
#define BROWSER_WINDOW_STRIDE 0x3cc
#define BROWSER_WINDOW_FONT ((int) ((char*) &d2_FramePool.d2_Windows + 0x27c))
#define BROWSER_RADIO_SELECTION ((int) d2_FramePool.d2_RadioGroups + 0x8)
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
		(int) txt_TextTable.txt_TextEntries[7357],
		(int) txt_TextTable.txt_TextEntries[7358],
		(int) txt_TextTable.txt_TextEntries[7359]
	);
	d2_SetElementEnabled(buttons[0], 0);
	while (main_RunFrameLoop((int) d2_ShowServerBrowser, 0x24087) != 0) {
		if (gm_GameTicks > last_refresh_tick + 0x5dc || refresh != 0) {
			int scan_message_dialog;
			save_match = 1;
			d2_SuppressOverlay = 1;
			scan_message_dialog = d2_OpenMessageBox((int) txt_TextTable.txt_TextEntries[7345], 0);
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
				*(int*) (element * BROWSER_CONTROL_STRIDE + BROWSER_CONTROL_FLAGS + (int) d2_GuiElementTable) = 1;
				if (hosts[row].size == 0x3f && hosts[row].player_count >= hosts[row].player_limit) {
					d2_SetElementEnabled(element, 0);
				}
				*(int*) (element * BROWSER_CONTROL_STRIDE + BROWSER_CONTROL_KIND + (int) d2_GuiElementTable) = 3;
				d2_AddToRadioGroup(group, element);
				server_row_controls[row][1] =
					d2_CreateChildWindow(0x88, row * 0x80 + 0xc, 400, 0x78, 0x10, d2_CurrentWindowId);
				d2_SetElementFont(*(int*) (d2_CurrentWindowId * BROWSER_WINDOW_STRIDE + BROWSER_WINDOW_FONT), 0x53);
				io_AppendText((char*) (0x1cbc), hosts[row].address, hosts[row].name, hosts[row].player_limit);
			}
			refresh = 0;
			last_refresh_tick = gm_GameTicks;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == buttons[0]) {
				selection = *(int*) (group * 0x8c + BROWSER_RADIO_SELECTION);
				if (selection != -1) {
					strcpy(app_RuntimeRecords.nt_IniHostName, hosts[selection].address);
					WritePrivateProfileStringA(
						"Network",
						"Host",
						app_RuntimeRecords.nt_IniHostName,
						io_SaveRegistry.io_GameIniPath
					);
					d2_DialogCloseRequested = 1;
					host_confirmed = 1;
					memcpy((void*) ((int) &lobbycommands_MainState.d2_BrowserSelectedHost), &hosts[selection], 0x80);
					if (load_saved_game != 0 && hosts[selection].size == 0x7f) {
						strcpy(app_RuntimeRecords.d2_SelectedPlayerName, hosts[selection].name);
						strcpy(io_SaveRegistry.ls_NetworkSavePath, hosts[selection].save_name);
						strcpy(
							(char*) ((int) &main_ConnEntries.nt_LocalSessionInfo + 0x2a),
							hosts[selection].save_name
						);
						*(int*) &gm_ClientModeFlags |= 0x40;
						sprintf(savePath, "Gamedata\\network\\%s.SAV", io_SaveRegistry.ls_NetworkSavePath);
						memset(&header2, 0, sizeof(header2));
						stream = (int) vfs_Tfopen(savePath, "rb", vfs_RootDir);
						if (stream != 0) {
							ls_LoadSavegameHeader((void*) stream, (char*) &header2);
							CloseVfsStream((void*) stream);
						}
						memset((void*) ((int) lobbycommands_MainState.lb_SavedPlayerConfig.first_name), 0, 0x30);
						lobbycommands_MainState.lb_SavedPlayerConfig.flags = header2.flags;
						lobbycommands_MainState.lb_SavedPlayerConfig.difficulty = header2.difficulty;
						strcpy(
							(char*) ((int) lobbycommands_MainState.lb_SavedPlayerConfig.first_name),
							header2.first_name
						);
						if (header2.version >= 0x10054) {
							strcpy(
								(char*) ((int) lobbycommands_MainState.lb_SavedPlayerConfig.last_name),
								header2.last_name
							);
							lobbycommands_MainState.lb_SavedPlayerConfig.map_or_speed = header2.map_or_speed;
							lobbycommands_MainState.lb_SavedPlayerConfig.start_year = header2.start_year;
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
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1) {
			d2_DialogCloseRequested = 1;
			result = 0;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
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
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1) {
			d2_DialogCloseRequested = 1;
			result = 0;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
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

	d2_BoundsBlock.d2_DirtyMinX = 0;
	d2_BoundsBlock.d2_DirtyMaxX = 1;
	d2_BoundsBlock.d2_DirtyMaxY = 1;
	d2_BoundsBlock.d2_DirtyMinY = 2;
	w = d2_CreateWindow(0x20, 0x60, 0x26c, 0x190, 0x15);
	t = d2_GetWindowListItem(-1, w, io_AppendText("$3ABetrag:%m"));
	d2_SetElementValue(t, 0, 0x2710, 0);
	while (main_RunFrameLoop((int) d2_ShowAmountDialog, 0x24087) != 0) {
		if (io_LastKeyCode == 1) {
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
	((D2_CONTROL_TL*) (d2_GuiElementTable))[id].value_06c = 1;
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
	*(int*) ((char*) d2_GuiElementTable + off + 0x5c) = 1;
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
	io_LastKeyCode = 0;
	evt_ResetCurrentContextId();
	fade_sprite = (char*) d2_StartScreenFade(
		0,
		0,
		(*(short*) &d2_ViewportWidth),
		(*(short*) &(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))),
		"BLACK",
		0,
		1
	);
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
		(*(short*) &(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))),
		0,
		0,
		*(int*) &d3_SceneCtxData.d3_ViewportZNear,
		*(int*) &d3_ViewportZFar,
		*(int*) &d3_FrameDepthBuffers.d3_ProjectionDist,
		(*(short*) &d2_ViewportWidth),
		(*(short*) &(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)))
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
		mov edi, offset d2_NewGameSlots     ; edi = destination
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
	d2_BoundsBlock.d2_DirtyMaxX = (*(short*) &d2_ViewportWidth);
	d2_SuppressOverlay = 0;
	d2_BoundsBlock.d2_DirtyMinX = 0;
	d2_BoundsBlock.d2_DirtyMaxY = 0;
	d2_BoundsBlock.d2_DirtyMinY = (*(short*) &(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)));
	d2_ClearScreen();
	d2_SetBackdropResource(0x797);
	restore_backdrop = 0;
	dialog_id = d2_LoadForm(0, 0, "MENU\\MAIN_MENU");
	d2_CenterForm(dialog_id, 3);
	d2_SetForm(dialog_id, 0);
	menu_window_id = d2_CurrentWindowId;
	menu_button_ids[3] = d2_AddStatusTextButton(0, (int) txt_TextTable.txt_TextEntries[7267], menu_window_id);
	menu_button_ids[6] = d2_AddStatusTextButton(1, (int) txt_TextTable.txt_TextEntries[7260], menu_window_id);
	tutorial_button = d2_AddStatusTextButton(2, (int) txt_TextTable.txt_TextEntries[16153], menu_window_id);
	menu_button_ids[2] = d2_AddStatusTextButton(3, (int) txt_TextTable.txt_TextEntries[7268], menu_window_id);
	menu_button_ids[7] = d2_AddStatusTextButton(4, (int) txt_TextTable.txt_TextEntries[7262], menu_window_id);
	credits_button = d2_AddStatusTextButton(7, (int) txt_TextTable.txt_TextEntries[7269], menu_window_id);
	menu_button_ids[5] = d2_AddStatusTextButton(8, (int) txt_TextTable.txt_TextEntries[7270], menu_window_id);
	if (main_MenuSaveToolMode == 0) {
		menu_button_ids[8] = d2_AddStatusTextButton(5, (int) txt_TextTable.txt_TextEntries[7263], menu_window_id);
		menu_button_ids[0] = d2_AddStatusTextButton(6, (int) txt_TextTable.txt_TextEntries[7264], menu_window_id);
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
	d2_StartScreenFade(
		0,
		0,
		(*(short*) &d2_ViewportWidth),
		(*(short*) &(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))),
		"BLACK",
		0x5a,
		10
	);
	io_LastKeyCode = 0;
	msx_SetFadeDuration(2000);
	read_profile = GetPrivateProfileStringA;
	do {
		d2_UpdateRadioGroup(radio_group_id);
		if (restore_backdrop) {
			d2_SetBackdropResource(0x797);
			restore_backdrop = 0;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0 && d2_CurrentElementId != -1) {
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
					strcpy(app_RuntimeRecords.d2_SelectedPlayerName, "Tutorial");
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
		if (io_LastKeyCode == 1) {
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
			main_RunFrameLoop(0, hud_State.main_LoopFlags);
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
	*(unsigned char*) &io_LastKeyCode = 0;
	evt_ResetCurrentContextId();
	fade_sprite = (char*) d2_StartScreenFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		"BLACK",
		0,
		1
	);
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
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		0,
		0,
		*(int*) &d3_SceneCtxData.d3_ViewportZNear,
		*(int*) &d3_ViewportZFar,
		*(int*) &d3_FrameDepthBuffers.d3_ProjectionDist,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))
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
		mov edi, offset d2_NewGameSlots     ; edi = destination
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
	d2_BoundsBlock.d2_DirtyMaxX = d2_ViewportWidth;
	d2_SuppressOverlay = 0;
	d2_BoundsBlock.d2_DirtyMinX = 0;
	d2_BoundsBlock.d2_DirtyMaxY = 0;
	d2_BoundsBlock.d2_DirtyMinY = (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight));
	d2_ClearScreen();
	d2_SetBackdropResource(0x797);
	restore_backdrop = 0;
	dialog_id_or_music_track = d2_LoadForm(0, 0, "MENU\\MAIN_MENU");
	d2_CenterForm(dialog_id_or_music_track, 3);
	d2_SetForm(dialog_id_or_music_track, 0);
	menu_window_id = d2_CurrentWindowId;
	menu_button_ids[MENU_BUTTON_NEW_GAME] =
		d2_AddMainMenuButton(0, (int) txt_TextTable.txt_TextEntries[7267], menu_window_id);
	menu_button_ids[MENU_BUTTON_LOAD_GAME] =
		d2_AddMainMenuButton(1, (int) txt_TextTable.txt_TextEntries[7260], menu_window_id);
	menu_button_ids[MENU_BUTTON_TUTORIAL] =
		d2_AddMainMenuButton(2, (int) txt_TextTable.txt_TextEntries[16153], menu_window_id);
	menu_button_ids[MENU_BUTTON_NETWORK] =
		d2_AddMainMenuButton(3, (int) txt_TextTable.txt_TextEntries[7268], menu_window_id);
	menu_button_ids[MENU_BUTTON_GAME_OPTIONS] =
		d2_AddMainMenuButton(4, (int) txt_TextTable.txt_TextEntries[7262], menu_window_id);
	menu_button_ids[MENU_BUTTON_CREDITS] =
		d2_AddMainMenuButton(7, (int) txt_TextTable.txt_TextEntries[7269], menu_window_id);
	menu_button_ids[MENU_BUTTON_QUIT] =
		d2_AddMainMenuButton(8, (int) txt_TextTable.txt_TextEntries[7270], menu_window_id);
	if (main_MenuSaveToolMode == 0) {
		menu_button_ids[MENU_BUTTON_GRAPHICS_OPTIONS] =
			d2_AddMainMenuButton(5, (int) txt_TextTable.txt_TextEntries[7263], menu_window_id);
		menu_button_ids[MENU_BUTTON_SOUND_OPTIONS] =
			d2_AddMainMenuButton(6, (int) txt_TextTable.txt_TextEntries[7264], menu_window_id);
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
	d2_StartScreenFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		"BLACK",
		0x5a,
		10
	);
	*(unsigned char*) &io_LastKeyCode = 0;
	msx_SetFadeDuration(2000);
	read_profile = GetPrivateProfileStringA;
	do {
		d2_UpdateRadioGroup(setup_bytes_or_radio_group_id);
		if (restore_backdrop) {
			d2_SetBackdropResource(0x797);
			restore_backdrop = 0;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0 && d2_CurrentElementId != -1) {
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
					strcpy(app_RuntimeRecords.d2_SelectedPlayerName, "Tutorial");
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
		if (*(unsigned char*) &io_LastKeyCode == 1) {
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
			main_RunFrameLoop(0, hud_State.main_LoopFlags);
		}
		Sleep(1000);
	}
	msx_SetFadeDuration(5000);
}
#endif

#pragma optimize("y", on)

#undef BROWSER_CONTROL_STRIDE
#undef BROWSER_CONTROL_FLAGS
#undef BROWSER_CONTROL_KIND
#undef BROWSER_WINDOW_STRIDE
#undef BROWSER_WINDOW_FONT
#undef BROWSER_RADIO_SELECTION
#undef WM_PRIVATE_7E7
#undef WM_MOUSEHWHEEL_VALUE
#undef WM_GETMINMAXINFO_VALUE
#undef D3DERR_DEVICELOST_VALUE
#ifdef d2_ReleaseQuadVertexBufferThunk
#undef d2_ReleaseQuadVertexBufferThunk
#endif

/* 1. gm_InitCivicBuildings (GOLDTL 0x0053abe0) */

/* ADDRESS: GOLDTL 0x0053abe0 */
/* ADDRESS: GOLDDETL 0x005223e0 */
/* ADDRESS: GOLDDE 0x00534040 */
void gm_InitCivicBuildings(unsigned int ownerSlot)
{
	BUILDING_RECORD* bld;
	OBJECT_INSTANCE* slot;
	int n;

	bld = gm_StartFilteredEntitySearch(1, 0, 6);
	if (bld != 0) {
		*(CIVIC_BLK16*) (((char*) bld) + 5) = *(CIVIC_BLK16*) "Home-Sweet-Home";
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 1, 0, 0x13);
		if (slot != 0) {
			d3_UpdateEntityStageMeshes((char*) bld, (char*) slot, ownerSlot);
		}
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x15, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x17, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x18, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x14, 1, gm_ActiveTownIndex, 0);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x20);
	if (bld != 0) {
		bld->owner_slot_index.s16 = ownerSlot;
		bld->slot_index.s16 = ownerSlot;
		n = 3;
		do {
			cm_RequestAssignWorker((int) bld, 0, 10, 0);
			n--;
		} while (n);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 0x19, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x2a);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 0x14, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d7, 0x0f, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d6, 0x0f, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x158, 10, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x1e);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x1f);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x12);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x14);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0xf7, 1, gm_ActiveTownIndex, 0);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x32);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cb, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cc, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 10, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x21);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x19);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x34);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cb, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cc, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 10, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x36);
	if (bld == 0) {
		return;
	}
	gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
}

/* 2. ch_CreateCharacterAtSceneObject (GOLDTL 0x0053b090) */

/* ADDRESS: GOLDDETL 0x00522890 */
/* ADDRESS: GOLDDE 0x005344f0 */
Figure* ch_CreateCharacterAtSceneObject(char* res, char* kind, int anim)
{
	float box[4];
	char* h;
	Figure* f;

	h = d3_FindSceneObject(0, 0x100, 0, res);
	if (h == 0) {
		return 0;
	}
	d3_TransformPoint(h, (float*) (h + 0x4c), box);
	f = (Figure*) ch_CreateAtPosition(kind, box);
	if (f != 0) {
		float pos[3];
		float at[3];

		pos[0] = 0.0f;
		pos[1] = 0.0f;
		pos[2] = 0.0f;
		d3_TransformDirection(h, ((char*) d3_UnitAxisVectors), at);
		pos[1] = d3_SignedPlanarAngle((float*) d3_UnitAxisVectors, at);
		d3_SetObjectRotation((char*) f->model, pos);
		ch_PlaceOnGround(f, 0);
#if defined(REBREW_GOLD)
		/* Gold stores the owner four bytes before the later model layout. */
		*(Figure**) ((char*) f->model + 0x200) = f;
#else
		f->model->owner = f;
#endif
		d3_InvalidateSubTreeFlags(f->model, 1);
		ch_PreloadCharacterMotions(f, 1, "bewegung/gehen");
		f->model->x48 = 0;
		f->speed = 0.7f;
		f->target = -1;
		f->active = 1;
		f->state = 4;
		RegisterStatusText(f->model, (int) txt_TextTable.txt_TextEntries[6896 + anim], 0);
	}
	return f;
}

/* 3. d2_RunChooseTalentDialog (GOLDTL 0x0053b1b0) */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00534680 */
/* ADDRESS: GOLDDE 0x00534610 */
int d2_RunChooseTalentDialog(void)
{
	int v_len;
	int v_id;
	int dlg;
	int v_first;
	int v_ret;
	int id;
	int st[11];
	int ids[14];
	int i;
	int j;
	int k;
	int y;
	int act;

	v_ret = 0;
	memset((void*) (((int*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection))) + 6), 0, 24);
	v_first = 1;
	v_len = 0x7e;
	memcpy(st, (void*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)), 44);
	v_id = -1;

	for (i = 4; i < 6; i++) {
		if (i < 4) {
			st[6 + st[i]] = st[6 + st[i]] + 21.0f;
		}
		else {
			st[6 + st[i]] = st[6 + st[i]] + 63.0;
		}
	}

	memcpy((void*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)), st, 44);

	dlg = d2_LoadForm(0, 0, "menu\\choosecharacter_talent");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) 0x1ae2);

	if (main_RunFrameLoop((int) d2_RunChooseTalentDialog, 0x12d6) != 0) {
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}

			if (v_first != 0) {
				d2_SetForm(dlg, 1);
				io_AppendText("$C$A");

				i = 0;
				y = 0x1c;
				for (; y < 0xd5; i++, y += 0x25) {
					io_AppendText("%s:$N", i + 0x16b7);
					d2_DrawSegmentedBar(0xd2, y, st[6 + i], 0x4d9);

					id = d2_AddElementToWindow(
						(*(short*) (d2_CurrentWindow + 8)) - 0x2c,
						i * 0x25 + 0x1c,
						0x519,
						d2_CurrentWindowId
					);
					ids[2 * i] = id;
					(((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].value_04c) = 1;
					(((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].flags_1c0) = 3;

					id = d2_AddElementToWindow(
						(*(short*) (d2_CurrentWindow + 8)) - 0x18,
						i * 0x25 + 0x1c,
						0x51a,
						d2_CurrentWindowId
					);
					ids[2 * i + 1] = id;
					(((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].value_04c) = 1;
					(((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].flags_1c0) = 3;
				}

				io_AppendText((char*) 0x1ae3);
				d2_DrawSegmentedBar(0xd2, 0xec, v_len, 0x4d9);
				v_id = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x1ae4));

				for (i = 0; i < 5; i++) {
					if (st[6 + i] > (((int*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection))) + 6)[i]) {
						id = ids[2 * i];
						(((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].hidden) = 0;
						(*(int*) ((char*) d2_GuiElementTable + (id) * sizeof(D2_CONTROL_GOLD) + 0x50)) = 0;
					}
					else {
						id = ids[2 * i];
						(((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].hidden) = 1;
						(*(int*) ((char*) d2_GuiElementTable + (id) * sizeof(D2_CONTROL_GOLD) + 0x50)) = 1;
					}

					if (v_len > 0 && st[6 + i] < 126.0f) {
						id = ids[2 * i + 1];
						(((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].hidden) = 0;
						(*(int*) ((char*) d2_GuiElementTable + (id) * sizeof(D2_CONTROL_GOLD) + 0x50)) = 0;
					}
					else {
						id = ids[2 * i + 1];
						(((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].hidden) = 1;
						(*(int*) ((char*) d2_GuiElementTable + (id) * sizeof(D2_CONTROL_GOLD) + 0x50)) = 1;
					}
				}

				v_first = 0;
			}

			if (v_len != 0) {
				d2_SetElementEnabled(v_id, 0);
			}
			else {
				d2_SetElementEnabled(v_id, 1);
			}

			act = d2_MouseInputTables.d2_DialogButtonAction;
			if (act != -1) {
				if (act == 0 || io_LastKeyCode == 0x1c) {
					v_ret = 1;
					for (i = 0; i < 5; i++) {
						d2_NewGameSlots.d2_MenuPlayerSetup[0x50 + i] = (char) st[6 + i];
					}

					switch (st[4]) {
					case 0:
						d2_NewGameSlots.d2_MenuPlayerSetup[0] = 0x1c;
						break;
					case 1:
						d2_NewGameSlots.d2_MenuPlayerSetup[0] = 0x31;
						break;
					case 2:
						d2_NewGameSlots.d2_MenuPlayerSetup[0] = 4;
						break;
					case 3:
						d2_NewGameSlots.d2_MenuPlayerSetup[0] = 0x37;
						break;
					case 4:
						d2_NewGameSlots.d2_MenuPlayerSetup[0] = 0x10;
						break;
					}

					switch (st[5]) {
					case 0:
						d2_NewGameSlots.d2_MenuPlayerSetup[1] = 0x1c;
						break;
					case 1:
						d2_NewGameSlots.d2_MenuPlayerSetup[1] = 0x25;
						break;
					case 2:
						d2_NewGameSlots.d2_MenuPlayerSetup[1] = 4;
						break;
					case 3:
						d2_NewGameSlots.d2_MenuPlayerSetup[1] = 0;
						break;
					case 4:
						d2_NewGameSlots.d2_MenuPlayerSetup[1] = 0x49;
						break;
					}

					memcpy((void*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)), st, 44);
					d2_DialogCloseRequested = 1;
				}
				else if (act == 1) {
					d2_DialogCloseRequested = 1;
					continue;
				}

				if (act == 0x519 || act == 0x51a) {
					j = 0;
					v_first = 1;
					for (; j < 0xc; j++) {
						if (d2_CurrentElementId != ids[j]) {
							continue;
						}

						k = j / 2;
						if (j % 2 != 0) {
							if (v_len > 0) {
								st[6 + k] = st[6 + k] + 21.0f;
								v_len = v_len - 21.0f;
							}
						}
						else if (
							st[6 + k] >
							(((int*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection))) + 6)[k]
						) {
							st[6 + k] = st[6 + k] - 21.0f;
							v_len = v_len + 21.0f;
						}
					}
				}
			}
		} while (main_RunFrameLoop((int) d2_RunChooseTalentDialog, 0x12d6) != 0);
	}

	d2_DestroyForm(dlg);
	return v_ret;
}
#else

/* ADDRESS: GOLDTL 0x0053b1b0 */
/* ADDRESS: GOLDDETL 0x005229b0 */
int d2_RunChooseTalentDialog(void)
{
	int v_len;
	int v_id;
	int dlg;
	int v_first;
	int v_ret;
	int id;
	int st[11];
	int ids[14];
	int i;
	int j;
	int k;
	int y;
	int act;

	v_ret = 0;
	memset((void*) (((int*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection))) + 6), 0, 24);
	v_first = 1;
	v_len = 0x7e;
	memcpy(st, (void*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)), 44);
	v_id = -1;
	for (i = 4; i < 6; i++) {
		if (i < 4) {
			st[6 + st[i]] = (st[6 + st[i]] + 21.0f);
		}
		else {
			st[6 + st[i]] = (st[6 + st[i]] + 63.0);
		}
	}
	memcpy((void*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)), st, 44);
	dlg = d2_LoadForm(0, 0, "menu\\choosecharacter_talent");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x1ae2));
	if (main_RunFrameLoop((int) d2_RunChooseTalentDialog, 0x12d6) != 0) {
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (v_first != 0) {
				d2_SetForm(dlg, 1);
				io_AppendText("$C$A");
				for (i = 0; i < 5; i++) {
					y = i * 0x25 + 0x1c;
					io_AppendText("%s:$N", i + 0x16b7);
					d2_DrawSegmentedBar(0xd2, y, st[6 + i], 0x4d9);
					id = d2_AddElementToWindow((*(int*) (d2_CurrentWindow + 0xc)) - 0x2c, y, 0x519, d2_CurrentWindowId);
					ids[2 * i] = id;
					(((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_05c) = 1;
					(((D2_CONTROL_TL*) d2_GuiElementTable)[id].flags_1d0) = 3;
					id = d2_AddElementToWindow((*(int*) (d2_CurrentWindow + 0xc)) - 0x18, y, 0x51a, d2_CurrentWindowId);
					ids[2 * i + 1] = id;
					(((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_05c) = 1;
					(((D2_CONTROL_TL*) d2_GuiElementTable)[id].flags_1d0) = 3;
				}
				io_AppendText((char*) (0x1ae3));
				d2_DrawSegmentedBar(0xd2, 0xec, v_len, 0x4d9);
				v_id = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1ae4)));
				for (i = 0; i < 5; i++) {
					if (st[6 + i] > (((int*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection))) + 6)[i]) {
						id = ids[2 * i];
						(((D2_CONTROL_TL*) d2_GuiElementTable)[id].disabled) = 0;
						(((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_060) = 0;
					}
					else {
						id = ids[2 * i];
						(((D2_CONTROL_TL*) d2_GuiElementTable)[id].disabled) = 1;
						(((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_060) = 1;
					}
					if (v_len > 0 && st[6 + i] < 126.0f) {
						id = ids[2 * i + 1];
						(((D2_CONTROL_TL*) d2_GuiElementTable)[id].disabled) = 0;
						(((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_060) = 0;
					}
					else {
						id = ids[2 * i + 1];
						(((D2_CONTROL_TL*) d2_GuiElementTable)[id].disabled) = 1;
						(((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_060) = 1;
					}
				}
				v_first = 0;
			}
			if (v_len != 0) {
				d2_SetElementEnabled(v_id, 0);
			}
			else {
				d2_SetElementEnabled(v_id, 1);
			}
			act = d2_MouseInputTables.d2_DialogButtonAction;
			if (act != -1) {
				if (act == 2 || io_LastKeyCode == 0x1c) {
					v_ret = 1;
					for (i = 0; i < 5; i++) {
						((char*) ((int) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x50)))[i] = st[6 + i];
					}
					switch (st[4]) {
					case 0:
						*(char*) ((int) d2_NewGameSlots.d2_MenuPlayerSetup) = 0x1c;
						break;
					case 1:
						*(char*) ((int) d2_NewGameSlots.d2_MenuPlayerSetup) = 0x31;
						break;
					case 2:
						*(char*) ((int) d2_NewGameSlots.d2_MenuPlayerSetup) = 4;
						break;
					case 3:
						*(char*) ((int) d2_NewGameSlots.d2_MenuPlayerSetup) = 0x37;
						break;
					case 4:
						*(char*) ((int) d2_NewGameSlots.d2_MenuPlayerSetup) = 0x10;
						break;
					}
					switch (st[5]) {
					case 0:
						*(char*) (((int) d2_NewGameSlots.d2_MenuPlayerSetup) + 1) = 0x1c;
						break;
					case 1:
						*(char*) (((int) d2_NewGameSlots.d2_MenuPlayerSetup) + 1) = 0x25;
						break;
					case 2:
						*(char*) (((int) d2_NewGameSlots.d2_MenuPlayerSetup) + 1) = 4;
						break;
					case 3:
						*(char*) (((int) d2_NewGameSlots.d2_MenuPlayerSetup) + 1) = 0;
						break;
					case 4:
						*(char*) (((int) d2_NewGameSlots.d2_MenuPlayerSetup) + 1) = 0x49;
						break;
					}
					d2_DialogCloseRequested = 1;
					memcpy((void*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)), st, 44);
				}
				else if (act == 1) {
					d2_DialogCloseRequested = 1;
					continue;
				}
				if (act == 0x519 || act == 0x51a) {
					j = 0;
					v_first = 1;
					for (; j < 0xc; j++) {
						if (d2_CurrentElementId != ids[j]) {
							continue;
						}
						k = j / 2;
						if (j % 2 != 0) {
							if (v_len > 0) {
								st[6 + k] = (st[6 + k] + 21.0f);
								v_len = (v_len - 21.0f);
							}
						}
						else if (
							st[6 + k] >
							(((int*) &(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection))) + 6)[k]
						) {
							st[6 + k] = (st[6 + k] - 21.0f);
							v_len = (v_len + 21.0f);
						}
					}
				}
			}
		} while (main_RunFrameLoop((int) d2_RunChooseTalentDialog, 0x12d6) != 0);
	}
	d2_DestroyForm(dlg);
	return v_ret;
}
#endif

/* 4. d2_ChooseCharacterModel (GOLDTL 0x0053b6b0) */

#if defined(REBREW_GOLD)
#define MODEL_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].value_04c)
#define MODEL_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].flags_1c0)
#define MODEL_SELECTION_FLAG_OFFSET 0x211
#define MODEL_SELECTION_FLAG_MASK 0xfb
#else
#define MODEL_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_05c)
#define MODEL_CONTROL_FLAGS(id) (((D2_CONTROL_TL*) d2_GuiElementTable)[id].flags_1d0)
#define MODEL_SELECTION_FLAG_OFFSET 0x215
#define MODEL_SELECTION_FLAG_MASK 0xfe
#endif

/* ADDRESS: GOLDTL 0x0053b6b0 */
/* ADDRESS: GOLDDETL 0x00522eb0 */
/* ADDRESS: GOLDDE 0x00534b30 */
unsigned int d2_ChooseCharacterModel(int jobCode)
{
	int selected = 0;
	char name[0x30];
	int next_btn;
	int prev_btn;
	int confirm_btn;
	int prev_idx = -1;
	float pos[4];
	void* gfx_script;
	void* character = 0;
	char maenner[17][0x20] = {
		"patrizier_MANN2",
		"wirt_DICKER",
		"arbeiter_MANN",
		"wirt3_MANN",
		"wirt2_DICKER",
		"buerger_MANN",
		"buerger2_MANN",
		"domherr_KUTTE",
		"buerger3_DICKER",
		"patrizier_MANN2",
		"offizier_SOLDAT",
		"DIEB2_KUTTE",
		"raeubermeister_SOLDAT",
		"Nekromant_MEISTER",
		"zigeunermeister_MANN3",
		"schneider3_DICKER",
		""
	};
	char frauen[17][0x20] = {
		"patrizierin_FRAU",
		"handwerkerin3_FRAU",
		"handwerkerin2_FRAU",
		"handwerkerin_FRAU",
		"magd_FRAU",
		"buergerin3_FRAU",
		"Bauerin_FRAU",
		"minerin2_FRAU",
		"buergerin2_FRAU",
		"buergerin2_FRAU",
		"buergerin_FRAU",
		"arbeiterin_FRAU",
		"minerin_FRAU",
		"feldarbeiterin_FRAU",
		"zigeunerin_FRAU",
		"schneiderin3_FRAU",
		""
	};
	void* dummy_spieler;
	int maenner_count;
	int frauen_count;
	int idx;
	char* p;
	int i;
	char c;

	idx = gm_MapEntityStatRange(jobCode);

	dummy_spieler = d3_FindSceneObject(0, 0x100, 0, "dummy_SPIELER");
	if (dummy_spieler != 0) {
		d3_TransformPoint(dummy_spieler, (float*) ((char*) dummy_spieler + 0x4c), pos);
	}

	next_btn = d2_CreateElement(
		(int) ((*(volatile float*) &d2_UiCenterScale * 150.0f) + *(volatile float*) &d2_UiCenterScale * 330.0f),
		(int) (*(volatile float*) &d2_UiCenterScale * 370.0f),
		0x1a
	);
	MODEL_CONTROL_VALUE(next_btn) = 1;
	MODEL_CONTROL_FLAGS(next_btn) = 3;

	prev_btn = d2_CreateElement(
		(int) (*(volatile float*) &d2_UiCenterScale * 330.0f),
		(int) (*(volatile float*) &d2_UiCenterScale * 370.0f),
		0x1b
	);
	MODEL_CONTROL_VALUE(prev_btn) = 1;
	MODEL_CONTROL_FLAGS(prev_btn) = 3;

	confirm_btn = d2_CreateElement(
		(int) ((*(volatile float*) &d2_UiCenterScale * 70.0f) + *(volatile float*) &d2_UiCenterScale * 330.0f),
		(int) ((*(volatile float*) &d2_UiCenterScale * 45.0f) + *(volatile float*) &d2_UiCenterScale * 370.0f),
		0x51b
	);
	MODEL_CONTROL_VALUE(confirm_btn) = 1;
	MODEL_CONTROL_FLAGS(confirm_btn) = 3;

	maenner_count = 0;
	if (maenner[0][0] != 0) {
		p = &maenner[0][0];
		do {
			p += 0x20;
			maenner_count += 1;
		} while (*p != 0);
	}
	frauen_count = 0;
	if (maenner[0][0] != 0) {
		for (p = &maenner[0][0]; *p != 0; p += 0x20) {
			frauen_count += 1;
		}
	}

	while (main_RunFrameLoop((int) d2_ChooseCharacterModel, 0x12d6)) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
			selected = 0;
		}
		if (io_LastKeyCode == 'N' ||
			(d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == next_btn)) {
			idx += 1;
		}
		else if (
			io_LastKeyCode == 'J' ||
			(d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == prev_btn)
		) {
			idx -= 1;
		}
		else if (
			io_LastKeyCode == 0x1c ||
			(d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == confirm_btn)
		) {
			d2_DialogCloseRequested = 1;
			selected = 1;
		}
		if (character != 0) {
			((CH_CHARACTER_RECORD*) character)->f_8c |= 8;
		}
		if (prev_idx != idx) {
			gfx_script = evt_LoadGfxScript("Effekte/choose_character.esc");
			if (gfx_script != 0) {
				evt_CallScriptFunction(
					gfx_script,
					6,
					(int) pos[0],
					(int) pos[1] + 0x14,
					(int) pos[2],
					0x28,
					0x5a,
#if defined(REBREW_GOLD)
					""
#else
					""
#endif
				);
			}
			if (character != 0) {
				ch_CreateAction(character, 0x38, 0);
				do {
					if (!main_RunFrameLoop(0, 0x12d6)) {
						break;
					}
				} while (((CH_CHARACTER_RECORD*) character)->f_128.s32 != 0);
				ch_DestroyCharacter(character);
			}
#if defined(REBREW_GOLD)
			if ((*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x8)) == 0) {
#else
			if ((*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x8)) == 0) {
#endif
				idx = idx % maenner_count;
				if (idx < 0) {
					idx = maenner_count - 1;
				}
				strcpy(name, maenner[idx]);
			}
			else {
				idx = idx % frauen_count;
				if (idx < 0) {
					idx = frauen_count - 1;
				}
				strcpy(name, frauen[idx]);
			}
			i = 0;
			do {
				c = name[i];
				(d2_NewGameSlots.d2_MenuPlayerSetup + 0x55)[i] = c;
				i++;
			} while (c != 0);
#if defined(REBREW_GOLD)
			(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x88)) = gm_FindHeadIconIndex(name) + 0x639;
#else
			(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x88)) = gm_FindHeadIconIndex(name) + 0x639;
#endif
			character = ch_CreateAtPosition(name, pos);
			ch_SetToDummy(character, dummy_spieler);
			ch_SetVisible(character, 0);
			*(unsigned char*) (((CH_CHARACTER_RECORD*) character)->scene_object.s32 + MODEL_SELECTION_FLAG_OFFSET) &=
				MODEL_SELECTION_FLAG_MASK;
			((CH_CHARACTER_RECORD*) character)->f_8c |= 8;
			ch_CreateAction(character, 0x38, 1);
			prev_idx = idx;
		}
	}
	if (character != 0) {
		ch_DestroyCharacter(character);
	}
	d2_DestroyElement(prev_btn);
	d2_DestroyElement(next_btn);
	d2_DestroyElement(confirm_btn);
	return selected;
}
#undef MODEL_CONTROL_VALUE
#undef MODEL_CONTROL_FLAGS
#undef MODEL_SELECTION_FLAG_OFFSET
#undef MODEL_SELECTION_FLAG_MASK

/* 5. d2_RunParentProfessionSelection (GOLDTL 0x0053c560) */

#if defined(REBREW_GOLD)
#define PARENT_FLOOR_FLAGS 0x1c70
#define PARENT_CLICKED_FIGURE 0x200
#else
#define PARENT_FLOOR_FLAGS 0x8036
#define PARENT_CLICKED_FIGURE 0x204
#endif
/* ADDRESS: GOLD 0x00535a60 */
/* ADDRESS: GOLDTL 0x0053c560 */
/* ADDRESS: GOLDDETL 0x00523d60 */
/* ADDRESS: GOLDDE 0x005359f0 */
int d2_RunParentProfessionSelection(void)
{
	int ret = 0;
	Figure* rhFrau;
	Figure* rhMann;
	Figure* hwMann;
	Figure* vhFrau;
	Figure* kampfMann;
	Figure* nnFrau;
	Figure* vhMann;
	Figure* hwFrau;
	char* spr;
	Figure* nnMann;
	Vec3 parentB;
	int oldSound;
	float parentA[4];
	int mode;
	int i;
	char buf[6][48] = {
		"dummy_GROSSVATER_VAETERLICH",
		"dummy_GROSSMUTTER_VAETERLICH",
		"dummy_GROSSVATER_MUETTERLICH",
		"dummy_GROSSMUTTER_MUETTERLICH",
		"dummy_VATER",
		"dummy_MUTTER"
	};
	int flag = 1;
	int obj;
	Figure* obj2;
	char* found;
	int base;
	int sub;
	int empty;
	VirtFn callback;

	spr = 0;
	memset(
		&(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)),
		0,
		sizeof((*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)))
	);
	memset(
		(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)).slots,
		-1,
		sizeof((*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)).slots)
	);
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(1, 0);
	base = d3_ActiveScene;
	if (base != 0) {
		sub = *(int*) (base + 0x3c8);
		if (sub != 0) {
			callback = *(VirtFn*) (sub + 0x210);
			if (callback != 0) {
				callback(base, 4, sub + 0x214, 0);
			}
		}
	}
	oldSound = evt_LastGfxScriptId;
	if (d3_CurrentFloor != 0) {
		base = d3_CurrentFloor;
		*(unsigned char*) (base + PARENT_FLOOR_FLAGS) = ((*(unsigned char*) (base + PARENT_FLOOR_FLAGS) & 0xeb) | 8);
	}
	memset(&obj2, 0, sizeof(obj2));
	nnMann = ch_CreateCharacterAtSceneObject("dummy_NACHT_UND_NEBEL_MANN", "dieb_MANN2", (int) obj2);
	nnFrau = ch_CreateCharacterAtSceneObject("dummy_NACHT_UND_NEBEL_FRAU", (char*) "zigeunerin_FRAU", 8);
	hwMann = ch_CreateCharacterAtSceneObject("dummy_HANDWERKSKUNST_MANN", "handwerker_MANN", 1);
	hwFrau = ch_CreateCharacterAtSceneObject("dummy_HANDWERKSKUNST_FRAU", (char*) "handwerkerin2_FRAU", 7);
	kampfMann = ch_CreateCharacterAtSceneObject("dummy_KAMPF_MANN", (char*) "offizier_SOLDAT", 4);
	vhMann = ch_CreateCharacterAtSceneObject("dummy_VERHANDELN_MANN", "buerger3_DICKER", 3);
	vhFrau = ch_CreateCharacterAtSceneObject("dummy_VERHANDELN_FRAU", "buergerin2_FRAU", 5);
	rhMann = ch_CreateCharacterAtSceneObject("dummy_RHETORIK_MANN", "priester_KUTTE", 2);
	rhFrau = ch_CreateCharacterAtSceneObject("dummy_RHETORIK_FRAU", (char*) "buergerin_FRAU", 6);
	obj = d2_LoadForm((int) obj2, (int) obj2, "Menu\\CHOOSECITY_HEADER");
	d2_CenterForm(obj, 1);
	i = 4;
	d3_InitSkyLayer("Sky_Mittel_02");
	d3_BlendSceneLightingPreset(i, (int) obj2, 1.0f, 1);
	if (d2_HistoryMessageBoxForm != -1) {
		d2_DestroyForm(d2_HistoryMessageBoxForm);
		d2_HistoryMessageBoxForm = -1;
	}
	d2_SuppressOverlay = (int) obj2;
	while (main_RunFrameLoop((int) d2_RunParentProfessionSelection, 0x12d6) != 0) {
		memset(&empty, -1, sizeof(empty));
		if (flag != (int) obj2) {
			for (i = 4; i < 6; i++) {
				if ((*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)).slots[i] == empty) {
					break;
				}
			}
			if (i < 6) {
				d2_SetForm(obj, (int) obj2);
				io_AppendText(str_dollar_C);
				io_AppendText((char*) (0x1ae6), i + 0x1aea);
				if (i % 2) {
					parentA[0] = *(float*) (d3_ActiveCamera + 0xfc);
					parentA[1] = *(float*) (d3_ActiveCamera + 0x100);
					parentA[2] = *(float*) (d3_ActiveCamera + 0x104);
					parentB.a = *(float*) (d3_ActiveCamera + 0x108);
					parentB.b = *(float*) (d3_ActiveCamera + 0x10c);
					parentB.c = *(float*) (d3_ActiveCamera + 0x110);
				}
				else {
					parentA[0] = *(float*) (d3_ActiveCamera + 0xe4);
					parentA[1] = *(float*) (d3_ActiveCamera + 0xe8);
					parentA[2] = *(float*) (d3_ActiveCamera + 0xec);
					parentB.a = *(float*) (d3_ActiveCamera + 0xf0);
					parentB.b = *(float*) (d3_ActiveCamera + 0xf4);
					parentB.c = *(float*) (d3_ActiveCamera + 0xf8);
				}
				d3_FreeObjectAnimation(d3_ActiveCamera);
				d3_CameraAnimating = (int) obj2;
				d3_ActiveCameraAnimation = (int) obj2;
				d3_AnimateObjectTransform(d3_ActiveCamera, (Vec3*) parentA, &parentB, 0x50, 8);
			}
			flag = 0;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != (int) obj2) {
			d2_DialogCloseRequested = 1;
		}
		if ((int) sv_ClickedObjekt != (int) obj2) {
			obj2 = (Figure*) *(int*) ((int) sv_ClickedObjekt + PARENT_CLICKED_FIGURE);
			if (obj2 != 0) {
				if (obj2->target == -1) {
					mode = 0;
					if (obj2 == nnMann || obj2 == nnFrau) {
						mode = 2;
					}
					else if (obj2 == vhMann || obj2 == vhFrau) {
						mode = 0;
					}
					else if (obj2 == kampfMann) {
						mode = 3;
					}
					else if (obj2 == rhMann || obj2 == rhFrau) {
						mode = 4;
					}
					else if (obj2 == hwMann || obj2 == hwFrau) {
						mode = 1;
					}
					if (i % 2) {
						if (obj2 == nnFrau || obj2 == vhFrau || obj2 == rhFrau || obj2 == hwFrau) {
							i = 5;
							goto slot_found;
						}
					}
					else if (
						obj2 == nnMann || obj2 == vhMann || obj2 == rhMann || obj2 == hwMann || obj2 == kampfMann
					) {
						i = 4;
					slot_found:
						(*(ParentSelection*) (&app_RuntimeRecords.d2_ParentSelection)).slots[i] = mode;
						obj2->target = i;
						found = d3_FindSceneObject(0, 0x100, 0, buf[i]);
						if (found != 0) {
							ch_QueueWalkToDummyRotate((char*) obj2, found);
						}
					}
				}
				flag = 1;
			}
		}
		memset(&obj2, 0, sizeof(obj2));
		if (i >= 6) {
			d2_SetForm(obj, (int) obj2);
			io_AppendText(str_dollar_C);
			d2_SetFormVisibility(obj, (int) obj2);
			d3_FreeObjectAnimation(d3_ActiveCamera);
			d3_CameraAnimating = (int) obj2;
			d3_ActiveCameraAnimation = (int) obj2;
			d3_AnimateObjectTransform(
				d3_ActiveCamera,
				(Vec3*) (d3_ActiveCamera + 0x114),
				(Vec3*) (d3_ActiveCamera + 0x120),
				0x50,
				8
			);
			if (d2_RunChooseTalentDialog()) {
				if (d2_ShowChooseProfessionDialog(0xc6) &&
					d2_ChooseCharacterModel((unsigned char) d2_NewGameSlots.d2_MenuPlayerSetup[3])) {
					d2_DialogCloseRequested = 1;
					ret = 1;
					goto next_frame;
				}
			}
			else {
				d2_DialogCloseRequested = 1;
				ret = (int) obj2;
			}
			if (ret == (int) obj2) {
				d2_SetFormVisibility(obj, 1);
			}
		}
	next_frame:;
	}
	if (ret == 1) {
		spr = (char*) d2_StartScreenFade(
			(int) obj2,
			(int) obj2,
			d2_ViewportWidth,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
			"BLACK",
			0x5a,
			1
		);
		while ((*(unsigned char*) spr & 4) == 0) {
			main_RunFrameLoop((int) obj2, 0xc6);
		}
	}
	if (nnMann != obj2) {
		ch_DestroyCharacter((char*) nnMann);
	}
	if (nnFrau != obj2) {
		ch_DestroyCharacter((char*) nnFrau);
	}
	if (hwMann != obj2) {
		ch_DestroyCharacter((char*) hwMann);
	}
	if (hwFrau != obj2) {
		ch_DestroyCharacter((char*) hwFrau);
	}
	if (kampfMann != obj2) {
		ch_DestroyCharacter((char*) kampfMann);
	}
	if (vhMann != obj2) {
		ch_DestroyCharacter((char*) vhMann);
	}
	if (vhFrau != obj2) {
		ch_DestroyCharacter((char*) vhFrau);
	}
	if (rhFrau != obj2) {
		ch_DestroyCharacter((char*) rhFrau);
	}
	if (rhMann != obj2) {
		ch_DestroyCharacter((char*) rhMann);
	}
	if (obj != -1) {
		d2_DestroyForm(obj);
	}
	if (oldSound != -1) {
		found = evt_FindScriptById(oldSound);
		if (found != (char*) obj2) {
			evt_RequestScriptExit(found);
		}
		evt_WaitForScriptExit(oldSound);
	}
	if (*(int*) (d3_ActiveScene + 0xb0) != (int) obj2) {
		d3sm_Destroy((void*) *(int*) (d3_ActiveScene + 0xb0));
		*(int*) (d3_ActiveScene + 0xb0) = (int) obj2;
	}
	d3_DestroySkyLayer();
	base = d3_ActiveScene;
	if (base != (int) obj2) {
		sub = *(int*) (base + 0x3c8);
		if (sub != (int) obj2) {
			callback = *(VirtFn*) (sub + 0x294);
			if (callback != (VirtFn) obj2) {
				callback(base, 5, sub + 0x298, (int) obj2);
			}
		}
	}
	d3_FreeObjectAnimation(d3_ActiveCamera);
	d3_CameraAnimating = (int) obj2;
	d3_ActiveCameraAnimation = (int) obj2;
	if (spr != (char*) obj2) {
		d2_ReleaseOverlaySprite(spr);
	}
	return ret;
}
#undef PARENT_FLOOR_FLAGS
#undef PARENT_CLICKED_FIGURE

/* 6. d2_ShowChooseProfessionDialog (GOLDTL 0x0053cd40) */

#if defined(REBREW_GOLDDE)
/* /OPT:REF-discarded literal-placement evidence: in GOLDDE orig,
 * d2_ShowChooseProfessionDialog lives in lobby.c (0x0058b880), while
 * "Menu\\CHOOSEPROFESSION" (0x6250b8) stays in main.c.obj at this
 * position. */
int d2_ChooseProfessionStringDiscarded(void)
{
	return d2_LoadForm(0, 0, "Menu\\CHOOSEPROFESSION");
}
#else
/* ADDRESS: GOLDDETL 0x00524540 */
/* ADDRESS: GOLD 0x00536240 */
int d2_ShowChooseProfessionDialog(int flags)
{
#if defined(REBREW_GOLD)
	int list;
	int result;
	int window;
	int entries[22];
	int i;
	int profession;
	int id;
	char* src;
	char* dst;
	char ch;
	int columns = 3;

	result = 0;
	entries[0] = 1;
	entries[1] = 2;
	entries[2] = columns;
	entries[3] = 4;
	entries[4] = 5;
	entries[5] = 6;
	entries[6] = 7;
	entries[7] = 11;
	entries[8] = 13;
	entries[9] = 14;
	entries[10] = 15;
	window = d2_LoadForm(0, 0, "Menu\\CHOOSEPROFESSION");
	d2_CenterDialogWindows(window);
	d2_SetForm(window, 0);
	io_AppendText((char*) 0x1afa);
	list = d2_CreateRadioGroup(0);

	i = 0;
	do {
		profession = entries[i];
		id = d2_AddElementToWindow(
			(i % columns) * 96 + 100,
			(i / columns * 5 + 5) * 16,
			profession + 0x5a1,
			d2_CurrentWindowId
		);
		entries[i + 11] = id;
		((struct control*) d2_GuiElementTable)[id].value = 1;
		((struct control*) d2_GuiElementTable)[id].flags = columns;
		src = txt_TextTable.txt_TextEntries[494 + profession];
		dst = ((struct control*) d2_GuiElementTable)[id].label;
		do {
			ch = *src++;
			*dst++ = ch;
		} while (ch != 0);
		((struct control*) d2_GuiElementTable)[id].color = 0x56;
		d2_AddToRadioGroup(list, id);
	} while (++i < 11);

	d2_MouseInputTables.d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((int) d2_ShowChooseProfessionDialog, flags)) {
		d2_UpdateRadioGroup(list);
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			i = 0;
			do {
				if (d2_CurrentElementId == entries[i + 11]) {
					((unsigned char*) d2_NewGameSlots.d2_MenuPlayerSetup)[3] = gm_GetRangeStatId(entries[i], 1);
					d2_DialogCloseRequested = 1;
					result = 1;
					break;
				}
			} while (++i < 11);
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(window);
	return result;
#else
	int list;
	int result;
	int h;
	int types[11];
	int ids[11];
	int i;
	int t;
	int id;

	result = 0;
	types[0] = 1;
	types[1] = 2;
	types[2] = 3;
	types[3] = 4;
	types[4] = 5;
	types[5] = 6;
	types[6] = 7;
	types[7] = 0xb;
	types[8] = 0xd;
	types[9] = 0xe;
	types[10] = 0xf;
	h = d2_LoadForm(0, 0, "Menu\\CHOOSEPROFESSION");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	io_AppendText((char*) (0x1afa));
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < 11; i++) {
		t = types[i];
		id = d2_AddElementToWindow((i % 3) * 0x60 + 0x64, (i / 3 * 5 + 5) * 0x10, t + 0x5a1, d2_CurrentWindowId);
		ids[i] = id;
		(((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_05c) = 1;
		(((D2_CONTROL_TL*) d2_GuiElementTable)[id].flags_1d0) = 3;
		strcpy(((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id] + 0xcc), txt_TextTable.txt_TextEntries[494 + t]);
		(((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_1cc) = 0x56;
		d2_AddToRadioGroup(list, id);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((int) d2_ShowChooseProfessionDialog, flags) != 0) {
		d2_UpdateRadioGroup(list);
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0; i < 11; i++) {
				if (d2_CurrentElementId == ids[i]) {
					(*(unsigned char*) &(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x3))) =
						gm_GetRangeStatId(types[i], 1);
					d2_DialogCloseRequested = 1;
					result = 1;
					break;
				}
			}
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
#endif
}
#endif

#if !defined(REBREW_GOLD)
/* 7. d2_RunChooseMissionWarning (GOLDTL 0x0053cf30) */

int d2_RunChooseMissionWarning(void)
{
	int r;
	int h;

	app_RuntimeRecords.gm_RandomSeed = timeGetTime();
	r = gm_PickRandomMissionEntry(gm_SelectedMissionIndex);
	if (gm_PlayerCount > 1) {
		h = d2_LoadForm(0, 0, "Menu\\GET_MISSION_WARNING");
		d2_CenterDialogWindows(h);
		d2_SetForm(h, 0);
		io_AppendText((char*) (0x1adc));
		io_AppendText((char*) (0x1add));
		while (main_RunFrameLoop((int) d2_RunChooseMissionWarning, 0xc6) != 0) {
			if (d2_MouseInputTables.d2_DialogButtonAction == 2) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				r = 0;
				d2_DialogCloseRequested = 1;
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
				r = 0;
			}
		}
		if (h != -1) {
			d2_DestroyForm(h);
		}
	}
	if (r != 0) {
		d2_ShowMissionSpecDialog(r, 0xc6);
	}
	(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x4c)) = r;
	return r;
}
#endif

/* 8. d2_ShowChoosePlayerDialog (GOLDTL 0x0053d020) */

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0053d020 */
unsigned int d2_ShowChoosePlayerDialog(int flags)
{
	int items[8];
	int sel;
	unsigned int changed;
	int win;
	int n;
	int i;
	int slot;
	int id;
	int w3;
	int w4;
	int elementAddress;
	int found;
	int r3;
	int r4;
	char* src;
	char* dst;
	char ch;

	sel = -1;
	changed = 0;
	win = d2_LoadForm(0, 0, "Menu\\CHOOSEPLAYER_NEW");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 1);
	io_AppendText((char*) (0x1acf), app_RuntimeRecords.d2_SelectedPlayerName);
	d2_SetForm(win, 2);
	n = (*(int*) ((char*) d2_FramePool.d2_Windows + 0xc + d2_CurrentWindowId * 0x3cc) - 0x20) / 0x30;
	for (i = 0; i < 8; i++) {
		slot = d2_AddElementToWindow((i % n) * 0x30, (i / n) * 0x30, i + 0x59a, d2_CurrentWindowId);
		items[i] = slot;
		((D2_CONTROL_TL*) d2_GuiElementTable)[slot].value_058 = 1;
		((D2_CONTROL_TL*) d2_GuiElementTable)[slot].value_038 = 0;
		((D2_CONTROL_TL*) d2_GuiElementTable)[slot].value_03c = 0;
		((D2_CONTROL_TL*) d2_GuiElementTable)[slot].value_060 = 1;
	}
	for (i = 0; i < 8; i++) {
		if ((*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x4)) == i + 0x59a) {
			slot = items[i];
			((D2_CONTROL_TL*) d2_GuiElementTable)[slot].disabled = 1;
			((D2_CONTROL_TL*) d2_GuiElementTable)[slot].value_068 = 1;
			((D2_CONTROL_TL*) d2_GuiElementTable)[slot].value_060 = 0;
			((D2_CONTROL_TL*) d2_GuiElementTable)[slot].value_03c = 0;
		}
	}
	for (i = 0; i < 8; i++) {
		if (((D2_CONTROL_TL*) d2_GuiElementTable)[items[i]].disabled == 0) {
			((D2_CONTROL_TL*) d2_GuiElementTable)[items[i]].value_038 = 1;
			((D2_CONTROL_TL*) d2_GuiElementTable)[items[i]].value_03c = 1;
			sel = items[i];
			break;
		}
	}
	d2_SetForm(win, 3);
	r3 = d2_GetWindowListItem(win, 3, io_AppendText((char*) ((int) "%2mt"), 0x489, 0x489));
	d2_SetForm(win, 4);
	r4 = d2_GetWindowListItem(win, 4, io_AppendText((char*) ((int) "%2mt"), 0x486, 0x486));
	w3 = d2_GetWindowListItem(win, 0, 3);
	w4 = d2_GetWindowListItem(win, 0, 5);
	{
		D2_CONTROL_TL* controls = (D2_CONTROL_TL*) d2_GuiElementTable;
		*(unsigned int*) ((char*) d2_FieldData.d2_UiFields + 0x18 + controls[w3].value_088 * 0x160) = 0xc;
		*(unsigned int*) ((char*) d2_FieldData.d2_UiFields + 0x18 + controls[w4].value_088 * 0x160) = 0xc;
	}
	if (((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0xa)[0]) {
		d2_SetElementValue(w3, ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0xa));
		d2_SetElementValue(w4, ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a));
		for (i = 0; i < 8; i++) {
			if (((D2_CONTROL_TL*) d2_GuiElementTable)[items[i]].value_008 ==
				(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x4))) {
				((D2_CONTROL_TL*) d2_GuiElementTable)[items[i]].value_038 = 1;
				((D2_CONTROL_TL*) d2_GuiElementTable)[items[i]].value_03c = 1;
				sel = items[i];
				break;
			}
		}
	}
	d2_ResetSelectionAndInput();
	id = main_RunFrameLoop((int) d2_ShowChoosePlayerDialog, flags);
	while (id) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 2) {
			d2_NewGameSlots.d2_MenuPlayerSetup[0] = 0;
			d2_NewGameSlots.d2_MenuPlayerSetup[1] = 0;
			d2_NewGameSlots.d2_MenuPlayerSetup[2] = 0x12;
			*(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 4) = ((D2_CONTROL_TL*) d2_GuiElementTable)[sel].value_008;
			d2_NewGameSlots.d2_MenuPlayerSetup[8] = (d2_GetControlValue(r3) + 'w');
			d2_NewGameSlots.d2_MenuPlayerSetup[9] = (d2_GetControlValue(r4) + 'z');
			src = (char*) d2_GetControlValue(w3);
			dst = (char*) &d2_NewGameSlots.d2_MenuPlayerSetup + 0xa;
			do {
				ch = *src;
				src++;
				*dst = ch;
				dst++;
			} while (ch);
			src = (char*) d2_GetControlValue(w4);
			dst = (char*) &d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a;
			do {
				ch = *src;
				src++;
				*dst = ch;
				dst++;
			} while (ch);
			d2_DialogCloseRequested = 1;
			changed = 1;
		}
		else if (
			d2_MouseInputTables.d2_DialogButtonAction >= 0x59a && d2_MouseInputTables.d2_DialogButtonAction < 0x5a2
		) {
			for (i = 0; i < 8; i++) {
				elementAddress = (int) &((D2_CONTROL_TL*) d2_GuiElementTable)[items[i]];
				found = 0;
				if (elementAddress != d2_MouseInputTables.tp_d2_HoveredControl) {
					((D2_CONTROL_TL*) d2_GuiElementTable)[items[i]].value_038 = 0;
					((D2_CONTROL_TL*) d2_GuiElementTable)[items[i]].value_03c = 0;
					((D2_CONTROL_TL*) d2_GuiElementTable)[items[i]].value_060 = 1;
				}
				else {
					sel = items[i];
					found = 1;
				}
			}
			if (!found) {
				((D2_CONTROL_TL*) d2_GuiElementTable)[sel].value_038 = 1;
				((D2_CONTROL_TL*) d2_GuiElementTable)[sel].value_03c = 1;
			}
		}
		id = main_RunFrameLoop((int) d2_ShowChoosePlayerDialog, flags);
	}
	d2_DestroyForm(win);
	return changed;
}
#endif

/* 9. d2_RunChoosePlayerDialog (GOLDTL 0x0053d490) */

#if defined(REBREW_GOLD)
#define PLAYER_WINDOW_EXTENT (*(short*) (((int) d2_FramePool.d2_Windows + 0x8) + d2_CurrentWindowId * 0x3c4))
#define PLAYER_CONTROL_ADDRESS(id) ((char*) &((D2_CONTROL_GOLD*) d2_GuiElementTable)[id])
#define PLAYER_CONTROL_VISIBLE(id) (((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].value_048)
#define PLAYER_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].value_028)
#define PLAYER_CONTROL_STATE(id) (((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].value_02c)
#define PLAYER_CONTROL_DIRTY(id) (*(int*) (PLAYER_CONTROL_ADDRESS(id) + 0x50))
#define PLAYER_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].flags_1c0)
#define PLAYER_CONTROL_RESOURCE(id) (((D2_CONTROL_GOLD*) d2_GuiElementTable)[id].resource_id)
#else
#define PLAYER_WINDOW_EXTENT (*(int*) (d2_CurrentWindowId * 0x3cc + ((int) d2_FramePool.d2_Windows + 0xc)))
#define PLAYER_CONTROL_ADDRESS(id) ((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id])
#define PLAYER_CONTROL_VISIBLE(id) (((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_058)
#define PLAYER_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_038)
#define PLAYER_CONTROL_STATE(id) (((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_03c)
#define PLAYER_CONTROL_DIRTY(id) (((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_060)
#define PLAYER_CONTROL_FLAGS(id) (((D2_CONTROL_TL*) d2_GuiElementTable)[id].flags_1d0)
#define PLAYER_CONTROL_RESOURCE(id) (((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_008)
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define PLAYER_RADIO_SELECTED ((int) d2_FramePool.d2_RadioGroups + 0x8)
#define PLAYER_RADIO_IDS ((int) d2_FramePool.d2_RadioGroups + 0xc)
#else
#define PLAYER_RADIO_SELECTED ((int) d2_FramePool.d2_RadioGroups + 0x8)
#define PLAYER_RADIO_IDS ((int) &d2_FramePool.d2_RadioGroups + 0xc)
#endif
/* ADDRESS: GOLD 0x00536430 */
/* ADDRESS: GOLDTL 0x0053d490 */
/* ADDRESS: GOLDDETL 0x00524730 */
/* ADDRESS: GOLDDE 0x005361d0 */
int d2_RunChoosePlayerDialog(int flags, int is_mission)
{
	char buf[0x100];
	char itoa_buf[0x30];
	int row_ids[4];
	int coat_element_ids[8];
	int firstNameField;
	int surnameField;
	int close_button_id;
	int list;
	int dlg;
	int gender_group;
	int faith_group;
	int rows;
	int wizard_step;
	int result;
	int i;
	char redraw;
	char* s;
	int gender1;
	int gender0;
	int faith0;
	int faith1;

	redraw = 1;
	result = 0;
	wizard_step = 0;
	GetPrivateProfileStringA(
		"Network",
		"Name",
		"Vorname",
		((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0xa),
		0x20,
		io_SaveRegistry.io_GameIniPath
	);
	GetPrivateProfileStringA(
		"Network",
		"Familienname",
		"Nachname",
		((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a),
		0x20,
		io_SaveRegistry.io_GameIniPath
	);
	(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x4)) =
		GetPrivateProfileIntA("Network", "Wappen", 0, io_SaveRegistry.io_GameIniPath) + 0x59a;
	(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x8)) =
		GetPrivateProfileIntA("Network", "Geschlecht", 0, io_SaveRegistry.io_GameIniPath);
	(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x9)) =
		GetPrivateProfileIntA("Network", "Glauben", 0, io_SaveRegistry.io_GameIniPath);
	dlg = d2_LoadForm(0, 0, "Menu\\CHOOSEPLAYER");
	d2_CenterDialogWindows(dlg);
	txt_GetCitySelectInfo(app_RuntimeRecords.d2_SelectedPlayerName, buf);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1acf), buf);
	firstNameField = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1ad0), 0x1ad2));
	d2_SetForm(dlg, 2);
	surnameField = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1ad1), 0x1ad3));
	d2_SetForm(dlg, 3);
	io_AppendText((char*) (0x1ad4));
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0x1c,
		row_ids,
		2,
		(int) txt_TextTable.txt_TextEntries[6869],
		(int) txt_TextTable.txt_TextEntries[6870]
	);
	gender0 = row_ids[0];
	gender1 = row_ids[1];
	d2_SetForm(dlg, 4);
	io_AppendText((char*) (0x1ad7));
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0x1c,
		row_ids,
		2,
		(int) txt_TextTable.txt_TextEntries[6872],
		(int) txt_TextTable.txt_TextEntries[6873]
	);
	faith0 = row_ids[0];
	faith1 = row_ids[1];
	d2_SetForm(dlg, 5);
	io_AppendText((char*) (0x1adb));
	rows = (PLAYER_WINDOW_EXTENT - 0x20) / 0x30;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < 8; i++) {
		coat_element_ids[i] =
			d2_AddElementToWindow((i % rows) * 0x30 + 0x50, (i / rows) * 0x30 + 0x20, i + 0x59a, d2_CurrentWindowId);
		PLAYER_CONTROL_VISIBLE(coat_element_ids[i]) = 1;
		PLAYER_CONTROL_VALUE(coat_element_ids[i]) = 0;
		PLAYER_CONTROL_STATE(coat_element_ids[i]) = 0;
		PLAYER_CONTROL_DIRTY(coat_element_ids[i]) = 1;
		PLAYER_CONTROL_FLAGS(coat_element_ids[i]) = 3;
		d2_AddToRadioGroup(list, coat_element_ids[i]);
	}
	d2_SetForm(dlg, 6);
	close_button_id = d2_GetWindowListItem(dlg, 6, io_AppendText((char*) (0x7e)));
	d2_SetElementValue(firstNameField, ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0xa));
	d2_SetElementValue(surnameField, ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a));
	for (i = 0; i < 8; i++) {
		if (PLAYER_CONTROL_RESOURCE(coat_element_ids[i]) ==
			(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x4))) {
			d2_SelectRadioGroup(list, i);
			break;
		}
	}
	d2_SetBildArgument(firstNameField, 0xc);
	d2_SetBildArgument(surnameField, 0xc);
	gender_group = d2_CreateRadioGroup(2, gender0, gender1);
	d2_SelectRadioGroup(gender_group, *(int*) &(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x8)) & 0xff);
	faith_group = d2_CreateRadioGroup(2, faith0, faith1);
	d2_SelectRadioGroup(faith_group, (*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x9)) & 0xff);
	d2_ResetSelectionAndInput();
	io_LastKeyCode = 0;
	for (;;) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 ||
			(d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == close_button_id) ||
			io_LastKeyCode == 1) {
			if (wizard_step == 0 && is_mission == 0) {
				d2_DialogCloseRequested = 1;
			}
			else {
				wizard_step--;
				redraw = 1;
			}
		}
		if (redraw != 0) {
			for (i = 0; i < 5; i++) {
				int id = d2_GetWindowListItem(dlg, 0, i);
				if (i <= wizard_step) {
					d2_SetSlotVisibility(id, 1);
				}
				else {
					d2_SetSlotVisibility(id, 0);
				}
			}
			if (wizard_step == 0) {
				d2_SelectControl(firstNameField);
			}
			else if (wizard_step == 1) {
				d2_SelectControl(surnameField);
			}
			redraw = 0;
		}
		if (wizard_step == 0) {
			if (io_LastKeyCode == 0x1c) {
				s = ((char*) d2_GetControlValue(firstNameField));
				strcpy(((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0xa), s);
				wizard_step = 1;
				redraw = 1;
				io_LastKeyCode = 0;
			}
		}
		else if (wizard_step == 1) {
			if (io_LastKeyCode == 0x1c) {
				s = ((char*) d2_GetControlValue(surnameField));
				strcpy(((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a), s);
				wizard_step = 2;
				redraw = 1;
				io_LastKeyCode = 0;
			}
		}
		else if (wizard_step == 2) {
			d2_UpdateRadioGroup(gender_group);
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == gender0) {
					(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x8)) = 0;
					wizard_step = 3;
					redraw = 1;
				}
				else if (d2_CurrentElementId == gender1) {
					(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x8)) = 1;
					wizard_step = 3;
					redraw = 1;
				}
			}
		}
		else if (wizard_step == 3) {
			d2_UpdateRadioGroup(faith_group);
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == faith1) {
					(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x9)) = 1;
					wizard_step = 4;
					redraw = 1;
				}
				else if (d2_CurrentElementId == faith0) {
					(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x9)) = 0;
					wizard_step = 4;
					redraw = 1;
				}
			}
		}
		else if (wizard_step == 4) {
			d2_UpdateRadioGroup(list);
			if (io_LastKeyCode == 0x1c) {
				wizard_step = 5;
				redraw = 1;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction >= 0x59a &&
				d2_MouseInputTables.d2_DialogButtonAction < 0x5a2) {
				for (i = 0; i < 8; i++) {
					if (PLAYER_CONTROL_ADDRESS(coat_element_ids[i]) !=
						(char*) d2_MouseInputTables.tp_d2_HoveredControl) {
						PLAYER_CONTROL_VALUE(coat_element_ids[i]) = 0;
						PLAYER_CONTROL_STATE(coat_element_ids[i]) = 0;
						PLAYER_CONTROL_DIRTY(coat_element_ids[i]) = 1;
					}
				}
				wizard_step++;
			}
		}
		else if (wizard_step == 5) {
			d2_NewGameSlots.d2_MenuPlayerSetup[0] = 0;
			(*(unsigned char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x1)) = 0;
			(*(unsigned char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x2)) = 0x12;
			(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x4)) = PLAYER_CONTROL_RESOURCE(
				((int*) PLAYER_RADIO_IDS)[list * 35 + ((int*) PLAYER_RADIO_SELECTED)[list * 35]]
			);
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (gm_SelectedMissionIndex != -1 && is_mission != 0) {
				result = 1;
			}
			else {
				result = 1;
			}
			d2_DialogCloseRequested = 1;
		}
		if (main_RunFrameLoop((int) d2_RunChoosePlayerDialog, flags) == 0) {
			d2_ClearRadioGroup(gender_group);
			d2_ClearRadioGroup(faith_group);
			d2_ClearRadioGroup(list);
			d2_DestroyForm(dlg);
			WritePrivateProfileStringA(
				"Network",
				"Name",
				((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0xa),
				io_SaveRegistry.io_GameIniPath
			);
			WritePrivateProfileStringA(
				"Network",
				"Familienname",
				((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a),
				io_SaveRegistry.io_GameIniPath
			);
			itoa((*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x4)) - 0x59a, itoa_buf, 10);
			WritePrivateProfileStringA("Network", "Wappen", itoa_buf, io_SaveRegistry.io_GameIniPath);
			itoa(*(int*) &(*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x8)) & 0xff, itoa_buf, 10);
			WritePrivateProfileStringA("Network", "Geschlecht", itoa_buf, io_SaveRegistry.io_GameIniPath);
			itoa((*(char*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x9)) & 0xff, itoa_buf, 10);
			WritePrivateProfileStringA("Network", "Glauben", itoa_buf, io_SaveRegistry.io_GameIniPath);
			return result;
		}
	}
}
#undef PLAYER_WINDOW_EXTENT
#undef PLAYER_CONTROL_ADDRESS
#undef PLAYER_CONTROL_VISIBLE
#undef PLAYER_CONTROL_VALUE
#undef PLAYER_CONTROL_STATE
#undef PLAYER_CONTROL_DIRTY
#undef PLAYER_CONTROL_FLAGS
#undef PLAYER_CONTROL_RESOURCE
#undef PLAYER_RADIO_SELECTED
#undef PLAYER_RADIO_IDS

/* 10. d2_RunChooseHistoryDialog (GOLDTL 0x0053dc20) */

/* ADDRESS: GOLD 0x00536be0 */
/* ADDRESS: GOLDDE 0x00536980 */
/* ADDRESS: GOLDTL 0x0053dc20 */
/* ADDRESS: GOLDDETL 0x00524ec0 */
int d2_RunChooseHistoryDialog(void)
{
	CharacterStatRecord statRecord;
	int retry;
	int again;
	int firstOption;
	int lastOption;
	int secondOption;
	int mission;
	int reenter;
	int obj;
	int radio_group;
	int intro;

	again = 0;
	retry = 0;
	secondOption = -1;
	mission = 0xff;
	reenter = 0;
	obj = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 0);
	if (main_GetLanguage()) {
		radio_group = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac4, 0x1ac2, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, radio_group);
		lastOption = d2_GetWindowListItem(obj, 0, radio_group + 1);
		radio_group = d2_GetWindowListItem(obj, 0, radio_group + 2);
		radio_group = d2_CreateRadioGroup(3, firstOption, lastOption, radio_group);
	}
	else {
		radio_group = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac3, 0x1ac4, 0x1ac2, 0x1ac3, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, radio_group);
		secondOption = d2_GetWindowListItem(obj, 0, radio_group + 1);
		lastOption = d2_GetWindowListItem(obj, 0, radio_group + 2);
		radio_group = d2_GetWindowListItem(obj, 0, radio_group + 3);
		radio_group = d2_CreateRadioGroup(4, firstOption, secondOption, lastOption, radio_group);
	}
	intro = io_GameOptions.d2_HistorySpeedMode;
	if (intro == 0) {
		d2_SelectRadioGroup(radio_group, 2);
	}
	else if (intro == 1) {
		d2_SelectRadioGroup(radio_group, 0);
	}
	else if (intro == 2) {
		d2_SelectRadioGroup(radio_group, 1);
	}
	while (main_RunFrameLoop((int) d2_RunChooseHistoryDialog, 0xc6) != 0) {
		d2_UpdateRadioGroup(radio_group);
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) || io_LastKeyCode == 1) {
			d2_DialogCloseRequested = 1;
		}
#if defined(REBREW_GOLD)
		if (d2_MouseInputTables.d2_DialogButtonAction == 0 || io_LastKeyCode == 0x1c || retry || reenter) {
#else
		if (d2_MouseInputTables.d2_DialogButtonAction == 2 || io_LastKeyCode == 0x1c || retry || reenter) {
#endif
			if (!reenter) {
				if (d2_CurrentElementId == firstOption) {
					hst_SetHistoryScrollModeFlag(1);
				}
				else if (d2_CurrentElementId == secondOption) {
					hst_SetHistoryScrollModeFlag(2);
				}
				else if (d2_CurrentElementId == lastOption || io_LastKeyCode == 0x1c) {
					hst_SetHistoryScrollModeFlag(0);
				}
				io_GameOptions.d2_HistorySpeedMode = hst_HistoryTextActive;
				if (io_GameOptions.d2_HistorySpeedMode == 0) {
					d2_SelectRadioGroup(radio_group, 2);
				}
				else if (io_GameOptions.d2_HistorySpeedMode == 1) {
					d2_SelectRadioGroup(radio_group, 0);
				}
				else if (io_GameOptions.d2_HistorySpeedMode == 2) {
					d2_SelectRadioGroup(radio_group, 1);
				}
				d2_SetFormVisibility(obj, 0);
				mission = d2_RunChooseMissionDialog();
				d2_SetFormVisibility(obj, 1);
			}
			d2_SetFormVisibility(obj, 0);
			retry = 0;
			if (mission != 0xff || reenter) {
				*(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x4c) = mission;
				if (!reenter) {
					hud_State.main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript("Startmenu/B_Persoenliches.esc"));
				}
				reenter = 0;
				again = d2_RunChoosePlayerDialog(0xc6, 0);
				if (again == 0) {
					hud_State.main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
					retry = 1;
					goto label_setvis;
				}
				intro = ((int (*)(int)) d2_RunChooseCharacterIntroDialog)(0);
				if (intro == 1) {
					d2_SuppressOverlay = intro;
					d2_HistoryMessageBoxForm =
						d2_OpenMessageBox(*(int*) ((char*) txt_TextTable.txt_TextEntries + 0x6be4), 0);
					if (((int (*)(int)) d2_RunParentProfessionSelection)(0) == 0) {
						d3_SelectSceneContext(0, 0);
						goto label_53dfae;
					}
					else {
						again = 1;
						d2_DialogCloseRequested = 1;
					}
				}
				else if (intro == 0) {
					if (d2_ShowChooseProfessionDialog(0xc6)) {
						statRecord = gm_GetStatRecord((unsigned char) d2_NewGameSlots.d2_MenuPlayerSetup[3]);
						*(Stats5*) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x50) = *(Stats5*) &statRecord;
						(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x88)) =
							gm_FindHeadIconIndex("patrizier_MANN2") + 0x639;
					label_53df85:
						again = 1;
						d2_DialogCloseRequested = again;
						goto label_setvis;
					}
					d3_SelectSceneContext(0, 0);
					again = 0;
					retry = 1;
					goto label_setvis;
				}
				else if (intro == -1) {
					again = 0;
				label_53dfae:
					reenter = 1;
				}
			}
		label_setvis:
			d2_SetFormVisibility(obj, 1);
		}
		else {
			if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = d2_MouseInputTables.d2_DialogButtonAction;
			}
		}
	}
	d2_ClearRadioGroup(radio_group);
	d2_DestroyForm(obj);
	if (again) {
		*(int*) &gm_ClientModeFlags |= 8;
	}
	else {
#if defined(REBREW_GOLD)
		*(float*) &gm_ClientModeFlags = 0.0f;
#else
		*(int*) &gm_ClientModeFlags = 0;
#endif
	}
	return again;
}

#if !defined(REBREW_GOLD)
/* 11. d2_RunChooseHistoryMenu (GOLDTL 0x0053e020) */

/* ADDRESS: GOLDTL 0x0053e020 */
int d2_RunChooseHistoryMenu(void)
{
	int accepted_selection;
	int multiplayer_mission_control;
	int retry_selection;
	int dialog;
	int list_base_or_final_control_or_fade;
	int default_mission_control;
	int mission_one_control;
	int mission_two_control;
	int group;
	int r;
	Name6_53e020 profession_stats;

	accepted_selection = 0;
	retry_selection = 0;
	multiplayer_mission_control = -1;
	dialog = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	list_base_or_final_control_or_fade = io_AppendText((char*) (0x1ac5), 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca);
	default_mission_control = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade);
	mission_one_control = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade + 1);
	mission_two_control = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade + 2);
	list_base_or_final_control_or_fade = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade + 3);
	if (*&gm_PlayerCount > 1) {
		multiplayer_mission_control = d2_GetWindowListItem(dialog, 0, io_AppendText("%it[%s]", 2, 0x1acb));
	}
	if (io_GameOptions.d2_HistoryMenuSelection <= -1) {
		io_GameOptions.d2_HistoryMenuSelection = -1;
	}
	group = d2_CreateRadioGroup(
		4,
		default_mission_control,
		mission_one_control,
		mission_two_control,
		list_base_or_final_control_or_fade
	);
	r = io_GameOptions.d2_HistoryMenuSelection;
	if (r != -1) {
		d2_SelectRadioGroup(group, r + 1);
	}
	else {
		d2_SelectRadioGroup(group, 0);
	}
	d2_AddToRadioGroup(group, d2_GetWindowListItem(dialog, 0, io_AppendText((char*) (0x7e))));
	for (;;) {
		if (main_RunFrameLoop((int) d2_RunChooseHistoryMenu, 0xc6) == 0) {
			break;
		}
		d2_UpdateRadioGroup(group);
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) || *(unsigned char*) &io_LastKeyCode == 1 ||
			*&d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		r = *&d2_MouseInputTables.d2_DialogButtonAction;
		if (r == 2 || retry_selection) {
			retry_selection = 0;
			if (d2_CurrentElementId == default_mission_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 0xff;
			}
			else if (d2_CurrentElementId == mission_one_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 1;
			}
			else if (d2_CurrentElementId == mission_two_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 2;
			}
			else if (d2_CurrentElementId == list_base_or_final_control_or_fade) {
				*(unsigned char*) &gm_SelectedMissionIndex = 3;
			}
			else if (d2_CurrentElementId == multiplayer_mission_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 5;
			}
			r = *&gm_SelectedMissionIndex;
			io_GameOptions.d2_HistoryMenuSelection = r;
			if (r != -1) {
				d2_SelectRadioGroup(group, r + 1);
			}
			else {
				d2_SelectRadioGroup(group, 0);
			}
			d2_SetFormVisibility(dialog, 0);
			*&hud_State.main_LoopFlags = 0x12d6;
			cut_EventLoopFlags = 0x12d6;
			cut_WaitForScript(cut_PlayEventScript("Startmenu/B_Persoenliches.esc"));
			accepted_selection = d2_RunChoosePlayerDialog(0xc6, 0);
			if (accepted_selection == 0) {
				*&hud_State.main_LoopFlags = 0x12d6;
				cut_EventLoopFlags = 0x12d6;
				cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
			}
			else {
				r = ((int (*)(int)) d2_RunChooseCharacterIntroDialog)(0);
				if (r == 1) {
					d2_SuppressOverlay = r;
					d2_HistoryMessageBoxForm = d2_OpenMessageBox((int) txt_TextTable.txt_TextEntries[6905], 0);
					if (((int (*)(int)) d2_RunParentProfessionSelection)(0) == 0) {
						d3_SelectSceneContext(0, 0);
						retry_selection = 1;
					}
				}
				else if (r == 0) {
					if (d2_ShowChooseProfessionDialog(0xc6) != 0) {
						CharacterStatRecord tmp_stats =
							gm_GetStatRecord((unsigned char) d2_NewGameSlots.d2_MenuPlayerSetup[3]);
						profession_stats = *(Name6_53e020*) &tmp_stats;
						*(Name5_53e020*) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x50) =
							*(Name5_53e020*) &profession_stats;
						(*(int*) ((char*) d2_NewGameSlots.d2_MenuPlayerSetup + 0x88)) =
							gm_FindHeadIconIndex("patrizier_MANN2") + 0x639;
					}
					else {
						d3_SelectSceneContext(0, 0);
						accepted_selection = 0;
						retry_selection = 1;
					}
				}
				else if (r == -1) {
					accepted_selection = 0;
					retry_selection = 1;
				}
			}
			d2_SetFormVisibility(dialog, 1);
			if (accepted_selection != 0) {
				if (*&gm_PlayerCount >= 1) {
					*(int*) &gm_ClientModeFlags |= 8;
				}
				d2_DialogCloseRequested = 1;
				accepted_selection = 1;
			}
		}
		else {
			retry_selection = 0;
			if (r == 1) {
				d2_DialogCloseRequested = r;
			}
		}
	}
	d2_ClearRadioGroup(group);
	d2_DestroyForm(dialog);
	if (accepted_selection != 0) {
		list_base_or_final_control_or_fade = (int) d2_StartScreenFade(
			0,
			0,
			d2_ViewportWidth,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
			"BLACK",
			100,
			1
		);
		*&hud_State.main_LoopFlags = 0x12d6;
		cut_EventLoopFlags = 0x12d6;
		cut_WaitForScript(cut_PlayEventScript("Startmenu/C_Ende.esc"));
		if (list_base_or_final_control_or_fade != 0) {
			d2_ReleaseOverlaySprite((void*) list_base_or_final_control_or_fade);
			return accepted_selection;
		}
	}
	else {
		*&hud_State.main_LoopFlags = 0x12d6;
		cut_EventLoopFlags = 0x12d6;
		cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
	}
	return accepted_selection;
}

/* 12. d2_ChooseHistory (GOLDTL 0x0053e420) */
#endif

int d2_ChooseHistory(void)
{
	int option1;
	int option2;
	int option3;
	int option4;
	int option5;
	int option6;
	int result;
	int dialogHandle;
	int textStart;
	int option0;
	int radioGroup;

	result = 0;
	dialogHandle = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(dialogHandle);
	d2_SetForm(dialogHandle, 0);
	textStart = io_AppendText((char*) (0x1ac5), 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca, 0x1acb, 0x1acc);
	option0 = d2_GetWindowListItem(dialogHandle, 0, textStart);
	option1 = d2_GetWindowListItem(dialogHandle, 0, textStart + 1);
	option2 = d2_GetWindowListItem(dialogHandle, 0, textStart + 2);
	option3 = d2_GetWindowListItem(dialogHandle, 0, textStart + 3);
	option4 = d2_GetWindowListItem(dialogHandle, 0, textStart + 4);
	option5 = d2_GetWindowListItem(dialogHandle, 0, textStart + 5);
	option6 = d2_GetWindowListItem(dialogHandle, 0, io_AppendText("%ia[%s]", 0x1acd));
	if (io_GameOptions.d2_HistorySelectedMission <= -1) {
		io_GameOptions.d2_HistorySelectedMission = -1;
	}
	radioGroup = d2_CreateRadioGroup(7, option0, option1, option2, option3, option4, option5, option6);
	if (io_GameOptions.d2_HistorySelectedMission != -1) {
		d2_SelectRadioGroup(radioGroup, io_GameOptions.d2_HistorySelectedMission + 1);
	}
	else {
		d2_SelectRadioGroup(radioGroup, 0);
	}
	while (main_RunFrameLoop((int) d2_ChooseHistory, 0xc6) != 0) {
		d2_UpdateRadioGroup(radioGroup);
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 2) {
			if (d2_CurrentElementId == option0) {
				(*(char*) &gm_SelectedMissionIndex) = -1;
			}
			else if (d2_CurrentElementId == option1) {
				(*(char*) &gm_SelectedMissionIndex) = 0;
			}
			else if (d2_CurrentElementId == option2) {
				(*(char*) &gm_SelectedMissionIndex) = 1;
			}
			else if (d2_CurrentElementId == option3) {
				(*(char*) &gm_SelectedMissionIndex) = 2;
			}
			else if (d2_CurrentElementId == option4) {
				(*(char*) &gm_SelectedMissionIndex) = 3;
			}
			else if (d2_CurrentElementId == option5) {
				(*(char*) &gm_SelectedMissionIndex) = 4;
			}
			else if (d2_CurrentElementId == option6) {
				(*(char*) &gm_SelectedMissionIndex) = 5;
			}
			io_GameOptions.d2_HistorySelectedMission = (*(char*) &gm_SelectedMissionIndex);
			if (io_GameOptions.d2_HistorySelectedMission != -1) {
				d2_SelectRadioGroup(radioGroup, io_GameOptions.d2_HistorySelectedMission + 1);
			}
			else {
				d2_SelectRadioGroup(radioGroup, 0);
			}
			result = 1;
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_ClearRadioGroup(radioGroup);
	d2_DestroyForm(dialogHandle);
	return result;
}

/* 13. d3_CreateMapTableTowerMarker (GOLDTL 0x0053e660) */

char* d3_CreateMapTableTowerMarker(float tx, float tz)
{
	struct vec4 v;
#if defined(REBREW_GOLD)
	char* p;
	char* q;
#else
	D3_OBJECT_VIEW_TL* p;
	D3_OBJECT_VIEW_TL* q;
#endif
	char* r;

	v.x = 0.0f;
	v.y = 0.0f;
	v.z = 0.0f;
	v.w = 0.0f;
#if defined(REBREW_GOLD)
	p = d3_FindSceneObject(0, 0x140, 0, "dummy_Kartentisch_LINKS_OBEN");
	q = d3_FindSceneObject(0, 0x140, 0, "dummy_Kartentisch_RECHTS_UNTEN");
#else
	p = (D3_OBJECT_VIEW_TL*) d3_FindSceneObject(0, 0x140, 0, "dummy_Kartentisch_LINKS_OBEN");
	q = (D3_OBJECT_VIEW_TL*) d3_FindSceneObject(0, 0x140, 0, "dummy_Kartentisch_RECHTS_UNTEN");
#endif
	if (p == 0 || q == 0) {
		return 0;
	}
	{
		double dx;
		double dz;
		double pz;

#if defined(REBREW_GOLD)
		dx = *(float*) (q + 0x4c) - *(float*) (p + 0x4c);
		dz = *(float*) (q + 0x54) - *(float*) (p + 0x54);
		v.x = 0.0f;
		v.y = 0.0f;
		v.z = 0.0f;
		v.w = 0.0f;
		v.x = *(float*) (p + 0x4c);
		v.y = *(float*) (p + 0x50);
		pz = *(float*) (p + 0x54);
#else
		dx = q->positionX.f32 - p->positionX.f32;
		dz = q->positionZ.f32 - p->positionZ.f32;
		v.x = 0.0f;
		v.y = 0.0f;
		v.z = 0.0f;
		v.w = 0.0f;
		v.x = p->positionX.f32;
		v.y = p->positionY.f32;
		pz = p->positionZ.f32;
#endif
		v.x = (v.x + tx * (1.0f / 700.0f) * dx);
		v.z = (tz * (1.0f / 750.0f) * dz + pz);
	}
	r = (char*) d3_CreateSceneModelObject(0, &v, ((char*) p) + 0x84, "sp_STADTTURM");
	r[0x215] |= 1;
#if defined(REBREW_GOLD)
	*(int*) (r + 0x220) = 4;
	r[0x216] = (r[0x216] & 0xfd) | 1;
	*(int*) (r + 0x224) = 1;
#else
	((D3_OBJECT_VIEW_TL*) r)->scene_kind = 4;
	r[0x216] = (r[0x216] & 0xfd) | 1;
	((D3_OBJECT_VIEW_TL*) r)->pick_mask.s32 = 1;
#endif
	d3_ApplyObjectAnimation(r, "sonstiges\\wimpel_STADTTURM.baf", 1);
	return r;
}

/* 14. d3_SpawnCityMapMarker (GOLDTL 0x0053e7a0) */

/* ADDRESS: GOLDDETL 0x005252c0 */
char* d3_SpawnCityMapMarker(char* name)
{
	struct vec4 v;
	char upper[0x100];
	char dummy[0x100];
	char* p;
	char* r;

	v.x = 0.0f;
	v.y = 0.0f;
	v.z = 0.0f;
	v.w = 0.0f;
	strcpy(upper, name);
	strupr(upper);
	sprintf(dummy, "dummy_%s", upper);
	p = d3_FindSceneObject(0, 0x140, 0, dummy);
	if (p == 0) {
		return 0;
	}
	d3_TransformPoint(p, (float*) (p + 0x4c), (float*) &v);
	r = (char*) d3_CreateSceneModelObject(0, &v, &(*(struct vec4*) d3_ZeroVec4), "sp_STADTPUNKT_K");
	r[0x215] |= 1;
#if defined(REBREW_GOLD)
	*(int*) (r + 0x220) = 4;
	r[0x216] = (r[0x216] & 0xfd) | 1;
	*(int*) (r + 0x224) = 1;
#else
	((D3_OBJECT_VIEW_TL*) r)->scene_kind = 4;
	r[0x216] = (r[0x216] & 0xfd) | 1;
	((D3_OBJECT_VIEW_TL*) r)->pick_mask.s32 = 1;
#endif
	d3_ApplyObjectAnimation(r, "sonstiges\\STADTPUNKT_ANM_K.baf", 1);
	return r;
}

/* 15. d2_RunChooseCharacterIntroDialog (GOLDTL 0x0053e8a0) */

#if defined(REBREW_GOLD)
#define CHARGEN_ACCEPT_ACTION 0
#else
#define CHARGEN_ACCEPT_ACTION 2
#endif
/* ADDRESS: GOLD 0x00536fe0 */
/* ADDRESS: GOLDDETL 0x005253c0 */
/* ADDRESS: GOLDDE 0x00536d80 */
int d2_RunChooseCharacterIntroDialog(void)
{
	int result;
	int h;
	int s;
	int a;
	int list;
	int action;
	char key;

	result = 0;
	h = d2_LoadForm(0, 0, "menu\\choosecharacter_intro");
	d2_CenterDialogWindows(h);
	io_AppendText((char*) (0x1adf));
	if ((*(char*) &gm_SelectedMissionIndex) != -1) {
		io_AppendText((char*) (0x1ae0));
	}
	s = io_AppendText((char*) (0x1ae1));
	a = d2_GetWindowListItem(h, 0, s);
	list = d2_CreateRadioGroup(2, a, d2_GetWindowListItem(h, 0, s + 1));
	while (main_RunFrameLoop((int) d2_RunChooseCharacterIntroDialog, 0xc6) != 0) {
		d2_UpdateRadioGroup(list);
		key = io_LastKeyCode;
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || key == 1) {
			result = -1;
			d2_DialogCloseRequested = 1;
		}
		action = d2_MouseInputTables.d2_DialogButtonAction;
		if (action == CHARGEN_ACCEPT_ACTION || key == 0x1c) {
			result = 1;
			d2_DialogCloseRequested = 1;
		}
		else if (action == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}

/* 16. d2_RunChooseIntroMenu (GOLDTL 0x0053e9a0) */

/* ADDRESS: GOLDDETL 0x005254c0 */
/* ADDRESS: GOLDDE 0x00536e80 */
int d2_RunChooseIntroMenu(void)
{
	int option1;
	int option2;
	int option3;
	int option4;
	int result;
	int h;
	int s;
	int option0;
	int list;

	result = 0;
	h = d2_LoadForm(0, 0, "menu\\choosecharacter_intro");
	d2_CenterDialogWindows(h);
	gm_DifficultyLevel = io_GameOptions.io_OptDifficultyLevel;
	s = io_AppendText((char*) (0x1abf));
	option0 = d2_GetWindowListItem(h, 0, s);
	option1 = d2_GetWindowListItem(h, 0, s + 1);
	option2 = d2_GetWindowListItem(h, 0, s + 2);
	option3 = d2_GetWindowListItem(h, 0, s + 3);
	option4 = d2_GetWindowListItem(h, 0, s + 4);
	list = d2_CreateRadioGroup(6, option0, option1, option2, option3, option4, d2_GetWindowListItem(h, 0, s + 5));
	d2_SelectRadioGroup(list, gm_DifficultyLevel);
	while (main_RunFrameLoop((int) d2_RunChooseIntroMenu, 0xc6) != 0) {
		d2_UpdateRadioGroup(list);
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1) {
			result = 0;
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == CHARGEN_ACCEPT_ACTION || io_LastKeyCode == 0x1c) {
			if (d2_CurrentElementId == option0) {
				gm_DifficultyLevel = 0;
			}
			else if (d2_CurrentElementId == option1) {
				gm_DifficultyLevel = 1;
			}
			else if (d2_CurrentElementId == option2) {
				gm_DifficultyLevel = 2;
			}
			else if (d2_CurrentElementId == option3) {
				gm_DifficultyLevel = 3;
			}
			else if (d2_CurrentElementId == option4) {
				gm_DifficultyLevel = 4;
			}
			result = 1;
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	io_GameOptions.io_OptDifficultyLevel = gm_DifficultyLevel;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}

/* 17. d2_RunChooseOpponentsDialog (GOLDTL 0x0053eb60) */

#if defined(REBREW_GOLD)
#define OPPONENTS_WINDOW_HEIGHT (*(short*) (d2_CurrentWindow + 0xa))
#else
#define OPPONENTS_WINDOW_HEIGHT (*(int*) (d2_CurrentWindow + 0x10))
#endif

/* ADDRESS: GOLDDETL 0x00525680 */
/* ADDRESS: GOLDDE 0x00537040 */
void d2_RunChooseOpponentsDialog(int n)
{
	int h;
	int ids[0x10];
	char buf[0x100];
	int w;
	int x;
	int i;
	int ok;

	h = d2_LoadForm(0, 0, "menu\\choose_opponents");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x42c5));
	d2_SetForm(h, 3);
	w = (10.0f / n * 24.0f);
	x = (OPPONENTS_WINDOW_HEIGHT - w * n) / 2 + 0xe;
	for (i = 0; i < n; i++) {
		sprintf(buf, "%s %c", txt_TextTable.txt_TextEntries[17094], i + 0x41);
		ids[i] = d2_AddWindowValueGauge(0x80, x + i * w, 0xc8, 0, 0x64, 0x7b, 0x802, d2_CurrentWindowId);
		d2_SetElementValue(ids[i], 0, 4, app_RuntimeRecords.cm_StartingBonusChoices[i]);
		d2_SetValueGaugeFlags(ids[i], 0x82);
		d2_SetValueGaugeLabel(ids[i], buf);
		d2_SetValueGaugeStepLabels(
			ids[i],
			5,
			(int) txt_TextTable.txt_TextEntries[17095],
			(int) txt_TextTable.txt_TextEntries[17096],
			(int) txt_TextTable.txt_TextEntries[17097],
			(int) txt_TextTable.txt_TextEntries[17098],
			(int) txt_TextTable.txt_TextEntries[17099]
		);
	}
	d2_SetForm(h, 2);
	ok = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x7d)));
	while (main_RunFrameLoop((int) d2_RunChooseOpponentsDialog, 0xc6) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1 ||
			(d2_MouseInputTables.d2_DialogButtonAction == CHARGEN_ACCEPT_ACTION && d2_CurrentElementId == ok)) {
			d2_DialogCloseRequested = 1;
		}
	}
	for (i = 0; i < n; i++) {
		app_RuntimeRecords.cm_StartingBonusChoices[i] = d2_GetControlValue(ids[i]);
	}
	d2_DestroyForm(h);
}
#undef OPPONENTS_WINDOW_HEIGHT
#undef CHARGEN_ACCEPT_ACTION

/* 18. d2_RunChooseCityDialog (GOLDTL 0x0053ed60) */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00537490 */
/* ADDRESS: GOLDDE 0x00537230 */
int d2_RunChooseCityDialog(int unused, int network)
{
	char langName[0x40];
	char hdr[0xfc];
	char* cities[0x40];
	char namebuf[0x100];
	int values[0x40];
	CITY_MAP_FILE_SLOT names[0x40];
	char* obj;
	char* city;
	char* image;
	char* sel;
	int win1;
	int win2;
	int tmp_ids[2];
	int ok_id;
	int info_id;
	int count;
	int i;
	int h;
	int idx;
	int result;
	int prev;
	int highlight;

	result = 0;
	obj = 0;
	prev = 0;
	highlight = -1;
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(0, 0);
	d3_SetNodePosition(d3_ActiveCamera, (int*) (d3_ActiveCamera + 0x5c));
	d3_SetObjectRotation(d3_ActiveCamera, (float*) (d3_ActiveCamera + 0x90));
	d3_BlendSceneLightingPreset(0, 0, 1.0f, 0);
	if (network == 0) {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, ".CTY", names);
	}
	else {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, ".NET", names);
	}
	for (i = 0; i < count; i++) {
		h = (int) vfs_Tfopen(names[i].path, "rb", vfs_RootDir);
		if (h == 0) {
			return 0;
		}
		if (ls_LoadSavegameHeader((void*) h, hdr) == 0) {
			CloseVfsStream((void*) h);
			return 0;
		}
		CloseVfsStream((void*) h);
		values[i] = (signed char) hdr[0x30] - (*(int*) &gm_PlayerCount & 0xff);
		city = d3_SpawnCityMarkerObject(hdr + 5);
		cities[i] = city;
		if (city != 0) {
			char keybuf[0x100];
			sprintf(keybuf, "_STADTAUSWAHL_%s_INFO+0", hdr + 5);
			strupr(keybuf);
			idx = txt_FindEntryIndex(keybuf);
			if (idx != -1) {
				strcpy(langName, txt_TextTable.txt_TextEntries[idx]);
			}
			else {
				strcpy(langName, hdr + 5);
			}
			sprintf(namebuf, "stadt_%s", hdr + 5);
			strcpy(city, namebuf);
			RegisterStatusText((Model*) namebuf, (int) langName, 0);
		}
	}
	city = cities[4];
	sel = city;
	if (city != 0) {
		float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		float dir[3] = {0.0f, 0.0f, 0.0f};
		pos[0] = *(float*) (city + 0x4c);
		pos[1] = *(float*) (city + 0x50);
		pos[2] = *(float*) (city + 0x54);
		obj = (char*) d3_CreateSceneModelObject(0, pos, dir, "sp_STADTTURM");
		obj[0x211] |= 4;
		obj[0x212] = (obj[0x212] & 0xf7) | 4;
		d3_UpdateObjectLighting(obj);
		d3_ApplyObjectAnimation(obj, "sonstiges\\wimpel_STADTTURM.baf", 1);
	}
	d3_SetObjectVisible(city, 0);
	hud_State.main_LoopFlags = 0x12d6;
	cut_EventLoopFlags = 0x12d6;
	cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
	win1 = d2_LoadForm(0, 0, "Menu\\CHOOSECITY_HEADER");
	d2_CenterForm(win1, 3);
	d2_PositionFormWindows(win1, 1);
	d2_SetForm(win1, 0);
	io_AppendText((char*) 0x1abb);
	d3_SetViewport(
		(float) d2_ViewportWidth,
		(float) (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		0,
		0,
		*(int*) &d3_SceneCtxData.d3_ViewportZNear,
		*(int*) &d3_ViewportZFar,
		*(int*) &d3_FrameDepthBuffers.d3_ProjectionDist,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))
	);
	win2 = d2_LoadForm(0, 0, "Menu\\CHOOSECITY");
	d2_CenterForm(win2, 3);
	d2_PositionFormWindows(win2, 1);
	d2_SetForm(win2, 2);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		tmp_ids,
		2,
		(int) txt_TextTable.txt_TextEntries[17100],
		(int) txt_TextTable.txt_TextEntries[17101]
	);
	ok_id = tmp_ids[0];
	info_id = tmp_ids[1];
	while (main_RunFrameLoop((int) d2_RunChooseCityDialog, 0x10d6) != 0) {
		sv_ClickedObjekt = 0;
		image = d3_FindSceneObjectAtScreenPoint((float) io_CursorXGold, (float) io_CursorYGold, 0x60, 1);
		d2_HoveredSceneObject = image;
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) != 0) {
			sv_ClickedObjekt = image;
		}
		else if (
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || (unsigned char) io_LastKeyCode == 1
		) {
			d2_DialogCloseRequested = 1;
		}
		if (sv_ClickedObjekt != 0 && strncmp(sv_ClickedObjekt, "stadt_", 6) == 0) {
			sel = sv_ClickedObjekt;
		}
		if (sel != (char*) prev) {
			float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			float dir[3] = {0.0f, 0.0f, 0.0f};
			d2_SetForm(win2, 1);
			io_AppendText("$C");
			pos[0] = pos[0] + *(float*) (sel + 0x4c);
			pos[1] = pos[1] + *(float*) (sel + 0x50);
			pos[2] = pos[2] + *(float*) (sel + 0x54);
			d3_AnimateObjectTransform(obj, (Vec3*) pos, (Vec3*) dir, 0x28, 0x20);
			for (i = 0; i < count; i++) {
				if (sel == cities[i]) {
					if (cities[i] != 0) {
						char keybuf[0x100];
						strcpy(app_RuntimeRecords.d2_SelectedPlayerName, sel + 6);
						sprintf(keybuf, "_STADTAUSWAHL_%s_BESCHR+0", app_RuntimeRecords.d2_SelectedPlayerName);
						strupr(keybuf);
						idx = txt_FindEntryIndex(keybuf);
						if (idx != -1) {
							d2_SetForm(win2, 1);
							io_AppendText((char*) idx);
							io_AppendText("$A");
							io_AppendText((char*) (idx + 1));
						}
						d3_SetObjectVisible(sel, 0);
						highlight = values[i];
					}
				}
				else if (cities[i] != 0) {
					d3_SetObjectVisible(cities[i], 1);
				}
			}
			prev = (int) sel;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 0) {
			if (d2_CurrentElementId == info_id) {
				d2_SetFormVisibility(win2, 0);
				d2_SetFormVisibility(win1, 0);
				d2_RunChooseOpponentsDialog(highlight);
				d2_SetFormVisibility(win2, 1);
				d2_SetFormVisibility(win1, 1);
				if (d2_MouseInputTables.d2_DialogButtonAction != 0) {
					goto not_checked;
				}
			}
			if (d2_CurrentElementId == ok_id) {
				goto accepted;
			}
		}
	not_checked:
		if ((unsigned char) io_LastKeyCode != 0x1c) {
			continue;
		}
	accepted:
		d2_SetFormVisibility(win2, 0);
		d2_SetFormVisibility(win1, 0);
		if (network != 0) {
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		else {
			if (d2_RunChooseIntroMenu() != 0 && d2_RunChooseHistoryDialog() != 0) {
				d2_DialogCloseRequested = 1;
				result = 1;
				d2_SetFormVisibility(win2, 1);
			}
			d2_SetFormVisibility(win2, 1);
			d2_SetFormVisibility(win1, 1);
		}
	}
	if (win2 != -1) {
		d2_DestroyForm(win2);
	}
	if (win1 != -1) {
		d2_DestroyForm(win1);
	}
	if (obj != 0) {
		d3_ClearSlotAnimation(obj, "wimpel_STADTTURM");
		d3_DestroyObject((D3_OBJECT*) obj);
	}
	for (i = 0; i < count; i++) {
		if (cities[i] != 0) {
			d3_DestroyObject((D3_OBJECT*) cities[i]);
		}
	}
	return result;
}
#else
/* ADDRESS: GOLDTL 0x0053ed60 */
/* ADDRESS: GOLDDETL 0x00525880 */
int d2_RunChooseCityDialog(int unused, int network)
{
	char langName[0x40];
	char hdr[0xfc];
	char* cities[0x40];
	char namebuf[0x100];
	int values[0x40];
	CITY_MAP_FILE_SLOT names[0x40];
	char* obj;
	char* city;
	char* image;
	char* sel;
	int win1;
	int win2;
	int tmp_ids[2];
	int ok_id;
	int info_id;
	int count;
	int i;
	int h;
	int idx;
	int result;
	int prev;
	int highlight;

	result = 0;
	obj = 0;
	prev = 0;
	highlight = -1;
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(0, 0);
	d3_SetNodePosition(d3_ActiveCamera, (int*) (d3_ActiveCamera + 0x5c));
	d3_SetObjectRotation(d3_ActiveCamera, (float*) (d3_ActiveCamera + 0x90));
	d3_BlendSceneLightingPreset(0, 0, 1.0f, 0);
	if (network == 0) {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, (char*) ((int) ".CTY"), names);
	}
	else {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, (char*) ((int) ".NET"), names);
	}
	for (i = 0; i < count; i++) {
		h = (int) vfs_Tfopen(names[i].path, "rb", vfs_RootDir);
		if (h == 0) {
			return 0;
		}
		if (ls_LoadSavegameHeader((void*) h, hdr) == 0) {
			CloseVfsStream((void*) h);
			return 0;
		}
		CloseVfsStream((void*) h);
		values[i] = (signed char) hdr[0x30] - (*(int*) &gm_PlayerCount & 0xff);
		city = d3_SpawnCityMapMarker(hdr + 5);
		cities[i] = city;
		if (city != 0) {
			char keybuf[0x100];
			sprintf(keybuf, "_STADTAUSWAHL_%s_INFO+0", hdr + 5);
			strupr(keybuf);
			idx = txt_FindEntryIndex(keybuf);
			if (idx != -1) {
				strcpy(langName, txt_TextTable.txt_TextEntries[idx]);
			}
			else {
				strcpy(langName, hdr + 5);
			}
			sprintf(namebuf, "stadt_%s", hdr + 5);
			strcpy(city, namebuf);
			RegisterStatusText((Model*) namebuf, (int) langName, 0);
		}
	}
	city = cities[4];
	sel = city;
	if (city != 0) {
		float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		float dir[3] = {0.0f, 0.0f, 0.0f};
		pos[0] = *(float*) (city + 0x4c);
		pos[1] = *(float*) (city + 0x50);
		pos[2] = *(float*) (city + 0x54);
		obj = (char*) d3_CreateSceneModelObject(0, pos, dir, (char*) ((int) "sp_STADTTURM"));
		obj[0x215] = obj[0x215] | 1;
		obj[0x216] = (obj[0x216] & 0xfd) | 1;
		d3_ApplyObjectAnimation(obj, (char*) ((int) "sonstiges\\wimpel_STADTTURM.baf"), 1);
	}
	d3_SetObjectVisible(city, 0);
	hud_State.main_LoopFlags = 0x12d6;
	cut_EventLoopFlags = 0x12d6;
	cut_WaitForScript(cut_PlayEventScript((char*) ((int) "Startmenu/A_Stadtwahl.esc")));
	win1 = d2_LoadForm(0, 0, (char*) ((int) "Menu\\CHOOSECITY_HEADER"));
	d2_CenterForm(win1, 3);
	d2_PositionFormWindows(win1, 1);
	d2_SetForm(win1, 0);
	io_AppendText((char*) (0x1abb));
	d3_SetViewport(
		(float) d2_ViewportWidth,
		(float) (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		0.0f,
		0.0f,
		*(int*) &d3_SceneCtxData.d3_ViewportZNear,
		*(int*) &d3_ViewportZFar,
		*(int*) &d3_FrameDepthBuffers.d3_ProjectionDist,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))
	);
	win2 = d2_LoadForm(0, 0, (char*) ((int) "Menu\\CHOOSECITY"));
	d2_CenterForm(win2, 3);
	d2_PositionFormWindows(win2, 1);
	d2_SetForm(win2, 2);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		tmp_ids,
		2,
		(int) txt_TextTable.txt_TextEntries[17100],
		(int) txt_TextTable.txt_TextEntries[17101]
	);
	ok_id = tmp_ids[0];
	info_id = tmp_ids[1];
	while (main_RunFrameLoop((int) d2_RunChooseCityDialog, 0x10d6) != 0) {
		sv_ClickedObjekt = 0;
		image = d3_FindSceneObjectAtScreenPoint(
			(float) io_MouseTable.io_ActiveCursorX,
			(float) (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)),
			0x60,
			1
		);
		d2_HoveredSceneObject = image;
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) != 0) {
			sv_ClickedObjekt = image;
		}
		else if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (sv_ClickedObjekt != 0 && strncmp(sv_ClickedObjekt, (char*) ((int) "stadt_"), 6) == 0) {
			sel = sv_ClickedObjekt;
		}
		if (sel != (char*) prev) {
			float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			float dir[3] = {0.0f, 0.0f, 0.0f};
			d2_SetForm(win2, 1);
			io_AppendText((char*) (((int) "$C")));
			pos[0] = pos[0] + *(float*) (sel + 0x4c);
			pos[1] = pos[1] + *(float*) (sel + 0x50);
			pos[2] = pos[2] + *(float*) (sel + 0x54);
			d3_AnimateObjectTransform(obj, (Vec3*) pos, (Vec3*) dir, 0x28, 0x20);
			for (i = 0; i < count; i++) {
				if (sel == cities[i]) {
					if (cities[i] != 0) {
						char keybuf[0x100];
						strcpy(app_RuntimeRecords.d2_SelectedPlayerName, sel + 6);
						sprintf(
							keybuf,
							(char*) ((int) "_STADTAUSWAHL_%s_BESCHR+0"),
							app_RuntimeRecords.d2_SelectedPlayerName
						);
						strupr(keybuf);
						idx = txt_FindEntryIndex(keybuf);
						if (idx != -1) {
							d2_SetForm(win2, 1);
							io_AppendText((char*) (idx));
							io_AppendText("$A");
							io_AppendText((char*) (idx + 1));
						}
						d3_SetObjectVisible(sel, 0);
						highlight = values[i];
					}
				}
				else if (cities[i] != 0) {
					d3_SetObjectVisible(cities[i], 1);
				}
			}
			prev = (int) sel;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction == 2) {
			if (d2_CurrentElementId == info_id) {
				d2_SetFormVisibility(win2, 0);
				d2_SetFormVisibility(win1, 0);
				d2_RunChooseOpponentsDialog(highlight);
				d2_SetFormVisibility(win2, 1);
				d2_SetFormVisibility(win1, 1);
				if (d2_MouseInputTables.d2_DialogButtonAction != 2) {
					goto not_checked;
				}
			}
			if (d2_CurrentElementId == ok_id) {
				goto accepted;
			}
		}
	not_checked:
		if (io_LastKeyCode != 0x1c) {
			continue;
		}
	accepted:
		d2_SetFormVisibility(win2, 0);
		d2_SetFormVisibility(win1, 0);
		if (network != 0) {
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		else {
			if (d2_RunChooseIntroMenu() != 0 && d2_RunChooseHistoryDialog() != 0) {
				d2_DialogCloseRequested = 1;
				result = 1;
				d2_SetFormVisibility(win2, 1);
			}
			d2_SetFormVisibility(win2, 1);
			d2_SetFormVisibility(win1, 1);
		}
	}
	if (win2 != -1) {
		d2_DestroyForm(win2);
	}
	if (win1 != -1) {
		d2_DestroyForm(win1);
	}
	if (obj != 0) {
		d3_ClearSlotAnimation(obj, (char*) ((int) "wimpel_STADTTURM"));
		d3_DestroyObject((D3_OBJECT*) obj);
	}
	for (i = 0; i < count; i++) {
		if (cities[i] != 0) {
			d3_DestroyObject((D3_OBJECT*) cities[i]);
		}
	}
	return result;
}
#endif

/* 19. d2_StartSinglePlayerChooseCity (GOLDTL 0x0053f460) */

/* ADDRESS: GOLDDETL 0x00525f80 */
/* ADDRESS: GOLDDE 0x00537930 */
int d2_StartSinglePlayerChooseCity(void)
{
	int r;

	(*(int*) &gm_ClientModeFlags) = 0;
	d2_SetOverlayAnimation(0, 0);
	(*(char*) &gm_PlayerCount) = 1;
	r = d2_RunChooseCityDialog(1, 0);
	if (r == 0) {
		d2_ClearSurface(d2_ScreenSurface);
		d2_SetBackdropResource(0x797);
	}
	return r;
}

/* 20. d2_LoadingScreenTimerCallback (GOLDTL 0x0053f4b0) */

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0053f4b0 */
void d2_LoadingScreenTimerCallback(void)
{
}
#endif

/* 21. d2_ShowLoadingScreen (GOLDTL 0x0053f4c0) */

/* ADDRESS: GOLDDETL 0x00525fd0 */
/* ADDRESS: GOLD 0x00537be0 */
/* ADDRESS: GOLDDE 0x00537980 */
void d2_ShowLoadingScreen(void)
{
	d2_SuppressOverlay = 1;
	d2_ClearScreen();
	d2_UpdateViewportCenter(0x24087);
	d2_SetBackdropResource(gm_RandomMod(2) == 1 ? 0x78e : 0x791);
#if defined(REBREW_GOLD)
	d2_BoundsBlock.d2_DirtyMaxX = -1;
	d2_BoundsBlock.d2_DirtyMinX = -1;
	d2_BoundsBlock.d2_DirtyMaxY = -1;
	d2_BoundsBlock.d2_DirtyMinY = -1;
#else
	d2_BoundsBlock.d2_DirtyMaxX = -1;
	d2_BoundsBlock.d2_DirtyMinX = -1;
	d2_BoundsBlock.d2_DirtyMaxY = -1;
	d2_BoundsBlock.d2_DirtyMinY = -1;
#endif
	d3_SetViewport(
		(float) d2_ViewportWidth,
		(float) (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		0.0f,
		0.0f,
		(*(int*) &d3_SceneCtxData.d3_ViewportZNear),
		(*(int*) &d3_ViewportZFar),
		(*(int*) &d3_FrameDepthBuffers.d3_ProjectionDist),
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))
	);
#if defined(REBREW_GOLD)
	if (gm_ClientModeFlags & 4) {
		app_RuntimeRecords.d2_LoadingScreenFormId = d2_LoadForm(0, 0, "Misc\\Loading_net");
	}
	else {
		app_RuntimeRecords.d2_LoadingScreenFormId = d2_LoadForm(0, 0, "Misc\\Loading_game");
	}
	d2_PositionControl(
		0,
		((*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) -
		 *(short*) (((char*) d2_FramePool.d2_Windows + 0xa) +
					(((Screen*) ((char*) d2_TemplatePool.d2_Forms + 0x4))[app_RuntimeRecords.d2_LoadingScreenFormId]
						 .image) *
						0x3c4) -
		 0x30),
		*(int*) (((char*) d2_FramePool.d2_Windows + 0x26c) +
				 (((Screen*) ((char*) d2_TemplatePool.d2_Forms + 0x4))[app_RuntimeRecords.d2_LoadingScreenFormId]
					  .image) *
					 0x3c4)
	);
	d2_CenterWindowAxes(
		(((Screen*) ((char*) d2_TemplatePool.d2_Forms + 0x4))[app_RuntimeRecords.d2_LoadingScreenFormId].image),
		1
	);
	d2_SetForm(app_RuntimeRecords.d2_LoadingScreenFormId, 1);
	d2_AddWindowValueGauge(0, 0, 0x246, 0, 0x246, 0x83, 0x42, d2_CurrentWindowId);
	d2_RenderAndPresentFrame();
	tb_OpenFunction((TIMER_CALLBACK) d2_NoOp, 7);
#else
	if (gm_ClientModeFlags & 4) {
		app_RuntimeRecords.d2_LoadingScreenFormId = d2_LoadForm(0, 0, "Misc\\Loading_net");
	}
	else {
		app_RuntimeRecords.d2_LoadingScreenFormId = d2_LoadForm(0, 0, "Misc\\Loading_game");
	}
	d2_PositionControl(
		0,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) -
			((struct ctlinfo*) ((char*) d2_FramePool.d2_Windows +
								0x10))[(
										   (struct dlgslot*) ((Page_1038144*) ((char*) d2_TemplatePool.d2_Forms + 0x4))
									   )[app_RuntimeRecords.d2_LoadingScreenFormId]
										   .ctl]
				.y -
			0x30,
		(
			(struct ctlinfo*) ((char*) d2_FramePool.d2_Windows + 0x10)
		)[((struct dlgslot*) ((Page_1038144*) ((char*) d2_TemplatePool.d2_Forms +
											   0x4)))[app_RuntimeRecords.d2_LoadingScreenFormId]
			  .ctl]
			.h
	);
	d2_PositionWindow(
		((struct dlgslot*) ((Page_1038144*) ((char*) d2_TemplatePool.d2_Forms +
											 0x4)))[app_RuntimeRecords.d2_LoadingScreenFormId]
			.ctl,
		1
	);
	d2_SetForm(app_RuntimeRecords.d2_LoadingScreenFormId, 1);
	d2_AddWindowValueGauge(0, 0, 0x246, 0, 0x246, 0x83, 0x42, d2_CurrentWindowId);
	d2_RenderAndPresentFrame();
	tb_OpenFunction((TIMER_CALLBACK) d2_LoadingScreenTimerCallback, 7);
#endif
}

/* 22. d2_SetProgressPercent (GOLDTL 0x0053f630) */

/* ADDRESS: GOLDDETL 0x00526140 */
/* ADDRESS: GOLDDE 0x00537af0 */
void d2_SetProgressPercent(int a, int pct)
{
	int t;

	if (app_RuntimeRecords.d2_LoadingScreenFormId != -1) {
		d2_SetForm(app_RuntimeRecords.d2_LoadingScreenFormId, 0);
		d2_SetForm(app_RuntimeRecords.d2_LoadingScreenFormId, 1);
		t = d2_GetWindowListItem(app_RuntimeRecords.d2_LoadingScreenFormId, 1, 0);
		d2_SetElementValue(t, 0, 0x246, pct * 0x246 / 100);
		d2_RenderAndPresentFrame();
	}
}

/* 23. d2_UpdateSceneLoadProgress (GOLDTL 0x0053f6a0) */

/* ADDRESS: GOLDDETL 0x005261b0 */
/* ADDRESS: GOLDDE 0x00537b60 */
void d2_UpdateSceneLoadProgress(int mode, int a, int b)
{
	int v;

	if (mode == 0) {
		d2_SetProgressPercent(0, a * 70 / (b * 2) + 10);
	}
	else if (mode == 1) {
		v = a * 70 / (b * 2) + 0x2d;
		if (v != d2_SceneLoadProgressLastPct) {
			d2_SceneLoadProgressLastPct = v;
			d2_SetProgressPercent(0, v);
		}
	}
}

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define d2_ClearBackdropResource d2_NoOp
#define d2_LoadingScreenTimerCallback ((TIMER_CALLBACK) d2_NoOp)
#endif

/* ADDRESS: GOLDDETL 0x00526230 */
/* ADDRESS: GOLDDE 0x00537be0 */
void main_FadeOutToBlack(void)
{
	int flags;
	unsigned char* p;

	flags = 0x24087;
	if (nt_ClientSocket == -1) {
		flags = 0x24086;
	}
	tb_CloseFunction(d2_LoadingScreenTimerCallback);
	p = d2_StartScreenFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		"BLACK",
		0x1e,
		1
	);
	while ((*p & 4) == 0) {
		main_RunFrameLoop(0, flags);
	}
	d2_DestroyForm(app_RuntimeRecords.d2_LoadingScreenFormId);
	d2_ClearBackdropResource();
	d2_ClearSurface(d2_ScreenSurface);
	d2_SuppressOverlay = 0;
	d2_ReleaseOverlaySprite(p);
}

/* ADDRESS: GOLDDETL 0x005262c0 */
/* ADDRESS: GOLDDE 0x00537c70 */
int main_PreloadSound(char* path)
{
	char line[0x100];
	FILE* f;
	int* slot;
	char* s;
	char* e;

	memset(app_RuntimeRecords.main_PreloadedSampleBanks, 0, sizeof(app_RuntimeRecords.main_PreloadedSampleBanks));
	f = fopen(path, "rt");
	if (f == 0) {
		MessageBoxA(0, "main_PreloadSound(): Could not open sound-definition!", "Error", 0x30);
		return 0;
	}
	slot = app_RuntimeRecords.main_PreloadedSampleBanks;
	do {
		memset(line, 0, sizeof(line));
		fgets(line, 0x100, f);
		if (strstr(line, "//") == 0) {
			s = strstr(line, "#include");
			if (s != 0) {
				s = strchr(s, '"');
				if (s == 0) {
					return 0;
				}
				s++;
				e = strchr(s, '"');
				if (e == 0) {
					return 0;
				}
				*e = 0;
				if (strnicmp(s, "sprache\\", 8) == 0) {
					e = strchr(s, '\\');
					*slot = sb_LoadLocalizedSampleBank(e + 1, 0);
				}
				else {
					*slot = sb_LoadSampleBank(s, 0);
				}
				slot++;
				if ((int) slot > (int) &app_RuntimeRecords.main_PreloadedSampleBanks[0x80]) {
					return 0;
				}
			}
		}
	} while (!feof(f));
	fclose(f);
	return 1;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00538010 */
/* ADDRESS: GOLDDE 0x00537db0 */
void main_ReleasePreloadedSampleBanks(void)
{
	int p;
	for (p = ((int) app_RuntimeRecords.main_PreloadedSampleBanks); p < ((int) &app_RuntimeRecords.gm_RandomSeed);
		 p += 4) {
		if (*(int*) p != 0) {
			sb_ReleaseSampleBank(*(char**) p);
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x0053f8f0 */
/* ADDRESS: GOLDDETL 0x00526400 */
void main_ReleasePreloadedSampleBanks(void)
{
	int* entry;

	for (entry = (int*) &app_RuntimeRecords.main_PreloadedSampleBanks;
		 (int) entry < ((int) &app_RuntimeRecords.main_PreloadedSampleBanks + 0x200);
		 entry++) {
		if (*entry != 0) {
			sb_ReleaseSampleBank((char*) *entry);
		}
	}
}
#endif

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_NoOp(void);
#define gm_SessionInitNoop d2_NoOp
#endif

/* ADDRESS: GOLDDETL 0x00526430 */
/* ADDRESS: GOLDDE 0x00537de0 */
void gm_InitGameSession(void)
{
	he_InitEventSystem();
	d2_GroundplanDirtyFlag = 1;
	gm_TurnTickCounter = 1;
	(*(int*) &gm_ClockTimestampNow) = 2;
	main_ExitGameLoopFlag = 0;
	main_QuitAppFlag = 0;
	gm_RoundSkipPromptFlag = 0;
	cm_GameSpeedIndex = 2;
	tb_OpenFunction(gm_AdvanceGameClock, 0x47);
	tb_SetCallbackPaused(gm_AdvanceGameClock, 1);
	he_TickEventDeals();
	cm_InitCrimeRecords();
	gm_ResetCityStats();
	gm_BookSceneModelId = d3_AcquireModel("Buch", "Buch");
	if (d3snd_SoundEnabled != 0) {
		d3snd_RainSampleBank = sb_LoadSampleBank("natur\\regen.sbf", 0);
		d2_NewGameSlots.d3snd_WindSampleBank = sb_LoadSampleBank("natur\\wind.sbf", 0);
		d3snd_ThunderSampleBank = sb_LoadSampleBank("natur\\blitzunddonner.sbf", 0);
		d3snd_BookSampleBank = sb_LoadSampleBank("objekte\\buecher.sbf", 0);
		d3snd_DoorRoomSampleBank = sb_LoadSampleBank("objekte\\TuerenUndRaeume.sbf", 0);
		d3snd_CartSampleBank = sb_LoadSampleBank("objekte\\Transporter.sbf", 0);
		d3snd_FootstepSampleBank = sb_LoadSampleBank("Lebewesen\\schritte.sbf", 1);
	}
	msx_SetFadeDuration(3000);
	d2_CreateEventBar();
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	gm_RoundSummaryShown = 0;
	(*(int*) &hud_State.d2_SelectedBuilding) = 0;
	(*(int*) &sv_SelectedBuilding) = 0;
	(*(int*) &d2_VisitedBuilding) = 0;
	(*(int*) &d2_InteriorBuilding) = 0;
	gm_SessionInitNoop();
	gm_AllocAmbientAnimals();
	ch_ResetGridAndUniverseCache();
	d2_ResetBookmarkSlots();
	d3_ResetSceneContextIndices();
	cut_InitCutsceneRegistry();
}

#if defined(REBREW_GOLDDETL)
#define gm_ClearMissionJobs gm_ClearMissionTable
#endif

/* ADDRESS: GOLDTL 0x0053fa80 */
/* ADDRESS: GOLDDETL 0x00526590 */
/* ADDRESS: GOLDDE 0x00537f40 */
/* ADDRESS: GOLD 0x005381a0 */
void gm_ShutdownGameRuntime(void)
{
	register int _dummy_reg_88 = 0;
	register int _dummy_reg_63 = 0;
	register int _dummy_reg_14 = 0;
	int* entry;

	d3_ClearSceneObjectCache();
	d2_SetMouseTooltip("");
	d2_ShowStatusBanner("");
	d2_SuppressOverlay = 1;
	tb_CloseFunction((void*) gm_AdvanceGameClock);
	cut_SkipMode = 0;
	evt_CloseAllScripts();
	if (gm_BookSceneModelId != 0) {
		d3_ReleaseModelIfUsed(gm_BookSceneModelId);
	}
	if (d3snd_SoundEnabled != 0) {
		d3snd_StopTrackedVoices();
		d3snd_StopAllObjectSounds();
		if (d3snd_RainSampleBank != 0) {
			sb_ReleaseSampleBank((char*) d3snd_RainSampleBank);
			d3snd_RainSampleBank = 0;
			sb_ReleaseSampleBank((char*) d3snd_ThunderSampleBank);
			d3snd_ThunderSampleBank = 0;
			sb_ReleaseSampleBank((char*) d3snd_BookSampleBank);
			d3snd_BookSampleBank = 0;
			sb_ReleaseSampleBank((char*) d3snd_DoorRoomSampleBank);
			d3snd_DoorRoomSampleBank = 0;
			sb_ReleaseSampleBank((char*) d3snd_CartSampleBank);
			d3snd_CartSampleBank = 0;
			sb_ReleaseSampleBank((char*) d3snd_FootstepSampleBank);
			d3snd_FootstepSampleBank = 0;
		}
	}
	hst_ResetHistoryState();
	gm_ClearMissionJobs();
	he_FreeAllActions();
	d2_ClearActionPopupSlots();
	he_ShutdownEventSystem();
	d2_DestroyAllHudPanels();
	gm_KillAllSpieler();
	gm_ResetAllEntities();
	gm_CleanupObjectEntities();
	for (entry = (int*) &ch_Storage.ch_CharacterSlots; (int) entry < ((int) &ch_Storage.ch_CharacterSlots + 0xc00);
		 entry++) {
		if (*entry != 0) {
			ch_DestroyCharacter((char*) *entry);
		}
	}
	if ((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_effect != 0) {
		d3_DestroySnowEffect((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_effect);
		(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).snow_effect = 0;
	}
	if ((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect != 0) {
		d3_DestroyRain((*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect);
		(*(GM_HOURLY_WEATHER_SLOTS*) ((char*) &hud_State.gm_TownWeatherChance + 0x4)).rain_effect = 0;
	}
	if (d3_ActiveSky != 0) {
		int ctx = d3_ActiveSky;
		for (entry = hud_State.d3_SkyLayers; (int) entry < (int) (hud_State.d3_SkyLayers + 6); entry++) {
			if (*entry != 0) {
				d3_RemoveSkyLayer((char*) ctx, (char*) *entry);
				ctx = d3_ActiveSky;
				*entry = 0;
			}
		}
		d3_FreeSkyDome((char*) ctx);
		d3_ActiveSky = 0;
	}
	d3_FloorFogClampEnabled = 0;
	if (SonnenstrahlenObjekt != 0) {
		d3_DestroySunRayObject(SonnenstrahlenObjekt);
		SonnenstrahlenObjekt = 0;
	}
	d3_ActiveCameraAnimation = 0;
	d3_ClearAllSceneContexts();
	d2_ClearPreviewTexture();
	gm_FreeAmbientAnimalSlots();
	cm_InitCommandQueue();
	nt_CloseBroadcastSocket();
	nt_CloseClientConnection();
	gm_GameSessionRunning = 0;
	d2_SetOverlayAnimation(0, 0);
	hud_State.d2_SelectedBuilding = 0;
	sv_SelectedBuilding = 0;
	d2_VisitedBuilding = 0;
	d2_InteriorBuilding = 0;
}

/* Round-begin HUD refresh: walks the entity slot table and attaches the role,
 * action, office and building icons of each visible entity. */

/* ADDRESS: GOLDTL 0x0053fc80 */
/* ADDRESS: GOLDDETL 0x00526790 */
/* ADDRESS: GOLDDE 0x00538140 */
void main_RundenBeginn(void)
{
	char bufA[256];
	char bufB[256];
	char bufC[256];
	char bufD[256];
	char bufE[256];
	char bufF[512];
	char bufG[512];
	char bufH[512];
	char disp[544];
	char* p;
	char* slot;
	char* slot2;
	int n;
	int i;
	int value;
	int eventValue;
	int tmp;

	bufA[0] = ""[0];
	for (i = 1; i < 0x100; i++) {
		bufA[i] = 0;
	}
	nt_FormatPacketStats();
	nt_ResetPacketStats();
	sprintf(bufA, "main_RundenBeginn(): init round no %i", *&gm_TurnTickCounter);
	slot2 = (char*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2));
	do {
		if (*(unsigned short*) (slot2 - 2) == 0xffff) {
			goto next;
		}
		slot = slot2 - 2;
		if (*(unsigned char*) slot2 < 1 || *(unsigned char*) slot2 > 8) {
			goto next;
		}
		if (*&nt_ClientSocket != -1) {
			if (gm_IsLocalSimEntity(slot) == 0) {
				goto next;
			}
			if (*&nt_ClientSocket != -1 && *(unsigned char*) slot2 == 7) {
				goto next;
			}
		}
		if (*(unsigned char*) slot2 == 6 || *(unsigned char*) slot2 == 5) {
			value = (int) gm_GetEntityTableEntry(slot);
			n = 0;
			do {
				i = gm_CheckStatLevel(*(unsigned short*) slot, n);
				if (gm_GetOppositeStatIndex(i) == 6) {
					io_FormatTextBuffer(bufF, 0x15c5, *(unsigned char*) (n + 0x74 + value) + 0x130);
					p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufF, 1, 0);
					if (p) {
						*p -= 1;
					}
				}
				n++;
			} while (n < 0x11);
		}
		if (gm_HasActiveSpecialObject(slot, 0x2c1) != 0) {
			io_FormatTextBuffer(bufE, 0x2052, 0xf2a);
			p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufE, 6, 0);
			if (p) {
				*p -= 1;
			}
		}
		if (gm_HasActiveSpecialObject(slot, 0x15b) != 0) {
			io_FormatTextBuffer(bufD, 0x2052, 0xc5e);
			p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufD, 1, 0);
			if (p) {
				*p -= 1;
			}
		}
		value = gm_HasActiveSpecialObject(slot, 0x2c4) != 0;
		if (*(int*) (slot + 0x1cc) & 0x100000) {
			if (value == 0) {
				io_FormatTextBuffer(bufC, 0x2054, 0xf18);
				p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufC, -3, 0);
				if (p) {
					*p -= 1;
				}
			}
			cm_RequestChangeBits(*(int*) (slot + 4), 0x1cc, 4, 0, 0x100000);
		}
		if (*(int*) (slot + 0x1cc) & 0x200000) {
			if (value == 0) {
				io_FormatTextBuffer(bufB, 0x2054, 0xf2c);
				p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufB, -8, 0);
				if (p) {
					*p -= 1;
				}
			}
			cm_RequestChangeBits(*(int*) (slot + 4), 0x1cc, 4, 0, 0x200000);
		}
		gm_BuildDealSummary(*(unsigned short*) slot, disp);
		if (*(int*) (slot + 0x170) != 0) {
			value = gm_GetBuildingTechEffect(*(int*) (slot + 0x170), 3, 1);
			if (value != 0) {
				io_FormatTextBuffer(bufH, 0x2053, *(int*) (slot + 0x170));
				p = (char*) he_RegisterApEvent(*(unsigned short*) slot, bufH, value, 0);
				if (p) {
					*p -= 1;
				}
			}
		}
		p = (char*) gm_StartFilteredEntitySearch(2, 4, *(unsigned short*) slot, 5, 5);
		while (p != 0) {
			eventValue = gm_GetBuildingTechEffect((int) p, 3, 1);
			if (eventValue != 0) {
				io_FormatTextBuffer(bufG, 0x3fd7, p);
				n = he_RegisterApEvent(*(unsigned short*) slot, bufG, eventValue, 0);
				if (n != 0) {
					*(char*) n -= 1;
				}
			}
			p = gm_FindNextFilteredEntity();
		}
		tmp = *(int*) (disp + 0x31) + 4;
		tmp += he_SumEventValuesForSubject(*(unsigned short*) slot);
		cm_RequestModifyHealth(*(int*) (slot + 4), tmp);
	next:
		slot2 += 0x21c;
	} while ((int) slot2 < (int) ((unsigned char (*)[])((char*) spiel_ActorSlots.g_entity_base + 0x2)));
}

#pragma pack(2)
typedef struct {
	pos14_7f4c00 clock;
	short e;
	short f;
	short out; /* +0x12, written by gm_FindRichestEntity */
} Pos;         /* 0x14 */
#pragma pack()

typedef struct {
	int stamp; /* +0x00 */
	union {
		unsigned char id; /* +0x04 */
		int now;          /* +0x04 */
	};
	int entity_id_feld;    /* +0x08 */
	int kind;              /* +0x0c */
	int f10;               /* +0x10 */
	int f14;               /* +0x14 */
	char pad18[0x10];      /* +0x18..0x27 */
	int year;              /* +0x28 */
	int mon;               /* +0x2c */
	int day;               /* +0x30 */
	short wd;              /* +0x34 */
	unsigned char visible; /* +0x36 */
	char pad37[0x21];      /* +0x37..0x57 */
	int f58;               /* +0x58 */
	int f5c;               /* +0x5c */
	char pad60[0x1c];
} Ev; /* 0x7c */

#define SLOTPTR(k) ((char*) &((ENTITY_RECORD*) ((char*) (&spiel_ActorSlots.gm_EntitySlotTable)))[(k)])
#define SLOT4(k) (*(int*) (SLOTPTR(k) + 4))
#define ENTTYPE(t) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(t)].category)
#define ENTCLASS(t) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[(t)].level)
#define OBJBYTE (*(unsigned char*) objekt)

#define TURN_TRACE_NAME ((int) "renovieren")
#if defined(REBREW_GOLD)
#define TURN_ACCEPT_ACTION 0
#define TURN_WINDOW_STRIDE 0x3c4
#define TURN_WINDOW_FLAGS_BASE ((int) d2_FramePool.d2_Windows + 0x264)
#else
#define TURN_ACCEPT_ACTION 2
#define TURN_WINDOW_STRIDE 972
#define TURN_WINDOW_FLAGS_BASE ((int) d2_FramePool.d2_Windows + 0x274)
#endif
/* ADDRESS: GOLD 0x00538740 */
/* ADDRESS: GOLDTL 0x00540020 */
/* ADDRESS: GOLDDETL 0x00526b30 */
/* ADDRESS: GOLDDE 0x005384e0 */
void gm_BeginPlayerTurn(void)
{
	int i;
	Pos uhr_pos;
	Ev timer_msg;
	unsigned char zusammenfassung[0x220];
	ENTITY_TABLE_ENTRY* lokaler_spieler;
	int saison;
	void* fade_overlay;
	void* befehl_wartend;
	void* objekt;
	int anzahl;
	int breite;

	lokaler_spieler =
		(ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(SLOTPTR(*(unsigned int*) &(*(int*) &gm_LocalPlayerSlot) & 0xffff));
	fade_overlay = 0;
	gm_GetSeason((int*) &gm_ClockTimestampNow);
	uhr_pos.clock.a = gm_ClockTimestampNow.a;
	uhr_pos.clock.b = gm_ClockTimestampNow.b;
	uhr_pos.clock.c = gm_ClockTimestampNow.c;
	uhr_pos.clock.d = gm_ClockTimestampNow.d;
	if ((gm_ClientModeFlags & 4) && (gm_TurnTickCounter > 1)) {
		uhr_pos.clock.a++;
	}
	saison = gm_QuerySeason((int*) &uhr_pos);
	ahm_DealPlayerPrototypes();
	lokaler_spieler->f_58 = 0.5f;
	lokaler_spieler->f_5c = 1.0f;
	lokaler_spieler->f_60 = 1.0f;

	if (cut_PendingCutscenesReady != 0) {
		d2_BoundsBlock.d2_DirtyMinX = 0;
		d2_BoundsBlock.d2_DirtyMaxX = d2_ViewportWidth;
		d2_BoundsBlock.d2_DirtyMaxY = 0;
		d2_BoundsBlock.d2_DirtyMinY = (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight));
		if (gm_RoundSummaryShown == 0) {
			fade_overlay = d2_StartScreenFade(
				0,
				0,
				d2_ViewportWidth,
				(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
				"BLACK",
				0,
				1
			);
			while (!(*(unsigned char*) fade_overlay & 4)) {
				main_RunFrameLoop(0, 0x24087);
			}
			d2_SetBackdropResource(0x79d);
			d2_ReleaseOverlaySprite(fade_overlay);
			d2_StartScreenFade(
				0,
				0,
				d2_ViewportWidth,
				(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
				"BLACK",
				0x32,
				0xa
			);
		}
	}
	if (gm_ClientModeFlags & 4) {
		sv_WaitForNetworkSync(0x24087);
	}

	gm_BuildDealSummary((*(int*) &gm_LocalPlayerSlot) & 0xffff, zusammenfassung);
	gm_UpdateDaylightSchedule((int) &uhr_pos);
	hud_State.gm_CachedSeasonIndex = gm_QuerySeason((int*) &uhr_pos);
	gm_FindRichestEntity(&uhr_pos.out, &i);
	i = 0;
	timer_msg.stamp = uhr_pos.clock.a;
	timer_msg.now = timeGetTime();
	befehl_wartend = cm_RequestSysMessage(0, &timer_msg);
	if (cm_GetCommandStatus((int) befehl_wartend) == 0) {
		do {
			cm_StepCommandQueue();
		} while (cm_GetCommandStatus((int) befehl_wartend) == 0);
	}
	tb_SetCallbackPaused((TIMER_CALLBACK) ((void*) gm_AdvanceGameClock), 1);

	if ((gm_ClientModeFlags & 0x80) == 0) {
		if (he_StartHandlungSearch(1, 0, 0x66) == 0) {
			Ev ereignisse[2];

			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
			ereignisse[0].year = gm_ClockTimestampNow.a;
			ereignisse[0].id = 0x66;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_ClockTimestampNow.b;
			ereignisse[0].day = gm_ClockTimestampNow.c;
			ereignisse[0].wd = gm_ClockTimestampNow.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
		if (he_StartHandlungSearch(1, 0, 0x70) == 0) {
			Ev ereignisse[2];

			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
			ereignisse[0].year = gm_ClockTimestampNow.a;
			ereignisse[0].id = 0x70;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_ClockTimestampNow.b;
			ereignisse[0].day = gm_ClockTimestampNow.c;
			ereignisse[0].wd = gm_ClockTimestampNow.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
		if (he_StartHandlungSearch(1, 0, 0x68) == 0) {
			Ev ereignisse[2];

			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
			ereignisse[0].year = gm_ClockTimestampNow.a;
			ereignisse[0].id = 0x68;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_ClockTimestampNow.b;
			ereignisse[0].day = gm_ClockTimestampNow.c;
			ereignisse[0].wd = gm_ClockTimestampNow.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
	}
	if (he_Event0x85Enabled != 0) {
		if (he_StartHandlungSearch(1, 0, 0x85) == 0) {
			Ev ereignisse[2];

			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
			ereignisse[0].year = gm_ClockTimestampNow.a;
			ereignisse[0].id = 0x85;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_ClockTimestampNow.b;
			ereignisse[0].day = gm_ClockTimestampNow.c;
			ereignisse[0].wd = gm_ClockTimestampNow.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
	}
	if (he_StartHandlungSearch(1, 0, 0x7c) == 0) {
		Ev ereignisse[2];

		memset(ereignisse, 0, sizeof(ereignisse));
		ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
		ereignisse[0].year = gm_ClockTimestampNow.a;
		ereignisse[0].id = 0x7c;
		ereignisse[0].kind = -1;
		ereignisse[0].visible = 1;
		ereignisse[0].mon = gm_ClockTimestampNow.b;
		ereignisse[0].day = gm_ClockTimestampNow.c;
		ereignisse[0].wd = gm_ClockTimestampNow.d;
		cm_SendCopyEntityData(&ereignisse[0]);
	}
	if (he_StartHandlungSearch(1, 0, 0x93) == 0) {
		Ev ereignisse[2];

		memset(ereignisse, 0, sizeof(ereignisse));
		ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
		ereignisse[0].year = gm_ClockTimestampNow.a;
		ereignisse[0].id = 0x93;
		ereignisse[0].kind = -1;
		ereignisse[0].visible = 1;
		ereignisse[0].mon = gm_ClockTimestampNow.b;
		ereignisse[0].day = gm_ClockTimestampNow.c;
		ereignisse[0].wd = gm_ClockTimestampNow.d;
		cm_SendCopyEntityData(&ereignisse[0]);
	}
	if (he_StartHandlungSearch(1, 0, 0x84) == 0 && io_GameOptions.io_OptHints != 0) {
		Ev ereignisse[2];

		memset(ereignisse, 0, sizeof(ereignisse));
		ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
		ereignisse[0].year = gm_ClockTimestampNow.a;
		ereignisse[0].id = 0x84;
		ereignisse[0].kind = -1;
		ereignisse[0].visible = 1;
		ereignisse[0].mon = gm_ClockTimestampNow.b;
		ereignisse[0].day = gm_ClockTimestampNow.c;
		ereignisse[0].wd = gm_ClockTimestampNow.d;
		cm_SendCopyEntityData(&ereignisse[0]);
	}

	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 0);
	}
	d2_ToggleActionPopupBar(0xffff);
	if (cut_PendingCutscenesReady != 0) {
		breite = d2_CreateScrollPerga();
		d2_SetForm(breite, 2);
		io_AppendText((char*) 0x7d);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, d2_GetFormWindow(breite, 1), 0x767);
		*(int*) (TURN_WINDOW_FLAGS_BASE + d2_GetFormWindow(breite, 1) * TURN_WINDOW_STRIDE) = 0x18;
		d2_SetForm(breite, 1);
		io_AppendText(
			(char*) 0x2051,
			&uhr_pos,
			(int) gm_BuildingOpenHours[saison],
			(int) gm_BuildingCloseHours[saison] % 12
		);
		io_AppendText((char*) 0x1ef9);
		io_AppendText((char*) 0x1eff, *(int*) (SLOTPTR((*(int*) &gm_LocalPlayerSlot) & 0xffff) + 0x190));
		i = 0;
		while (i < 0x100) {
			if ((he_ApEvents[i].health_delta != 0 || he_ApEvents[i].currency_delta != 0 ||
				 he_ApEvents[i].name[0] != 0) &&
				he_ApEvents[i].subject_slot_index == (*(unsigned int*) &(*(int*) &gm_LocalPlayerSlot) & 0xffff)) {
				if (he_ApEvents[i].health_delta != 0) {
					if (he_ApEvents[i].health_delta >= 0) {
						io_AppendText((char*) 0x1efc, he_ApEvents[i].name, he_ApEvents[i].health_delta);
					}
					else {
						io_AppendText((char*) 0x1efb, he_ApEvents[i].name, he_ApEvents[i].health_delta);
					}
				}
				else if (he_ApEvents[i].currency_delta > 0) {
					io_AppendText((char*) 0x1efe, he_ApEvents[i].name, he_ApEvents[i].currency_delta);
				}
				else if (he_ApEvents[i].currency_delta < 0) {
					io_AppendText((char*) 0x1efd, he_ApEvents[i].name, he_ApEvents[i].currency_delta);
				}
				else {
					io_AppendText((char*) 0x1efb, he_ApEvents[i].name);
				}
			}
			i++;
		}
		for (i = 0; zusammenfassung[4 + i * 5] != 0; i++) {
			if (i >= 9) {
				break;
			}
			io_AppendText((char*) 0x1efd, zusammenfassung[4 + i * 5] + 0x253, *(int*) (zusammenfassung + 5 + i * 5));
		}
		io_AppendText((char*) 0x1efa, *(int*) (SLOTPTR((*(int*) &gm_LocalPlayerSlot) & 0xffff) + 0x194));
		while (main_RunFrameLoop((int) gm_BeginPlayerTurn, 0x24087) != 0) {
			if (d2_MouseInputTables.d2_DialogButtonAction == TURN_ACCEPT_ACTION || io_LastKeyCode == 0x1c) {
				d2_DialogCloseRequested = 1;
			}
		}
		fade_overlay = d2_StartScreenFade(
			0,
			0,
			d2_ViewportWidth,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
			"BLACK",
			0x1e,
			1
		);
		while (!(*(unsigned char*) fade_overlay & 4)) {
			main_RunFrameLoop(0, hud_State.main_LoopFlags | 0x80);
		}
		d2_DestroyScrollPerga();
		d2_ClearBackdropResource();
	}
	cm_RequestTransferCurrencyNoKill(
		-1,
		SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff),
		gm_ActiveTownIndex,
		-he_SumEventCostsForSubject(*(unsigned int*) &(*(int*) &gm_LocalPlayerSlot) & 0xffff)
	);
	gm_SendRandomTurnEvents(3, SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff));
	cm_RequestSysMessage(1, 0);
	if (gm_ClientModeFlags & 4) {
		sv_WaitForNetworkSync(0x24087);
	}
	d2_BoundsBlock.d2_DirtyMinX = d3_ViewportRight_2;
	d2_BoundsBlock.d2_DirtyMaxX = d3_ViewportLeft_2;
	d2_BoundsBlock.d2_DirtyMaxY = d3_ViewportTop_2;
	d2_BoundsBlock.d2_DirtyMinY = d3_ViewportBottom_2;
	d3_ResetWorldSceneState();
	d2_UpdateHudVisibility(1);
	d2_RestoreHudPanels();
	if (cut_PendingCutscenesReady != 0) {
		if (fade_overlay != 0) {
			d2_ReleaseOverlaySprite(fade_overlay);
		}
		d2_StartScreenFade(
			0,
			0,
			d2_ViewportWidth,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
			"BLACK",
			0x32,
			0xa
		);
	}
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 1);
	}
	if (gm_SelectedMissionIndex != 5 && gm_SelectedMissionIndex > -1) {
		if (he_StartHandlungSearch(2, 0, 0x4c, 2, (*(int*) &gm_LocalPlayerSlot) & 0xffff) == 0) {
			Ev ereignisse[2];

			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].id = 0x4c;
			ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
			ereignisse[0].kind = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
			ereignisse[0].f10 = 0;
			ereignisse[0].f14 = 0;
			ereignisse[0].year = gm_ClockTimestampNow.a;
			ereignisse[0].mon = gm_ClockTimestampNow.b;
			ereignisse[0].day = gm_ClockTimestampNow.c;
			ereignisse[0].wd = gm_ClockTimestampNow.d;
			ereignisse[0].visible = 1;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
	}

	if (gm_ClientModeFlags & 8) {
		char* p;

		p = gm_StartFilteredEntitySearch(1, 0, 0x44);
		objekt = gm_QueryEntities(((BUILDING_RECORD*) p)->object_list_head.s32, 1, 4, 0x1d);
		if (objekt != 0) {
			char* s;
			int entity_id_feld;

			do {
				entity_id_feld = *(int*) ((char*) objekt + 0x3b);
				p = gm_StartFilteredEntitySearch(1, 1, *(int*) ((char*) objekt + 0x1c));
				if (p != 0 && (s = SLOTPTR(*(unsigned short*) (p + 0x27))) != 0 && gm_IsLocalSimEntity(s) != 0) {
					ch_SetVisible((void*) entity_id_feld, 1);
				}
				else {
					ch_SetVisible((void*) entity_id_feld, 0);
				}
				/* NOLINTNEXTLINE(clang-diagnostic-int-conversion): query match returns entity ptr as int. */
			} while ((objekt = (void*) gm_NextEntityQueryMatch()) != 0);
		}
	}

	for (i = 0; i < 0x300; i++) {
		int rest_breite;

		if (*(unsigned short*) SLOTPTR(i) == 0xffff) {
			continue;
		}
		if (*(unsigned char*) (SLOTPTR(i) + 2) == 6 || *(unsigned char*) (SLOTPTR(i) + 2) == 7) {
			continue;
		}
		rest_breite = gm_AccumulateTyped2(SLOTPTR(i)) * 75;
		anzahl = 0;
		objekt = gm_StartFilteredEntitySearch(1, 4, i);
		if (objekt != 0) {
			do {
				if (gm_GetBuildingTypeCategory(OBJBYTE) == 1 || gm_GetBuildingTypeCategory(OBJBYTE) == 4 ||
					gm_GetBuildingTypeCategory(OBJBYTE) == 2 || ENTTYPE(OBJBYTE) == 0x13 || ENTTYPE(OBJBYTE) == 4 ||
					ENTTYPE(OBJBYTE) == 0x10 || ENTTYPE(OBJBYTE) == 5 || ENTTYPE(OBJBYTE) == 9) {
					unsigned char c = ENTCLASS(OBJBYTE);

					if (c == 1) {
						anzahl += 2;
					}
					else if (c == 2) {
						anzahl += 4;
					}
					else if (c == 3) {
						anzahl += 8;
					}
				}
				if (ai_IsEntityTurnActive(SLOTPTR(i)) != 0 || *(unsigned char*) (SLOTPTR(i) + 2) == 1) {
					if (gm_GetEntityMood(objekt) < (gm_RandomMod(0x5a) & 0x1ffff)) {
						ENTITY_TABLE_ENTRY* entity_id_feld;
						float kosten;
						float guthaben;

						kosten = (float) gm_CalculateGebaeudeValue(objekt, 0x64) * 0.005f;
						if (32.0f > kosten) {
							kosten = 32.0f;
						}
						if ((guthaben = rest_breite) * 0.75f > kosten) {
							Ev ereignisse[2];

							memset(ereignisse, 0, sizeof(ereignisse));
							ereignisse[0].id = 0x1c;
							ereignisse[0].kind = -1;
							ereignisse[0].visible = 1;
							ereignisse[0].f5c = 0xa;
							*(int*) ((char*) ereignisse + 8) = SLOT4(i);
							*(int*) ((char*) ereignisse + 0x58) = *(int*) ((char*) objekt + 1);
							cm_SendLogAction(TURN_TRACE_NAME);
							cm_RequestMoveCredits(-1, SLOT4(i), gm_ActiveTownIndex, kosten);
							cm_SendCopyEntityData(&ereignisse[0]);
							cm_SendTraceEnd(TURN_TRACE_NAME);
							entity_id_feld = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(SLOTPTR(i));
							if (entity_id_feld != 0) {
								entity_id_feld->f_44 = ((float) entity_id_feld->f_44 + kosten);
							}
							rest_breite = guthaben - kosten;
						}
					}
				}
			} while ((objekt = gm_FindNextFilteredEntity()) != 0);
		}

		objekt = gm_StartFilteredEntitySearch(1, 4, i);
		if (objekt != 0) {
			do {
				unsigned char c;
				int v;

				if (gm_GetBuildingTypeCategory(OBJBYTE) != 1 && gm_GetBuildingTypeCategory(OBJBYTE) != 4 &&
					gm_GetBuildingTypeCategory(OBJBYTE) != 2 && ENTTYPE(OBJBYTE) != 0x13 && ENTTYPE(OBJBYTE) != 4 &&
					ENTTYPE(OBJBYTE) != 0x10 && ENTTYPE(OBJBYTE) != 5 && ENTTYPE(OBJBYTE) != 9) {
					goto next2;
				}
				c = ENTCLASS(OBJBYTE);
				if (c == 1) {
					*(int*) ((char*) objekt + 0x39) = rest_breite * 2 / anzahl;
					v = (*(int*) ((char*) objekt + 0x39) < 0) ? 0 : *(int*) ((char*) objekt + 0x39);
					*(int*) ((char*) objekt + 0x39) = v;
					if (ENTTYPE(OBJBYTE) == 5) {
						if (v >= 0x2ee00) {
							v = 0x2ee00;
						}
					}
					else if (v >= 0xfa00) {
						v = 0xfa00;
					}
					*(int*) ((char*) objekt + 0x39) = v;
				}
				else if (c == 2) {
					*(int*) ((char*) objekt + 0x39) = rest_breite * 4 / anzahl;
					v = (*(int*) ((char*) objekt + 0x39) < 0) ? 0 : *(int*) ((char*) objekt + 0x39);
					*(int*) ((char*) objekt + 0x39) = v;
					if (ENTTYPE(OBJBYTE) == 5) {
						if (v >= 0x4e200) {
							v = 0x4e200;
						}
					}
					else if (v >= 0x1f400) {
						v = 0x1f400;
					}
					*(int*) ((char*) objekt + 0x39) = v;
				}
				else if (c == 3) {
					*(int*) ((char*) objekt + 0x39) = rest_breite * 8 / anzahl;
					v = (*(int*) ((char*) objekt + 0x39) < 0) ? 0 : *(int*) ((char*) objekt + 0x39);
					*(int*) ((char*) objekt + 0x39) = v;
					if (ENTTYPE(OBJBYTE) == 5) {
						if (v >= 0x9c400) {
							v = 0x9c400;
						}
					}
					else if (v >= 0x3e800) {
						v = 0x3e800;
					}
					*(int*) ((char*) objekt + 0x39) = v;
				}
			next2:;
			} while ((objekt = gm_FindNextFilteredEntity()) != 0);
		}
	}

	for (i = 0; i < 0x300; i++) {

		if (*(unsigned short*) SLOTPTR(i) == 0xffff) {
			continue;
		}
		((int*) (SLOTPTR(i) + 0x1c8))[0] &= 0xffffe7ff;
		if (gm_CanEvaluateMaster(SLOTPTR(i)) != 0) {
			*(int*) (SLOTPTR(i) + 0x1b8) = *(int*) (*(int*) (SLOTPTR(i) + 0x16c) + 0x39);
		}
	}

	for (i = 0; i < 0x300; i++) {
		int alters_bits;
		int kandidat;
		int verbleibend;

		kandidat = -1;
		alters_bits = -1;
		if (*(char**) (SLOTPTR(i) + 0x184) != 0 &&
			he_GetEntityHomeTarget(SLOTPTR(i), &kandidat, &alters_bits, &verbleibend) != 0 &&
			(kandidat != *(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x2c) ||
			 alters_bits != *(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x30))) {
			if (*(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x28) != -1) {
				evt_RequestScriptExit(evt_FindScriptById(*(int*) (*(char**) (SLOTPTR(i) + 0x184) + 0x28)));
			}
			ch_CancelActionQueue(*(char**) (SLOTPTR(i) + 0x184));
			if (alters_bits != -1) {
				char* r = ch_CreateAction(*(char**) (SLOTPTR(i) + 0x184), 0x33, verbleibend, kandidat, alters_bits);

				if (r != 0) {
					strcpy((char*) (r + 0x70), "Beamed home");
				}
			}
		}
		if ((gm_ClientModeFlags & 8) && *(char**) (SLOTPTR(i) + 0x184) != 0 &&
			*(unsigned char*) (SLOTPTR(i) + 2) == 0x0d && *(int*) (SLOTPTR(i) + 0x17c) == 0) {
			cm_RequestKillSpieler(*(int*) (SLOTPTR(i) + 4), 1);
		}
	}

	hst_DueHistoryScrollActive = 1;
	amt_NotifyLowRankEligibility(SLOTPTR((*(int*) &gm_LocalPlayerSlot) & 0xffff));
	msx_FadeMasterVolumeIfTrackActive(1.0f, 0x7d0);
}

#pragma pack(push, 1)
/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x222];
	unsigned char level;
	char pad224[0x29];
} Office;

/* SIZE 0x25 */
typedef struct {
	unsigned char office;
	char pad1[4];
	char name[0x20];
} Player;
#pragma pack(pop)

/* SIZE 0x290 */
typedef struct {
	char pad0[0x28c];
	int style;
} Dialog;

void d2_ShowGebaeudeRoundBalance(Player* p)
{
	int st[21];
	Office* o;
	int box;
	int sum;

	o = (Office*) (gm_QueryBaseRegistry.lpGebaeudePROT + p->office * sizeof(Office));
	box = d2_LoadForm(0x3c, 0, "Runden\\Spielerrunde_Ende_geb");
	d2_CenterDialogWindows(box);
	d2_SetForm(box, 1);
	((Dialog*) d2_CurrentWindow)->style = 0x55;
	gm_GetBuildingTypeCategory(p->office);
	if (gm_CalcBuildingRoundBalance(p, (unsigned short) (*(int*) &(*(int*) &gm_LocalPlayerSlot)), st) != 0) {
		if (p->name[0] != 0) {
			io_AppendText("$A$Z%1s >%s<$2A", p->office * 14 + 0x48e, p->name);
		}
		else {
			io_AppendText("$A$Z%1s$2A", p->office * 14 + 0x48e);
		}
		if (st[0] != 0) {
			io_AppendText((char*) 0x2039, st[0]);
		}
		if (st[2] != 0) {
			io_AppendText((char*) 0x203a, st[2]);
		}
		if (st[6] != 0) {
			io_AppendText((char*) 0x203b, o->level + 0x130, st[6]);
		}
		sum = st[4] + st[5];
		if (sum != 0) {
			io_AppendText((char*) 0x203c, sum);
		}
		if (st[8] != 0) {
			io_AppendText((char*) 0x203d, st[8]);
		}
		if (st[12] != 0) {
			io_AppendText((char*) 0x203e, st[12]);
		}
		if (st[15] != 0) {
			io_AppendText((char*) 0x203f, st[15]);
		}
		if (st[13] != 0) {
			io_AppendText((char*) 0x2040, st[13]);
		}
		if (st[14] != 0) {
			io_AppendText((char*) 0x2041, st[14]);
		}
		if (st[19] != 0) {
			io_AppendText((char*) 0x2042, st[19]);
		}
		if (st[18] != 0) {
			if (o->kind == 4 || o->kind == 0x10 || o->kind == 0x13) {
				io_AppendText((char*) 0x2043, st[18]);
			}
			else {
				io_AppendText((char*) 0x2044, st[18]);
			}
		}
		if (st[1] != 0) {
			io_AppendText((char*) 0x2045, st[1]);
		}
		if (st[20] > 0) {
			io_AppendText((char*) 0x2046, st[20]);
		}
		else if (st[20] < 0) {
			io_AppendText((char*) 0x2047, st[20] + st[18]);
		}
	}
	while (main_RunFrameLoop((int) d2_ShowGebaeudeRoundBalance, 0x24087) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(box);
}

/* SIZE 0x21c */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	unsigned char active;
	unsigned char female;
	char pada[0x26];
	char name[0x20];
	unsigned short serial;
	char pad52[0xa];
	int slots[8];
	char pad7c[0x1a0];
};

/* SIZE 0x114 */
struct building {
	int handle;
	char pad4[4];
	unsigned char kind;
	char pad9[0x27];
	unsigned char used;
	char pad31[0xe3];
};

extern int gm_NextNonHumanFamilyId;

/* ADDRESS: GOLDDETL 0x00527c60 */
/* ADDRESS: GOLDDE 0x00539620 */
void gm_ResetDynastySlot(int idx)
{
	int keep[3];
	int kill[15];
	int i;
	int j;
	int found;
	struct house* h;
	HE_ACTION* u;

	kill[0] = 0x5d;
	kill[1] = 0x11;
	kill[2] = 0x30;
	kill[3] = 0x35;
	kill[4] = 0x42;
	kill[5] = 0x60;
	kill[6] = 0x4b;
	kill[7] = 0x5b;
	kill[8] = 0x5c;
	kill[9] = 0x5a;
	kill[10] = 0x46;
	kill[11] = 0x2e;
	kill[12] = 0x2d;
	kill[13] = 0x41;
	kill[14] = 0;
	keep[0] = 0x45;
	keep[1] = 0x47;
	keep[2] = 0;
	found = 0xffff;
	for (i = 0; i < 768; i++) {
		if (((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].type == 6 &&
			((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].active != 0) {
			found = i;
			break;
		}
	}
	if (found == 0xffff) {
		main_ExitGameLoopFlag = 1;
		return;
	}
	if (((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].type == 6 &&
		((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx].active == 0) {
		h = &((struct house*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx];
		for (j = 0; j < 1024; j++) {
			u = &he_State.he_ActionSlots[j];
			if (u->kind != 0 && u->house == idx) {
				for (i = 0; kill[i] != 0; i++) {
					if (kill[i] == u->kind) {
						he_FreeAction(u);
						break;
					}
				}
				for (i = 0; keep[i] != 0; i++) {
					if (kill[i] == u->kind) {
						u->action_state = -1;
						break;
					}
				}
			}
		}
		h->type = 5;
		if (h->female == 0) {
			strcpy(h->name, txt_TextTable.txt_TextEntries[679 + gm_RandomMod(0xbf)]);
		}
		else {
			strcpy(h->name, txt_TextTable.txt_TextEntries[TXT_FEMALE_NAMES + gm_RandomMod(0x70)]);
		}
		h->serial = gm_NextNonHumanFamilyId;
		memset(h->slots, 0xff, sizeof(h->slots));
		gm_NextNonHumanFamilyId++;
		for (j = 0; j < 96; j++) {
			if (((struct building*) cut_Cutscenes)[j].used != 0 &&
				cut_IsParticipant(h->owner, (unsigned char*) &((struct building*) cut_Cutscenes)[j]) != 0) {
				if (((struct building*) cut_Cutscenes)[j].kind == 3 ||
					((struct building*) cut_Cutscenes)[j].kind == 5 ||
					((struct building*) cut_Cutscenes)[j].kind == 4 ||
					((struct building*) cut_Cutscenes)[j].kind == 6 ||
					((struct building*) cut_Cutscenes)[j].kind == 9 ||
					((struct building*) cut_Cutscenes)[j].kind == 7) {
					cut_FreeCutscene(((struct building*) cut_Cutscenes)[j].handle);
				}
			}
		}
	}
}

/* Black editor panel for the current 0x7f4ca0 entity: prints the building
 * and unit counters, then runs the modal 0x24087 message loop. */
#if defined(REBREW_GOLD)
#define SUMMARY_GAME_TIME ((char*) &gm_ClockTimestampNow)
#define SUMMARY_ENTITY_ID_FIELD (((char*) (&spiel_ActorSlots.gm_EntitySlotTable)) + 4)
#define SUMMARY_VOICE "RollenKurz_s_01"
#define SUMMARY_WINDOW_STRIDE 0x3c4
#define SUMMARY_SCROLL_FIELD ((int) d2_FramePool.d2_Windows + 0x264)
#define SUMMARY_ACCEPT_ACTION 0
#define SUMMARY_TAX_FORMAT "$L%s %i%%:$R-%T$A"
#else
#define SUMMARY_VOICE "RollenKurz_s_01"
#define SUMMARY_WINDOW_STRIDE 0x3cc
#define SUMMARY_ACCEPT_ACTION 2
#define SUMMARY_GAME_TIME ((char*) &gm_ClockTimestampNow)
#define SUMMARY_ENTITY_ID_FIELD (((char*) (&spiel_ActorSlots.gm_EntitySlotTable)) + 4)
#define SUMMARY_TAX_FORMAT ((int) "$L%s %i%%:$R-%T$A")
#define SUMMARY_SCROLL_FIELD ((int) d2_FramePool.d2_Windows + 0x274)
#endif
#define SUMMARY_RECEIVED ((int) (((char*) (&spiel_ActorSlots.gm_EntitySlotTable)) + 0x19c))
#define SUMMARY_PAID ((int) (((char*) (&spiel_ActorSlots.gm_EntitySlotTable)) + 0x198))
#define SUMMARY_TITLE_A ((int) (((char*) (&spiel_ActorSlots.gm_EntitySlotTable)) + 0x166))
#define SUMMARY_TITLE_B ((int) (((char*) (&spiel_ActorSlots.gm_EntitySlotTable)) + 0x169))
/* Keep this include here to preserve compiler declaration order. */
/* ADDRESS: GOLD 0x00539ad0 */
/* ADDRESS: GOLDTL 0x00541620 */
/* ADDRESS: GOLDDETL 0x00527eb0 */
/* ADDRESS: GOLDDE 0x00539870 */
void d2_RunRoundSummaryDialog(void)
{
	unsigned char panel[0x114];
	GM_TAX_SLOTS revenue;

	int dlg;
	int info[0x15];
	int v1d0[9];
	int priv[4];
	char date[10];
	unsigned char* win;
	char* ent;

	int runningTotal;
	int owed;
	int b200;
	int c1fc;
	int d1f8;
	int e1ec;
	int f1e8;
	int g1f4;
	int h1f0;
	int n;
	int i;
	int k;
	ENTITY_TABLE_ENTRY* sel;
	int kind;
	double dbl;

	b200 = 0;
	owed = 0;
	e1ec = 0;
	f1e8 = 0;
	g1f4 = 0;
	*(int*) (char*) &d2_InsideBuildingActive.active = 0;
	if (cut_PendingCutscenesReady != 0) {
		win = (unsigned char*) d2_StartScreenFade(
			0,
			0,
			d2_ViewportWidth,
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
			"BLACK",
			0x1e,
			1
		);
		g1f4 = (int) win;
		while ((*win & 4) == 0) {
			main_RunFrameLoop(0, hud_State.main_LoopFlags);
			win = (unsigned char*) g1f4;
		}
	}

	sel = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(&(
		(char*) (&spiel_ActorSlots.gm_EntitySlotTable)
	)[(((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c]);
	k = (((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c;
	sel->f_3c += *(int*) (k + ((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x1a0))) +
				 *(int*) (k + ((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x1a4)));
	d3_SetNodePosition((char*) d3_ActiveCamera, (int*) (((int) sel) + 0x8c));
	d3_SetObjectRotation((char*) d3_ActiveCamera, (int*) (((int) sel) + 0x9c));
	if (cut_PendingCutscenesReady == 0) {
		goto fold;
	}
	d1f8 = 0;
	d2_SetOverlayAnimation(0, 0);
	d2_DestroyHudOverlay();
	d2_UpdateViewportCenter(0x24087);
	dlg = d2_CreateScrollPerga();
	d2_CenterDialogWindows(dlg);
	if (g1f4 != 0) {
		d2_ReleaseOverlaySprite((unsigned char*) g1f4);
		g1f4 = 0;
	}
	d2_StartScreenFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		"BLACK",
		0x1e,
		10
	);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x7d));
	gm_PackGameTime(SUMMARY_GAME_TIME, date);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x2007));
	runningTotal = *(int*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + SUMMARY_RECEIVED) -
				   *(int*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + SUMMARY_PAID);
	c1fc = *(int*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + SUMMARY_RECEIVED) -
		   *(int*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + SUMMARY_PAID);
	if (*(int*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + SUMMARY_RECEIVED) != 0) {
		io_AppendText(
			(char*) (0x2008),
			*(int*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + SUMMARY_RECEIVED)
		);
	}
	if (*(int*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + SUMMARY_PAID) != 0) {
		io_AppendText(
			(char*) (0x2009),
			*(int*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + SUMMARY_PAID)
		);
	}
	if (sel->f_40 != 0) {
		io_AppendText((char*) (0x2014), sel->f_40);
		runningTotal -= sel->f_40;
		b200 = sel->f_40;
	}
	if (sel->f_44 != 0) {
		io_AppendText((char*) (0x2016), sel->f_44);
		runningTotal -= sel->f_44;
		b200 += sel->f_44;
	}
	if (sel->f_48 != 0) {
		io_AppendText((char*) (0x201b), sel->f_48);
		runningTotal -= sel->f_48;
		b200 += sel->f_48;
	}
	if (sel->f_4c != 0) {
		io_AppendText((char*) (0x201a), sel->f_4c);
		runningTotal -= sel->f_4c;
		b200 += sel->f_4c;
	}
	if (sel->f_54 != 0) {
		io_AppendText((char*) (0x2015), sel->f_54);
		runningTotal -= sel->f_54;
		b200 += sel->f_54;
	}
	if (sel->f_28 != 0) {
		io_AppendText((char*) (0x201c), sel->f_28);
		runningTotal -= sel->f_28;
		b200 += sel->f_28;
	}
	if (sel->f_14 != 0) {
		io_AppendText((char*) (0x200d), sel->f_14);
		runningTotal += sel->f_14;
		c1fc += sel->f_14;
	}
	if (sel->f_18 != 0) {
		io_AppendText((char*) (0x200c), sel->f_18);
		runningTotal += sel->f_18;
		c1fc += sel->f_18;
	}
	if (sel->f_1c != 0) {
		io_AppendText((char*) (0x200b), sel->f_1c);
		runningTotal += sel->f_1c;
		c1fc += sel->f_1c;
	}
	if (sel->f_20 != 0) {
		io_AppendText((char*) (0x2010), sel->f_20);
		runningTotal += sel->f_20;
		c1fc += sel->f_20;
	}
	if (sel->f_50 != 0) {
		io_AppendText((char*) (0x201d), sel->f_50);
		runningTotal -= sel->f_50;
		b200 += sel->f_50;
	}
	if (runningTotal == 0) {
		io_AppendText((char*) (0x201e));
	}
	else {
		io_AppendText((char*) (0x204c), runningTotal);
	}
	d2_SetForm(dlg, 3);
#if defined(REBREW_GOLD)
	*(short*) ((char*) d2_CurrentWindow + 0x27c) = 0x55;
#else
	*(int*) ((char*) d2_CurrentWindow + 0x28c) = 0x55;
#endif
	io_AppendText((char*) (0x2005));
	d2_SetForm(dlg, 1);
	io_AppendText("$N");
	ent = (char*) gm_StartFilteredEntitySearch(1, 6);
	while (ent != 0) {
		if (*(short*) (ent + 0x27) == (short) (((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) ||
			*(short*) (ent + 0x25) == (short) (((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff)) {
			kind = gm_GetBuildingTypeCategory(*(unsigned char*) ent);
			if (gm_CalcBuildingRoundBalance(ent, (((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff), info) !=
					0 ||
				(kind != 5 && kind != 6)) {
				e1ec += info[3];
				b200 += info[0x10];
				c1fc += info[0x11];
				d1f8 += info[0x14];
			}
		}
		ent = (char*) gm_FindNextFilteredEntity();
	}
	n = he_GetActiveKrediteByLender(
		((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff,
		0,
		0xffff,
		(char**) v1d0
	);
	i = 0;
	k = 0;
	if (n > 0) {
		do {
			dbl = (double) *(int*) ((char*) v1d0[i] + 0xc0) * 0.01;
			dbl *= *(int*) ((char*) v1d0[i] + 0xb4);
			c1fc = (c1fc + dbl);
			k = (k + dbl);
			d1f8 = (d1f8 + dbl);
			i++;
		} while (i < n);
		if (k != 0) {
			io_AppendText((char*) (0x2048), k);
		}
	}
	k = (((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c;
	if (*(char*) (k + SUMMARY_TITLE_A) != 0 || *(char*) (k + SUMMARY_TITLE_B) != 0) {
		amt_ProcessPrivilegeIncome(((*(int*) &gm_LocalPlayerSlot)), 0, priv);
		k = (((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c;
		h1f0 = (*(char*) (k + ((int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x09))) != 0 ? 0x28 : 0) + 0x253;
		if (*(unsigned char*) (k + SUMMARY_TITLE_A) != 0) {
			io_AppendText((char*) (0x2049), *(unsigned char*) (k + SUMMARY_TITLE_A) + h1f0, priv[1]);
		}
		if (*(unsigned char*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + SUMMARY_TITLE_B) !=
			0) {
			io_AppendText(
				(char*) (0x2049),
				*(unsigned char*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c +
								   SUMMARY_TITLE_B) +
					h1f0,
				priv[2]
			);
		}
		d1f8 += priv[1] + priv[2];
		c1fc += priv[1] + priv[2];
	}
	n = gm_CalcEntityTaxSlots(((*(int*) &gm_LocalPlayerSlot)), (int*) &revenue, 0);
	if (n != 0) {
		i = 0;
		do {

			if (revenue.used[i] == 0) {
				break;
			}
			io_AppendText((char*) (SUMMARY_TAX_FORMAT), revenue.used[i] + 0x1f64, revenue.amount[i], revenue.value[i]);
			d1f8 -= revenue.value[i];
			b200 += revenue.value[i];
			f1e8 += revenue.value[i];
			i++;

		} while (i < 6);
	}
	if (e1ec != 0) {
		io_AppendText((char*) (0x204a), e1ec);
	}
	n = he_GetActiveKrediteByBorrower(((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff, 0, (char**) v1d0);
	owed = 0;
	i = 0;
	if (n > 0) {
		do {
			dbl = (double) *(int*) ((char*) v1d0[i] + 0xc0) * 0.01;
			dbl *= *(int*) ((char*) v1d0[i] + 0xb4);
			b200 = (b200 + dbl);
			owed = (owed + dbl);
			d1f8 = (d1f8 - dbl);
			i++;
		} while (i < n);
	}
	if (b200 != 0 && owed != 0) {
		io_AppendText((char*) (0x204b), owed);
	}
	io_AppendText((char*) (0x204c), d1f8);
	n = c1fc - b200;
	if (n > 0) {
		io_AppendText((char*) (0x204d), n);
	}
	else if (n < 0) {
		io_AppendText((char*) (0x204e), n);
	}
	n = gm_AccumulateTyped2(&(
		(char*) (&spiel_ActorSlots.gm_EntitySlotTable)
	)[(((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c]);
	io_AppendText((char*) (0x2029), ((n - e1ec) - f1e8) - owed);
	d2_ToggleActionPopupBar(0xffff);
	d2_ClearSurface(d2_ScreenSurface);
	d2_SetBackdropResource(0x79d);
	gm_RoundSummaryShown = 1;
	d2_BoundsBlock.d2_DirtyMinX = 0;
	d2_BoundsBlock.d2_DirtyMaxX = d2_ViewportWidth;
	d2_BoundsBlock.d2_DirtyMaxY = 0;
	d2_BoundsBlock.d2_DirtyMinY = (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight));
	d2_SetForm(dlg, 1);
	k = d2_CurrentWindowId;
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x7d));
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, k, 0x767);
	*(int*) (k * SUMMARY_WINDOW_STRIDE + SUMMARY_SCROLL_FIELD) = 0x18;
	sb_PlayVoice(0, SUMMARY_VOICE, 1, 0x3f, 0x7f, 0, 0);
	i = main_RunFrameLoop((int) d2_RunRoundSummaryDialog, 0x24087);
	while (i != 0) {
		d2_UpdateScrollPerga();
		if (d2_MouseInputTables.d2_DialogButtonAction == SUMMARY_ACCEPT_ACTION || io_LastKeyCode == 0x1c) {
			d2_DialogCloseRequested = 1;
		}
		i = main_RunFrameLoop((int) d2_RunRoundSummaryDialog, 0x24087);
	}
	d2_DestroyScrollPerga();
fold:
	sel->f_2c += sel->f_14 + sel->f_18;
	sel->f_14 = 0;
	sel->f_30 += sel->f_1c;
	sel->f_18 = 0;
	sel->f_34 += sel->f_20;
	sel->f_1c = 0;
	sel->f_38 += sel->f_24;
	sel->f_20 = 0;
	sel->f_24 = 0;
	sel->f_28 = 0;
	sel->f_40 = 0;
	sel->f_44 = 0;
	sel->f_48 = 0;
	sel->f_4c = 0;
	sel->f_50 = 0;
	sel->f_54 = 0;
	if (g1f4 != 0) {
		d2_ReleaseOverlaySprite((unsigned char*) g1f4);
		g1f4 = 0;
	}
	n = gm_CheckAndCollectEntityDebt(
		((char*) spiel_ActorSlots.gm_EntitySlotTable) +
			(((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c,
		-(f1e8 + e1ec + owed)
	);
	if (n != 0) {
		memset(panel, 0, 0x114);
		panel[8] = 9;
		panel[0x26] = 0x60;
		*(int*) (panel + 0x14) = -1;
		panel[0x30] = 1;
		*(int*) (panel + 0xc) =
			*(int*) (SUMMARY_ENTITY_ID_FIELD + (((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c);
		*(int*) (panel + 0x34) = *(int*) (panel + 0xc);
		if (g1f4 != 0) {
			d2_ReleaseOverlaySprite((unsigned char*) g1f4);
		}
		cut_ExecuteCutscene((int*) panel);
		if (d2_RoundSummaryPendingFlag != 0) {
			gm_ResetDynastySlot(((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff);
		}
		d2_RoundSummaryPendingFlag = 0;
	}
}

/* SIZE 0x21c */
typedef struct {
	unsigned short slot;
	unsigned char type;
	char pad3;
	int id;
	char pad8[0x15c];
	unsigned char trade;
	char pad165[7];
	int apprentice;
	char pad170[4];
	int busy;
	char pad178[0x1c];
	int rank;
	char pad198[0x84];
} Entity;

/* SIZE 0xf8 */
typedef struct {
	char pad0[4];
	unsigned char type;
	char pad5[3];
	int id;
	int target;
	char pad10[0x26];
	char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	int x60;
	int x64;
	char pad68[0x90];
} AgingMsg;

/* ADDRESS: GOLDDETL 0x00528880 */
/* ADDRESS: GOLDDE 0x0053a250 */
void gm_UpdateEntityAgingAndTraining(int index)
{
	float grade;
	int info[4];
	AgingMsg msg;
	char text[0x100];
	Entity* e;
	int step;
	int busy;

	if ((((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].entity_type) != 6 &&
		(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].entity_type) != 7 &&
		(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].entity_type) < 10) {
		int one;

		e = ((Entity*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index]);
		one = 1;
		if ((*(int*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].ptr_16c) != 0 ||
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].entity_type) == 5 ||
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].entity_type) == 1 ||
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].entity_type) == 2 ||
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].entity_type) == 4) {
			cm_BeginPacketFieldDelta((char*) e, e->id);
			cm_AppendPacketFieldValue(4, 1, 0x174, &one);
			cm_RequestChangeAttribute();
		}
		if ((((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].stat_category) != 0) {
			step = gm_GetOppositeStatIndex(
				(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].stat_category)
			);
			busy = (int) he_StartHandlungSearch(2, 2, e->slot, 0, 0x24);
			e->busy++;
			grade = gm_CalcActionCompletionTime(index, info);
			e->busy--;
			if (busy == 0 && step != 0 && step < 6 && grade >= 1.0 &&
				(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].value_194) >= 0) {
				memset(&msg, 0, sizeof(msg));
				msg.x64 = 0;
				msg.x5c = 0;
				msg.type = 0x24;
				msg.id = e->id;
				msg.target = -1;
				msg.x36 = 0x11;
				msg.x60 = 1;
				msg.x58 = e->id;
				cm_SendCopyEntityData(&msg);
				sprintf(
					text,
					"MeisterPr\xfc"
					"fung started: player_id:%i beruf:%i grad:%i",
					e->id,
					e->trade,
					step + 1
				);
				gm_ModifyHealth(e->id, -4);
			}
		}
	}
	else if (
		(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].entity_type) == 6 ||
		(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index].entity_type) == 7
	) {
		int flag;

		e = ((Entity*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[index]);
		flag = 1;
		cm_BeginPacketFieldDelta((char*) e, e->id);
		cm_AppendPacketFieldValue(4, 1, 0x174, &flag);
		cm_RequestChangeAttribute();
	}
}

/* SIZE 0x21c */
struct s_7f4ca0 {
	unsigned short id;
	char kind;
	char pad;
	int f4;
	char pad2[0x14];
	float f1c;
	char pad3[0x144];
	char b164;
	char b165;
	char pad4[0x4b];
	unsigned char b1b1;
	char pad5[0x6a];
};

/* ADDRESS: GOLDDETL 0x00528a80 */
/* ADDRESS: GOLDDE 0x0053a450 */
void gm_ApplyHourlyEntityUpdates(void)
{
	int i;
	char* cursor;
	struct s_7f4ca0* rec;
	char flag_val;

	i = 0;
	for (cursor = &((struct s_7f4ca0*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[0].kind;
		 (int) cursor < (int) &((struct s_7f4ca0*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[768].kind;
		 cursor += sizeof(struct s_7f4ca0)) {
		rec = (struct s_7f4ca0*) (cursor - 2);
		if (rec->id != 0xffff) {
			if (rec->b164 != 0 || rec->b165 != 0) {
				gm_UpdateEntityAgingAndTraining(i);
			}
			if ((rec->kind == 2 || rec->kind == 5 || rec->kind == 4) && gm_CheckAndCollectEntityDebt(rec, 0) != 0) {
				gm_ApplyEntityHealthDelta(rec->id, -(rec->f1c + 5.0f));
			}
			if (rec->b1b1 > 0) {
				flag_val = -1;
				cm_BeginPacketFieldDelta((char*) rec, rec->f4);
				cm_AppendPacketFieldValue(1, 1, cursor - cm_AttrDeltaBase + 0x1af, &flag_val);
				cm_RequestChangeAttribute();
			}
		}
		i++;
	}
}

typedef struct {
	int f0;
	unsigned char type;
	char pad5[3];
	int who;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 t;
	unsigned char f36;
	char pad37[0x21];
	int f58;
	int f5c;
	char pad60[0x98];
} OwnerMsg;

typedef struct {
	int count;
	int workers[2][12];
	int other[12];
	int special;
} BUILDING_SLOTS;

typedef struct {
	int a;
	int b;
	int c;
	int d;
} FLAGS_1B4;

/* ADDRESS: GOLDTL 0x005422c0 */
/* ADDRESS: GOLD 0x0053a780 */
/* ADDRESS: GOLDDETL 0x00528b50 */
/* ADDRESS: GOLDDE 0x0053a520 */
void gm_UpdateOwnerBuildings(unsigned int arg)
{
	unsigned char* rec;
	unsigned char* def;
	ENTITY_SLOT* kachel;
	unsigned char* tile2;
	unsigned char* obj;
	unsigned char* q;
	unsigned char* r;
	BUILDING_RECORD* p;
	int ergebnis[21];
	int anzahl;
	int menge;
	int i;
	int j;
	int wert_a;
	int entity_id_2;
	int wert_v;
	int flag_b1;
	char delta_byte;

	anzahl = 0;
	menge = 0x100;
	rec = spiel_BuildingStateData.lpGebaeudeINST;
	do {
		if (*rec != 0 && *(unsigned short*) (rec + 0x27) == (unsigned short) arg) {
			OwnerMsg msg_a;
			OwnerMsg msg_b;

			def = ((unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*rec]);
			*(int*) (rec + 0x51) = 0;
			*(int*) (rec + 0x55) = 0;
			*(int*) (rec + 0x4d) = 0;
			if ((*(unsigned short*) (rec + 0x5a) & 0x800) || (*(unsigned short*) (rec + 0x5a) & 0x1000) ||
				(*(unsigned short*) (rec + 0x5a) & 0x2000)) {
				cm_RequestChangeBits(*(int*) (rec + 1), 0x5a, 2, 0, 0x3800);
				anzahl++;
			}
			if (*def != 4 && *def != 0x10 && *def != 0x13) {
				if (*def == 5) {
					int null_wert;

					null_wert = 0;
					cm_BeginPacketFieldDelta((char*) rec, *(int*) (rec + 1));
					for (i = 0; i < 3; i++) {
						cm_AppendCommandSyncField(
							4,
							1,
							((i * 3) << 2) - (int) cm_AttrDeltaBase + (int) rec + 0x71,
							&null_wert
						);
					}
					cm_SendSetAttribute();
					anzahl++;
					if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff].entity_state !=
							6 &&
						((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff].entity_state !=
							7) {
						if (gm_AccumulateTyped2(
								(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff]
							) < 160000) {
							anzahl++;
							cm_RequestMoveCredits(
								*&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff]
									  .entity_id,
								-1,
								gm_ActiveTownIndex,
								def[0x247] * 16000
							);
						}
					}
				}
				else if (*def == 0xd || *def == 0xc || *def == 0xb) {
					if (*(unsigned short*) (rec + 0x27) == gm_CityEntity[0]) {
						obj = gm_FindBuildingOwner(rec);
						if (obj == 0) {
							anzahl++;
							cm_RequestAssignWorker(
								(int) rec,
								1,
								0,
								(
									(unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*rec]
								)[0x223]
							);
						}
						else if ((obj[0x1b4] & 1) == 0) {
							FLAGS_1B4 buf_vier;

							buf_vier = *(FLAGS_1B4*) (obj + 0x1b4);
							buf_vier.a |= 1;
							cm_BeginPacketFieldDelta((char*) obj, *(int*) (obj + 4));
							cm_AppendPacketFieldDelta(4, 1, (int) obj - (int) cm_AttrDeltaBase + 0x1b4, &buf_vier);
							cm_RequestChangeAttribute();
						}
					}
				}
				else if (*def == 0x1d) {
					gv_UpdateGraveyardPlots((char*) rec);
				}
			}
			else {
				obj = (unsigned char*) gm_QueryEntities(*(int*) (rec + 0x5d), 1, 0, 0xca);
				while (obj != 0) {
					anzahl++;
					if (obj[0x37] <= 5) {
						cm_SendRemoveLinkedObject(*(int*) (rec + 1), -1, *(int*) (obj + 2));
					}
					else {
						r = (unsigned char*) gm_SearchTable67(*(int*) (obj + 0x2a));
						if (r != 0) {
							char steuer_byte;

							steuer_byte = (obj[0x37] - gm_GetBuildingProtLevel(r) * 2);
							steuer_byte = steuer_byte < 0 ? 0 : steuer_byte;
							cm_BeginPacketFieldDelta((char*) obj, *(int*) (obj + 2));
							cm_AppendPacketFieldDelta(1, 1, (int) obj - (int) cm_AttrDeltaBase + 0x37, &steuer_byte);
							cm_RequestChangeAttribute();
						}
						else {
							cm_RequestFreeEntity(*(int*) (obj + 2));
						}
					}
					obj = (unsigned char*) gm_NextEntityQueryMatch();
				}
			}
			if (*(unsigned short*) (rec + 0x25) == gm_CityEntity[0] && (rec[0x5a] & 3) == 0 && *def != 1 && *def != 3 &&
				*def != 6 && *def != 0xa && *def != 0xb && *def != 0xc && *def != 0xd && *def != 0xf && *def != 0x1c &&
				*def != 0x1b && *def != 0x1a && *def != 0x19 && *def != 0x18 && *def != 0x17) {
				msg_b.type = 0x1b;
				msg_b.who = *(int*) (gm_CityEntity + 2);
				msg_b.fc = -1;
				msg_b.f36 = 2;
				msg_b.f58 = *(int*) (rec + 1);
				msg_b.f5c = gm_CalculateGebaeudeValue((char*) rec, *(signed char*) (rec + 0x5c));
				cm_SendCopyEntityData(&msg_b);
			}
			if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff].entity_state == 0xd ||
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff].entity_state == 0 ||
				*&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff].entity_id == -1) {
				cm_SendSetGebBesitzer(*(int*) (rec + 1), *(int*) (gm_CityEntity + 2), *(int*) (gm_CityEntity + 2));
				anzahl++;
				if (*def != 0xd && *def != 0xc && *def != 0xb) {
					msg_a.type = 0x1b;
					msg_a.who = *(int*) (gm_CityEntity + 2);
					msg_a.fc = -1;
					msg_a.f36 = 2;
					msg_a.f58 = *(int*) (rec + 1);
					msg_a.f5c = gm_CalculateGebaeudeValue((char*) rec, *(signed char*) (rec + 0x5c));
					cm_SendCopyEntityData(&msg_a);
					anzahl++;
					for (i = 0; i < 768; i++) {
						if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].home_building_ptr ==
							(char*) rec) {
							memset(&msg_a, 0, sizeof(msg_a));
							msg_a.type = 0x31;
							msg_a.who = *(int*) (gm_CityEntity + 2);
							msg_a.fc = *(int*) (rec + 1);
							msg_a.f36 = 1;
							msg_a.t = gm_ClockTimestampNow;
							msg_a.f58 = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id;
							cm_SendCopyEntityData(&msg_a);
							anzahl++;
						}
					}
				}
			}
			if (gm_RandomMod(100) > 0x1e && *def != 0xd && *def != 0xc && *def != 0xb && *def != 0x10 &&
				(rec[0x5a] & 1) == 0 && *def != 0xa) {
				wert_v = (gm_RandomMod(3) & 0xffff) + 2;
				gm_AdjustGebaeudeCondition((char*) rec, -wert_v);
				anzahl++;
			}
		}
		rec += 0xa9;
		menge--;
	} while (menge != 0);

	wert_v =
		gm_GetItemGuild(*&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff].stat_category);
	if (wert_v >= 2 && wert_v <= 5) {
		gm_HasGuildHall(wert_v);
	}
	p = gm_StartFilteredEntitySearch(1, 6);
	while (p != 0) {
		if (p->slot_index.u16 == (unsigned short) arg) {
			kachel =
				((ENTITY_SLOT*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(p->slot_index.u16)]);
			if (*(((unsigned char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->type.u8])) ==
				0x1e) {
				tile2 = ahm_GetWorkshopOwner((unsigned char*) p);
				if (tile2 != 0) {
					flag_b1 = ahm_CalcWorkshopOutputScore((char*) p);
					cm_RequestTransferCurrencyNoKill(
						*(int*) (tile2 + 4),
						kachel->entity_id.s32,
						gm_ActiveTownIndex,
						flag_b1
					);
					anzahl++;
				}
			}
			else {
				BUILDING_SLOTS slots;
				OwnerMsg msg_b;
				OwnerMsg msg_c;

				if (gm_CollectBuildingObjectSlots((unsigned char*) p, &slots)) {
					int lohn;
					int lohn_drei;
					char neu;

					for (wert_a = 0; wert_a < 2; wert_a++) {
						for (j = 0; j < 12; j++) {
							lohn =
								(gm_GetTypeWageBase((unsigned char*) kachel, p->type.u8, -1, wert_a) *
								 ((double) p->wage_percent * 0.01));
							entity_id_2 = slots.workers[wert_a][j];
							if (entity_id_2 != 0xffff) {
								delta_byte = 0;
								tile2 = ((char*) &(
									(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								)[entity_id_2]);
								r = (unsigned char*) ((ENTITY_SLOT*) tile2)->character_instance.s32;
								if (r == 0) {
									if (((ENTITY_SLOT*) tile2)->current_building.s32 != 0) {
										q = sim_StartEntityQueryByType(((ENTITY_SLOT*) tile2)->current_building.up);
										if (q != 0 && *(int*) (q + 2) != -1) {
											anzahl++;
											init_SpawnBuildingCharacter(
												((ENTITY_SLOT*) tile2)->entity_id.s32,
												*(int*) (((ENTITY_SLOT*) tile2)->current_building.s32 + 1),
												*(int*) (q + 2),
												0,
												0
											);
										}
									}
									else {
										q = gm_FindBuildingPrimarySlot((unsigned char*) p);
										if (q != 0 && *(int*) (q + 2) != -1) {
											anzahl++;
											init_SpawnBuildingCharacter(
												((ENTITY_SLOT*) tile2)->entity_id.s32,
												p->entity_id.s32,
												*(int*) (q + 2),
												0,
												0
											);
										}
									}
								}
								else {
									r[0x8c] &= 0xfb;
								}
								if (tile2[2] != 0x14) {
									cm_RequestTransferCurrencyNoKill(
										(
											(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
										)[slots.workers[wert_a][j]]
											.entity_id,
										((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff]
											.entity_id,
										gm_ActiveTownIndex,
										lohn
									);
								}
								anzahl++;
								if (p->wage_percent < 100 &&
									gm_GetEntityRelation(arg & 0xffff, ((ENTITY_SLOT*) tile2)->entity_index.u16) >
										-120) {
									flag_b1 = (100 - p->wage_percent) / 3;
									if (flag_b1 < 1) {
										flag_b1 = 1;
									}
									delta_byte = -flag_b1;
								}
								else if (
									p->wage_percent > 100 &&
									gm_GetEntityRelation(arg & 0xffff, ((ENTITY_SLOT*) tile2)->entity_index.u16) < 100
								) {
									flag_b1 = (p->wage_percent - 100) / 3;
									delta_byte = flag_b1 < 1 ? 1 : flag_b1;
								}
								if (p->work_intensity_level < 100 &&
									gm_GetEntityRelation(arg & 0xffff, ((ENTITY_SLOT*) tile2)->entity_index.u16) >
										-120) {
									flag_b1 = (p->work_intensity_level - 100) / 5;
									if (flag_b1 < 1) {
										flag_b1 = 1;
									}
									delta_byte = (delta_byte + flag_b1);
								}
								else if (
									p->work_intensity_level > 100 &&
									gm_GetEntityRelation(arg & 0xffff, ((ENTITY_SLOT*) tile2)->entity_index.u16) < 100
								) {
									flag_b1 = (100 - p->work_intensity_level) / 5;
									if (flag_b1 < 1) {
										flag_b1 = 1;
									}
									delta_byte = (delta_byte - flag_b1);
								}
								if (delta_byte != 0) {
									anzahl++;
									cm_RequestCopyEntityData(
										((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff]
											.entity_id,
										((ENTITY_SLOT*) tile2)->entity_id.s32,
										delta_byte,
										0
									);
								}
								cm_BeginPacketFieldDelta((char*) tile2, ((ENTITY_SLOT*) tile2)->entity_id.s32);
								cm_AppendPacketFieldDelta(4, 1, 0x19c, &lohn);
								cm_RequestChangeAttribute();
								anzahl++;
								flag_b1 = gm_GetEntityRelation(arg & 0xffff, ((ENTITY_SLOT*) tile2)->entity_index.u16) +
										  delta_byte;
								if (flag_b1 < -26) {
									if (-((gm_RandomMod(0x4a) & 0xffff)) < flag_b1) {
										if (gm_RandomMod(100) > 0x32) {
											memset(&msg_c, 0, sizeof(msg_c));
											msg_c.type = 0x33;
											msg_c.who =
												((ENTITY_RECORD*) ((char*) (&spiel_ActorSlots
																				 .gm_EntitySlotTable)))[arg & 0xffff]
													.entity_id;
											msg_c.fc = p->entity_id.s32;
											msg_c.t = gm_ClockTimestampNow;
											msg_c.f36 = 1;
											msg_c.f58 = ((ENTITY_SLOT*) tile2)->entity_id.s32;
											gm_AddTime(&msg_c.t, (gm_RandomMod(6) & 0xffff) + 4, 0, 0);
											cm_SendCopyEntityData(&msg_c);
											anzahl++;
										}
										else {
											memset(&msg_b, 0, sizeof(msg_b));
											msg_b.type = 0x34;
											msg_b.who =
												((ENTITY_RECORD*) ((char*) (&spiel_ActorSlots
																				 .gm_EntitySlotTable)))[arg & 0xffff]
													.entity_id;
											msg_b.fc = p->entity_id.s32;
											msg_b.t = gm_ClockTimestampNow;
											msg_b.f36 = 1;
											msg_b.f58 = ((ENTITY_SLOT*) tile2)->entity_id.s32;
											gm_AddTime(&msg_b.t, (gm_RandomMod(6) & 0xffff) + 4, 0, 0);
											cm_SendCopyEntityData(&msg_b);
											anzahl++;
										}
									}
									if (tile2[0x165] == 2 || tile2[0x165] == 1 || tile2[0x165] == 0x13 ||
										tile2[0x165] == 0x14 || tile2[0x165] == 0x10 || tile2[0x165] == 0xf) {
										cm_BeginPacketFieldDelta((char*) tile2, ((ENTITY_SLOT*) tile2)->entity_id.s32);
										neu = (int) ((double) tile2[0x82] * 0.9 + 0.5);
										if (tile2[0x82] > 42.0f) {
											cm_AppendPacketFieldDelta(
												1,
												1,
												(int) tile2 - (int) cm_AttrDeltaBase + 0x82,
												&neu
											);
										}
										neu = (int) ((double) tile2[0x83] * 0.9 + 0.5);
										if (tile2[0x83] > 42.0f) {
											cm_AppendPacketFieldDelta(
												1,
												1,
												(int) tile2 - (int) cm_AttrDeltaBase + 0x83,
												&neu
											);
										}
										cm_RequestChangeAttribute();
										anzahl++;
									}
								}
							}
						}
					}
					for (j = 0; j < 12; j++) {
						ENTITY_SLOT* besitzer;

						besitzer = ((ENTITY_SLOT*) &(
							(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[(p->slot_index.u16)]);
						lohn_drei =
							(gm_GetTypeWageBase((unsigned char*) besitzer, p->type.u8, -1, 0) *
							 ((double) p->wage_percent * 0.01));
						entity_id_2 = slots.other[j];
						if (entity_id_2 != 0xffff) {
							tile2 = ((char*) &(
								(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[entity_id_2]);
							cm_RequestTransferCurrencyNoKill(
								((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[entity_id_2].entity_id,
								((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[arg & 0xffff]
									.entity_id,
								gm_ActiveTownIndex,
								lohn_drei
							);
							anzahl++;
							cm_BeginPacketFieldDelta((char*) tile2, ((ENTITY_SLOT*) tile2)->entity_id.s32);
							cm_AppendPacketFieldDelta(4, 1, 0x19c, &lohn_drei);
							cm_RequestChangeAttribute();
							anzahl++;
						}
					}
				}
			}
		}
		p = gm_FindNextFilteredEntity();
	}

	if (anzahl > 0x20) {
		cm_StepCommandQueue();
		Sleep(0x14);
		anzahl = 0;
	}
	p = gm_StartFilteredEntitySearch(1, 4, arg & 0xffff);
	while (p != 0) {
		if (gm_CalcBuildingRoundBalance((unsigned char*) p, arg & 0xffff, ergebnis) != 0) {
			if (ergebnis[12]) {
				r = (unsigned char*) gm_QueryEntities(p->object_list_head.s32, 2, 6, 0, 0xe8);
				if (r != 0) {
					wert_v = gm_SumQueryEntryValues(*(int*) (r + 0x14), gm_ActiveTownIndex);
					if (wert_v > 0) {
						anzahl++;
						cm_RequestMoveCredits(
							*(int*) (((char*) &(
										 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									 )[(p->slot_index.u16)]) +
									 4),
							*(int*) (r + 2),
							(unsigned char) gm_ActiveTownIndex,
							wert_v
						);
					}
				}
			}
			if (ergebnis[15]) {
				r = (unsigned char*) gm_QueryEntities(p->object_list_head.s32, 1, 0, 0xf0);
				if (r != 0) {
					wert_v = gm_SumQueryEntryValues(*(int*) (r + 0x14), gm_ActiveTownIndex);
					if (wert_v > 0) {
						anzahl++;
						cm_RequestMoveCredits(
							*(int*) (((char*) &(
										 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									 )[(p->slot_index.u16)]) +
									 4),
							*(int*) (r + 2),
							(unsigned char) gm_ActiveTownIndex,
							wert_v
						);
					}
				}
			}
		}
		p = gm_FindNextFilteredEntity();
		if (anzahl > 0x20) {
			cm_StepCommandQueue();
			Sleep(0x14);
			anzahl = 0;
		}
	}
}

#define gm_CheckRoundDisc CheckGameDisc

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define gm_RunRoundPostActionsNoop d2_NoOp
#endif

/* ADDRESS: GOLDTL 0x00543080 */
/* ADDRESS: GOLDDETL 0x00529910 */
/* ADDRESS: GOLDDE 0x0053b2e0 */
void gm_RunRoundUpdate(void)
{
	int savedSpeed;
	int tmpVal;
	BUILDING_RECORD* bldPtr;
	unsigned int* ptr;
	int tmpIdx;
	int loopStat;
	char messageText[256];
	char timeBuf[12];
	char* entPtr;
	Rec24_99f5a0 st;
	BUILDING_PROTOTYPE* proto;

	tmpIdx = -1;
	savedSpeed = *&d3snd_AmbientEnabled;
	gm_UpdateBuildingGridStats();
	loopStat = 0;
	do {
		srv_FormatStatEntity(&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[loopStat]);
		*(unsigned int*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[loopStat].unk_198[0x30] &=
			0xe0874703;
		((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[loopStat].entity_flags &= 0x3d31ffc7;
		if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[loopStat].entity_state == 6) {
			tmpIdx = loopStat;
		}
		loopStat += 1;
	} while (loopStat < 768);
	*(short*) &gm_LocalPlayerSlot = tmpIdx;
	he_DispatchFlaggedEvents();
	if (!(gm_ClientModeFlags & 4) && (unsigned short) gm_RandomMod(10) > 6) {
		loopStat = gm_CheckRoundDisc();
		while (loopStat != 1) {
			d2_SuppressOverlay = 0;
			*&hud_State.main_LoopFlags = 0x24087;
			io_FormatTextBuffer(messageText, 0x79);
			if (!d2_ShowModalMessageBox(messageText, 1)) {
				main_ExitGameLoopFlag = 1;
				main_ExitToFrameHandler((void*) main_RunGameLoop);
				return;
			}
			d2_RenderAndPresentFrame();
			Sleep(1000);
			loopStat = gm_CheckRoundDisc();
		}
	}
	*&hud_State.main_LoopFlags = 0x24087;
	if (gm_ClientModeFlags & 4) {
		sv_WaitForNetworkSync(0x24087);
	}
	cut_ResetEventSlots(0);
	if (cut_RunPendingCutscenes(tmpIdx) && cut_PendingCutscenesReady) {
		d2_BoundsBlock.d2_DirtyMinX = 0;
		d2_BoundsBlock.d2_DirtyMaxX = d2_ViewportWidth;
		d2_BoundsBlock.d2_DirtyMaxY = 0;
		d2_BoundsBlock.d2_DirtyMinY = (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight));
		d2_ClearSurface(*&d2_ScreenSurface);
		d2_SetBackdropResource(0x79d);
	}
	he_TickEventDeals();
	he_TickApEvents();
	if (cut_PendingCutscenesReady) {
		tmpVal = d2_LoadForm(0, 0, "Runden\\Spielerrunde_Beginn_NEU");
		d2_CenterForm(tmpVal, 3);
		d2_SetForm(tmpVal, 1);
		io_AppendText((char*) (0x7d));
#if defined(REBREW_GOLD)
		gm_PackGameTime(&(*(int*) (&gm_ClockTimestampNow)), timeBuf);
#else
		gm_PackGameTime(&gm_ClockTimestampNow, timeBuf);
#endif
		d2_SetForm(tmpVal, 0);
		d2_DestroyForm(tmpVal);
	}
	bldPtr = gm_StartFilteredEntitySearch(1, 6);
	while (bldPtr) {
		proto = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[bldPtr->type.u8];
		if (bldPtr->type.u8 == 0x1e) {
			tmpIdx = init_AllocateGebaeudeSceneSlot((unsigned char*) bldPtr);
			if (tmpIdx != -1) {
				tmpVal = d3_CurrentContextIndex;
				d3_SelectSceneContext(
					(
						int
					) *(char*) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[bldPtr->type.u8].category +
								(unsigned long) &d3_BuildingCategorySceneIndices),
					1
				);
				d3_InitUniverse(3);
				plt_UpdatePlantStages((void*) bldPtr->plant_map.u32);
				d3_DeinitUniverse(3);
				d3_SelectSceneContext(tmpVal, 1);
			}
		}
		else if (proto->category == 7) {
			bldPtr->f_69.s32 = 0;
		}
		bldPtr = gm_FindNextFilteredEntity();
	}
	tmpIdx = 0;
	gm_UpdateAllTownSeasonPrices();
	gm_PushCityHistorySample();
	if ((*&nt_NetSyncFlags & 8) || nt_ClientSocket == -1) {
		cm_PruneCompletedStraftaten();
		cm_StepCommandQueue();
		Sleep(100);
		entPtr = (char*) ((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x4);
		do {
			if (*(unsigned short*) &entPtr[-8] != 0xffff && *entPtr) {
				gm_UpdateOwnerBuildings(tmpIdx);
			}
			entPtr = &entPtr[0x21c];
			tmpIdx += 1;
		} while ((int) entPtr < ((int) ((char (*)[])((char*) spiel_ActorSlots.g_entity_base + 0x4)) + 0x4));
		cm_StepCommandQueue();
		Sleep(100);
		gm_UpdateActiveEntities();
		cm_StepCommandQueue();
		Sleep(100);
		gm_RefreshEntityChainStats();
		cm_StepCommandQueue();
		Sleep(100);
		gm_AdvanceRoundCounters(3);
		gm_UpdateBuildingSubsidies();
		cm_StepCommandQueue();
		Sleep(100);
		gm_CollectAllTaxes();
		amt_UpdateAllOffices();
		cm_StepCommandQueue();
		Sleep(100);
		he_RunDailyActionMaintenance();
		gm_RunRoundPostActionsNoop();
		cm_StepCommandQueue();
		Sleep(100);
		gm_UpdateAllTitles();
		cm_StepCommandQueue();
		Sleep(100);
		ai_RollNpcActionFlags();
		cm_StepCommandQueue();
		Sleep(100);
		gm_UpdateEconomyStats();
		gm_GetDisasterState(&st);
		if (st.head == -1) {
			gm_InitDisasterState(1, 0x3f800000, 0x3f000000, (10.0 - (double) (4 - gm_DifficultyLevel) * 2.5));
		}
		else {
			gm_UpdateDisasterState();
		}
		ai_SpawnRoundImmigrants();
		cm_StepCommandQueue();
		Sleep(100);
		ptr = (unsigned int*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
		do {
			cm_RequestCopyEntityData(0xffffffff, *ptr, 0, 3);
			ptr = &ptr[0x87];
		} while ((int) ptr < (int) ((char (*)[])((char*) spiel_ActorSlots.g_entity_base + 0x4)));
		cm_RequestCopyEntityData(0xffffffff, 0xffffffff, 0, 4);
		gm_ReplenishOfficeCandidates();
	}
	else {
		gm_AdvanceRoundCounters(2);
	}
	ptr = (unsigned int*) ((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x1e8);
	do {
		*ptr = 0;
		ptr = &ptr[0x87];
	} while ((int) ptr < ((int) ((char (*)[])((char*) spiel_ActorSlots.g_entity_base + 0x4)) + 0x1e8));
	if (cut_PendingCutscenesReady) {
		if (gm_RoundSkipPromptFlag && !(gm_ClientModeFlags & 4)) {
			tmpVal = d2_CreateScrollPerga();
			d2_SetForm(tmpVal, 2);
			io_AppendText((char*) (0x7d));
			d2_SetForm(tmpVal, 1);
			io_AppendText((char*) (0x1ba0), *(int*) &gm_LocalPlayerSlot & 0xffff, *(int*) &gm_LocalPlayerSlot & 0xffff);
			d3snd_QueueSound(0xfffffff9, 0, "FanfarePositivHeldenhaftLang", 0xffffffff, 0);
			tmpIdx = main_RunFrameLoop((int) gm_RunRoundUpdate, 0x66087);
			while (tmpIdx) {
#if defined(REBREW_GOLD)
				if (*&d2_MouseInputTables.d2_DialogButtonAction == 0) {
					d2_DialogCloseRequested = 1;
				}
#else
				if (*&d2_MouseInputTables.d2_DialogButtonAction == 2) {
					d2_DialogCloseRequested = 1;
				}
#endif
				tmpIdx = main_RunFrameLoop((int) gm_RunRoundUpdate, 0x66087);
			}
			d2_DestroyForm(tmpVal);
			main_PlayOutroMovie();
			main_ExitGameLoopFlag = 1;
		}
		if (cut_PendingCutscenesReady && !main_ExitGameLoopFlag) {
			if (!(*&nt_NetSyncFlags & 8) && nt_ClientSocket != -1) {
				hst_ShowDueHistoryScroll(0);
			}
			else {
				hst_ShowDueHistoryScroll(1);
			}
		}
	}
	if ((*&nt_NetSyncFlags & 8) || nt_ClientSocket == -1) {
		gm_ApplyHourlyEntityUpdates();
	}
	*(char*) &d3snd_AmbientEnabled = savedSpeed;
}

/* ADDRESS: GOLDTL 0x005435d0 */
/* ADDRESS: GOLDDETL 0x00529e60 */
static int CheckGameDisc(void)
{
	return 1;
}

/* SIZE 0x8c */
typedef struct {
	unsigned char spouse_look;
	unsigned char child_look;
	char enabled;
	unsigned char look;
	int face;
	unsigned char hair;
	unsigned char body;
	char name[0x20];
	char family[0x22];
	int dynasty;
	char skills[5];
	char motto[0x33];
	int emblem;
} Setup;

/* SIZE 0x208 */
typedef struct {
	unsigned short slot;
	char pad2[2];
	int id;
	char pad8[0x28];
	char name[0x10];
	char family[0x10];
	short look;
	char pad52[2];
	int home;
	char pad58[4];
	int spouse;
	int partner;
	int child;
	int parent;
	char pad6c[0x14];
	char skills[5];
	char pad85[0x107];
	int emblem;
	char pad190[0x64];
	char motto[0x14];
} SetupFigure;

/* ADDRESS: GOLDDETL 0x00529e70 */
/* ADDRESS: GOLDDE 0x0053b840 */
void gm_CreateSetupFamily(void)
{
	SetupFigure* p;
	SetupFigure* spouse;
	SetupFigure* child;
	int h;
	int i;

#ifdef REBREW_GOLD
	gm_ClearMissionJobs();
#else
	gm_ClearMissionTable();
#endif
	if ((*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).enabled == 0) {
		return;
	}
	cm_BeginCommandSync();
	h = cm_SendAllocClientSpieler(
		-1,
		-1,
		0x10,
		(*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).look,
		(*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).face,
		(*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).hair,
		(*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).body,
		(*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).name,
		(*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).family
	);
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
	p = cm_GetCommandResult(h);
	cm_BeginCommandSync();
	h = cm_RequestAllocSpieler(
		9,
		-1,
		-1,
		gm_RandomMod(4) + 0x20,
		-1,
		(*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).child_look,
		0,
		1
	);
	i = cm_RequestAllocSpieler(
		9,
		-1,
		-1,
		gm_RandomMod(4) + 0x20,
		-1,
		(*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).spouse_look,
		0,
		0
	);
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
	child = cm_GetCommandResult(h);
	spouse = cm_GetCommandResult(i);
	strncpy(spouse->family, (*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).family, 0x10);
	child->look = p->look;
	child->home = p->home;
	child->parent = p->id;
	strcpy(child->name, txt_TextTable.txt_TextEntries[TXT_FEMALE_NAMES + gm_RandomMod(0x70)]);
	gm_SelectEntityHeadSet(child->slot);
	spouse->look = p->look;
	spouse->home = p->home;
	spouse->parent = p->id;
	strcpy(spouse->name, txt_TextTable.txt_TextEntries[679 + gm_RandomMod(0xbf)]);
	gm_SelectEntityHeadSet(spouse->slot);
	child->spouse = spouse->id;
	spouse->spouse = child->id;
	p->partner = spouse->id;
	p->child = child->id;
	child->parent = p->id;
	spouse->parent = p->id;
	strcpy(p->motto, (*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).motto);
	p->emblem = (*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).emblem;
	cm_RequestCopyEntityData(p->id, spouse->id, 0x7f, 0);
	cm_RequestCopyEntityData(spouse->id, p->id, 0x7f, 0);
	cm_RequestCopyEntityData(p->id, child->id, 0x7f, 0);
	cm_RequestCopyEntityData(child->id, p->id, 0x7f, 0);
	cm_RequestCopyEntityData(spouse->id, child->id, 0x7f, 0);
	cm_RequestCopyEntityData(child->id, spouse->id, 0x7f, 0);
	cm_RequestMoveCredits(spouse->id, -1, ((char) gm_ActiveTownIndex), (gm_RandomMod(0x200) + 0x1f4) << 5);
	cm_RequestMoveCredits(child->id, -1, ((char) gm_ActiveTownIndex), (gm_RandomMod(0x200) + 0x1f4) << 5);
	if (gm_SelectedMissionIndex > -1) {
		gm_AllocMissionJob(p->id, (*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).dynasty, 0);
	}
	for (i = 0; i < 5; i++) {
		p->skills[i] = (*(Setup*) d2_NewGameSlots.d2_MenuPlayerSetup).skills[i];
	}
}

#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
#define str_player_left_terminated "$3AEin Spieler hat die Partie verlassen. Das Spiel wurde beendet...$2A%ia[Okay]"
#define str_network_error_terminated "$3AEs trat ein Netzwerkfehler auf! Das Spiel wurde beendet...$2A%ia[Okay]"
#else
#define str_player_left_terminated "$3AA player has left the game. The game was terminated...          $2A%ia[Okay]"
#define str_network_error_terminated "$3AA network error has occured! The game was terminated......$2A%ia[Okay]"
#endif
#define main_CheckDisc CheckGameDisc

/* Rectangle-plus-handle records exchanged with the town view. */
typedef struct {
	int x;
	int y;
	int w;
	short h;
} SyncRect;

#define LOOP_PAUSE_CALLBACK ((int) gm_AdvanceGameClock)
/* ADDRESS: GOLD 0x0053bd80 */
/* ADDRESS: GOLDTL 0x005438c0 */
/* ADDRESS: GOLDDETL 0x0052a150 */
/* ADDRESS: GOLDDE 0x0053bb20 */
void main_RunGameLoop(int skipBuildingInit)
{
	register int _dummy_reg_8 = 0;
	unsigned char _mk_20 = 0x24;
	int _dummy_reg_67;
	int _dummy_reg_40 = 0;
	int c;
	int _t647;
	SyncRect r[3];
	unsigned char buf[0x280];
	char name[0x104];
	unsigned char path[0x104];
	int h;
	int n;
	int x;
	int count;
	unsigned short _mk_99 = 0x16c;
	int p;
	void* fp;
	void* proc;
	void* base;
	_dummy_reg_67 = 0;

	if (((gm_ClientModeFlags & 1)) && ((!skipBuildingInit))) {
		srv_InitBuildingTypeTable();
	}
	d2_NewGameSlots.nt_ServerDllHandle = 0;
	if (gm_ClientModeFlags & 4) {
		h = -1;
		hst_SetHistoryScrollModeFlag(0);
		if (gm_ClientModeFlags & 0x10) {
			if (main_CheckDisc() != 1) {
				int r;

				n = 0x24087;
				do {
					hud_State.main_LoopFlags = n;
					io_FormatTextBuffer(buf + 0x6c, 0x79);
					r = d2_ShowModalMessageBox(buf + 0x6c, 1);
					if (r == 0) {
						break;
					}
					d2_RenderAndPresentFrame();
					Sleep(1000);
				} while (1);
				main_QuitAppFlag ^= main_QuitAppFlag;
				main_ExitGameLoopFlag = 1;
				return;
			}
			d2_NewGameSlots.nt_ServerDllHandle = (int) LoadLibraryA(app_RuntimeRecords.nt_ServerDllPath);
			if (d2_NewGameSlots.nt_ServerDllHandle == 0) {
				hud_State.main_LoopFlags = 0x66087;
				d2_ShowModalMessageBox((void*) txt_TextTable.txt_TextEntries[7339], 0x100);
				main_QuitAppFlag = 0;
				main_ExitGameLoopFlag = 1;
				return;
			}
			h = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
			d2_CenterDialogWindows(h);
			io_AppendText((char*) (0x3ff6));
			main_RunFrameLoop(0, 0x24087);
			proc = GetProcAddress((void*) d2_NewGameSlots.nt_ServerDllHandle, "Init");
			if (proc == 0) {
				FreeLibrary((void*) d2_NewGameSlots.nt_ServerDllHandle);
				d2_NewGameSlots.nt_ServerDllHandle = 0;
				hud_State.main_LoopFlags = 0x66087;
				d2_DestroyForm(h);
				d2_ShowModalMessageBox((void*) txt_TextTable.txt_TextEntries[7339], 0x100);
				main_QuitAppFlag ^= main_QuitAppFlag;
				main_ExitGameLoopFlag = 1;
				return;
			}
			if (((int (*)(int)) proc)((int) &main_ConnEntries.nt_LocalSessionInfo) == 0) {
				FreeLibrary((void*) d2_NewGameSlots.nt_ServerDllHandle);
				if (!(0)) {
					d2_NewGameSlots.nt_ServerDllHandle = 0;
				}
				hud_State.main_LoopFlags = 0x66087;
				d2_DestroyForm(h);
				d2_ShowModalMessageBox((void*) txt_TextTable.txt_TextEntries[7339], 0x100);
				main_QuitAppFlag = 0;
				main_ExitGameLoopFlag = 1;
				return;
			}
			Sleep(0x9c4);
			nt_InitBroadcastSocket(0x3039);
			gm_GameSessionRunning = 1;
		}
		nt_ConnectTcp((int) app_RuntimeRecords.nt_IniHostName, *(int*) &d2_NewGameSlots.nt_ServerPort);
		d2_DestroyForm(h);
	}
	else {
		nt_ConnectTcp(0, 0);
		if (main_CheckDisc() != 1) {
			int r;

			n = 0x24087;
			while (1) {
				if (!(0)) {
					d2_SuppressOverlay = 0;
				}
				hud_State.main_LoopFlags = n;
				io_FormatTextBuffer(buf + 0x6c, 0x79);
				r = d2_ShowModalMessageBox(buf + 0x6c, 1);
				if (!r) {
					break;
				}
				d2_SuppressOverlay = 1;
				d2_RenderAndPresentFrame();
				Sleep(1000);
			}
			main_QuitAppFlag = 0;
			main_ExitGameLoopFlag = 1;
			return;
		}
	}
	cm_ResetCommandQueue();
	if (gm_ClientModeFlags & 0x44) {
		d2_SuppressOverlay &= 0;
		if (d2_RunNetLobbySetup() != 0) {
			if (d2_NewGameSlots.nt_ServerDllHandle != 0) {
				Sleep(1000);
				FreeLibrary((void*) d2_NewGameSlots.nt_ServerDllHandle);
				d2_NewGameSlots.nt_ServerDllHandle = 0;
			}
			main_QuitAppFlag &= 0;
			main_ExitGameLoopFlag = 1;
			return;
		}
	}
	d2_SuppressOverlay = 1;
	{
		d2_ShowLoadingScreen();
		d2_SetForm(app_RuntimeRecords.d2_LoadingScreenFormId, 1);
	}
	if (gm_ClientModeFlags & 4) {
		d2_SetProgressPercent((int) txt_TextTable.txt_TextEntries[7341], 5);
	}
	else {
		d2_SetProgressPercent((int) txt_TextTable.txt_TextEntries[109], 5);
	}
	main_PumpWindowMessages();
	d2_SetProgressPercent((int) txt_TextTable.txt_TextEntries[108], 5);
	gm_InitGameSession();
	if ((gm_ClientModeFlags & 1) && (main_NetworkModeGateFlag != 0)) {
		gm_CreateSetupFamily();
	}
	d2_SetProgressPercent(0, 10);
	if (gm_ClientModeFlags & 0x41) {
		if (!(gm_ClientModeFlags & 4)) {
			sprintf(name, "%s/%s.cty", main_CitiesDataPath, app_RuntimeRecords.d2_SelectedPlayerName);
			if (((int (*)(char*, int)) ls_LoadSavegame)(name, 2) == 0) {
				main_ShutdownEngine();
				return;
			}
			gm_CreateSetupFamily();
			((void (*)(int)) &gm_InitCityAndTradeState)((int) gm_ActiveTownIndex);
			init_LocalData();
			((void (*)(int)) &gm_RestockTownMarket)((int) gm_ActiveTownIndex);
			d2_SetProgressPercent(0, 100);
			d2_SetProgressPercent(0, 100);
			if (gm_BonusStartEnabled != 0) {
				gm_InitStartingBuildingsAndWorkers();
			}
		}
		else {
			if (nt_ClientSocket != -1) {
				if (!(!(gm_ClientModeFlags & 0x40))) {
					ls_LoadNetworkGame((char*) &main_ConnEntries.nt_LocalSessionInfo + 0x2a);
				}
				else {
					ls_StartNetworkGame(io_SaveRegistry.ls_NetworkSavePath);
				}
				gm_DifficultyLevel = 2;
			}
			else {
				d2_ShowModalMessageBox((void*) txt_TextTable.txt_TextEntries[7340], 0);
				gm_ShutdownGameRuntime();
				main_FadeOutToBlack();
				return;
			}
		}
	}
	else if (gm_ClientModeFlags & 0x40) {
		gm_DifficultyLevel = 2;
		if (nt_ClientSocket != -1) {
			ls_LoadNetworkGame(io_SaveRegistry.ls_NetworkSavePath);
		}
		else {
			d2_ShowModalMessageBox((void*) txt_TextTable.txt_TextEntries[7340], 0);
			gm_ShutdownGameRuntime();
			main_FadeOutToBlack();
			return;
		}
	}
	else if (gm_ClientModeFlags & 2) {
		gm_DifficultyLevel = io_GameOptions.io_OptDifficultyLevel;
		if (((int (*)(char*, int)) ls_LoadSavegame)(io_SaveRegistry.ls_NetworkSavePath, 1) == 0) {
			hud_State.main_LoopFlags = 0x46086;
			d2_ShowModalMessageBox((void*) txt_TextTable.txt_TextEntries[7364], 0);
			main_ExitGameLoopFlag = 1;
			gm_ShutdownGameRuntime();
			main_FadeOutToBlack();
			return;
		}
		gm_UpdateDaylightSchedule((int) &gm_ClockTimestampNow);
		hud_State.gm_CachedSeasonIndex = gm_QuerySeason((int*) &gm_ClockTimestampNow);
	}
	init_AllocateKind0bSceneSlot();
	if (gm_ClientModeFlags & 1) {
		if (!(gm_ClientModeFlags & 4)) {
			(r[2]).x = 0;
			sim_SetSyncParams((int) &2 [r], 6, 0, 0);
			x = (int) cm_RequestSysMessage(3, &r[2]);
			if (cm_GetCommandStatus(x) == 0) {
				do {
					cm_StepCommandQueue();
				} while (cm_GetCommandStatus(x) == 0);
			}
			if ((!!main_PostInitMenuFlag)) {
				n = 750000;
			}
			else {
				n = (5 - gm_DifficultyLevel) * 250;
			}
			p = (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2);
			do {
				if ((*(char*) (p + 6) != 0) && ((*(char*) p == 6) || (*(char*) p == 7))) {
					c = ((int (*)(int, unsigned char)) &gm_ConvertUnitsToAmount)(n, gm_ActiveTownIndex);
					((
						void (*)(int, int, unsigned char, int)
					) &cm_RequestMoveCredits)(*(int*) (p + 2), -1, gm_ActiveTownIndex, c);
				}
				p += 0x21c;
			} while (!(p >= ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2) + 0x65400)));
		}
		if (gm_ClientModeFlags & 1) {
			hst_LoadHistoryText();
		}
	}
	main_PumpWindowMessages();
	d2_LoadCityMapImage();
	main_PumpWindowMessages();
	main_FadeOutToBlack();
	d2_SuppressOverlay = 0;
#if defined(REBREW_GOLD)
	d2_InitHudPanels(d2_GetHudThemeResourceId());
#else
	d2_InitHudPanels((char*) d2_GetHudThemeResourceId());
#endif
	d3_SelectSceneContext(0, 0);
	if ((gm_ClientModeFlags & 1) && (!(gm_ClientModeFlags & 0x40))) {
		d3_RebuildWorldScene();
		d3_RebuildSceneQuadtree();
		d2_InitDefaultBookmarks();
	}
	gm_ApplyGameSettings();
	d3_SetViewport(
		(d3_ViewportRight_2 - d3_ViewportLeft_2),
		(d3_ViewportBottom_2 - d3_ViewportTop_2),
		d3_ViewportLeft_2,
		d3_ViewportTop_2,
		*(int*) &d3_SceneCtxData.d3_ViewportZNear,
		*(int*) &d3_ViewportZFar,
		*(int*) &d3_FrameDepthBuffers.d3_ProjectionDist,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))
	);
	if (gm_ClientModeFlags & 2) {
		gm_UpdateWeatherAndSky(&gm_ClockTimestampNow, 0);
		if ((*(int*) ((char*) &loadsave_Storage.ls_LoadedHeaderVersion + 0x70)) != -1) {
			base = (void*) gm_SearchTable67((*(int*) ((char*) &loadsave_Storage.ls_LoadedHeaderVersion + 0x70)));
			x = gm_FindRecordById((*(int*) ((char*) &loadsave_Storage.ls_LoadedHeaderVersion + 0x74)));
			d2_SceneOverlayModalCount = 2;
			if ((base) && (x != 0)) {
				init_LoadObjektScene(*(unsigned short*) x);
				d2_EnterBuildingObjekt((char*) base, *(int*) (x + 2), "");
			}
			else {
				init_LoadGebaeudeScene(*((unsigned char*) base));
				d2_EnterBuildingObjekt((char*) base, -1, "");
			}
		}
	}
	if (gm_LocalPlayerSlot < 0x300) {
		do {
			if (main_ExitGameLoopFlag != 0) {
				break;
			}
			else {
				if (*(char*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c +
							  ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2))) == 6) {
					break;
				}
				gm_LocalPlayerSlot++;
			}
		} while (gm_LocalPlayerSlot < 0x300);
	}
	if (gm_ClientModeFlags & 0x80) {
		d2_StartTutorial();
		memset(buf + 0x6c, 0, 0xf8);
		buf[0x70] = 0x87;
		((HE_MESSAGE_HEADER*) (buf + 0x6c))->f_c.s32 = -1;
		buf[0xa2] = 9;
		{
			((HE_MESSAGE_HEADER*) (buf + 0x6c))->f_8.s32 =
				*(int*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c +
						 ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2) + 2));
			cm_SendCopyEntityData(buf + 0x6c);
		}
	}
	for (;;) {
		if (main_ExitGameLoopFlag != 0) {
			break;
		}
		if (main_RunFrameLoop((int) main_RunGameLoop, 0x20007) == 0) {
			break;
		}
		if (gm_TurnTickCounter >= 0x320) {
			break;
		}
		(*(int*) &main_PlayerTurnIndex) = 0;
		if (!(gm_ClientModeFlags & 0x42)) {
			gm_LocalPlayerSlot = 0;
			(*(int*) &main_PlayerTurnIndex) = 0;
			main_RundenBeginn();
		}
		else {
			count = *(int*) &gm_LocalPlayerSlot & 0xffff;
			if (count > 0) {
				p = (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2);
				do {
					if (*(char*) p == 6) {
						(*(int*) &main_PlayerTurnIndex)++;
					}
					p += 0x21c;
				} while (--count != 0);
			}
		}
		if (gm_LocalPlayerSlot < 0x300) {
			do {
				if (main_ExitGameLoopFlag != 0) {
					break;
				}
				if (*(char*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c +
							  ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2))) == 6) {
					break;
				}
				gm_LocalPlayerSlot++;
			} while (gm_LocalPlayerSlot < 0x300);
		}
		if (*(char*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c +
					  ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2))) != 6) {
			goto l_gate;
		}
		if (!(gm_ClientModeFlags & 0x46)) {
			r[2].x = *(int*) ((int) &gm_ClockTimestampNow);
			r[2].y = *(int*) ((int) (((char*) &gm_ClockTimestampNow) + 4));
			r[2].w = *(int*) ((int) (((char*) &gm_ClockTimestampNow) + 8));
			r[2].h = *(short*) ((int) (((char*) &gm_ClockTimestampNow) + 12));
			sim_SetSyncParams((int) &r[2], 6, 0, 0);
			x = (int) cm_RequestSysMessage(3, &r[2]);
		_loop_276:
			if (!(cm_GetCommandStatus(x) == 0)) {
				goto _end_276;
			}
			cm_StepCommandQueue();
			goto _loop_276;
		_end_276:;
		}
		if (!(gm_ClientModeFlags & 0x42)) {
			gm_BeginPlayerTurn();
		}
		else {
			d3_ResetWorldSceneState();
			d2_RestoreHudPanels();
			if (gm_ClientModeFlags & 4) {
				cm_RequestSysMessage(1, 0);
				if (gm_ClientModeFlags & 4) {
					sv_WaitForNetworkSync(0x67fff);
				}
			}
		}
		if (!(2 & gm_ClientModeFlags)) {
			cm_BeginCommandSync();
			if ((gm_ClientModeFlags & 8) || ((nt_ClientSocket != -1) && (nt_NetSyncFlags & 8))) {
				he_PostSimPersonal();
				he_RestartMarktSupervisor();
				he_RestartAction0xa6();
			}
			he_ClearActivePlayerActions();
			cm_EndCommandSync();
			while (cm_AreQueuedCommandsDone() == 0) {
				cm_StepCommandQueue();
			}
		}
		if ((!(gm_ClientModeFlags & 0x42)) && (main_MultiplayerSyncGateFlag != 0) && (main_ExitGameLoopFlag == 0) &&
			(!(gm_ClientModeFlags & 0x80))) {
			ls_SaveSlotIndex &= (0);
			if (!(gm_ClientModeFlags & 4)) {
				sprintf(name, "%s\\gamedata\\saves\\autosave.sav", main_GfxPath);
				fp = fopen(name, "rb");
				if (fp != 0) {
					sprintf(path, "%s\\gamedata\\saves\\autosave.bak", main_GfxPath);
					fseek(fp, 0, 2);
					n = ftell(fp);
					fseek(fp, 0, 0);
					base = m_alloc(n, "tmp");
					c = (int) fopen(path, "wb");
					if (base) {
						if (c != 0) {
							fread(base, n, 1, fp);
							fwrite(base, n, 1, (void*) c);
							fclose((void*) c);
						}
						m_FreeTracked(base);
					}
					fclose(fp);
				}
				sprintf(name, "%s/standard.scr", main_CitiesDataPath);
				ls_LoadSavePreview(name);
				ls_SaveGame("Gamedata\\Saves\\Autosave.SAV", "Autosave", 1);
			}
			else {
				if (gm_ClientModeFlags & 0x10) {
					memset(buf + 0x6c, 0, 0x7c);
					*(int*) (buf + 0x6c) = 0;
					strcpy(buf + 0x70, "AUTOSAVE");
					x = (int) cm_RequestSysMessage(15, buf + 0x6c);
					while (cm_GetCommandStatus(x) == 0) {
						cm_StepCommandQueue();
					}
				}
			}
		}
		d2_ToggleActionPopupBar(gm_LocalPlayerSlot & 0xffff);
		c = 0;
		command_StatusBlock.ai_SysMessageRoundFlag = c;
		main_RoundEndRequested = c;
		d2_RunWorldHudLoop();
		if (c != main_ExitGameLoopFlag) {
			goto l_inc;
		}
		tb_SetCallbackPaused((TIMER_CALLBACK) LOOP_PAUSE_CALLBACK, 1);
		if (!(gm_ClientModeFlags & 8)) {
			r[1].x = *(int*) ((int) &gm_ClockTimestampNow);
			r[1].y = *(int*) ((int) (((char*) &gm_ClockTimestampNow) + 4));
			r[1].w = *(int*) ((int) (((char*) &gm_ClockTimestampNow) + 8));
			r[1].h = *(short*) ((int) (((char*) &gm_ClockTimestampNow) + 12));
			while ((unsigned short) r[1].y < 0x17) {
				gm_AddTime((pos14_7f4c00*) &r[1], c, 0x1e, c);
				x = cm_RequestUpdateGameTime(&r[1]);
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
			}
		}
		d2_RunRoundSummaryDialog();
		if (main_ExitGameLoopFlag != c) {
			goto l_inc;
		}
		if (main_QuitAppFlag != c) {
			goto l_inc;
		}
		*(int*) &gm_ClientModeFlags &= ~0x42;
	l_inc:
		(*(int*) &main_PlayerTurnIndex) += 1;
	l_gate:
		if (main_ExitGameLoopFlag != 0) {
			(*(int*) &main_PlayerTurnIndex) = *(int*) &main_PlayerTurnIndex;
			goto l_step;
		}
		if (nt_ClientSocket == -1) {
			tb_SetCallbackPaused((TIMER_CALLBACK) LOOP_PAUSE_CALLBACK, 1);
			r[0].x = *(int*) ((int) &gm_ClockTimestampNow);
			(r[0]).y = *(int*) ((int) (((char*) &gm_ClockTimestampNow) + 4));
			r[0].w = *(int*) ((int) (((char*) &gm_ClockTimestampNow) + 8));
			r[0].h = *(short*) ((int) (((char*) &gm_ClockTimestampNow) + 12));
			while ((unsigned short) r[0].y < 0x17) {
				gm_AddTime((pos14_7f4c00*) &r[0], 0, 0x1e, 0);
				x = cm_RequestUpdateGameTime(&r[0]);
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
			}
			gm_AddTime((pos14_7f4c00*) &r[0], 0x18, 0, 0);
			sim_SetSyncParams((int) &r[0], 6, 0, 0);
			cm_RequestUpdateGameTime(&r[0]);
			tb_SetCallbackPaused((TIMER_CALLBACK) LOOP_PAUSE_CALLBACK, 0);
		}
		if (((nt_NetSyncFlags & 8) != 0) || (nt_ClientSocket == -1)) {
			if (amt_ProcessOfficeElections() != 0) {
				_t647 = (int) (buf + 0x16c);
				memset((void*) _t647, 0, 0x114);
				c = 0;
				p = (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2) + 2;
				if (!(p >= ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2) + 0x65402))) {
					do {
						if (*(char*) (p - 2) == 6) {
							n = *(int*) p;
							*(int*) ((buf + 0x16c) + 0xc) = n;
							*(volatile int*) ((buf + 0x16c) + 0x34 + 4 * c) = n;
							c++;
						}
						else if (*(char*) (p - 2) == 7) {
							*(int*) ((buf + 0x16c) + 0x34 + c * 4) = *(int*) p;
							c++;
						}
						p += 0x21c;
					} while (p < ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2) + 0x65402));
				}
				(buf + _mk_99)[0x30] = c;
				*(int*) ((buf + 0x16c) + 0x18) = *(int*) ((int) &gm_ClockTimestampNow);
				*(int*) ((buf + 0x16c) + 0x1c) = *(int*) ((int) (((char*) &gm_ClockTimestampNow) + 4));
				hud_State.main_LoopFlags = 0x24087;
				(0x16c + buf)[8] = 1;
				(buf + 0x16c)[0x26] = 0x61;
				*(int*) ((buf + 0x16c) + 0x14) = -1;
				*(int*) ((buf + 0x16c) + 0x20) = *(int*) ((int) (((char*) &gm_ClockTimestampNow) + 8));
				*(short*) (buf + (0x16c + _mk_20)) = *(short*) ((int) (((char*) &gm_ClockTimestampNow) + 12));
				x = cm_EnqueueStagedPacket(buf + 0x16c);
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
			}
			else {
				amt_SyncAllOfficeSlots();
			}
		}
		if (gm_ClientModeFlags & 4) {
			sv_WaitForNetworkSync(0x24087);
		}
		gm_RunRoundUpdate();
	l_step:
		gm_TurnTickCounter += 1;
		if (main_ExitGameLoopFlag != 0) {
			break;
		}
	}
	if (gm_ClientModeFlags & 4) {
		if (!(cm_SessionQuitEntityId == -1)) {
			if (cm_SessionQuitEntityId != *(int*) ((0xffff & (*(int*) &gm_LocalPlayerSlot)) * 0x21c +
												   ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2) + 2))) {
				d2_ShowModalMessageBox((void*) str_player_left_terminated, 0);
			}
		}
		else {
			d2_ShowModalMessageBox((void*) str_network_error_terminated, 0);
		}
	}
	if (gm_ClientModeFlags & 0x80) {
		d2_ShutdownTutorial();
	}
	gm_ShutdownGameRuntime();
	{
		int dummy2;
		dummy2 = 1;
		(void) dummy2;
	}
}

/* ADDRESS: GOLDDETL 0x0052afe0 */
/* ADDRESS: GOLDDE 0x0053c9b0 */
void main_PlayIntroMovies(void)
{
	char path[0x104];

	Sleep(400);
	main_InitComMovieState();
	sprintf(path, "%sjowood.mpg", main_MoviePath);
	main_IntroMovieHandle =
		OpenMovieWindow(path, 0, (void*) (*(int*) (&app_RuntimeRecords.main_AppInstance)), 10, 10, 0xdc, 0xdc, 0x8a);
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	Sleep(400);
	sprintf(path, "%s4head.mpg", main_MoviePath);
	main_IntroMovieHandle =
		OpenMovieWindow(path, 0, (void*) (*(int*) (&app_RuntimeRecords.main_AppInstance)), 10, 10, 0xdc, 0xdc, 0x8a);
	main_PumpWindowMessages();
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	Sleep(400);
	sprintf(path, "%sintro.mpg", main_MoviePath);
	main_IntroMovieHandle =
		OpenMovieWindow(path, 0, (void*) (*(int*) (&app_RuntimeRecords.main_AppInstance)), 10, 10, 0xdc, 0xdc, 0x8a);
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	sprintf(path, "%sintro_addon.mpg", main_MoviePath);
	main_IntroMovieHandle =
		OpenMovieWindow(path, 0, (void*) (*(int*) (&app_RuntimeRecords.main_AppInstance)), 10, 10, 0xdc, 0xdc, 0x8a);
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	main_PumpWindowMessages();
}

#ifdef REBREW_GOLD
#define EFFECT_VOLUME io_GameOptions.msx_AudioVolumeSettings[2]
#else
/* Both TL editions place msx_AudioVolumeSettings[2] at this displacement. */
#define EFFECT_VOLUME *(unsigned char*) ((int) &main_GameWindow + 0x1d62)
#endif

/* ADDRESS: GOLDTL 0x005448e0 */
/* ADDRESS: GOLD 0x0053cda0 */
/* ADDRESS: GOLDDE 0x0053cb40 */
/* ADDRESS: GOLDDETL 0x0052b170 */
void main_PlayOutroMovie(void)
{
	char movie_path_buffer[0x104];
	unsigned char* fade_overlay;
	char* movie_path;
	int saved_ambient_enabled;
	float effect_volume_setting;

	if (main_ShowIntroFlag == 0) {
		main_InitComMovieState();
	}
	msx_FadeMasterVolumeIfTrackActive(0.0f, 0x3e8);
	fade_overlay = d2_StartScreenFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		"BLACK",
		0x5a,
		1
	);
	for (;;) {
		if ((*fade_overlay & 4) && !(msx_MasterFadeTarget >= 0.0f)) {
			break;
		}
		main_RunFrameLoop(0, hud_State.main_LoopFlags);
	}
	movie_path = movie_path_buffer;
	saved_ambient_enabled = d3snd_AmbientEnabled;
	d3snd_AmbientEnabled = 0;
	sprintf(movie_path, "%soutro.mpg", (char*) &main_MoviePath);
	*(int*) &io_InputSuspended = 1;
	io_PollKeyboardInput();
	*(int*) &io_InputSuspended = 0;
	io_AcquireKeyboard(0);
	io_AcquireMouse(0);
	main_PumpWindowMessages();
	Sleep(0x1f4);
	main_IntroMovieHandle =
		OpenMovieWindow(movie_path, 0, (void*) (*(int*) (&app_RuntimeRecords.main_AppInstance)), 0, 0, 0, 0, 0x8a);
	Sleep(0xc8);
	PlayVideo(main_IntroMovieHandle);
	d2_ReleaseOverlaySprite(fade_overlay);
	main_PumpWindowMessages();
	SetFocus(main_GameWindow);
	io_AcquireKeyboard(1);
	io_AcquireMouse(1);
	*(int*) &io_InputSuspended = 1;
	io_PollKeyboardInput();
	effect_volume_setting = EFFECT_VOLUME;
	*(int*) &io_InputSuspended = 0;
	io_LastKeyCode = 0;
	msx_FadeMasterVolumeIfTrackActive(effect_volume_setting * (1.0f / 127.0f), 0x3e8);
	if (main_ShowIntroFlag == 0) {
		d3snd_AmbientEnabled = saved_ambient_enabled;
		ShutdownVideo();
	}
	else {
		d3snd_AmbientEnabled = saved_ambient_enabled;
	}
}

#ifdef d2_ClearBackdropResource
#undef d2_ClearBackdropResource
#endif
#ifdef d2_LoadingScreenTimerCallback
#undef d2_LoadingScreenTimerCallback
#endif
#ifdef gm_SessionInitNoop
#undef gm_SessionInitNoop
#endif
#ifdef gm_ClearMissionJobs
#undef gm_ClearMissionJobs
#endif
#undef SLOTPTR
#undef SLOT4
#undef ENTTYPE
#undef ENTCLASS
#undef OBJBYTE
#ifdef TURN_TRACE_NAME
#undef TURN_TRACE_NAME
#endif
#undef TURN_ACCEPT_ACTION
#undef TURN_WINDOW_STRIDE
#undef TURN_WINDOW_FLAGS_BASE
#undef SUMMARY_GAME_TIME
#undef SUMMARY_ENTITY_ID_FIELD
#undef SUMMARY_VOICE
#undef SUMMARY_WINDOW_STRIDE
#undef SUMMARY_SCROLL_FIELD
#undef SUMMARY_ACCEPT_ACTION
#undef SUMMARY_TAX_FORMAT
#undef SUMMARY_RECEIVED
#undef SUMMARY_PAID
#undef SUMMARY_TITLE_A
#undef SUMMARY_TITLE_B
#undef gm_CheckRoundDisc
#ifdef gm_RunRoundPostActionsNoop
#undef gm_RunRoundPostActionsNoop
#endif
#undef str_player_left_terminated
#undef str_network_error_terminated
#undef main_CheckDisc
#undef LOOP_PAUSE_CALLBACK
#undef EFFECT_VOLUME

#if !defined(REBREW_GOLD)
typedef unsigned int (*CheckProc)(void);

#pragma optimize("", off)
__declspec(noreturn) void exit(int);

/* ADDRESS: GOLDTL 0x00544a90 */
int main_RunRainierProtectionCheck(void)
{
	HMODULE hmod;
	CheckProc proc;
	int t;
	unsigned int u;
	char libname[0x40];
	char entryname[0x40];
	int j;
	int k;
	int m;
	int n;

	t = 0;
	strcpy(libname, "math64.dll");
	hmod = LoadLibraryA(libname);
	if (hmod != 0) {
		strcpy(entryname, "_Rainier@0");
		proc = (CheckProc) GetProcAddress(hmod, entryname);
		if (proc == 0) {
			FreeLibrary(hmod);
			return -1;
		}
		k = 0x65;
		m = 0xf9e;
		n = 0;
		j = 0x3e7;
		u = proc();
		u = u * 3;
		if (u > 0x7d0) {
			n = k + 1;
		}
		for (t = 1; t <= 10; t++) {
			j = j + k - 1;
		}
		n = n + j;
		j = j + m;
		j = j + 0x10;
		if (u + 0x14 - j != 10) {
			return -1;
		}
		FreeLibrary(hmod);
	}
	else {
		MessageBoxA(
			0,
			"Es ist ein LoadLibrary-Fehler aufgetreten. Bitte beenden sie alle Antiviren-Programme und starten sie Die "
			"Gilde Gold-Edition erneut.",
			"Fehler",
			0x40
		);
		return -1;
	}
	return 0;
}
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x00544c30 */
int main_VerifyMath64Protection(void)
{
	if (main_RunRainierProtectionCheck() != 0) {
		exit(-1);
	}
	return 0;
}
#endif

/* ADDRESS: GOLDTL 0x00544c50 */
/* ADDRESS: GOLDDETL 0x0052b320 */
/* ADDRESS: GOLD 0x0053cf50 */
/* ADDRESS: GOLDDE 0x0053ccf0 */
int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, char* command, int show)
{
	char pbuf[0x80];
	OSVERSIONINFOA os;
	char text[0x100];
	int server;
	int windowed;
	char* p;
	char* e;
	char* q;
	int i;
	int n;

	server = 0;
	*(void**) app_RuntimeRecords.main_AppInstance = instance;
	os.dwOSVersionInfoSize = sizeof(os);
	GetVersionExA(&os);
	d2_NewGameSlots.main_IsWindowsNT = (os.dwPlatformId != 1);

	GetModuleFileNameA(*(HMODULE*) app_RuntimeRecords.main_AppInstance, io_SaveRegistry.io_GameIniPath, 0x104);
	strcpy(app_RuntimeRecords.main_IniDirPath, io_SaveRegistry.io_GameIniPath);
	p = strrchr(app_RuntimeRecords.main_IniDirPath, 0x5c);
	*p = 0;
	p = strrchr(io_SaveRegistry.io_GameIniPath, 0x5c) + 1;
	strcpy(p, "game.INI");

	main_LoadMessageFilterMask(io_SaveRegistry.io_GameIniPath);

	GetPrivateProfileStringA(
		"Network",
		"Server",
		"Server\\Server.dll",
		app_RuntimeRecords.nt_ServerDllPath,
		0x104,
		io_SaveRegistry.io_GameIniPath
	);
	strcpy(nt_DllPathBuf, app_RuntimeRecords.nt_ServerDllPath);
	p = strrchr(nt_DllPathBuf, 0x5c);
	*p = 0;
	strupr(command);

	main_IniTextureDivider = GetPrivateProfileIntA("Gfx", "TextureDivider", 0, io_SaveRegistry.io_GameIniPath);
	msx_MusicEnabled = GetPrivateProfileIntA("Sound", "msx", 0, io_SaveRegistry.io_GameIniPath);
	main_AmbientSoundEnabled = GetPrivateProfileIntA("Sound", "ambient", 0, io_SaveRegistry.io_GameIniPath);
	d3snd_SoundEnabled = GetPrivateProfileIntA("Sound", "sfx", 0, io_SaveRegistry.io_GameIniPath);
	main_FrameSkipRenderFlag = GetPrivateProfileIntA("Sound", "weather", 1, io_SaveRegistry.io_GameIniPath);

	GetPrivateProfileStringA("General", "Bildmodus", "FULLSCREEN", text, 0x100, io_SaveRegistry.io_GameIniPath);
	strupr(text);
#if defined(REBREW_GOLD)
	windowed = strcmp(text, "DIRECTWINDOW") == 0 ? 1 : 3;
#else
	windowed = (strcmp(text, "DIRECTWINDOW") == 0);
#endif
	if (strstr(command, "DIRECTWINDOW") != 0) {
		windowed = 1;
	}
	if (strstr(command, "FULLSCREEN") != 0) {
#if defined(REBREW_GOLD)
		windowed = 3;
#else
		windowed = 0;
#endif
	}

	GetPrivateProfileStringA(
		"General",
		"GfxPath",
		"\\project\\gfx\\",
		main_GfxPath,
		0x104,
		io_SaveRegistry.io_GameIniPath
	);
	GetPrivateProfileStringA(
		"General",
		"GamePath",
		"\\project\\game\\",
		main_GamePath,
		0x104,
		io_SaveRegistry.io_GameIniPath
	);
	GetPrivateProfileStringA(
		"General",
		"MoviePath",
		"\\project\\movie\\",
		main_MoviePath,
		0x104,
		io_SaveRegistry.io_GameIniPath
	);
	GetPrivateProfileStringA("General", "Language", "german", main_IniLanguage, 0x40, io_SaveRegistry.io_GameIniPath);
	main_SetLanguageByName(main_IniLanguage);
	main_ShowIntroFlag = GetPrivateProfileIntA("General", "show_intro", 0, io_SaveRegistry.io_GameIniPath);
	main_ResolutionIndex = GetPrivateProfileIntA("Gfx", "cur_res", 0, io_SaveRegistry.io_GameIniPath);
	main_ScreenWidth = main_ScreenSizes[main_ResolutionIndex].width;
	main_ScreenHeight = main_ScreenSizes[main_ResolutionIndex].height;
	if (strstr(command, "MO_MONEY") != 0) {
		main_PostInitMenuFlag = 1;
	}

	GetPrivateProfileStringA(
		"General",
		"Stadt",
		"Augsburg",
		app_RuntimeRecords.d2_SelectedPlayerName,
		0x40,
		io_SaveRegistry.io_GameIniPath
	);
	GetPrivateProfileStringA(
		"Network",
		"Host",
		"128.0.0.1",
		app_RuntimeRecords.nt_IniHostName,
		0x80,
		io_SaveRegistry.io_GameIniPath
	);
	*(int*) &d2_NewGameSlots.nt_ServerPort =
		GetPrivateProfileIntA("Network", "Port", 0x1d6b, io_SaveRegistry.io_GameIniPath);

	e = strstr(command, "STADT=\"");
	if (e != 0) {
		p = e + 7;
		q = app_RuntimeRecords.d2_SelectedPlayerName;
		e = strchr(p, 0x22);
		if (e != 0) {
			while (p < e) {
				*q++ = *p++;
			}
		}
		*q = 0;
	}

	e = strstr(command, "BERUF=\"");
	if (e != 0) {
		p = e + 7;
		q = main_CmdLineScenario;
		e = strchr(p, 0x22);
		if (e != 0) {
			while (p < e) {
				*q++ = *p++;
			}
		}
		*q = 0;
	}

	e = strstr(command, "IP=\"");
	if (e != 0) {
		p = e + 4;
		q = app_RuntimeRecords.nt_IniHostName;
		e = strchr(p, 0x22);
		if (e != 0) {
			while (p < e) {
				*q++ = *p++;
			}
		}
		*q = 0;
		server = 1;
	}

	e = strstr(command, "PORT=\"");
	if (e != 0) {
		p = e + 6;
		q = pbuf;
		e = strchr(p, 0x22);
		if (e != 0 && p < e) {
			i = e - p;
			memcpy(pbuf, p, i);
			q = pbuf + i;
		}
		*q = 0;
		*(int*) &d2_NewGameSlots.nt_ServerPort = atoi(pbuf);
	}

	{
		void* mutex;

		if (main_CheckExistingInstance(&mutex) != 0) {
			exit(1);
		}
	}

	if (main_CreateWindow((HINSTANCE) instance, show, windowed) == 0) {
		main_ShutdownEngine();
		return 0;
	}
	if (main_InitRuntime() == 0) {
		main_ShutdownEngine();
		return 0;
	}
	if (main_ShowIntroFlag != 0) {
		main_PlayIntroMovies();
	}
	if (main_CreateGameWindowAndDevice(windowed) == 0) {
		main_ShutdownEngine();
		return 0;
	}
	if (main_OpenEngine() == 0) {
		main_ShutdownEngine();
		return 0;
	}

	do {
		if (main_SkipMenuQuickStartFlag == 0 && server == 0) {
			main_Menue();
			if (main_PendingGfxApply != 0) {
				main_ShutdownSubsystems();
				main_PumpWindowMessages();
				if (main_CreateGameWindowAndDevice(windowed) == 0) {
					main_ShutdownEngine();
					return 0;
				}
				main_PendingGfxApply = 0;
				main_PumpWindowMessages();
			}
		}
		else if (main_SkipMenuQuickStartFlag != 0) {
			CharacterStatRecord r;

			n = 0x38;
			if (main_CmdLineScenario[0] != 0) {
				for (i = 0; i < 0x5f; i++) {
					if (strcmpi(main_CmdLineScenario, txt_TextTable.txt_TextEntries[i + 304]) == 0) {
						n = i;
						break;
					}
				}
			}
			*(int*) &gm_ClientModeFlags = 9;
			d2_NewGameSlots.d2_MenuPlayerSetup[0] = gm_RandomMod(0x5f) + 1;
			d2_NewGameSlots.d2_MenuPlayerSetup[1] = gm_RandomMod(0x5f) + 1;
			d2_NewGameSlots.d2_MenuPlayerSetup[3] = n;
			d2_NewGameSlots.d2_MenuPlayerSetup[2] = 0x12;
			*(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 4) = 0x59a;
			d2_NewGameSlots.d2_MenuPlayerSetup[8] = 0;
			d2_NewGameSlots.d2_MenuPlayerSetup[9] = 1;
			*(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x88) = gm_FindHeadIconIndex("patrizier_MANN2") + 0x639;
			strcpy(d2_NewGameSlots.d2_MenuPlayerSetup + 0xa, "Tobias");
			strcpy(d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a, "Severin");
			r = gm_GetStatRecord(*(unsigned char*) (d2_NewGameSlots.d2_MenuPlayerSetup + 3));
			*(Rec5*) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x50) = *(Rec5*) &r;
			d2_NewGameSlots.d2_MenuPlayerSetup[0x53] = (char) 0xa8;
			d2_NewGameSlots.d2_MenuPlayerSetup[0x50] = 0;
			d2_NewGameSlots.d2_MenuPlayerSetup[0x51] = 0;
			hst_SetHistoryScrollModeFlag(1);
		}
		else {
			*(int*) &gm_ClientModeFlags = 5;
		}
		main_QuitAppFlag = 1;
		if (*(int*) &gm_ClientModeFlags != 0 && main_QuitRequested == 0) {
			do {
				main_RunGameLoop(0);
			} while (main_QuitAppFlag != 0);
		}
		if (main_SkipMenuQuickStartFlag != 0 || server != 0) {
			main_QuitRequested = 1;
		}
		d2_DialogCloseRequested = 0;
		main_FrameLoopDepth = 0;
	} while (main_QuitRequested == 0);

	main_ShutdownEngine();
	if (main_ScreensaverWasActive != 0) {
		main_SetScreensaverActive((void*) 1);
	}
	return 1;
}

APP_RUNTIMERECORDS app_RuntimeRecords;
IO_SAVEREGISTRY io_SaveRegistry;
D2_NEWGAMESLOTS d2_NewGameSlots;
MAIN_CONNENTRIES main_ConnEntries;
char nt_DllPathBuf[260];
