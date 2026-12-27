#ifndef SRC_DEVELOP_DIEGILDEADDON_AI_AI_STORAGE_H
#define SRC_DEVELOP_DIEGILDEADDON_AI_AI_STORAGE_H

#include "DieGildeAddOn/command/lb_lobby_player_id_table.h"
#include "DieGildeAddOn/command/lobbycommands.h"
#include "DieGildeAddOn/game/client_method_registry.h"
#include "DieGildeAddOn/game/client_straftat.h"
#include "DieGildeAddOn/game/evidence_link.h"
#include "DieGildeAddOn/game/game_timestamp.h"
#include "DieGildeAddOn/game/goods_plan.h"
#include "DieGildeAddOn/game/head_set.h"
#include "DieGildeAddOn/game/production_goods.h"
#include "Units/d2.v1/text_log_record.h"
#include "client_types.h"

#include <stddef.h>

typedef struct AI_TURN_STATE {
	int entity_index;
	GAME_TIMESTAMP last_timestamp;
	int carry_accumulator;
} AI_TURN_STATE;
typedef char check_ai_NextTurnEntityIndex_size[sizeof(AI_TURN_STATE) == 24 ? 1 : -1];
typedef char check_ai_NextTurnEntityIndex_last_off[offsetof(AI_TURN_STATE, last_timestamp) == 4 ? 1 : -1];
typedef char check_ai_NextTurnEntityIndex_carry_off[offsetof(AI_TURN_STATE, carry_accumulator) == 20 ? 1 : -1];
extern AI_TURN_STATE ai_NextTurnEntityIndex;

typedef struct SIM_GLOBALS {
	HEAD_SET gm_PortraitHeadSets[8];
	CRIME_GRID_CELL gm_CrimeGrid[8][8];
	unsigned char gm_CitySkillAverages[16];
	char gm_LastCityPopTime[14];
	unsigned char reserved_83e[2];
	unsigned char gm_DisasterState[36];
	unsigned char reserved_864[28];
	char gm_CityStatsBuffer[64];
	char gm_SimCityStatsRecord[104];
	unsigned char reserved_928[24];
	char gm_RoundTaxStatHistory[340];
} SIM_GLOBALS;
typedef char check_sim_Globals_size[sizeof(SIM_GLOBALS) == 2708 ? 1 : -1];
typedef char check_sim_Globals_gm_PortraitHeadSets_off[offsetof(SIM_GLOBALS, gm_PortraitHeadSets) == 0 ? 1 : -1];
typedef char check_sim_Globals_gm_CrimeGrid_off[offsetof(SIM_GLOBALS, gm_CrimeGrid) == 544 ? 1 : -1];
typedef char check_sim_Globals_gm_CitySkillAverages_off[offsetof(SIM_GLOBALS, gm_CitySkillAverages) == 2080 ? 1 : -1];
typedef char check_sim_Globals_gm_LastCityPopTime_off[offsetof(SIM_GLOBALS, gm_LastCityPopTime) == 2096 ? 1 : -1];
typedef char check_sim_Globals_gm_DisasterState_off[offsetof(SIM_GLOBALS, gm_DisasterState) == 2112 ? 1 : -1];
typedef char check_sim_Globals_gm_CityStatsBuffer_off[offsetof(SIM_GLOBALS, gm_CityStatsBuffer) == 2176 ? 1 : -1];
typedef char check_sim_Globals_gm_SimCityStatsRecord_off[offsetof(SIM_GLOBALS, gm_SimCityStatsRecord) == 2240 ? 1 : -1];
typedef char
	check_sim_Globals_gm_RoundTaxStatHistory_off[offsetof(SIM_GLOBALS, gm_RoundTaxStatHistory) == 2368 ? 1 : -1];
extern SIM_GLOBALS sim_Globals;

typedef struct GESETZ_STORAGE {
	CRIME_EVIDENCE_LINK cm_CrimeEvidenceLinks[2048];
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLD)
	unsigned char reserved_de_4000[32];
