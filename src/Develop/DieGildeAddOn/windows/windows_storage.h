#ifndef SRC_DEVELOP_DIEGILDEADDON_WINDOWS_WINDOWS_STORAGE_H
#define SRC_DEVELOP_DIEGILDEADDON_WINDOWS_WINDOWS_STORAGE_H

#include "DieGildeAddOn/game/event_deal.h"
#include "DieGildeAddOn/game/he_action.h"
#include "Units/d2.v1/d2_production_rows.h"
#include "Units/d2.v1/d2_training_rows.h"
#include "Units/d2.v1/d2_worker_overlay.h"
#include "Units/net/nt_session_info.h"
#include "client_types.h"

#include <stddef.h>

typedef struct INVENTORY_CONTEXT {
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
	unsigned char d2_DealSummaryButtons[2048];
#endif
	D2_TRAINING_ROW d2_TrainingRows[32];
	int d2_ScrollbarUpButtonId;
	unsigned char reserved_1004[28];
	D2_WORKER_OVERLAY d2_WorkerOverlay;
	unsigned char reserved_1048[24];
	unsigned char d2_MeisterListeRows[3072];
	int d2_GebaeudeListControlIds[128];
	int d2_ScrollbarCountLabelId;
#if defined(REBREW_GOLDDETL)
	int d2_CityMapHeight;
	int d2_CityMapWidth;
#endif
} INVENTORY_CONTEXT;
#if defined(REBREW_GOLDDETL)
typedef char check_inventory_Context_size[sizeof(INVENTORY_CONTEXT) == 5740 ? 1 : -1];
typedef char check_inventory_Context_d2_TrainingRows_off[offsetof(INVENTORY_CONTEXT, d2_TrainingRows) == 0 ? 1 : -1];
typedef char check_inventory_Context_d2_ScrollbarUpButtonId_off
	[offsetof(INVENTORY_CONTEXT, d2_ScrollbarUpButtonId) == 2048 ? 1 : -1];
typedef char
	check_inventory_Context_d2_WorkerOverlay_off[offsetof(INVENTORY_CONTEXT, d2_WorkerOverlay) == 2080 ? 1 : -1];
typedef char
	check_inventory_Context_d2_MeisterListeRows_off[offsetof(INVENTORY_CONTEXT, d2_MeisterListeRows) == 2144 ? 1 : -1];
typedef char check_inventory_Context_d2_GebaeudeListControlIds_off
	[offsetof(INVENTORY_CONTEXT, d2_GebaeudeListControlIds) == 5216 ? 1 : -1];
typedef char check_inventory_Context_d2_ScrollbarCountLabelId_off
	[offsetof(INVENTORY_CONTEXT, d2_ScrollbarCountLabelId) == 5728 ? 1 : -1];
typedef char
	check_inventory_Context_d2_CityMapHeight_off[offsetof(INVENTORY_CONTEXT, d2_CityMapHeight) == 5732 ? 1 : -1];
typedef char check_inventory_Context_d2_CityMapWidth_off[offsetof(INVENTORY_CONTEXT, d2_CityMapWidth) == 5736 ? 1 : -1];
#elif defined(REBREW_GOLD)
typedef char check_inventory_Context_size[sizeof(INVENTORY_CONTEXT) == 5732 ? 1 : -1];
typedef char check_inventory_Context_d2_TrainingRows_off[offsetof(INVENTORY_CONTEXT, d2_TrainingRows) == 0 ? 1 : -1];
typedef char check_inventory_Context_d2_ScrollbarUpButtonId_off
	[offsetof(INVENTORY_CONTEXT, d2_ScrollbarUpButtonId) == 2048 ? 1 : -1];
typedef char
	check_inventory_Context_d2_WorkerOverlay_off[offsetof(INVENTORY_CONTEXT, d2_WorkerOverlay) == 2080 ? 1 : -1];
typedef char
	check_inventory_Context_d2_MeisterListeRows_off[offsetof(INVENTORY_CONTEXT, d2_MeisterListeRows) == 2144 ? 1 : -1];
typedef char check_inventory_Context_d2_GebaeudeListControlIds_off
	[offsetof(INVENTORY_CONTEXT, d2_GebaeudeListControlIds) == 5216 ? 1 : -1];
typedef char check_inventory_Context_d2_ScrollbarCountLabelId_off
	[offsetof(INVENTORY_CONTEXT, d2_ScrollbarCountLabelId) == 5728 ? 1 : -1];
#else
typedef char check_inventory_Context_size[sizeof(INVENTORY_CONTEXT) == 7780 ? 1 : -1];
typedef char
	check_inventory_Context_d2_DealSummaryButtons_off[offsetof(INVENTORY_CONTEXT, d2_DealSummaryButtons) == 0 ? 1 : -1];
typedef char check_inventory_Context_d2_TrainingRows_off[offsetof(INVENTORY_CONTEXT, d2_TrainingRows) == 2048 ? 1 : -1];
typedef char check_inventory_Context_d2_ScrollbarUpButtonId_off
	[offsetof(INVENTORY_CONTEXT, d2_ScrollbarUpButtonId) == 4096 ? 1 : -1];
typedef char
	check_inventory_Context_d2_WorkerOverlay_off[offsetof(INVENTORY_CONTEXT, d2_WorkerOverlay) == 4128 ? 1 : -1];
