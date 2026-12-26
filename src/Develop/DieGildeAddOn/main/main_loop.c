/* clang-format off */
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/cutscene.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_tables.h"
#include "Develop/DieGildeAddOn/game/hourly_weather.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/tax_slots.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/net/net.h"
#include "Develop/Units/net/nt_connection.h"
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format on */

/* Shared externs not declared by the included headers. */
extern int d2_LoadingScreenFormId;
extern int main_PreloadedSampleBanks[0x80];
extern unsigned int gm_RandomSeed;
extern int d2_GroundplanDirtyFlag;
extern pos14_7f4c00 gm_GameTime;
extern char* d2_SelectedBuilding;
extern int str_empty;
extern int cut_SkipMode;
extern int gm_BookSceneModelId;
extern int d3snd_RainSampleBank;
extern int d3snd_ThunderSampleBank;
extern int d3snd_BookSampleBank;
extern int d3snd_DoorRoomSampleBank;
extern int d3snd_CartSampleBank;
extern int d3snd_FootstepSampleBank;
extern int d3_SkyLayers[6];
extern char d3_FloorFogClampEnabled;
extern char* SonnenstrahlenObjekt;
extern int gm_GameSessionRunning;
extern unsigned char g_85a0a2[];
extern int gm_TurnTickCounter;
extern char gm_SlotTableKindView[];
extern unsigned char gm_ClientModeFlags;
extern int gm_RoundSummaryShown;
extern int he_Event0x85Enabled;
extern unsigned char io_OptHints;
extern signed char gm_SelectedMissionIndex;
extern int cut_PendingCutscenesReady;
extern int d2_InfoPanelFormId;
extern int gm_CachedSeasonIndex;
extern int hst_DueHistoryScrollActive;
extern unsigned char* lpGebaeudePROT;
extern unsigned char* lpGebaeudeINST;
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];
extern int d3_ViewportLeft_2;
extern int d3_ViewportTop_2;
extern int d3_ViewportRight_2;
extern int d3_ViewportBottom_2;
extern Win_1015f40 d2_Windows[0x60];
extern char* d2_CurrentWindow;
extern int g_773d68;
extern int d2_RoundSummaryPendingFlag;
extern int d2_InsideBuildingActive;
extern unsigned short* gm_CityEntity;
extern char d2_MenuPlayerSetup[];
extern int main_NetworkModeGateFlag;
extern unsigned char io_OptDifficultyLevel;
extern int gm_DifficultyLevel;
extern short nt_ServerPort;
extern int main_QuitAppFlag;
extern int main_ExitGameLoopFlag;
extern unsigned int main_PlayerTurnIndex;
extern unsigned char ls_SaveSlotIndex;
extern int main_MultiplayerSyncGateFlag;
extern int gm_BonusStartEnabled;
extern int main_PostInitMenuFlag;
extern int g_7f3a30;
extern int g_7f3a34;
extern int d2_SceneOverlayModalCount;
extern int main_RoundEndRequested;
extern int ai_SysMessageRoundFlag;
extern int cm_SessionQuitEntityId;
extern char nt_LocalSessionInfo[];
extern char main_CitiesDataPath[];
extern char d2_SelectedPlayerName[];
extern char main_GfxPath[];
extern char g_7e254a[];
extern char nt_IniHostName[];
extern float msx_MasterFadeTarget;
extern HWND main_GameWindow;
#ifdef REBREW_GOLD
extern unsigned char msx_AudioVolumeSettings[];
#endif