#endif
	STRAFTAT_RECORD cm_CrimeRecords[512];
} GESETZ_STORAGE;
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLD)
typedef char check_gesetz_Storage_size[sizeof(GESETZ_STORAGE) == 39456 ? 1 : -1];
typedef char
	check_gesetz_Storage_cm_CrimeEvidenceLinks_off[offsetof(GESETZ_STORAGE, cm_CrimeEvidenceLinks) == 0 ? 1 : -1];
typedef char check_gesetz_Storage_cm_CrimeRecords_off[offsetof(GESETZ_STORAGE, cm_CrimeRecords) == 16416 ? 1 : -1];
#else
typedef char check_gesetz_Storage_size[sizeof(GESETZ_STORAGE) == 39424 ? 1 : -1];
typedef char
	check_gesetz_Storage_cm_CrimeEvidenceLinks_off[offsetof(GESETZ_STORAGE, cm_CrimeEvidenceLinks) == 0 ? 1 : -1];
typedef char check_gesetz_Storage_cm_CrimeRecords_off[offsetof(GESETZ_STORAGE, cm_CrimeRecords) == 16384 ? 1 : -1];
#endif
extern GESETZ_STORAGE gesetz_Storage;

typedef struct CUTSCENE_WORKSPACE {
	char* cut_DuelFighterA;
	char* cut_DuelFighterB;
	unsigned char reserved_8[24];
	int gm_ShuffledIndices[128];
	int gm_TaskProgressCounter;
	unsigned char reserved_224[28];
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLD)
	unsigned short cut_HiddenControlIndices[768];
#else
	unsigned short cut_HiddenControlIndices[1024];
#endif
	unsigned int cut_RandomSeed;
	unsigned char reserved_a44[28];
	char he_EventCallbacks[256];
	char cut_SceneScratchBuffer[1152];
	char* cut_CutsceneSpectators[16];
	int cut_SavedEventContextId;
	unsigned char reserved_1024[28];
	char cut_ParticipantSlots[13760];
} CUTSCENE_WORKSPACE;
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLD)
typedef char check_cutscene_Workspace_size[sizeof(CUTSCENE_WORKSPACE) == 17408 ? 1 : -1];
typedef char
	check_cutscene_Workspace_cut_DuelFighterA_off[offsetof(CUTSCENE_WORKSPACE, cut_DuelFighterA) == 0 ? 1 : -1];
typedef char
	check_cutscene_Workspace_cut_DuelFighterB_off[offsetof(CUTSCENE_WORKSPACE, cut_DuelFighterB) == 4 ? 1 : -1];
typedef char
	check_cutscene_Workspace_gm_ShuffledIndices_off[offsetof(CUTSCENE_WORKSPACE, gm_ShuffledIndices) == 32 ? 1 : -1];