typedef char
	check_inventory_Context_d2_MeisterListeRows_off[offsetof(INVENTORY_CONTEXT, d2_MeisterListeRows) == 4192 ? 1 : -1];
typedef char check_inventory_Context_d2_GebaeudeListControlIds_off
	[offsetof(INVENTORY_CONTEXT, d2_GebaeudeListControlIds) == 7264 ? 1 : -1];
typedef char check_inventory_Context_d2_ScrollbarCountLabelId_off
	[offsetof(INVENTORY_CONTEXT, d2_ScrollbarCountLabelId) == 7776 ? 1 : -1];
#endif
extern INVENTORY_CONTEXT inventory_Context;

#if defined(REBREW_GOLDDETL)
#define citymap_Storage inventory_Context
#else
typedef struct CITYMAP_STORAGE {
	int d2_CityMapHeight;
	int d2_CityMapWidth;
} CITYMAP_STORAGE;
typedef char check_citymap_Storage_size[sizeof(CITYMAP_STORAGE) == 8 ? 1 : -1];
typedef char check_citymap_Storage_d2_CityMapHeight_off[offsetof(CITYMAP_STORAGE, d2_CityMapHeight) == 0 ? 1 : -1];
typedef char check_citymap_Storage_d2_CityMapWidth_off[offsetof(CITYMAP_STORAGE, d2_CityMapWidth) == 4 ? 1 : -1];
extern CITYMAP_STORAGE citymap_Storage;
#endif

typedef struct PRODUKTION_STORAGE {
	unsigned char d2_StockUiSlots[936];
	void* d3_PrefixObjectList;
	unsigned char reserved_3ac[20];
	Panel d2_ProductionPanels[16];
	unsigned char d2_TradeCartUiSlots[448];
	int d2_ProduktionCategoryFilter;
	unsigned char reserved_b04[28];
	unsigned char d2_WareProdSlots[896];
} PRODUKTION_STORAGE;
typedef char check_produktion_Storage_size[sizeof(PRODUKTION_STORAGE) == 3744 ? 1 : -1];
typedef char check_produktion_Storage_d2_StockUiSlots_off[offsetof(PRODUKTION_STORAGE, d2_StockUiSlots) == 0 ? 1 : -1];
typedef char
	check_produktion_Storage_d3_PrefixObjectList_off[offsetof(PRODUKTION_STORAGE, d3_PrefixObjectList) == 936 ? 1 : -1];
typedef char
	check_produktion_Storage_d2_ProductionPanels_off[offsetof(PRODUKTION_STORAGE, d2_ProductionPanels) == 960 ? 1 : -1];
typedef char check_produktion_Storage_d2_TradeCartUiSlots_off
	[offsetof(PRODUKTION_STORAGE, d2_TradeCartUiSlots) == 2368 ? 1 : -1];
typedef char check_produktion_Storage_d2_ProduktionCategoryFilter_off
	[offsetof(PRODUKTION_STORAGE, d2_ProduktionCategoryFilter) == 2816 ? 1 : -1];
typedef char
	check_produktion_Storage_d2_WareProdSlots_off[offsetof(PRODUKTION_STORAGE, d2_WareProdSlots) == 2848 ? 1 : -1];
extern PRODUKTION_STORAGE produktion_Storage;

typedef struct LOBBY_STORAGE {
	int d2_NetLobbySelectedPlayerId;
	unsigned char reserved_4[28];
	unsigned char d2_NetLobbyPlayerProfile[87];
	unsigned char reserved_77[1];
	void* d2_LobbyLocalPlayerEntry;
} LOBBY_STORAGE;
typedef char check_lobby_Storage_size[sizeof(LOBBY_STORAGE) == 124 ? 1 : -1];
typedef char check_lobby_Storage_d2_NetLobbySelectedPlayerId_off
	[offsetof(LOBBY_STORAGE, d2_NetLobbySelectedPlayerId) == 0 ? 1 : -1];
typedef char
	check_lobby_Storage_d2_NetLobbyPlayerProfile_off[offsetof(LOBBY_STORAGE, d2_NetLobbyPlayerProfile) == 32 ? 1 : -1];
typedef char
	check_lobby_Storage_d2_LobbyLocalPlayerEntry_off[offsetof(LOBBY_STORAGE, d2_LobbyLocalPlayerEntry) == 120 ? 1 : -1];
extern LOBBY_STORAGE lobby_Storage;

typedef struct D2_KANONE_STORAGE {
	char d2_KanoneHitTable[192];
	char d2_KanoneState[64];
} D2_KANONE_STORAGE;
typedef char check_d2_kanone_Storage_size[sizeof(D2_KANONE_STORAGE) == 256 ? 1 : -1];
typedef char
	check_d2_kanone_Storage_d2_KanoneHitTable_off[offsetof(D2_KANONE_STORAGE, d2_KanoneHitTable) == 0 ? 1 : -1];
typedef char check_d2_kanone_Storage_d2_KanoneState_off[offsetof(D2_KANONE_STORAGE, d2_KanoneState) == 192 ? 1 : -1];
extern D2_KANONE_STORAGE d2_kanone_Storage;

typedef struct MESSAGE_FILTER_STORAGE {
	int d2_TutorialStateData[32];
	char main_MessageFilterIniPath[256];
} MESSAGE_FILTER_STORAGE;
typedef char check_message_filter_Storage_size[sizeof(MESSAGE_FILTER_STORAGE) == 384 ? 1 : -1];
typedef char check_message_filter_Storage_d2_TutorialStateData_off
	[offsetof(MESSAGE_FILTER_STORAGE, d2_TutorialStateData) == 0 ? 1 : -1];