/* Shared prototypes across functions in this translation unit. */
extern void d2_NoOp(void);
void d2_LoadingScreenTimerCallback(void);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int main_RunFrameLoop(void*, int);
void d2_ClearBackdropResource(void);
void d2_ClearSurface(int);
int sb_LoadSampleBank(char*, int);
void he_TickEventDeals(void);
int d3_AcquireModel(char*, char*);
void d3_ResetSceneContextIndices(void);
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
void gm_KillAllSpieler(void);
void gm_ResetAllEntities(void);
void gm_CleanupObjectEntities(void);
void d3_DestroySnowEffect(int);
void d3_DestroyRain(int);
void d3_DestroySunRayObject(char*);
void d3_ClearAllSceneContexts(void);
void gm_FreeAmbientAnimalSlots(void);
void d2_SetOverlayAnimation(int, int);
int gm_CheckStatLevel(int, int);
int he_RegisterApEvent(int, char*, int, int);
int gm_HasActiveSpecialObject(void*, int);
void cm_RequestChangeBits(int, int, int, int, int);
void gm_BuildDealSummary(int, void*);
int gm_GetBuildingTechEffect(int, int, int);
void* gm_StartFilteredEntitySearch(int, ...);
void* gm_FindNextFilteredEntity(void);
int he_SumEventValuesForSubject(int);
void io_FormatTextBuffer(void*, int, ...);
int gm_GetSeason(int*);
void sv_WaitForNetworkSync(int);
void d2_DestroyScrollPerga(void);
void* cm_RequestSysMessage(int, void*);
void cm_StepCommandQueue(void);
HE_ACTION_RECORD* he_StartHandlungSearch(int, ...);
void cm_SendCopyEntityData(void*);
void cm_SendLogAction(int);
void cm_SendTraceEnd(int);
void cm_RequestMoveCredits(int, int, char, int);
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
int d2_SetFormVisibility(int, int);
void d2_ToggleActionPopupBar(int);
int d2_CreateScrollPerga(void);
void d2_SetForm(int, int);
int d2_GetFormWindow(int, int);
void d2_AddWindowScrollButtons(int, int, int, int, int);
int io_AppendText(char*, ...);
void cm_RequestKillSpieler(int, int);
int he_SumEventCostsForSubject(int);
void d3_ResetWorldSceneState(void);
void d2_UpdateHudVisibility(int);
void d2_RestoreHudPanels(void);
int gm_AccumulateTyped2(void*);
void* gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
void ch_SetVisible(int, int);
int ai_IsEntityTurnActive(void*);
unsigned short gm_RandomMod(int);
int gm_GetEntityMood(void*);
int gm_CalculateGebaeudeValue(void*, int);
int gm_CanEvaluateMaster(void*);
void* evt_FindScriptById(int);
void evt_RequestScriptExit(void*);
void ch_CancelActionQueue(void*);
char* ch_CreateAction(void*, int, ...);
void amt_NotifyLowRankEligibility(void*);
void msx_FadeMasterVolumeIfTrackActive(float, int);
int d2_LoadForm(int, int, const char*);
int gm_CalcBuildingRoundBalance(void*, int, int*);
void he_FreeAction(HE_ACTION*);
void d3_SetNodePosition(char*, int*);
void d3_SetObjectRotation(char*, int*);
void gm_PackGameTime(void*, void*);
int gm_CalcEntityTaxSlots(unsigned short, int*, int);
void sb_PlayVoice(char*, char*, int, int, int, int, int);
void d2_UpdateScrollPerga(void);
int gm_CheckAndCollectEntityDebt(void*, int);
void gm_ResetDynastySlot(int);
void cm_AppendPacketFieldValue(int, int, int, void*);
void cm_RequestChangeAttribute(void);
float gm_CalcActionCompletionTime(int, int*);
void gm_ModifyHealth(int, int);
void gm_UpdateEntityAgingAndTraining(int);
int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestFreeEntity(int);
void cm_SendSetGebBesitzer(int, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
int cm_RequestAssignWorker(int, char, int, int);
void gm_AdjustGebaeudeCondition(char*, int);
unsigned char* gm_FindBuildingOwner(unsigned char*);
unsigned char* ahm_GetWorkshopOwner(unsigned char*);
BUILDING_RECORD* gm_SearchTable67(int);
void gm_HasGuildHall(int);
int gm_CollectBuildingObjectSlots(unsigned char*, void*);
void* sim_StartEntityQueryByType(unsigned char*);
unsigned char* gm_FindBuildingPrimarySlot(unsigned char*);
int init_SpawnBuildingCharacter(int, int, int, int, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int gm_SumQueryEntryValues(int, char);
int gm_GetEntityRelation(int, int);
void main_RunGameLoop(int);
int d3_SelectSceneContext(int, int);
void d2_CenterForm(int, int);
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
int main_ExitToFrameHandler(int);
void gm_ApplyHourlyEntityUpdates(void);
void gm_UpdateOwnerBuildings(unsigned int);
int CheckGameDisc(void);
int ai_PrivilegeAction33AlwaysAllowed(void);
int gm_AlwaysAllowSpecialObjectUse(void);
void main_PlayOutroMovie(void);
int he_DispatchFlaggedEvents(void);
void he_TickApEvents(void);
void ai_SpawnRoundImmigrants(void);
void he_RunDailyActionMaintenance(void);
int gm_RunRoundPostActionsNoop(void);
void cm_BeginCommandSync(void);
void cm_EndCommandSync(void);
int cm_AreQueuedCommandsDone(void);
void* cm_GetCommandResult(int);
int cm_RequestAllocSpieler(int, int, int, short, int, unsigned char, int, int);
void gm_SelectEntityHeadSet(int);
void* gm_AllocMissionJob(int, int, ...);
void srv_InitBuildingTypeTable(void);
void nt_InitBroadcastSocket(int);
void nt_ConnectTcp(int, int);
void cm_ResetCommandQueue(void);
int d2_RunNetLobbySetup(void);
void d2_ShowLoadingScreen(void);
void d2_SetProgressPercent(int, int);
void main_PumpWindowMessages(void);
void gm_InitGameSession(void);
void gm_CreateSetupFamily(void);
void gm_ShutdownGameRuntime(void);
void main_FadeOutToBlack(void);
void main_ShutdownEngine(void);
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
void ls_SaveGame(char*, char*, int);
void d2_LoadCityMapImage(void);
void d2_InitDefaultBookmarks(void);
void d3_RebuildWorldScene(void);
void d3_RebuildSceneQuadtree(void);
void gm_ApplyGameSettings(void);
void d3_SetViewport(float, float, float, float, int, int, int, int, int);
int gm_FindRecordById(int);
void init_LoadObjektScene(int);
void init_LoadGebaeudeScene(int);
void d2_EnterBuildingObjekt(char*, int, char*);
void main_RundenBeginn(void);
void main_InitComMovieState(void);
int PlayVideo(int);
void io_AcquireKeyboard(int);
void io_AcquireMouse(int);
void ShutdownVideo(void);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define d2_ClearBackdropResource d2_NoOp
#endif

#if defined(REBREW_GOLD)
#define d2_LoadingScreenTimerCallback ((TIMER_CALLBACK) d2_NoOp)
#define FADE_BLACK_NAME "BLACK"
#else
#define FADE_BLACK_NAME "BLACK"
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
	p = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, FADE_BLACK_NAME, 0x1e, 1);
	while ((*p & 4) == 0) {
		main_RunFrameLoop(0, flags);
	}
	d2_DestroyForm(d2_LoadingScreenFormId);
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

	memset(main_PreloadedSampleBanks, 0, sizeof(main_PreloadedSampleBanks));
	f = fopen(path, "rt");
	if (f == 0) {
		MessageBoxA(0, "main_PreloadSound(): Could not open sound-definition!", "Error", 0x30);
		return 0;
	}
	slot = main_PreloadedSampleBanks;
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
				if ((int) slot > (int) &main_PreloadedSampleBanks[0x80]) {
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
	for (p = ((int) main_PreloadedSampleBanks); p < ((int) &gm_RandomSeed); p += 4) {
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

	for (entry = (int*) &main_PreloadedSampleBanks; (int) entry < ((int) &main_PreloadedSampleBanks + 0x200); entry++) {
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
	(*(int*) &gm_GameTime) = 2;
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
		d3snd_WindSampleBank = sb_LoadSampleBank("natur\\wind.sbf", 0);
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
	(*(int*) &d2_SelectedBuilding) = 0;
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
	d2_SetMouseTooltip(&str_empty);
	d2_ShowStatusBanner(&str_empty);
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
	for (entry = (int*) &ch_CharacterSlots; (int) entry < ((int) &ch_CharacterSlots + 0xc00); entry++) {
		if (*entry != 0) {
			ch_DestroyCharacter((char*) *entry);
		}
	}
	if (gm_HourlyWeatherSlots.snow_effect != 0) {
		d3_DestroySnowEffect(gm_HourlyWeatherSlots.snow_effect);
		gm_HourlyWeatherSlots.snow_effect = 0;
	}
	if (gm_HourlyWeatherSlots.rain_effect != 0) {
		d3_DestroyRain(gm_HourlyWeatherSlots.rain_effect);
		gm_HourlyWeatherSlots.rain_effect = 0;
	}
	if (d3_ActiveSky != 0) {
		int ctx = d3_ActiveSky;
		for (entry = d3_SkyLayers; (int) entry < (int) (d3_SkyLayers + 6); entry++) {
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
	d2_SelectedBuilding = 0;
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

	bufA[0] = *(char*) &str_empty;
	for (i = 1; i < 0x100; i++) {
		bufA[i] = 0;
	}
	nt_FormatPacketStats();
	nt_ResetPacketStats();
	sprintf(bufA, "main_RundenBeginn(): init round no %i", *&gm_TurnTickCounter);
	slot2 = (char*) &gm_SlotTableKindView;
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
	} while ((int) slot2 < (int) &g_85a0a2);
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

#define SLOTPTR(k) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(k)])
#define SLOT4(k) (*(int*) (SLOTPTR(k) + 4))
#define ENTTYPE(t) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(t)].category)
#define ENTCLASS(t) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(t)].level)
#define OBJBYTE (*(unsigned char*) objekt)

#if defined(REBREW_GOLD)
#define TURN_CALLBACK ((void*) gm_BeginPlayerTurn)
#define TURN_PAUSED_CALLBACK ((void*) gm_AdvanceGameClock)
#define TURN_TRACE_NAME ((int) "renovieren")
#define TURN_ACCEPT_ACTION 0
#define TURN_WINDOW_STRIDE 0x3c4
#define TURN_SUMMARY_BYTES 0x220
#define ADDR_10161B4 ((int) d2_Windows + 0x264)
#else
#define TURN_CALLBACK ((void*) gm_BeginPlayerTurn)
#define TURN_PAUSED_CALLBACK ((void*) gm_AdvanceGameClock)
#define TURN_TRACE_NAME ((int) "renovieren")
#define TURN_ACCEPT_ACTION 2
#define TURN_WINDOW_STRIDE 972
#define TURN_SUMMARY_BYTES 0x220
#define ADDR_10161B4 ((int) d2_Windows + 0x274)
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
	unsigned char zusammenfassung[TURN_SUMMARY_BYTES];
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
	gm_GetSeason((int*) &gm_GameTime);
	uhr_pos.clock.a = gm_GameTime.a;
	uhr_pos.clock.b = gm_GameTime.b;
	uhr_pos.clock.c = gm_GameTime.c;
	uhr_pos.clock.d = gm_GameTime.d;
	if ((gm_ClientModeFlags & 4) && (gm_TurnTickCounter > 1)) {
		uhr_pos.clock.a++;
	}
	saison = gm_QuerySeason((int*) &uhr_pos);
	ahm_DealPlayerPrototypes();
	lokaler_spieler->f_58 = 0.5f;
	lokaler_spieler->f_5c = 1.0f;
	lokaler_spieler->f_60 = 1.0f;

	if (cut_PendingCutscenesReady != 0) {
		d2_DirtyMinX = 0;
		d2_DirtyMaxX = d2_ViewportWidth;
		d2_DirtyMaxY = 0;
		d2_DirtyMinY = d2_ScreenHeight;
		if (gm_RoundSummaryShown == 0) {
			fade_overlay = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0, 1);
			while (!(*(unsigned char*) fade_overlay & 4)) {
				main_RunFrameLoop(0, 0x24087);
			}
			d2_SetBackdropResource(0x79d);
			d2_ReleaseOverlaySprite(fade_overlay);
			d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 0xa);
		}
	}
	if (gm_ClientModeFlags & 4) {
		sv_WaitForNetworkSync(0x24087);
	}

	gm_BuildDealSummary((*(int*) &gm_LocalPlayerSlot) & 0xffff, zusammenfassung);
	gm_UpdateDaylightSchedule((int) &uhr_pos);
	gm_CachedSeasonIndex = gm_QuerySeason((int*) &uhr_pos);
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
	tb_SetCallbackPaused((TIMER_CALLBACK) TURN_PAUSED_CALLBACK, 1);

	if ((gm_ClientModeFlags & 0x80) == 0) {
		if (he_StartHandlungSearch(1, 0, 0x66) == 0) {
			Ev ereignisse[2];

			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
			ereignisse[0].year = gm_GameTime.a;
			ereignisse[0].id = 0x66;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_GameTime.b;
			ereignisse[0].day = gm_GameTime.c;
			ereignisse[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
		if (he_StartHandlungSearch(1, 0, 0x70) == 0) {
			Ev ereignisse[2];

			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
			ereignisse[0].year = gm_GameTime.a;
			ereignisse[0].id = 0x70;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_GameTime.b;
			ereignisse[0].day = gm_GameTime.c;
			ereignisse[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
		if (he_StartHandlungSearch(1, 0, 0x68) == 0) {
			Ev ereignisse[2];

			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
			ereignisse[0].year = gm_GameTime.a;
			ereignisse[0].id = 0x68;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_GameTime.b;
			ereignisse[0].day = gm_GameTime.c;
			ereignisse[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
	}
	if (he_Event0x85Enabled != 0) {
		if (he_StartHandlungSearch(1, 0, 0x85) == 0) {
			Ev ereignisse[2];

			memset(ereignisse, 0, sizeof(ereignisse));
			ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
			ereignisse[0].year = gm_GameTime.a;
			ereignisse[0].id = 0x85;
			ereignisse[0].kind = -1;
			ereignisse[0].visible = 1;
			ereignisse[0].mon = gm_GameTime.b;
			ereignisse[0].day = gm_GameTime.c;
			ereignisse[0].wd = gm_GameTime.d;
			cm_SendCopyEntityData(&ereignisse[0]);
		}
	}
	if (he_StartHandlungSearch(1, 0, 0x7c) == 0) {
		Ev ereignisse[2];

		memset(ereignisse, 0, sizeof(ereignisse));
		ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
		ereignisse[0].year = gm_GameTime.a;
		ereignisse[0].id = 0x7c;
		ereignisse[0].kind = -1;
		ereignisse[0].visible = 1;
		ereignisse[0].mon = gm_GameTime.b;
		ereignisse[0].day = gm_GameTime.c;
		ereignisse[0].wd = gm_GameTime.d;
		cm_SendCopyEntityData(&ereignisse[0]);
	}
	if (he_StartHandlungSearch(1, 0, 0x93) == 0) {
		Ev ereignisse[2];

		memset(ereignisse, 0, sizeof(ereignisse));
		ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
		ereignisse[0].year = gm_GameTime.a;
		ereignisse[0].id = 0x93;
		ereignisse[0].kind = -1;
		ereignisse[0].visible = 1;
		ereignisse[0].mon = gm_GameTime.b;
		ereignisse[0].day = gm_GameTime.c;
		ereignisse[0].wd = gm_GameTime.d;
		cm_SendCopyEntityData(&ereignisse[0]);
	}
	if (he_StartHandlungSearch(1, 0, 0x84) == 0 && io_OptHints != 0) {
		Ev ereignisse[2];

		memset(ereignisse, 0, sizeof(ereignisse));
		ereignisse[0].entity_id_feld = SLOT4((*(int*) &gm_LocalPlayerSlot) & 0xffff);
		ereignisse[0].year = gm_GameTime.a;
		ereignisse[0].id = 0x84;
		ereignisse[0].kind = -1;
		ereignisse[0].visible = 1;
		ereignisse[0].mon = gm_GameTime.b;
		ereignisse[0].day = gm_GameTime.c;
		ereignisse[0].wd = gm_GameTime.d;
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
		*(int*) (ADDR_10161B4 + d2_GetFormWindow(breite, 1) * TURN_WINDOW_STRIDE) = 0x18;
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
		while (main_RunFrameLoop(TURN_CALLBACK, 0x24087) != 0) {
			if (d2_DialogButtonAction == TURN_ACCEPT_ACTION || io_LastKeyScancode == 0x1c) {
				d2_DialogCloseRequested = 1;
			}
		}
		fade_overlay = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x1e, 1);
		while (!(*(unsigned char*) fade_overlay & 4)) {
			main_RunFrameLoop(0, main_LoopFlags | 0x80);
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
	d2_DirtyMinX = d3_ViewportRight_2;
	d2_DirtyMaxX = d3_ViewportLeft_2;
	d2_DirtyMaxY = d3_ViewportTop_2;
	d2_DirtyMinY = d3_ViewportBottom_2;
	d3_ResetWorldSceneState();
	d2_UpdateHudVisibility(1);
	d2_RestoreHudPanels();
	if (cut_PendingCutscenesReady != 0) {
		if (fade_overlay != 0) {
			d2_ReleaseOverlaySprite(fade_overlay);
		}
		d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 0xa);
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
			ereignisse[0].year = gm_GameTime.a;
			ereignisse[0].mon = gm_GameTime.b;
			ereignisse[0].day = gm_GameTime.c;
			ereignisse[0].wd = gm_GameTime.d;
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
					ch_SetVisible(entity_id_feld, 1);
				}
				else {
					ch_SetVisible(entity_id_feld, 0);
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
#if defined(REBREW_GOLD)
		kandidat = -1;
		alters_bits = -1;
#endif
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

	o = (Office*) (lpGebaeudePROT + p->office * sizeof(Office));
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
		if (st[4] + st[5] != 0) {
			io_AppendText((char*) 0x203c, st[4] + st[5]);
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
	while (main_RunFrameLoop(d2_ShowGebaeudeRoundBalance, 0x24087) != 0) {
		if (io_RightButtonReleased != 0) {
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
		if (((struct house*) gm_EntitySlotTable)[i].type == 6 && ((struct house*) gm_EntitySlotTable)[i].active != 0) {
			found = i;
			break;
		}
	}
	if (found == 0xffff) {
		main_ExitGameLoopFlag = 1;
		return;
	}
	if (((struct house*) gm_EntitySlotTable)[idx].type == 6 && ((struct house*) gm_EntitySlotTable)[idx].active == 0) {
		h = &((struct house*) gm_EntitySlotTable)[idx];
		for (j = 0; j < 1024; j++) {
			u = &he_ActionSlots[j];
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
			strcpy(h->name, txt_TextEntries[679 + gm_RandomMod(0xbf)]);
		}
		else {
			strcpy(h->name, txt_TextEntries[TXT_FEMALE_NAMES + gm_RandomMod(0x70)]);
		}
		h->serial = g_773d68;
		memset(h->slots, 0xff, sizeof(h->slots));
		g_773d68++;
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
#define SUMMARY_GAME_TIME ((char*) &gm_CurrentYear)
static char str_RollenKurz_s_01[] = "RollenKurz_s_01";
#define SUMMARY_ENTITY_ID_FIELD (gm_EntitySlotTable + 4)
#define SUMMARY_BLACK "BLACK"
#define SUMMARY_VOICE str_RollenKurz_s_01
#define SUMMARY_WINDOW_STRIDE 0x3c4
#define SUMMARY_SCROLL_FIELD ((int) d2_Windows + 0x264)
#define SUMMARY_ACCEPT_ACTION 0
#define SUMMARY_TAX_FORMAT "$L%s %i%%:$R-%T$A"
#else
#define SUMMARY_BLACK "BLACK"
#define SUMMARY_VOICE "RollenKurz_s_01"
#define SUMMARY_WINDOW_STRIDE 0x3cc
#define SUMMARY_ACCEPT_ACTION 2
#define SUMMARY_GAME_TIME ((char*) &gm_GameTime)
#define SUMMARY_ENTITY_ID_FIELD gm_EntityIdField
#define SUMMARY_TAX_FORMAT ((int) "$L%s %i%%:$R-%T$A")
#if defined(REBREW_GOLDDETL)
#define SUMMARY_SCROLL_FIELD ((int) d2_Windows + 0x274)
#else
#define SUMMARY_SCROLL_FIELD ((int) d2_Windows + 0x274)
#endif
#endif
#define SUMMARY_INCOME_A ((int) (gm_EntitySlotTable + 0x1a4))
#define SUMMARY_INCOME_B ((int) (gm_EntitySlotTable + 0x1a0))
#define SUMMARY_RECEIVED ((int) (gm_EntitySlotTable + 0x19c))
#define SUMMARY_PAID ((int) (gm_EntitySlotTable + 0x198))
#define SUMMARY_TITLE_A ((int) (gm_EntitySlotTable + 0x166))
#define SUMMARY_GENDER ((int) (gm_EntitySlotTable + 0x09))
#define ADDR_7F4E09 ((int) (gm_EntitySlotTable + 0x169))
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
	*(int*) (char*) &d2_InsideBuildingActive = 0;
	if (cut_PendingCutscenesReady != 0) {
		win = (unsigned char*) d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, SUMMARY_BLACK, 0x1e, 1);
		g1f4 = (int) win;
		while ((*win & 4) == 0) {
			main_RunFrameLoop(0, main_LoopFlags);
			win = (unsigned char*) g1f4;
		}
	}

	sel = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(
		&gm_EntitySlotTable[(((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c]
	);
	k = (((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c;
	sel->f_3c += *(int*) (k + SUMMARY_INCOME_B) + *(int*) (k + SUMMARY_INCOME_A);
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
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, SUMMARY_BLACK, 0x1e, 10);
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
	if (*(char*) (k + SUMMARY_TITLE_A) != 0 || *(char*) (k + ADDR_7F4E09) != 0) {
		amt_ProcessPrivilegeIncome(((*(int*) &gm_LocalPlayerSlot)), 0, priv);
		k = (((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c;
		h1f0 = (*(char*) (k + SUMMARY_GENDER) != 0 ? 0x28 : 0) + 0x253;
		if (*(unsigned char*) (k + SUMMARY_TITLE_A) != 0) {
			io_AppendText((char*) (0x2049), *(unsigned char*) (k + SUMMARY_TITLE_A) + h1f0, priv[1]);
		}
		if (*(unsigned char*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + ADDR_7F4E09) !=
			0) {
			io_AppendText(
				(char*) (0x2049),
				*(unsigned char*) ((((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c + ADDR_7F4E09) +
					h1f0,
				priv[2]
			);
		}
		k = priv[1] + priv[2];
		d1f8 += k;
		c1fc += k;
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
	n = gm_AccumulateTyped2(&gm_EntitySlotTable[(((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c]);
	io_AppendText((char*) (0x2029), ((n - e1ec) - f1e8) - owed);
	d2_ToggleActionPopupBar(0xffff);
	d2_ClearSurface(d2_ScreenSurface);
	d2_SetBackdropResource(0x79d);
	gm_RoundSummaryShown = 1;
	d2_DirtyMinX = 0;
	d2_DirtyMaxX = d2_ViewportWidth;
	d2_DirtyMaxY = 0;
	d2_DirtyMinY = d2_ScreenHeight;
	d2_SetForm(dlg, 1);
	k = d2_CurrentWindowId;
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x7d));
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, k, 0x767);
	*(int*) (k * SUMMARY_WINDOW_STRIDE + SUMMARY_SCROLL_FIELD) = 0x18;
	sb_PlayVoice(0, SUMMARY_VOICE, 1, 0x3f, 0x7f, 0, 0);
	i = main_RunFrameLoop((void*) d2_RunRoundSummaryDialog, 0x24087);
	while (i != 0) {
		d2_UpdateScrollPerga();
		if (d2_DialogButtonAction == SUMMARY_ACCEPT_ACTION || io_LastKeyScancode == 0x1c) {
			d2_DialogCloseRequested = 1;
		}
		i = main_RunFrameLoop((void*) d2_RunRoundSummaryDialog, 0x24087);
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
		gm_EntitySlotTable + (((unsigned short) (*(int*) &gm_LocalPlayerSlot)) & 0xffff) * 0x21c,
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

	if ((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].entity_type) != 6 &&
		(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].entity_type) != 7 &&
		(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].entity_type) < 10) {
		int one;

		e = ((Entity*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index]);
		one = 1;
		if ((*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].ptr_16c) != 0 ||
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].entity_type) == 5 ||
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].entity_type) == 1 ||
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].entity_type) == 2 ||
			(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].entity_type) == 4) {
			cm_BeginPacketFieldDelta((char*) e, e->id);
			cm_AppendPacketFieldValue(4, 1, 0x174, &one);
			cm_RequestChangeAttribute();
		}
		if ((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].stat_category) != 0) {
			step = gm_GetOppositeStatIndex((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].stat_category));
			busy = (int) he_StartHandlungSearch(2, 2, e->slot, 0, 0x24);
			e->busy++;
			grade = gm_CalcActionCompletionTime(index, info);
			e->busy--;
			if (busy == 0 && step != 0 && step < 6 && grade >= 1.0 &&
				(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].value_194) >= 0) {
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
		(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].entity_type) == 6 ||
		(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index].entity_type) == 7
	) {
		int flag;

		e = ((Entity*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index]);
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
	for (cursor = &((struct s_7f4ca0*) gm_EntitySlotTable)[0].kind;
		 (int) cursor < (int) &((struct s_7f4ca0*) gm_EntitySlotTable)[768].kind;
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
				cm_AppendPacketFieldValue(1, 1, cursor - cm_PacketDeltaBase + 0x1af, &flag_val);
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
	rec = lpGebaeudeINST;
	do {
		if (*rec != 0 && *(unsigned short*) (rec + 0x27) == (unsigned short) arg) {
			OwnerMsg msg_a;
			OwnerMsg msg_b;

			def = ((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*rec]);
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
							((i * 3) << 2) - (int) cm_PacketDeltaBase + (int) rec + 0x71,
							&null_wert
						);
					}
					cm_SendSetAttribute();
					anzahl++;
					if (((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_state != 6 &&
						((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_state != 7) {
						if (gm_AccumulateTyped2((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff]) <
							160000) {
							anzahl++;
							cm_RequestMoveCredits(
								*&((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id,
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
								((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*rec])[0x223]
							);
						}
						else if ((obj[0x1b4] & 1) == 0) {
							FLAGS_1B4 buf_vier;

							buf_vier = *(FLAGS_1B4*) (obj + 0x1b4);
							buf_vier.a |= 1;
							cm_BeginPacketFieldDelta((char*) obj, *(int*) (obj + 4));
							cm_AppendPacketFieldDelta(4, 1, (int) obj - (int) cm_PacketDeltaBase + 0x1b4, &buf_vier);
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
							cm_AppendPacketFieldDelta(1, 1, (int) obj - (int) cm_PacketDeltaBase + 0x37, &steuer_byte);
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
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_state == 0xd ||
				((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_state == 0 ||
				*&((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id == -1) {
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
						if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].home_building_ptr == (char*) rec) {
							memset(&msg_a, 0, sizeof(msg_a));
							msg_a.type = 0x31;
							msg_a.who = *(int*) (gm_CityEntity + 2);
							msg_a.fc = *(int*) (rec + 1);
							msg_a.f36 = 1;
							msg_a.t = gm_GameTime;
							msg_a.f58 = ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id;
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

	wert_v = gm_GetItemGuild(*&((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].stat_category);
	if (wert_v >= 2 && wert_v <= 5) {
		gm_HasGuildHall(wert_v);
	}
	p = gm_StartFilteredEntitySearch(1, 6);
	while (p != 0) {
		if (p->slot_index.u16 == (unsigned short) arg) {
			kachel = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)]);
			if (*(((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->type.u8])) == 0x1e) {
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
								tile2 = ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_2]);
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
										((ENTITY_RECORD*) gm_EntitySlotTable)[slots.workers[wert_a][j]].entity_id,
										((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id,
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
										((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id,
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
											msg_c.who = ((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id;
											msg_c.fc = p->entity_id.s32;
											msg_c.t = gm_GameTime;
											msg_c.f36 = 1;
											msg_c.f58 = ((ENTITY_SLOT*) tile2)->entity_id.s32;
											gm_AddTime(&msg_c.t, (gm_RandomMod(6) & 0xffff) + 4, 0, 0);
											cm_SendCopyEntityData(&msg_c);
											anzahl++;
										}
										else {
											memset(&msg_b, 0, sizeof(msg_b));
											msg_b.type = 0x34;
											msg_b.who = ((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id;
											msg_b.fc = p->entity_id.s32;
											msg_b.t = gm_GameTime;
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
												(int) tile2 - (int) cm_PacketDeltaBase + 0x82,
												&neu
											);
										}
										neu = (int) ((double) tile2[0x83] * 0.9 + 0.5);
										if (tile2[0x83] > 42.0f) {
											cm_AppendPacketFieldDelta(
												1,
												1,
												(int) tile2 - (int) cm_PacketDeltaBase + 0x83,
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

						besitzer = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)]);
						lohn_drei =
							(gm_GetTypeWageBase((unsigned char*) besitzer, p->type.u8, -1, 0) *
							 ((double) p->wage_percent * 0.01));
						entity_id_2 = slots.other[j];
						if (entity_id_2 != 0xffff) {
							tile2 = ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_2]);
							cm_RequestTransferCurrencyNoKill(
								((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_2].entity_id,
								((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id,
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
							*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)]) + 4),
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
							*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)]) + 4),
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

#if defined(REBREW_GOLDDETL)
/* The German round check calls the return-one body at 0x529e60. */
#define gm_CheckRoundDisc ai_PrivilegeAction33AlwaysAllowed
#else
#define gm_CheckRoundDisc CheckGameDisc
#endif

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define CheckGameDisc gm_AlwaysAllowSpecialObjectUse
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
		srv_FormatStatEntity(&((ENTITY_RECORD*) gm_EntitySlotTable)[loopStat]);
		*(unsigned int*) &((ENTITY_RECORD*) gm_EntitySlotTable)[loopStat].unk_198[0x30] &= 0xe0874703;
		((ENTITY_RECORD*) gm_EntitySlotTable)[loopStat].entity_flags &= 0x3d31ffc7;
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[loopStat].entity_state == 6) {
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
			*&main_LoopFlags = 0x24087;
			io_FormatTextBuffer(messageText, 0x79);
			if (!d2_ShowModalMessageBox(messageText, 1)) {
				main_ExitGameLoopFlag = 1;
				main_ExitToFrameHandler((int) main_RunGameLoop);
				return;
			}
			d2_RenderAndPresentFrame();
			Sleep(1000);
			loopStat = gm_CheckRoundDisc();
		}
	}
	*&main_LoopFlags = 0x24087;
	if (gm_ClientModeFlags & 4) {
		sv_WaitForNetworkSync(0x24087);
	}
	cut_ResetEventSlots(0);
	if (cut_RunPendingCutscenes(tmpIdx) && cut_PendingCutscenesReady) {
#if defined(REBREW_GOLD)
		d2_DirtyMinX = 0;
		d2_DirtyMaxX = d2_ViewportWidth;
		d2_DirtyMaxY = 0;
		d2_DirtyMinY = d2_ScreenHeight;
#else
		d2_DirtyMinX = 0;
		d2_DirtyMaxX = d2_ViewportWidth;
		d2_DirtyMaxY = 0;
		d2_DirtyMinY = d2_ScreenHeight;
#endif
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
		gm_PackGameTime(&gm_CurrentYear, timeBuf);
#else
		gm_PackGameTime(&gm_GameTime, timeBuf);
#endif
		d2_SetForm(tmpVal, 0);
		d2_DestroyForm(tmpVal);
	}
	bldPtr = gm_StartFilteredEntitySearch(1, 6);
	while (bldPtr) {
		proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[bldPtr->type.u8];
		if (bldPtr->type.u8 == 0x1e) {
			tmpIdx = init_AllocateGebaeudeSceneSlot((unsigned char*) bldPtr);
			if (tmpIdx != -1) {
				tmpVal = d3_CurrentContextIndex;
				d3_SelectSceneContext(
					(int) *(char*) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[bldPtr->type.u8].category +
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
		entPtr = (char*) ((int) &gm_EntityIdField + 0x4);
		do {
			if (*(unsigned short*) &entPtr[-8] != 0xffff && *entPtr) {
				gm_UpdateOwnerBuildings(tmpIdx);
			}
			entPtr = &entPtr[0x21c];
			tmpIdx += 1;
		} while ((int) entPtr < ((int) &gm_EntitySlotTableEnd + 0x4));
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
		ptr = (unsigned int*) &gm_EntityIdField;
		do {
			cm_RequestCopyEntityData(0xffffffff, *ptr, 0, 3);
			ptr = &ptr[0x87];
		} while ((int) ptr < (int) &gm_EntitySlotTableEnd);
		cm_RequestCopyEntityData(0xffffffff, 0xffffffff, 0, 4);
		gm_ReplenishOfficeCandidates();
	}
	else {
		gm_AdvanceRoundCounters(2);
	}
	ptr = (unsigned int*) ((int) &gm_EntityIdField + 0x1e8);
	do {
		*ptr = 0;
		ptr = &ptr[0x87];
	} while ((int) ptr < ((int) &gm_EntitySlotTableEnd + 0x1e8));
	if (cut_PendingCutscenesReady) {
		if (gm_RoundSkipPromptFlag && !(gm_ClientModeFlags & 4)) {
			tmpVal = d2_CreateScrollPerga();
			d2_SetForm(tmpVal, 2);
			io_AppendText((char*) (0x7d));
			d2_SetForm(tmpVal, 1);
			io_AppendText((char*) (0x1ba0), *(int*) &gm_LocalPlayerSlot & 0xffff, *(int*) &gm_LocalPlayerSlot & 0xffff);
			d3snd_QueueSound(0xfffffff9, 0, "FanfarePositivHeldenhaftLang", 0xffffffff, 0);
			tmpIdx = main_RunFrameLoop((void*) gm_RunRoundUpdate, 0x66087);
			while (tmpIdx) {
#if defined(REBREW_GOLD)
				if (*&d2_DialogButtonAction == 0) {
					d2_DialogCloseRequested = 1;
				}
#else
				if (*&d2_DialogButtonAction == 2) {
					d2_DialogCloseRequested = 1;
				}
#endif
				tmpIdx = main_RunFrameLoop((void*) gm_RunRoundUpdate, 0x66087);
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

#if defined(REBREW_GOLD)
#undef CheckGameDisc
#endif

/* ADDRESS: GOLDTL 0x005435d0 */
/* ADDRESS: GOLDDETL 0x005be140 */
int CheckGameDisc(void)
{
	return 1;
}

#if defined(REBREW_GOLDDETL)
int d3_HandleEventNone(void)
{
	return 1;
}
#endif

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
} Figure;

/* ADDRESS: GOLDDETL 0x00529e70 */
/* ADDRESS: GOLDDE 0x0053b840 */
void gm_CreateSetupFamily(void)
{
	Figure* p;
	Figure* spouse;
	Figure* child;
	int h;
	int i;

#ifdef REBREW_GOLD
	gm_ClearMissionJobs();
#else
	gm_ClearMissionTable();
#endif
	if ((*(Setup*) d2_MenuPlayerSetup).enabled == 0) {
		return;
	}
	cm_BeginCommandSync();
	h = cm_SendAllocClientSpieler(
		-1,
		-1,
		0x10,
		(*(Setup*) d2_MenuPlayerSetup).look,
		(*(Setup*) d2_MenuPlayerSetup).face,
		(*(Setup*) d2_MenuPlayerSetup).hair,
		(*(Setup*) d2_MenuPlayerSetup).body,
		(*(Setup*) d2_MenuPlayerSetup).name,
		(*(Setup*) d2_MenuPlayerSetup).family
	);
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
	p = cm_GetCommandResult(h);
	cm_BeginCommandSync();
	h = cm_RequestAllocSpieler(9, -1, -1, gm_RandomMod(4) + 0x20, -1, (*(Setup*) d2_MenuPlayerSetup).child_look, 0, 1);
	i = cm_RequestAllocSpieler(9, -1, -1, gm_RandomMod(4) + 0x20, -1, (*(Setup*) d2_MenuPlayerSetup).spouse_look, 0, 0);
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
	child = cm_GetCommandResult(h);
	spouse = cm_GetCommandResult(i);
	strncpy(spouse->family, (*(Setup*) d2_MenuPlayerSetup).family, 0x10);
	child->look = p->look;
	child->home = p->home;
	child->parent = p->id;
	strcpy(child->name, txt_TextEntries[TXT_FEMALE_NAMES + gm_RandomMod(0x70)]);
	gm_SelectEntityHeadSet(child->slot);
	spouse->look = p->look;
	spouse->home = p->home;
	spouse->parent = p->id;
	strcpy(spouse->name, txt_TextEntries[679 + gm_RandomMod(0xbf)]);
	gm_SelectEntityHeadSet(spouse->slot);
	child->spouse = spouse->id;
	spouse->spouse = child->id;
	p->partner = spouse->id;
	p->child = child->id;
	child->parent = p->id;
	spouse->parent = p->id;
	strcpy(p->motto, (*(Setup*) d2_MenuPlayerSetup).motto);
	p->emblem = (*(Setup*) d2_MenuPlayerSetup).emblem;
	cm_RequestCopyEntityData(p->id, spouse->id, 0x7f, 0);
	cm_RequestCopyEntityData(spouse->id, p->id, 0x7f, 0);
	cm_RequestCopyEntityData(p->id, child->id, 0x7f, 0);
	cm_RequestCopyEntityData(child->id, p->id, 0x7f, 0);
	cm_RequestCopyEntityData(spouse->id, child->id, 0x7f, 0);
	cm_RequestCopyEntityData(child->id, spouse->id, 0x7f, 0);
	cm_RequestMoveCredits(spouse->id, -1, (*(char*) &gm_ActiveTownIndex), (gm_RandomMod(0x200) + 0x1f4) << 5);
	cm_RequestMoveCredits(child->id, -1, (*(char*) &gm_ActiveTownIndex), (gm_RandomMod(0x200) + 0x1f4) << 5);
	if (gm_SelectedMissionIndex > -1) {
		gm_AllocMissionJob(p->id, (*(Setup*) d2_MenuPlayerSetup).dynasty, 0);
	}
	for (i = 0; i < 5; i++) {
		p->skills[i] = (*(Setup*) d2_MenuPlayerSetup).skills[i];
	}
}

#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
#define str_player_left_terminated "$3AEin Spieler hat die Partie verlassen. Das Spiel wurde beendet...$2A%ia[Okay]"
#else
#define str_player_left_terminated "$3AA player has left the game. The game was terminated...          $2A%ia[Okay]"
#endif
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
#define str_network_error_terminated "$3AEs trat ein Netzwerkfehler auf! Das Spiel wurde beendet...$2A%ia[Okay]"
#else
#define str_network_error_terminated "$3AA network error has occured! The game was terminated......$2A%ia[Okay]"
#endif
#if defined(REBREW_GOLDDETL)
/* The German disc check calls the return-one body at 0x529e60. */
#define main_CheckDisc ai_PrivilegeAction33AlwaysAllowed
#elif defined(REBREW_GOLD)
#define main_CheckDisc gm_AlwaysAllowSpecialObjectUse
#else
#define main_CheckDisc CheckGameDisc
#endif

/* Rectangle-plus-handle records exchanged with the town view. */
typedef struct {
	int x;
	int y;
	int w;
	short h;
} SyncRect;

#define LOOP_CREDIT_END ((int) (gm_SlotTableKindView + 0x65400))
#define LOOP_FRAME_CALLBACK ((int) main_RunGameLoop)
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
	nt_ServerDllHandle = 0;
	if (gm_ClientModeFlags & 4) {
		h = -1;
		hst_SetHistoryScrollModeFlag(0);
		if (gm_ClientModeFlags & 0x10) {
			if (main_CheckDisc() != 1) {
				int r;

				n = 0x24087;
				do {
					main_LoopFlags = n;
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
			nt_ServerDllHandle = (int) LoadLibraryA(nt_ServerDllPath);
			if (nt_ServerDllHandle == 0) {
				main_LoopFlags = 0x66087;
				d2_ShowModalMessageBox((void*) txt_TextEntries[7339], 0x100);
				main_QuitAppFlag = 0;
				main_ExitGameLoopFlag = 1;
				return;
			}
			h = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
			d2_CenterDialogWindows(h);
			io_AppendText((char*) (0x3ff6));
			main_RunFrameLoop(0, 0x24087);
			proc = GetProcAddress((void*) nt_ServerDllHandle, "Init");
			if (proc == 0) {
				FreeLibrary((void*) nt_ServerDllHandle);
				nt_ServerDllHandle = 0;
				main_LoopFlags = 0x66087;
				d2_DestroyForm(h);
				d2_ShowModalMessageBox((void*) txt_TextEntries[7339], 0x100);
				main_QuitAppFlag ^= main_QuitAppFlag;
				main_ExitGameLoopFlag = 1;
				return;
			}
			if (((int (*)(int)) proc)((int) nt_LocalSessionInfo) == 0) {
				FreeLibrary((void*) nt_ServerDllHandle);
				if (!(0)) {
					nt_ServerDllHandle = 0;
				}
				main_LoopFlags = 0x66087;
				d2_DestroyForm(h);
				d2_ShowModalMessageBox((void*) txt_TextEntries[7339], 0x100);
				main_QuitAppFlag = 0;
				main_ExitGameLoopFlag = 1;
				return;
			}
			Sleep(0x9c4);
			nt_InitBroadcastSocket(0x3039);
			gm_GameSessionRunning = 1;
		}
		nt_ConnectTcp((int) nt_IniHostName, *(int*) &nt_ServerPort);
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
				main_LoopFlags = n;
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
			if (nt_ServerDllHandle != 0) {
				Sleep(1000);
				FreeLibrary((void*) nt_ServerDllHandle);
				nt_ServerDllHandle = 0;
			}
			main_QuitAppFlag &= 0;
			main_ExitGameLoopFlag = 1;
			return;
		}
	}
	d2_SuppressOverlay = 1;
	{
		d2_ShowLoadingScreen();
		d2_SetForm(d2_LoadingScreenFormId, 1);
	}
	if (gm_ClientModeFlags & 4) {
		d2_SetProgressPercent((int) txt_TextEntries[7341], 5);
	}
	else {
		d2_SetProgressPercent((int) txt_TextEntries[109], 5);
	}
	main_PumpWindowMessages();
	d2_SetProgressPercent((int) txt_TextEntries[108], 5);
	gm_InitGameSession();
	if ((gm_ClientModeFlags & 1) && (main_NetworkModeGateFlag != 0)) {
		gm_CreateSetupFamily();
	}
	d2_SetProgressPercent(0, 10);
	if (gm_ClientModeFlags & 0x41) {
		if (!(gm_ClientModeFlags & 4)) {
			sprintf(name, "%s/%s.cty", main_CitiesDataPath, d2_SelectedPlayerName);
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
					ls_LoadNetworkGame(g_7e254a);
				}
				else {
					ls_StartNetworkGame(ls_NetworkSavePath);
				}
				gm_DifficultyLevel = 2;
			}
			else {
				d2_ShowModalMessageBox((void*) txt_TextEntries[7340], 0);
				gm_ShutdownGameRuntime();
				main_FadeOutToBlack();
				return;
			}
		}
	}
	else if (gm_ClientModeFlags & 0x40) {
		gm_DifficultyLevel = 2;
		if (nt_ClientSocket != -1) {
			ls_LoadNetworkGame(ls_NetworkSavePath);
		}
		else {
			d2_ShowModalMessageBox((void*) txt_TextEntries[7340], 0);
			gm_ShutdownGameRuntime();
			main_FadeOutToBlack();
			return;
		}
	}
	else if (gm_ClientModeFlags & 2) {
		gm_DifficultyLevel = io_OptDifficultyLevel;
		if (((int (*)(char*, int)) ls_LoadSavegame)(ls_NetworkSavePath, 1) == 0) {
			main_LoopFlags = 0x46086;
			d2_ShowModalMessageBox((void*) txt_TextEntries[7364], 0);
			main_ExitGameLoopFlag = 1;
			gm_ShutdownGameRuntime();
			main_FadeOutToBlack();
			return;
		}
		gm_UpdateDaylightSchedule((int) &gm_GameTime);
		gm_CachedSeasonIndex = gm_QuerySeason((int*) &gm_GameTime);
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
			p = ((int) gm_SlotTableKindView);
			do {
				if ((*(char*) (p + 6) != 0) && ((*(char*) p == 6) || (*(char*) p == 7))) {
					c = ((int (*)(int, unsigned char)) &gm_ConvertUnitsToAmount)(n, gm_ActiveTownIndex);
					((
						void (*)(int, int, unsigned char, int)
					) &cm_RequestMoveCredits)(*(int*) (p + 2), -1, gm_ActiveTownIndex, c);
				}
				p += 0x21c;
			} while (!(p >= LOOP_CREDIT_END));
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
		*(int*) &d3_ViewportZNear,
		*(int*) &d3_ViewportZFar,
		*(int*) &d3_ProjectionDist,
		d2_ViewportWidth,
		d2_ScreenHeight
	);
	if (gm_ClientModeFlags & 2) {
		gm_UpdateWeatherAndSky(&gm_GameTime, 0);
		if (g_7f3a30 != -1) {
			base = (void*) gm_SearchTable67(g_7f3a30);
			x = gm_FindRecordById(g_7f3a34);
			d2_SceneOverlayModalCount = 2;
			if ((base) && (x != 0)) {
				init_LoadObjektScene(*(unsigned short*) x);
				d2_EnterBuildingObjekt((char*) base, *(int*) (x + 2), (char*) &str_empty);
			}
			else {
				init_LoadGebaeudeScene(*((unsigned char*) base));
				d2_EnterBuildingObjekt((char*) base, -1, (char*) &str_empty);
			}
		}
	}
	if (gm_LocalPlayerSlot < 0x300) {
		do {
			if (main_ExitGameLoopFlag != 0) {
				break;
			}
			else {
				if (*(char*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c + ((int) gm_SlotTableKindView)) == 6) {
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
				*(int*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c + ((int) (gm_SlotTableKindView + 2)));
			cm_SendCopyEntityData(buf + 0x6c);
		}
	}
	for (;;) {
		if (main_ExitGameLoopFlag != 0) {
			break;
		}
		if (main_RunFrameLoop((void*) LOOP_FRAME_CALLBACK, 0x20007) == 0) {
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
				p = ((int) gm_SlotTableKindView);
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
				if (*(char*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c + ((int) gm_SlotTableKindView)) == 6) {
					break;
				}
				gm_LocalPlayerSlot++;
			} while (gm_LocalPlayerSlot < 0x300);
		}
		if (*(char*) ((*(int*) &gm_LocalPlayerSlot & 0xffff) * 0x21c + ((int) gm_SlotTableKindView)) != 6) {
			goto l_gate;
		}
		if (!(gm_ClientModeFlags & 0x46)) {
			r[2].x = *(int*) ((int) &gm_GameTime);
			r[2].y = *(int*) ((int) (((char*) &gm_GameTime) + 4));
			r[2].w = *(int*) ((int) (((char*) &gm_GameTime) + 8));
			r[2].h = *(short*) ((int) (((char*) &gm_GameTime) + 12));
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
		ai_SysMessageRoundFlag = c;
		main_RoundEndRequested = c;
		d2_RunWorldHudLoop();
		if (c != main_ExitGameLoopFlag) {
			goto l_inc;
		}
		tb_SetCallbackPaused((TIMER_CALLBACK) LOOP_PAUSE_CALLBACK, 1);
		if (!(gm_ClientModeFlags & 8)) {
			r[1].x = *(int*) ((int) &gm_GameTime);
			r[1].y = *(int*) ((int) (((char*) &gm_GameTime) + 4));
			r[1].w = *(int*) ((int) (((char*) &gm_GameTime) + 8));
			r[1].h = *(short*) ((int) (((char*) &gm_GameTime) + 12));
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
			r[0].x = *(int*) ((int) &gm_GameTime);
			(r[0]).y = *(int*) ((int) (((char*) &gm_GameTime) + 4));
			r[0].w = *(int*) ((int) (((char*) &gm_GameTime) + 8));
			r[0].h = *(short*) ((int) (((char*) &gm_GameTime) + 12));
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
				p = ((int) (gm_SlotTableKindView + 2));
				if (!(p >= ((int) (gm_SlotTableKindView + 0x65402)))) {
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
					} while (p < ((int) (gm_SlotTableKindView + 0x65402)));
				}
				(buf + _mk_99)[0x30] = c;
				*(int*) ((buf + 0x16c) + 0x18) = *(int*) ((int) &gm_GameTime);
				*(int*) ((buf + 0x16c) + 0x1c) = *(int*) ((int) (((char*) &gm_GameTime) + 4));
				main_LoopFlags = 0x24087;
				(0x16c + buf)[8] = 1;
				(buf + 0x16c)[0x26] = 0x61;
				*(int*) ((buf + 0x16c) + 0x14) = -1;
				*(int*) ((buf + 0x16c) + 0x20) = *(int*) ((int) (((char*) &gm_GameTime) + 8));
				*(short*) (buf + (0x16c + _mk_20)) = *(short*) ((int) (((char*) &gm_GameTime) + 12));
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
			if (cm_SessionQuitEntityId !=
				*(int*) ((0xffff & (*(int*) &gm_LocalPlayerSlot)) * 0x21c + ((int) (gm_SlotTableKindView + 2)))) {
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
	main_IntroMovieHandle = OpenMovieWindow(path, 0, (void*) main_Instance, 10, 10, 0xdc, 0xdc, 0x8a);
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	Sleep(400);
	sprintf(path, "%s4head.mpg", main_MoviePath);
	main_IntroMovieHandle = OpenMovieWindow(path, 0, (void*) main_Instance, 10, 10, 0xdc, 0xdc, 0x8a);
	main_PumpWindowMessages();
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	Sleep(400);
	sprintf(path, "%sintro.mpg", main_MoviePath);
	main_IntroMovieHandle = OpenMovieWindow(path, 0, (void*) main_Instance, 10, 10, 0xdc, 0xdc, 0x8a);
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	sprintf(path, "%sintro_addon.mpg", main_MoviePath);
	main_IntroMovieHandle = OpenMovieWindow(path, 0, (void*) main_Instance, 10, 10, 0xdc, 0xdc, 0x8a);
	Sleep(100);
	PlayVideo(main_IntroMovieHandle);
	main_PumpWindowMessages();
}

#ifdef REBREW_GOLD
#define EFFECT_VOLUME msx_AudioVolumeSettings[2]
#else
/* Both TL editions place msx_AudioVolumeSettings[2] at this displacement. */
#define EFFECT_VOLUME_FROM_GAME_WINDOW_OFFSET 0x1d62
#define EFFECT_VOLUME *(unsigned char*) ((int) &main_GameWindow + EFFECT_VOLUME_FROM_GAME_WINDOW_OFFSET)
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
	fade_overlay = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 1);
	for (;;) {
		if ((*fade_overlay & 4) && !(msx_MasterFadeTarget >= 0.0f)) {
			break;
		}
		main_RunFrameLoop(0, main_LoopFlags);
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
	main_IntroMovieHandle = OpenMovieWindow(movie_path, 0, (void*) main_Instance, 0, 0, 0, 0, 0x8a);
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
	io_LastKeyScancode = 0;
	msx_FadeMasterVolumeIfTrackActive(effect_volume_setting * (1.0f / 127.0f), 0x3e8);
	if (main_ShowIntroFlag == 0) {
		d3snd_AmbientEnabled = saved_ambient_enabled;
		ShutdownVideo();
	}
	else {
		d3snd_AmbientEnabled = saved_ambient_enabled;
	}
}