typedef char check_cutscene_Workspace_gm_TaskProgressCounter_off
	[offsetof(CUTSCENE_WORKSPACE, gm_TaskProgressCounter) == 544 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_HiddenControlIndices_off
	[offsetof(CUTSCENE_WORKSPACE, cut_HiddenControlIndices) == 576 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_RandomSeed_off[offsetof(CUTSCENE_WORKSPACE, cut_RandomSeed) == 2112 ? 1 : -1];
typedef char
	check_cutscene_Workspace_he_EventCallbacks_off[offsetof(CUTSCENE_WORKSPACE, he_EventCallbacks) == 2144 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_SceneScratchBuffer_off
	[offsetof(CUTSCENE_WORKSPACE, cut_SceneScratchBuffer) == 2400 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_CutsceneSpectators_off
	[offsetof(CUTSCENE_WORKSPACE, cut_CutsceneSpectators) == 3552 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_SavedEventContextId_off
	[offsetof(CUTSCENE_WORKSPACE, cut_SavedEventContextId) == 3616 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_ParticipantSlots_off
	[offsetof(CUTSCENE_WORKSPACE, cut_ParticipantSlots) == 3648 ? 1 : -1];
#else
typedef char check_cutscene_Workspace_size[sizeof(CUTSCENE_WORKSPACE) == 17920 ? 1 : -1];
typedef char
	check_cutscene_Workspace_cut_DuelFighterA_off[offsetof(CUTSCENE_WORKSPACE, cut_DuelFighterA) == 0 ? 1 : -1];
typedef char
	check_cutscene_Workspace_cut_DuelFighterB_off[offsetof(CUTSCENE_WORKSPACE, cut_DuelFighterB) == 4 ? 1 : -1];
typedef char
	check_cutscene_Workspace_gm_ShuffledIndices_off[offsetof(CUTSCENE_WORKSPACE, gm_ShuffledIndices) == 32 ? 1 : -1];
typedef char check_cutscene_Workspace_gm_TaskProgressCounter_off
	[offsetof(CUTSCENE_WORKSPACE, gm_TaskProgressCounter) == 544 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_HiddenControlIndices_off
	[offsetof(CUTSCENE_WORKSPACE, cut_HiddenControlIndices) == 576 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_RandomSeed_off[offsetof(CUTSCENE_WORKSPACE, cut_RandomSeed) == 2624 ? 1 : -1];
typedef char
	check_cutscene_Workspace_he_EventCallbacks_off[offsetof(CUTSCENE_WORKSPACE, he_EventCallbacks) == 2656 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_SceneScratchBuffer_off
	[offsetof(CUTSCENE_WORKSPACE, cut_SceneScratchBuffer) == 2912 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_CutsceneSpectators_off
	[offsetof(CUTSCENE_WORKSPACE, cut_CutsceneSpectators) == 4064 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_SavedEventContextId_off
	[offsetof(CUTSCENE_WORKSPACE, cut_SavedEventContextId) == 4128 ? 1 : -1];
typedef char check_cutscene_Workspace_cut_ParticipantSlots_off
	[offsetof(CUTSCENE_WORKSPACE, cut_ParticipantSlots) == 4160 ? 1 : -1];
#endif
extern CUTSCENE_WORKSPACE cutscene_Workspace;

typedef struct CUT_COMBAT_GLOBALS {
	char* d3_CollectedNodes[32];
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLD)
	unsigned char reserved_80[256];
#endif
	unsigned char d2_CombatUnitCards[192];
	unsigned char d3_ActionTimers[320];
	char gm_SmallEntityTable[17280];
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLD)
	unsigned char reserved_4700[128];
#endif
	int cut_ArenaResetBuffer[1024];
	char* d3_CombatFlagObjects[32];
	unsigned char cut_BombThrowSlots[512];
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLD)
	unsigned char reserved_5a00[256];
#endif
	char d3_ActiveBombs[256];
	float cut_BattleArenaScale;
	unsigned char reserved_5c04[28];
	int d2_EntityStatusPopupWinIds[32];
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLD)
	unsigned char reserved_5ca0[64];
#endif
} CUT_COMBAT_GLOBALS;
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLD)
typedef char check_cut_combat_Globals_size[sizeof(CUT_COMBAT_GLOBALS) == 23072 ? 1 : -1];
typedef char
	check_cut_combat_Globals_d3_CollectedNodes_off[offsetof(CUT_COMBAT_GLOBALS, d3_CollectedNodes) == 0 ? 1 : -1];
typedef char
	check_cut_combat_Globals_d2_CombatUnitCards_off[offsetof(CUT_COMBAT_GLOBALS, d2_CombatUnitCards) == 128 ? 1 : -1];
typedef char
	check_cut_combat_Globals_d3_ActionTimers_off[offsetof(CUT_COMBAT_GLOBALS, d3_ActionTimers) == 320 ? 1 : -1];
typedef char
	check_cut_combat_Globals_gm_SmallEntityTable_off[offsetof(CUT_COMBAT_GLOBALS, gm_SmallEntityTable) == 640 ? 1 : -1];
typedef char check_cut_combat_Globals_cut_ArenaResetBuffer_off
	[offsetof(CUT_COMBAT_GLOBALS, cut_ArenaResetBuffer) == 17920 ? 1 : -1];
typedef char check_cut_combat_Globals_d3_CombatFlagObjects_off
	[offsetof(CUT_COMBAT_GLOBALS, d3_CombatFlagObjects) == 22016 ? 1 : -1];
typedef char
	check_cut_combat_Globals_cut_BombThrowSlots_off[offsetof(CUT_COMBAT_GLOBALS, cut_BombThrowSlots) == 22144 ? 1 : -1];
typedef char
	check_cut_combat_Globals_d3_ActiveBombs_off[offsetof(CUT_COMBAT_GLOBALS, d3_ActiveBombs) == 22656 ? 1 : -1];
typedef char check_cut_combat_Globals_cut_BattleArenaScale_off
	[offsetof(CUT_COMBAT_GLOBALS, cut_BattleArenaScale) == 22912 ? 1 : -1];
typedef char check_cut_combat_Globals_d2_EntityStatusPopupWinIds_off
	[offsetof(CUT_COMBAT_GLOBALS, d2_EntityStatusPopupWinIds) == 22944 ? 1 : -1];
#else
typedef char check_cut_combat_Globals_size[sizeof(CUT_COMBAT_GLOBALS) == 23776 ? 1 : -1];
typedef char
	check_cut_combat_Globals_d3_CollectedNodes_off[offsetof(CUT_COMBAT_GLOBALS, d3_CollectedNodes) == 0 ? 1 : -1];
typedef char
	check_cut_combat_Globals_d2_CombatUnitCards_off[offsetof(CUT_COMBAT_GLOBALS, d2_CombatUnitCards) == 384 ? 1 : -1];
typedef char
	check_cut_combat_Globals_d3_ActionTimers_off[offsetof(CUT_COMBAT_GLOBALS, d3_ActionTimers) == 576 ? 1 : -1];
typedef char
	check_cut_combat_Globals_gm_SmallEntityTable_off[offsetof(CUT_COMBAT_GLOBALS, gm_SmallEntityTable) == 896 ? 1 : -1];
typedef char check_cut_combat_Globals_cut_ArenaResetBuffer_off
	[offsetof(CUT_COMBAT_GLOBALS, cut_ArenaResetBuffer) == 18304 ? 1 : -1];
typedef char check_cut_combat_Globals_d3_CombatFlagObjects_off
	[offsetof(CUT_COMBAT_GLOBALS, d3_CombatFlagObjects) == 22400 ? 1 : -1];
typedef char
	check_cut_combat_Globals_cut_BombThrowSlots_off[offsetof(CUT_COMBAT_GLOBALS, cut_BombThrowSlots) == 22528 ? 1 : -1];
typedef char
	check_cut_combat_Globals_d3_ActiveBombs_off[offsetof(CUT_COMBAT_GLOBALS, d3_ActiveBombs) == 23296 ? 1 : -1];
typedef char check_cut_combat_Globals_cut_BattleArenaScale_off
	[offsetof(CUT_COMBAT_GLOBALS, cut_BattleArenaScale) == 23552 ? 1 : -1];
typedef char check_cut_combat_Globals_d2_EntityStatusPopupWinIds_off
	[offsetof(CUT_COMBAT_GLOBALS, d2_EntityStatusPopupWinIds) == 23584 ? 1 : -1];
#endif
extern CUT_COMBAT_GLOBALS cut_combat_Globals;

typedef struct LOBBY_CHATLINESTORAGE {
	TEXT_LOG_RECORD lb_ChatLogRecords[15];
} LOBBY_CHATLINESTORAGE;
typedef char check_lobby_ChatLineStorage_size[sizeof(LOBBY_CHATLINESTORAGE) == 1620 ? 1 : -1];
typedef char
	check_lobby_ChatLineStorage_lb_ChatLogRecords_off[offsetof(LOBBY_CHATLINESTORAGE, lb_ChatLogRecords) == 0 ? 1 : -1];
extern LOBBY_CHATLINESTORAGE lobby_ChatLineStorage;

extern int lb_ChatWriteIndex;
typedef char check_lb_ChatWriteIndex_size[sizeof(lb_ChatWriteIndex) == 4 ? 1 : -1];

typedef struct LOBBYCOMMANDS_MAINSTATE {
	struct LB_SESSION_STATE lb_SessionState;
	unsigned char reserved_c[20];
	LB_LOBBY_PLAYER_ID_TABLE lb_LobbyPlayerIdTable;
	unsigned char reserved_44[28];
	struct LB_SELECTED_SESSION d2_BrowserSelectedHost;
	char lb_PlayerRecords[696];
	unsigned char reserved_398[8];
	struct LB_SAVED_PLAYER lb_SavedPlayerConfig;
} LOBBYCOMMANDS_MAINSTATE;
typedef char check_lobbycommands_MainState_size[sizeof(LOBBYCOMMANDS_MAINSTATE) == 976 ? 1 : -1];
typedef char
	check_lobbycommands_MainState_lb_SessionState_off[offsetof(LOBBYCOMMANDS_MAINSTATE, lb_SessionState) == 0 ? 1 : -1];
typedef char check_lobbycommands_MainState_lb_LobbyPlayerIdTable_off
	[offsetof(LOBBYCOMMANDS_MAINSTATE, lb_LobbyPlayerIdTable) == 32 ? 1 : -1];
typedef char check_lobbycommands_MainState_d2_BrowserSelectedHost_off
	[offsetof(LOBBYCOMMANDS_MAINSTATE, d2_BrowserSelectedHost) == 96 ? 1 : -1];
typedef char check_lobbycommands_MainState_lb_PlayerRecords_off
	[offsetof(LOBBYCOMMANDS_MAINSTATE, lb_PlayerRecords) == 224 ? 1 : -1];
typedef char check_lobbycommands_MainState_lb_SavedPlayerConfig_off
	[offsetof(LOBBYCOMMANDS_MAINSTATE, lb_SavedPlayerConfig) == 928 ? 1 : -1];
extern LOBBYCOMMANDS_MAINSTATE lobbycommands_MainState;

typedef struct GM_MISSION_STORAGE {
	char gm_MissionJobs[4592];
	unsigned char reserved_11f0[16];
} GM_MISSION_STORAGE;
typedef char check_gm_mission_Storage_size[sizeof(GM_MISSION_STORAGE) == 4608 ? 1 : -1];
typedef char check_gm_mission_Storage_gm_MissionJobs_off[offsetof(GM_MISSION_STORAGE, gm_MissionJobs) == 0 ? 1 : -1];
extern GM_MISSION_STORAGE gm_mission_Storage;

typedef struct HST_TEXT_STORAGE {
	char hst_EventHistoryFlags[16];
	unsigned char reserved_10[16];
	char hst_HistoryGroups[272];
} HST_TEXT_STORAGE;
typedef char check_hst_text_Storage_size[sizeof(HST_TEXT_STORAGE) == 304 ? 1 : -1];
typedef char
	check_hst_text_Storage_hst_EventHistoryFlags_off[offsetof(HST_TEXT_STORAGE, hst_EventHistoryFlags) == 0 ? 1 : -1];
typedef char check_hst_text_Storage_hst_HistoryGroups_off[offsetof(HST_TEXT_STORAGE, hst_HistoryGroups) == 32 ? 1 : -1];
extern HST_TEXT_STORAGE hst_text_Storage;

typedef struct AI_KARTENSPIEL_STORAGE {
	unsigned char gm_CardGameSlots[384];
	unsigned char gm_CardGamePlayers[1080];
} AI_KARTENSPIEL_STORAGE;
typedef char check_ai_kartenspiel_Storage_size[sizeof(AI_KARTENSPIEL_STORAGE) == 1464 ? 1 : -1];
typedef char
	check_ai_kartenspiel_Storage_gm_CardGameSlots_off[offsetof(AI_KARTENSPIEL_STORAGE, gm_CardGameSlots) == 0 ? 1 : -1];
typedef char check_ai_kartenspiel_Storage_gm_CardGamePlayers_off
	[offsetof(AI_KARTENSPIEL_STORAGE, gm_CardGamePlayers) == 384 ? 1 : -1];
extern AI_KARTENSPIEL_STORAGE ai_kartenspiel_Storage;

typedef struct AI_METHOD_TABLES {
	AM_METHOD am_Methods[73];
	unsigned char reserved_2a34[12];
	int ai_ActiveMethodStack[73];
} AI_METHOD_TABLES;
typedef char check_ai_method_Tables_size[sizeof(AI_METHOD_TABLES) == 11108 ? 1 : -1];
typedef char check_ai_method_Tables_am_Methods_off[offsetof(AI_METHOD_TABLES, am_Methods) == 0 ? 1 : -1];
typedef char
	check_ai_method_Tables_ai_ActiveMethodStack_off[offsetof(AI_METHOD_TABLES, ai_ActiveMethodStack) == 10816 ? 1 : -1];
extern AI_METHOD_TABLES ai_method_Tables;

extern int ai_SupplyReqLen;
typedef char check_ai_SupplyReqLen_size[sizeof(ai_SupplyReqLen) == 4 ? 1 : -1];

extern int ai_GoodsPlanCount;
typedef char check_ai_GoodsPlanCount_size[sizeof(ai_GoodsPlanCount) == 4 ? 1 : -1];

typedef struct AI_MEISTERREQTABLES {
	GOODS_PLAN_ENTRY ai_ResourceRequests[128];
} AI_MEISTERREQTABLES;
typedef char check_ai_MeisterReqTables_size[sizeof(AI_MEISTERREQTABLES) == 8192 ? 1 : -1];
typedef char
	check_ai_MeisterReqTables_ai_ResourceRequests_off[offsetof(AI_MEISTERREQTABLES, ai_ResourceRequests) == 0 ? 1 : -1];
extern AI_MEISTERREQTABLES ai_MeisterReqTables;

typedef struct AI_GOODSPLANBUFFER {
	PRODUCTION_GOODS_RECORD ai_ProductionGoodsPlans[32];
} AI_GOODSPLANBUFFER;
typedef char check_ai_GoodsPlanBuffer_size[sizeof(AI_GOODSPLANBUFFER) == 2816 ? 1 : -1];
typedef char check_ai_GoodsPlanBuffer_ai_ProductionGoodsPlans_off
	[offsetof(AI_GOODSPLANBUFFER, ai_ProductionGoodsPlans) == 0 ? 1 : -1];
extern AI_GOODSPLANBUFFER ai_GoodsPlanBuffer;

typedef struct AI_STORAGE {
	MEISTER_DEBUG_BLOCK ai_MeisterDebugState;
} AI_STORAGE;
typedef char check_ai_Storage_size[sizeof(AI_STORAGE) == 2816 ? 1 : -1];
typedef char check_ai_Storage_ai_MeisterDebugState_off[offsetof(AI_STORAGE, ai_MeisterDebugState) == 0 ? 1 : -1];
extern AI_STORAGE ai_Storage;

typedef struct AI_GEARDATA {
	int ai_ArmorGoodsIds[4];
	int ai_ArmorGoodsEnd;
	unsigned char reserved_14[20];
	char* ai_CurrentMeisterBuilding;
	int ai_TradeCartCount;
	unsigned char reserved_30[16];
} AI_GEARDATA;
typedef char check_ai_GearData_size[sizeof(AI_GEARDATA) == 64 ? 1 : -1];
typedef char check_ai_GearData_ai_ArmorGoodsIds_off[offsetof(AI_GEARDATA, ai_ArmorGoodsIds) == 0 ? 1 : -1];
typedef char check_ai_GearData_ai_ArmorGoodsEnd_off[offsetof(AI_GEARDATA, ai_ArmorGoodsEnd) == 16 ? 1 : -1];
typedef char
	check_ai_GearData_ai_CurrentMeisterBuilding_off[offsetof(AI_GEARDATA, ai_CurrentMeisterBuilding) == 40 ? 1 : -1];
typedef char check_ai_GearData_ai_TradeCartCount_off[offsetof(AI_GEARDATA, ai_TradeCartCount) == 44 ? 1 : -1];
extern AI_GEARDATA ai_GearData;

typedef struct AI_WEAPONENTRIES {
	int ai_WeaponGoodsIds[5];
	int ai_WeaponGoodsEnd;
#if !defined(REBREW_GOLD)
	unsigned char reserved_18[40];
#endif
} AI_WEAPONENTRIES;
#if defined(REBREW_GOLD)
typedef char check_ai_WeaponEntries_size[sizeof(AI_WEAPONENTRIES) == 24 ? 1 : -1];
#else
typedef char check_ai_WeaponEntries_size[sizeof(AI_WEAPONENTRIES) == 64 ? 1 : -1];
#endif
typedef char check_ai_WeaponEntries_ai_WeaponGoodsIds_off[offsetof(AI_WEAPONENTRIES, ai_WeaponGoodsIds) == 0 ? 1 : -1];
typedef char check_ai_WeaponEntries_ai_WeaponGoodsEnd_off[offsetof(AI_WEAPONENTRIES, ai_WeaponGoodsEnd) == 20 ? 1 : -1];
extern AI_WEAPONENTRIES ai_WeaponEntries;

typedef struct RD_SUPERMAP_STATE {
	int* rd_SupermapScenePtr;
	char* rd_SupermapPathMap;
	int rd_SupermapNodeKindB;
	int rd_SupermapNodeKindA;
	unsigned char rd_SupermapScratchBuf[2048];
	int rd_SupermapPathLength;
	unsigned char rd_SupermapPathOutputBuf[2048];
	int rd_SupermapSubpathLength;
} RD_SUPERMAP_STATE;
typedef char check_rd_SupermapState_size[sizeof(RD_SUPERMAP_STATE) == 4120 ? 1 : -1];
typedef char
	check_rd_SupermapState_rd_SupermapScenePtr_off[offsetof(RD_SUPERMAP_STATE, rd_SupermapScenePtr) == 0 ? 1 : -1];
typedef char
	check_rd_SupermapState_rd_SupermapPathMap_off[offsetof(RD_SUPERMAP_STATE, rd_SupermapPathMap) == 4 ? 1 : -1];
typedef char
	check_rd_SupermapState_rd_SupermapNodeKindB_off[offsetof(RD_SUPERMAP_STATE, rd_SupermapNodeKindB) == 8 ? 1 : -1];
typedef char
	check_rd_SupermapState_rd_SupermapNodeKindA_off[offsetof(RD_SUPERMAP_STATE, rd_SupermapNodeKindA) == 12 ? 1 : -1];
typedef char
	check_rd_SupermapState_rd_SupermapScratchBuf_off[offsetof(RD_SUPERMAP_STATE, rd_SupermapScratchBuf) == 16 ? 1 : -1];
typedef char check_rd_SupermapState_rd_SupermapPathLength_off
	[offsetof(RD_SUPERMAP_STATE, rd_SupermapPathLength) == 2064 ? 1 : -1];
typedef char check_rd_SupermapState_rd_SupermapPathOutputBuf_off
	[offsetof(RD_SUPERMAP_STATE, rd_SupermapPathOutputBuf) == 2068 ? 1 : -1];
typedef char check_rd_SupermapState_rd_SupermapSubpathLength_off
	[offsetof(RD_SUPERMAP_STATE, rd_SupermapSubpathLength) == 4116 ? 1 : -1];
extern RD_SUPERMAP_STATE rd_SupermapState;

#endif /* SRC_DEVELOP_DIEGILDEADDON_AI_AI_STORAGE_H */