typedef char check_message_filter_Storage_main_MessageFilterIniPath_off
	[offsetof(MESSAGE_FILTER_STORAGE, main_MessageFilterIniPath) == 128 ? 1 : -1];
extern MESSAGE_FILTER_STORAGE message_filter_Storage;

typedef struct HE_ACTIONS_STORAGE {
	char he_HelpEvents[1536];
	unsigned char reserved_600[512];
} HE_ACTIONS_STORAGE;
typedef char check_he_actions_Storage_size[sizeof(HE_ACTIONS_STORAGE) == 2048 ? 1 : -1];
typedef char check_he_actions_Storage_he_HelpEvents_off[offsetof(HE_ACTIONS_STORAGE, he_HelpEvents) == 0 ? 1 : -1];
extern HE_ACTIONS_STORAGE he_actions_Storage;

typedef struct HE_STATE {
	HE_ACTION he_ActionSlots[1024];
	unsigned char* he_ActiveActions[256];
	char he_EventCreateHandlers[672];
	EVENT_DEAL he_EventDeals[256];
	HE_ACTION* he_HandlungSearchCursor;
	int he_ActiveActionCount;
	unsigned char reserved_5daa8[24];
	char he_EventDispatchHandlers[672];
	unsigned char he_EntityMarkerSlots[1024];
} HE_STATE;
typedef char check_he_State_size[sizeof(HE_STATE) == 385376 ? 1 : -1];
typedef char check_he_State_he_ActionSlots_off[offsetof(HE_STATE, he_ActionSlots) == 0 ? 1 : -1];
typedef char check_he_State_he_ActiveActions_off[offsetof(HE_STATE, he_ActiveActions) == 339968 ? 1 : -1];
typedef char check_he_State_he_EventCreateHandlers_off[offsetof(HE_STATE, he_EventCreateHandlers) == 340992 ? 1 : -1];
typedef char check_he_State_he_EventDeals_off[offsetof(HE_STATE, he_EventDeals) == 341664 ? 1 : -1];
typedef char check_he_State_he_HandlungSearchCursor_off[offsetof(HE_STATE, he_HandlungSearchCursor) == 383648 ? 1 : -1];
typedef char check_he_State_he_ActiveActionCount_off[offsetof(HE_STATE, he_ActiveActionCount) == 383652 ? 1 : -1];
typedef char
	check_he_State_he_EventDispatchHandlers_off[offsetof(HE_STATE, he_EventDispatchHandlers) == 383680 ? 1 : -1];
typedef char check_he_State_he_EntityMarkerSlots_off[offsetof(HE_STATE, he_EntityMarkerSlots) == 384352 ? 1 : -1];
extern HE_STATE he_State;

typedef struct APP_RUNTIMERECORDS {
	char nt_ServerDllPath[260];
	unsigned char reserved_104[28];
	char d2_SelectedPlayerName[64];
	int d2_LoadingScreenFormId;
	unsigned char reserved_164[28];
	int main_PreloadedSampleBanks[128];
	unsigned int gm_RandomSeed;
	unsigned char reserved_384[12];
	pos14_7f4c00 gm_SyncGameTime;
	unsigned char reserved_39e[2];
	char main_AppInstance[4];
	unsigned char reserved_3a4[28];
	int cm_StartingBonusChoices[6];
	unsigned char reserved_3d8[8];
	unsigned char d2_ParentSelection[44];
	unsigned char reserved_40c[20];
	char nt_IniHostName[128];
	char main_IniDirPath[260];
	unsigned char reserved_5a4[28];
} APP_RUNTIMERECORDS;
typedef char check_app_RuntimeRecords_size[sizeof(APP_RUNTIMERECORDS) == 1472 ? 1 : -1];
typedef char
	check_app_RuntimeRecords_nt_ServerDllPath_off[offsetof(APP_RUNTIMERECORDS, nt_ServerDllPath) == 0 ? 1 : -1];
typedef char check_app_RuntimeRecords_d2_SelectedPlayerName_off
	[offsetof(APP_RUNTIMERECORDS, d2_SelectedPlayerName) == 288 ? 1 : -1];
typedef char check_app_RuntimeRecords_d2_LoadingScreenFormId_off
	[offsetof(APP_RUNTIMERECORDS, d2_LoadingScreenFormId) == 352 ? 1 : -1];
typedef char check_app_RuntimeRecords_main_PreloadedSampleBanks_off
	[offsetof(APP_RUNTIMERECORDS, main_PreloadedSampleBanks) == 384 ? 1 : -1];
typedef char check_app_RuntimeRecords_gm_RandomSeed_off[offsetof(APP_RUNTIMERECORDS, gm_RandomSeed) == 896 ? 1 : -1];
typedef char
	check_app_RuntimeRecords_gm_SyncGameTime_off[offsetof(APP_RUNTIMERECORDS, gm_SyncGameTime) == 912 ? 1 : -1];
typedef char
	check_app_RuntimeRecords_main_AppInstance_off[offsetof(APP_RUNTIMERECORDS, main_AppInstance) == 928 ? 1 : -1];
typedef char check_app_RuntimeRecords_cm_StartingBonusChoices_off
	[offsetof(APP_RUNTIMERECORDS, cm_StartingBonusChoices) == 960 ? 1 : -1];
typedef char
	check_app_RuntimeRecords_d2_ParentSelection_off[offsetof(APP_RUNTIMERECORDS, d2_ParentSelection) == 992 ? 1 : -1];
typedef char check_app_RuntimeRecords_nt_IniHostName_off[offsetof(APP_RUNTIMERECORDS, nt_IniHostName) == 1056 ? 1 : -1];
typedef char
	check_app_RuntimeRecords_main_IniDirPath_off[offsetof(APP_RUNTIMERECORDS, main_IniDirPath) == 1184 ? 1 : -1];
extern APP_RUNTIMERECORDS app_RuntimeRecords;

typedef struct IO_SAVEREGISTRY {
	char ls_NetworkSavePath[260];
	unsigned char reserved_104[28];
	char io_GameIniPath[260];
	unsigned char reserved_224[28];
} IO_SAVEREGISTRY;
typedef char check_io_SaveRegistry_size[sizeof(IO_SAVEREGISTRY) == 576 ? 1 : -1];
typedef char check_io_SaveRegistry_ls_NetworkSavePath_off[offsetof(IO_SAVEREGISTRY, ls_NetworkSavePath) == 0 ? 1 : -1];
typedef char check_io_SaveRegistry_io_GameIniPath_off[offsetof(IO_SAVEREGISTRY, io_GameIniPath) == 288 ? 1 : -1];
extern IO_SAVEREGISTRY io_SaveRegistry;

typedef struct D2_NEWGAMESLOTS {
	char d2_MenuPlayerSetup[140];
	int main_IsWindowsNT;
	int d3snd_WindSampleBank;
	unsigned char reserved_94[12];
	char ls_CurrentSaveTitle[96];
	unsigned char reserved_100[32];
	int nt_ServerDllHandle;
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
	unsigned char reserved_124[12];
#endif
	short nt_ServerPort;
#if defined(REBREW_GOLD)
	unsigned char reserved_126[26];
#elif defined(REBREW_GOLDDETL)
	unsigned char reserved_126[12];
	unsigned char reserved_132[14];
#else
	unsigned char reserved_132[14];
#endif
} D2_NEWGAMESLOTS;
typedef char check_d2_NewGameSlots_size[sizeof(D2_NEWGAMESLOTS) == 320 ? 1 : -1];
typedef char check_d2_NewGameSlots_d2_MenuPlayerSetup_off[offsetof(D2_NEWGAMESLOTS, d2_MenuPlayerSetup) == 0 ? 1 : -1];
typedef char check_d2_NewGameSlots_main_IsWindowsNT_off[offsetof(D2_NEWGAMESLOTS, main_IsWindowsNT) == 140 ? 1 : -1];
typedef char
	check_d2_NewGameSlots_d3snd_WindSampleBank_off[offsetof(D2_NEWGAMESLOTS, d3snd_WindSampleBank) == 144 ? 1 : -1];
typedef char
	check_d2_NewGameSlots_ls_CurrentSaveTitle_off[offsetof(D2_NEWGAMESLOTS, ls_CurrentSaveTitle) == 160 ? 1 : -1];
typedef char
	check_d2_NewGameSlots_nt_ServerDllHandle_off[offsetof(D2_NEWGAMESLOTS, nt_ServerDllHandle) == 288 ? 1 : -1];
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
typedef char check_d2_NewGameSlots_nt_ServerPort_off[offsetof(D2_NEWGAMESLOTS, nt_ServerPort) == 292 ? 1 : -1];
#else
typedef char check_d2_NewGameSlots_nt_ServerPort_off[offsetof(D2_NEWGAMESLOTS, nt_ServerPort) == 304 ? 1 : -1];
#endif
extern D2_NEWGAMESLOTS d2_NewGameSlots;

typedef struct MAIN_CONNENTRIES {
	struct NT_SESSION_INFO nt_LocalSessionInfo;
	unsigned char reserved_6a[22];
	char g_7e25a0[64];
} MAIN_CONNENTRIES;
typedef char check_main_ConnEntries_size[sizeof(MAIN_CONNENTRIES) == 192 ? 1 : -1];
typedef char
	check_main_ConnEntries_nt_LocalSessionInfo_off[offsetof(MAIN_CONNENTRIES, nt_LocalSessionInfo) == 0 ? 1 : -1];
typedef char check_main_ConnEntries_g_7e25a0_off[offsetof(MAIN_CONNENTRIES, g_7e25a0) == 128 ? 1 : -1];
extern MAIN_CONNENTRIES main_ConnEntries;

extern char nt_DllPathBuf[260];
typedef char check_nt_DllPathBuf_size[sizeof(nt_DllPathBuf) == 260 ? 1 : -1];

typedef struct HUD_STATE {
	char main_WindowMsg[28];
	int* d2_SelectedItem;
	char* d2_SelectedBuilding;
	unsigned char reserved_24[28];
	unsigned char he_ActionJobNames[1536];
	unsigned char d2_PlayerBarWorkerSlots[1280];
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	int main_FrameHandlerStack[256];
#else
	int main_FrameHandlerStack[288];
#endif
	float d3_SavedCameraPos[3];
	unsigned char reserved_fcc[4];
	float d3_CameraTargetRotation[3];
	unsigned char reserved_fdc[4];
	char lb_QuickChatBuffer[2048];
	char* ch_ContextCharacters[32];
	float d3_DaylightCloudFactor;
	unsigned char reserved_1864[28];
	int d3_SelectionBoxActive;
	int d3_SelectionBoxStartX;
	int d3_SelectionBoxStartY;
	int d3_SelectionBoxEndX;
	int d3_SelectionBoxEndY;
	int gm_CachedSeasonIndex;
	int he_StreifeTargetGroup;
	unsigned short* sv_SelectedObjekt;
	char* sv_ActiveSceneCharacter;
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
	unsigned char reserved_18a4[92];
#endif
	int d3_LastDaylightTimelinePos;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	unsigned char reserved_1904[24];
#else
	unsigned char reserved_1904[28];
#endif
	int gm_TownWeatherChance;
	unsigned char reserved_1924[412];
	int d3_SkyLayers[6];
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
	unsigned char reserved_1ad8[340];
#endif
	int main_LoopFlags;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	unsigned char reserved_1c30[4];
#else
	unsigned char reserved_1c30[16];
#endif
	unsigned char d2_StatusTextObjectCache[6400];
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	char d2_StatusBannerText[128];
#else
	char d2_StatusBannerText[160];
#endif
	unsigned char d2_HoverTooltipEntries[17152];
} HUD_STATE;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
typedef char check_hud_State_size[sizeof(HUD_STATE) == 30336 ? 1 : -1];
typedef char check_hud_State_main_WindowMsg_off[offsetof(HUD_STATE, main_WindowMsg) == 0 ? 1 : -1];
typedef char check_hud_State_d2_SelectedItem_off[offsetof(HUD_STATE, d2_SelectedItem) == 28 ? 1 : -1];
typedef char check_hud_State_d2_SelectedBuilding_off[offsetof(HUD_STATE, d2_SelectedBuilding) == 32 ? 1 : -1];
typedef char check_hud_State_he_ActionJobNames_off[offsetof(HUD_STATE, he_ActionJobNames) == 64 ? 1 : -1];
typedef char check_hud_State_d2_PlayerBarWorkerSlots_off[offsetof(HUD_STATE, d2_PlayerBarWorkerSlots) == 1600 ? 1 : -1];
typedef char check_hud_State_main_FrameHandlerStack_off[offsetof(HUD_STATE, main_FrameHandlerStack) == 2880 ? 1 : -1];
typedef char check_hud_State_d3_SavedCameraPos_off[offsetof(HUD_STATE, d3_SavedCameraPos) == 3904 ? 1 : -1];
typedef char check_hud_State_d3_CameraTargetRotation_off[offsetof(HUD_STATE, d3_CameraTargetRotation) == 3920 ? 1 : -1];
typedef char check_hud_State_lb_QuickChatBuffer_off[offsetof(HUD_STATE, lb_QuickChatBuffer) == 3936 ? 1 : -1];
typedef char check_hud_State_ch_ContextCharacters_off[offsetof(HUD_STATE, ch_ContextCharacters) == 5984 ? 1 : -1];
typedef char check_hud_State_d3_DaylightCloudFactor_off[offsetof(HUD_STATE, d3_DaylightCloudFactor) == 6112 ? 1 : -1];
typedef char check_hud_State_d3_SelectionBoxActive_off[offsetof(HUD_STATE, d3_SelectionBoxActive) == 6144 ? 1 : -1];
typedef char check_hud_State_d3_SelectionBoxStartX_off[offsetof(HUD_STATE, d3_SelectionBoxStartX) == 6148 ? 1 : -1];
typedef char check_hud_State_d3_SelectionBoxStartY_off[offsetof(HUD_STATE, d3_SelectionBoxStartY) == 6152 ? 1 : -1];
typedef char check_hud_State_d3_SelectionBoxEndX_off[offsetof(HUD_STATE, d3_SelectionBoxEndX) == 6156 ? 1 : -1];
typedef char check_hud_State_d3_SelectionBoxEndY_off[offsetof(HUD_STATE, d3_SelectionBoxEndY) == 6160 ? 1 : -1];
typedef char check_hud_State_gm_CachedSeasonIndex_off[offsetof(HUD_STATE, gm_CachedSeasonIndex) == 6164 ? 1 : -1];
typedef char check_hud_State_he_StreifeTargetGroup_off[offsetof(HUD_STATE, he_StreifeTargetGroup) == 6168 ? 1 : -1];
typedef char check_hud_State_sv_SelectedObjekt_off[offsetof(HUD_STATE, sv_SelectedObjekt) == 6172 ? 1 : -1];
typedef char check_hud_State_sv_ActiveSceneCharacter_off[offsetof(HUD_STATE, sv_ActiveSceneCharacter) == 6176 ? 1 : -1];
typedef char
	check_hud_State_d3_LastDaylightTimelinePos_off[offsetof(HUD_STATE, d3_LastDaylightTimelinePos) == 6180 ? 1 : -1];
typedef char check_hud_State_gm_TownWeatherChance_off[offsetof(HUD_STATE, gm_TownWeatherChance) == 6208 ? 1 : -1];
typedef char check_hud_State_d3_SkyLayers_off[offsetof(HUD_STATE, d3_SkyLayers) == 6624 ? 1 : -1];
typedef char check_hud_State_main_LoopFlags_off[offsetof(HUD_STATE, main_LoopFlags) == 6648 ? 1 : -1];
typedef char
	check_hud_State_d2_StatusTextObjectCache_off[offsetof(HUD_STATE, d2_StatusTextObjectCache) == 6656 ? 1 : -1];
typedef char check_hud_State_d2_StatusBannerText_off[offsetof(HUD_STATE, d2_StatusBannerText) == 13056 ? 1 : -1];
typedef char check_hud_State_d2_HoverTooltipEntries_off[offsetof(HUD_STATE, d2_HoverTooltipEntries) == 13184 ? 1 : -1];
#else
typedef char check_hud_State_size[sizeof(HUD_STATE) == 30944 ? 1 : -1];
typedef char check_hud_State_main_WindowMsg_off[offsetof(HUD_STATE, main_WindowMsg) == 0 ? 1 : -1];
typedef char check_hud_State_d2_SelectedItem_off[offsetof(HUD_STATE, d2_SelectedItem) == 28 ? 1 : -1];
typedef char check_hud_State_d2_SelectedBuilding_off[offsetof(HUD_STATE, d2_SelectedBuilding) == 32 ? 1 : -1];
typedef char check_hud_State_he_ActionJobNames_off[offsetof(HUD_STATE, he_ActionJobNames) == 64 ? 1 : -1];
typedef char check_hud_State_d2_PlayerBarWorkerSlots_off[offsetof(HUD_STATE, d2_PlayerBarWorkerSlots) == 1600 ? 1 : -1];
typedef char check_hud_State_main_FrameHandlerStack_off[offsetof(HUD_STATE, main_FrameHandlerStack) == 2880 ? 1 : -1];
typedef char check_hud_State_d3_SavedCameraPos_off[offsetof(HUD_STATE, d3_SavedCameraPos) == 4032 ? 1 : -1];
typedef char check_hud_State_d3_CameraTargetRotation_off[offsetof(HUD_STATE, d3_CameraTargetRotation) == 4048 ? 1 : -1];
typedef char check_hud_State_lb_QuickChatBuffer_off[offsetof(HUD_STATE, lb_QuickChatBuffer) == 4064 ? 1 : -1];
typedef char check_hud_State_ch_ContextCharacters_off[offsetof(HUD_STATE, ch_ContextCharacters) == 6112 ? 1 : -1];
typedef char check_hud_State_d3_DaylightCloudFactor_off[offsetof(HUD_STATE, d3_DaylightCloudFactor) == 6240 ? 1 : -1];
typedef char check_hud_State_d3_SelectionBoxActive_off[offsetof(HUD_STATE, d3_SelectionBoxActive) == 6272 ? 1 : -1];
typedef char check_hud_State_d3_SelectionBoxStartX_off[offsetof(HUD_STATE, d3_SelectionBoxStartX) == 6276 ? 1 : -1];
typedef char check_hud_State_d3_SelectionBoxStartY_off[offsetof(HUD_STATE, d3_SelectionBoxStartY) == 6280 ? 1 : -1];
typedef char check_hud_State_d3_SelectionBoxEndX_off[offsetof(HUD_STATE, d3_SelectionBoxEndX) == 6284 ? 1 : -1];
typedef char check_hud_State_d3_SelectionBoxEndY_off[offsetof(HUD_STATE, d3_SelectionBoxEndY) == 6288 ? 1 : -1];
typedef char check_hud_State_gm_CachedSeasonIndex_off[offsetof(HUD_STATE, gm_CachedSeasonIndex) == 6292 ? 1 : -1];
typedef char check_hud_State_he_StreifeTargetGroup_off[offsetof(HUD_STATE, he_StreifeTargetGroup) == 6296 ? 1 : -1];
typedef char check_hud_State_sv_SelectedObjekt_off[offsetof(HUD_STATE, sv_SelectedObjekt) == 6300 ? 1 : -1];
typedef char check_hud_State_sv_ActiveSceneCharacter_off[offsetof(HUD_STATE, sv_ActiveSceneCharacter) == 6304 ? 1 : -1];
typedef char
	check_hud_State_d3_LastDaylightTimelinePos_off[offsetof(HUD_STATE, d3_LastDaylightTimelinePos) == 6400 ? 1 : -1];
typedef char check_hud_State_gm_TownWeatherChance_off[offsetof(HUD_STATE, gm_TownWeatherChance) == 6432 ? 1 : -1];
typedef char check_hud_State_d3_SkyLayers_off[offsetof(HUD_STATE, d3_SkyLayers) == 6848 ? 1 : -1];
typedef char check_hud_State_main_LoopFlags_off[offsetof(HUD_STATE, main_LoopFlags) == 7212 ? 1 : -1];
typedef char
	check_hud_State_d2_StatusTextObjectCache_off[offsetof(HUD_STATE, d2_StatusTextObjectCache) == 7232 ? 1 : -1];
typedef char check_hud_State_d2_StatusBannerText_off[offsetof(HUD_STATE, d2_StatusBannerText) == 13632 ? 1 : -1];
typedef char check_hud_State_d2_HoverTooltipEntries_off[offsetof(HUD_STATE, d2_HoverTooltipEntries) == 13792 ? 1 : -1];
#endif
extern HUD_STATE hud_State;

typedef struct HUD_PERSONMAINSTORE {
	int d2_SelectedPerson;
	unsigned char reserved_4[28];
	int d2_GroundplanElements[15];
	int sv_SelectionClearedFlag;
} HUD_PERSONMAINSTORE;
typedef char check_hud_PersonMainStore_size[sizeof(HUD_PERSONMAINSTORE) == 96 ? 1 : -1];
typedef char
	check_hud_PersonMainStore_d2_SelectedPerson_off[offsetof(HUD_PERSONMAINSTORE, d2_SelectedPerson) == 0 ? 1 : -1];
typedef char check_hud_PersonMainStore_d2_GroundplanElements_off
	[offsetof(HUD_PERSONMAINSTORE, d2_GroundplanElements) == 32 ? 1 : -1];
typedef char check_hud_PersonMainStore_sv_SelectionClearedFlag_off
	[offsetof(HUD_PERSONMAINSTORE, sv_SelectionClearedFlag) == 92 ? 1 : -1];
extern HUD_PERSONMAINSTORE hud_PersonMainStore;

typedef struct LOADSAVE_STORAGE {
	int ls_LoadedHeaderVersion;
	unsigned char reserved_4[252];
	char ls_NetSavePeerChecksums[64];
} LOADSAVE_STORAGE;
typedef char check_loadsave_Storage_size[sizeof(LOADSAVE_STORAGE) == 320 ? 1 : -1];
typedef char
	check_loadsave_Storage_ls_LoadedHeaderVersion_off[offsetof(LOADSAVE_STORAGE, ls_LoadedHeaderVersion) == 0 ? 1 : -1];
typedef char check_loadsave_Storage_ls_NetSavePeerChecksums_off
	[offsetof(LOADSAVE_STORAGE, ls_NetSavePeerChecksums) == 256 ? 1 : -1];
extern LOADSAVE_STORAGE loadsave_Storage;

typedef struct SCENE_GLOBALS {
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
	char* d3_FackelSlots[32];
#endif
	char* d3_ViewedBuildingRecord;
} SCENE_GLOBALS;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
typedef char check_scene_Globals_size[sizeof(SCENE_GLOBALS) == 4 ? 1 : -1];
typedef char
	check_scene_Globals_d3_ViewedBuildingRecord_off[offsetof(SCENE_GLOBALS, d3_ViewedBuildingRecord) == 0 ? 1 : -1];
#else
typedef char check_scene_Globals_size[sizeof(SCENE_GLOBALS) == 132 ? 1 : -1];
typedef char check_scene_Globals_d3_FackelSlots_off[offsetof(SCENE_GLOBALS, d3_FackelSlots) == 0 ? 1 : -1];
typedef char
	check_scene_Globals_d3_ViewedBuildingRecord_off[offsetof(SCENE_GLOBALS, d3_ViewedBuildingRecord) == 128 ? 1 : -1];
#endif
extern SCENE_GLOBALS scene_Globals;

typedef struct GTL_OPTIONS {
	unsigned char io_OptGfxPreset;
	unsigned char reserved_1[3];
	unsigned char d3_GfxDetails;
	unsigned char d3_OptTextureScale;
	unsigned char d3_OptLodHandling;
	unsigned char d3_OptShadowDetail;
	unsigned char d3_OptFloorMipmapping;
	unsigned char d3_OptCameraLimits;
	unsigned char d3_TerrainDetailSetting;
	unsigned char d3_OptCharacterDetail;
	unsigned char d3_FogDensitySetting;
	unsigned char reserved_d[3];
	float io_OptGfxOffsetChannels[3];
	float io_OptGfxOffsetMaster;
	float io_OptGfxScaleChannels[3];
	float io_OptGfxScaleMaster;
	float io_OptGfxGammaChannels[3];
	float io_OptGfxGammaMaster;
	unsigned char msx_AudioVolumeSettings[4];
	unsigned char msx_AudioExtraSettings[4];
	int io_OptGameSpeed;
	unsigned char io_OptCameraSpeed;
	unsigned char reserved_4d[3];
	unsigned int io_OptMouseSpeed;
	unsigned int io_OptScrollSpeed;
	unsigned char io_OptInvertMouse;
	unsigned char io_OptNightWatchman;
	unsigned char io_OptShowCursorTxt;
	unsigned char io_OptShowGebInfo;
	char io_OptCityName[64];
	int d2_HistorySpeedMode;
	int d2_HistoryMenuSelection;
	int d2_HistorySelectedMission;
	unsigned char io_OptPanelMode;
	unsigned char io_OptHelpEvents;
	unsigned char io_OptDifficultyLevel;
	unsigned char io_OptHints;
	unsigned char io_OptPanelHelp;
	unsigned char reserved_ad[3];
} GTL_OPTIONS;
typedef char check_io_GameOptions_size[sizeof(GTL_OPTIONS) == 176 ? 1 : -1];
typedef char check_io_GameOptions_io_OptGfxPreset_off[offsetof(GTL_OPTIONS, io_OptGfxPreset) == 0 ? 1 : -1];
typedef char check_io_GameOptions_d3_GfxDetails_off[offsetof(GTL_OPTIONS, d3_GfxDetails) == 4 ? 1 : -1];
typedef char check_io_GameOptions_d3_OptTextureScale_off[offsetof(GTL_OPTIONS, d3_OptTextureScale) == 5 ? 1 : -1];
typedef char check_io_GameOptions_d3_OptLodHandling_off[offsetof(GTL_OPTIONS, d3_OptLodHandling) == 6 ? 1 : -1];
typedef char check_io_GameOptions_d3_OptShadowDetail_off[offsetof(GTL_OPTIONS, d3_OptShadowDetail) == 7 ? 1 : -1];
typedef char check_io_GameOptions_d3_OptFloorMipmapping_off[offsetof(GTL_OPTIONS, d3_OptFloorMipmapping) == 8 ? 1 : -1];
typedef char check_io_GameOptions_d3_OptCameraLimits_off[offsetof(GTL_OPTIONS, d3_OptCameraLimits) == 9 ? 1 : -1];
typedef char
	check_io_GameOptions_d3_TerrainDetailSetting_off[offsetof(GTL_OPTIONS, d3_TerrainDetailSetting) == 10 ? 1 : -1];
typedef char
	check_io_GameOptions_d3_OptCharacterDetail_off[offsetof(GTL_OPTIONS, d3_OptCharacterDetail) == 11 ? 1 : -1];
typedef char check_io_GameOptions_d3_FogDensitySetting_off[offsetof(GTL_OPTIONS, d3_FogDensitySetting) == 12 ? 1 : -1];
typedef char
	check_io_GameOptions_io_OptGfxOffsetChannels_off[offsetof(GTL_OPTIONS, io_OptGfxOffsetChannels) == 16 ? 1 : -1];
typedef char
	check_io_GameOptions_io_OptGfxOffsetMaster_off[offsetof(GTL_OPTIONS, io_OptGfxOffsetMaster) == 28 ? 1 : -1];
typedef char
	check_io_GameOptions_io_OptGfxScaleChannels_off[offsetof(GTL_OPTIONS, io_OptGfxScaleChannels) == 32 ? 1 : -1];
typedef char check_io_GameOptions_io_OptGfxScaleMaster_off[offsetof(GTL_OPTIONS, io_OptGfxScaleMaster) == 44 ? 1 : -1];
typedef char
	check_io_GameOptions_io_OptGfxGammaChannels_off[offsetof(GTL_OPTIONS, io_OptGfxGammaChannels) == 48 ? 1 : -1];
typedef char check_io_GameOptions_io_OptGfxGammaMaster_off[offsetof(GTL_OPTIONS, io_OptGfxGammaMaster) == 60 ? 1 : -1];
typedef char
	check_io_GameOptions_msx_AudioVolumeSettings_off[offsetof(GTL_OPTIONS, msx_AudioVolumeSettings) == 64 ? 1 : -1];
typedef char
	check_io_GameOptions_msx_AudioExtraSettings_off[offsetof(GTL_OPTIONS, msx_AudioExtraSettings) == 68 ? 1 : -1];
typedef char check_io_GameOptions_io_OptGameSpeed_off[offsetof(GTL_OPTIONS, io_OptGameSpeed) == 72 ? 1 : -1];
typedef char check_io_GameOptions_io_OptCameraSpeed_off[offsetof(GTL_OPTIONS, io_OptCameraSpeed) == 76 ? 1 : -1];
typedef char check_io_GameOptions_io_OptMouseSpeed_off[offsetof(GTL_OPTIONS, io_OptMouseSpeed) == 80 ? 1 : -1];
typedef char check_io_GameOptions_io_OptScrollSpeed_off[offsetof(GTL_OPTIONS, io_OptScrollSpeed) == 84 ? 1 : -1];
typedef char check_io_GameOptions_io_OptInvertMouse_off[offsetof(GTL_OPTIONS, io_OptInvertMouse) == 88 ? 1 : -1];
typedef char check_io_GameOptions_io_OptNightWatchman_off[offsetof(GTL_OPTIONS, io_OptNightWatchman) == 89 ? 1 : -1];
typedef char check_io_GameOptions_io_OptShowCursorTxt_off[offsetof(GTL_OPTIONS, io_OptShowCursorTxt) == 90 ? 1 : -1];
typedef char check_io_GameOptions_io_OptShowGebInfo_off[offsetof(GTL_OPTIONS, io_OptShowGebInfo) == 91 ? 1 : -1];
typedef char check_io_GameOptions_io_OptCityName_off[offsetof(GTL_OPTIONS, io_OptCityName) == 92 ? 1 : -1];
typedef char check_io_GameOptions_d2_HistorySpeedMode_off[offsetof(GTL_OPTIONS, d2_HistorySpeedMode) == 156 ? 1 : -1];
typedef char
	check_io_GameOptions_d2_HistoryMenuSelection_off[offsetof(GTL_OPTIONS, d2_HistoryMenuSelection) == 160 ? 1 : -1];
typedef char check_io_GameOptions_d2_HistorySelectedMission_off
	[offsetof(GTL_OPTIONS, d2_HistorySelectedMission) == 164 ? 1 : -1];
typedef char check_io_GameOptions_io_OptPanelMode_off[offsetof(GTL_OPTIONS, io_OptPanelMode) == 168 ? 1 : -1];
typedef char check_io_GameOptions_io_OptHelpEvents_off[offsetof(GTL_OPTIONS, io_OptHelpEvents) == 169 ? 1 : -1];
typedef char
	check_io_GameOptions_io_OptDifficultyLevel_off[offsetof(GTL_OPTIONS, io_OptDifficultyLevel) == 170 ? 1 : -1];
typedef char check_io_GameOptions_io_OptHints_off[offsetof(GTL_OPTIONS, io_OptHints) == 171 ? 1 : -1];
typedef char check_io_GameOptions_io_OptPanelHelp_off[offsetof(GTL_OPTIONS, io_OptPanelHelp) == 172 ? 1 : -1];
extern GTL_OPTIONS io_GameOptions;

#endif /* SRC_DEVELOP_DIEGILDEADDON_WINDOWS_WINDOWS_STORAGE_H */
