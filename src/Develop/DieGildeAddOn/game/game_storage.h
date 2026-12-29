#ifndef SRC_DEVELOP_DIEGILDEADDON_GAME_GAME_STORAGE_H
#define SRC_DEVELOP_DIEGILDEADDON_GAME_GAME_STORAGE_H

#include "DieGildeAddOn/command/client_packet_builder.h"
#include "DieGildeAddOn/command/client_queued_packet.h"
#include "DieGildeAddOn/command/command_status_queue.h"
#include "DieGildeAddOn/game/ai_supply_candidate.h"
#include "DieGildeAddOn/game/season_slots.h"
#include "client_types.h"

#include <stddef.h>

#if !defined(REBREW_BSS_LATE_CLOCK)
extern GM_CLOCK_TIMESTAMP gm_ClockTimestampNow;
typedef char check_gm_ClockTimestampNow_size[sizeof(gm_ClockTimestampNow) == 14 ? 1 : -1];
#endif
#if defined(REBREW_SERVER)
extern unsigned short gm_CurrentHour;
#endif

extern int d2_DepGraphPanel;
typedef char check_d2_DepGraphPanel_size[sizeof(d2_DepGraphPanel) == 4 ? 1 : -1];

extern unsigned short d2_DependencyTierOffsets[64];
typedef char check_d2_DependencyTierOffsets_size[sizeof(d2_DependencyTierOffsets) == 128 ? 1 : -1];

#if !defined(REBREW_BSS_LATE_CLOCK)
typedef struct SPIEL_ACTORSLOTS {
	unsigned char gm_EntitySlotTable[414720];
	unsigned char g_entity_base[2752];
} SPIEL_ACTORSLOTS;
typedef char check_spiel_ActorSlots_size[sizeof(SPIEL_ACTORSLOTS) == 417472 ? 1 : -1];
typedef char
	check_spiel_ActorSlots_gm_EntitySlotTable_off[offsetof(SPIEL_ACTORSLOTS, gm_EntitySlotTable) == 0 ? 1 : -1];
typedef char check_spiel_ActorSlots_g_entity_base_off[offsetof(SPIEL_ACTORSLOTS, g_entity_base) == 414720 ? 1 : -1];
extern SPIEL_ACTORSLOTS spiel_ActorSlots;
#endif
#if defined(REBREW_SERVERDE)
extern int g_entity_id_field;
extern int g_entity_ref_table;
#endif

extern int d2_DepTreeCount;
typedef char check_d2_DepTreeCount_size[sizeof(d2_DepTreeCount) == 4 ? 1 : -1];

typedef struct SPIEL_MARKETCOREAREA {
	SEASON_TABLE gm_SeasonTable[5];
} SPIEL_MARKETCOREAREA;
typedef char check_spiel_MarketCoreArea_size[sizeof(SPIEL_MARKETCOREAREA) == 54480 ? 1 : -1];
typedef char
	check_spiel_MarketCoreArea_gm_SeasonTable_off[offsetof(SPIEL_MARKETCOREAREA, gm_SeasonTable) == 0 ? 1 : -1];
extern SPIEL_MARKETCOREAREA spiel_MarketCoreArea;

typedef struct GM_QUERYBASEREGISTRY {
	unsigned char* lpGebaeudePROT;
	unsigned short* lpObjekteINST;
	int gm_QueryMatchCount;
} GM_QUERYBASEREGISTRY;
typedef char check_gm_QueryBaseRegistry_size[sizeof(GM_QUERYBASEREGISTRY) == 12 ? 1 : -1];
typedef char
	check_gm_QueryBaseRegistry_lpGebaeudePROT_off[offsetof(GM_QUERYBASEREGISTRY, lpGebaeudePROT) == 0 ? 1 : -1];
typedef char check_gm_QueryBaseRegistry_lpObjekteINST_off[offsetof(GM_QUERYBASEREGISTRY, lpObjekteINST) == 4 ? 1 : -1];
typedef char
	check_gm_QueryBaseRegistry_gm_QueryMatchCount_off[offsetof(GM_QUERYBASEREGISTRY, gm_QueryMatchCount) == 8 ? 1 : -1];
extern GM_QUERYBASEREGISTRY gm_QueryBaseRegistry;

extern int gm_SellerTotal;
typedef char check_gm_SellerTotal_size[sizeof(gm_SellerTotal) == 4 ? 1 : -1];

typedef struct GM_TOWNBASEBLOCK {
	char gm_TownTable[3024];
	unsigned char reserved_bd0[16];
} GM_TOWNBASEBLOCK;
typedef char check_gm_TownBaseBlock_size[sizeof(GM_TOWNBASEBLOCK) == 3040 ? 1 : -1];
typedef char check_gm_TownBaseBlock_gm_TownTable_off[offsetof(GM_TOWNBASEBLOCK, gm_TownTable) == 0 ? 1 : -1];
extern GM_TOWNBASEBLOCK gm_TownBaseBlock;

typedef struct GM_TRADECOREDATA {
	AI_SUPPLY_CANDIDATE ai_SupplyCandidates[88];
} GM_TRADECOREDATA;
typedef char check_gm_TradeCoreData_size[sizeof(GM_TRADECOREDATA) == 2112 ? 1 : -1];
typedef char
	check_gm_TradeCoreData_ai_SupplyCandidates_off[offsetof(GM_TRADECOREDATA, ai_SupplyCandidates) == 0 ? 1 : -1];
extern GM_TRADECOREDATA gm_TradeCoreData;

#if defined(REBREW_SERVER)
typedef struct SPIEL_DIPLOMACYRECORDS {
	char gm_EntityRelationMatrix[768][768];
	int gm_ManufacturerPrototypeByType[25];
	unsigned char reserved_90064[24];
	int gm_ObjectQueryStackPre[1];
	int gm_ObjectQueryStack[20488];
} SPIEL_DIPLOMACYRECORDS;
typedef char check_spiel_DiplomacyRecords_size[sizeof(SPIEL_DIPLOMACYRECORDS) == 671904 ? 1 : -1];
extern SPIEL_DIPLOMACYRECORDS spiel_DiplomacyRecords;

typedef struct SPIEL_BUILDINGSTATEDATA {
	unsigned char* lpGebaeudeINST;
	unsigned char reserved_4[28];
} SPIEL_BUILDINGSTATEDATA;
typedef char check_spiel_BuildingStateData_size[sizeof(SPIEL_BUILDINGSTATEDATA) == 32 ? 1 : -1];
extern SPIEL_BUILDINGSTATEDATA spiel_BuildingStateData;

typedef struct SPIEL_DIPLOMACYDELTASTORE {
	char gm_RelationDeltaMatrix[768][768];
	int gm_ObjektNr2MinimalHersteller[732];
} SPIEL_DIPLOMACYDELTASTORE;
typedef char check_spiel_DiplomacyDeltaStore_size[sizeof(SPIEL_DIPLOMACYDELTASTORE) == 592752 ? 1 : -1];
extern SPIEL_DIPLOMACYDELTASTORE spiel_DiplomacyDeltaStore;
#else
typedef struct SPIEL_DIPLOMACYRECORDS {
	char gm_EntityRelationMatrix[768][768];
	unsigned char reserved_90000[124];
	int gm_ObjectQueryStackPre[1];
	int gm_ObjectQueryStack[20480];
	unsigned char reserved_a4080[32];
	int gm_CollectedTradeItemIds[732];
} SPIEL_DIPLOMACYRECORDS;
typedef char check_spiel_DiplomacyRecords_size[sizeof(SPIEL_DIPLOMACYRECORDS) == 674832 ? 1 : -1];
typedef char check_spiel_DiplomacyRecords_gm_EntityRelationMatrix_off
	[offsetof(SPIEL_DIPLOMACYRECORDS, gm_EntityRelationMatrix) == 0 ? 1 : -1];
typedef char check_spiel_DiplomacyRecords_gm_ObjectQueryStackPre_off
	[offsetof(SPIEL_DIPLOMACYRECORDS, gm_ObjectQueryStackPre) == 589948 ? 1 : -1];
typedef char check_spiel_DiplomacyRecords_gm_ObjectQueryStack_off
	[offsetof(SPIEL_DIPLOMACYRECORDS, gm_ObjectQueryStack) == 589952 ? 1 : -1];
typedef char check_spiel_DiplomacyRecords_gm_CollectedTradeItemIds_off
	[offsetof(SPIEL_DIPLOMACYRECORDS, gm_CollectedTradeItemIds) == 671904 ? 1 : -1];
extern SPIEL_DIPLOMACYRECORDS spiel_DiplomacyRecords;

typedef struct SPIEL_BUILDINGSTATEDATA {
	int d2_DepDiagramMaxDepth;
	unsigned char* lpGebaeudeINST;
} SPIEL_BUILDINGSTATEDATA;
typedef char check_spiel_BuildingStateData_size[sizeof(SPIEL_BUILDINGSTATEDATA) == 8 ? 1 : -1];
typedef char check_spiel_BuildingStateData_d2_DepDiagramMaxDepth_off
	[offsetof(SPIEL_BUILDINGSTATEDATA, d2_DepDiagramMaxDepth) == 0 ? 1 : -1];
typedef char
	check_spiel_BuildingStateData_lpGebaeudeINST_off[offsetof(SPIEL_BUILDINGSTATEDATA, lpGebaeudeINST) == 4 ? 1 : -1];
extern SPIEL_BUILDINGSTATEDATA spiel_BuildingStateData;

typedef struct SPIEL_DIPLOMACYDELTASTORE {
	char gm_RelationDeltaMatrix[768][768];
	unsigned char reserved_90000[2928];
} SPIEL_DIPLOMACYDELTASTORE;
typedef char check_spiel_DiplomacyDeltaStore_size[sizeof(SPIEL_DIPLOMACYDELTASTORE) == 592752 ? 1 : -1];
typedef char check_spiel_DiplomacyDeltaStore_gm_RelationDeltaMatrix_off
	[offsetof(SPIEL_DIPLOMACYDELTASTORE, gm_RelationDeltaMatrix) == 0 ? 1 : -1];
extern SPIEL_DIPLOMACYDELTASTORE spiel_DiplomacyDeltaStore;
#endif

typedef struct COMMAND_FRONTSTORE {
	CLIENT_QUEUED_PACKET cm_CommandQueuePool[8192];
	int cm_LastSyncCount;
	unsigned int cm_NextLocalTickDeadline;
	unsigned char reserved_132008[24];
	unsigned char cm_RawPacketPayloadBuf[1024];
	char* cm_CommandQueueFreeHead;
	unsigned int cm_CommandSyncEnd;
	unsigned int cm_AttributePacketBytes;
	unsigned char reserved_13242c[20];
	COMMAND_PACKET_DELTA cm_AttributePacketData;
	unsigned char reserved_1324bc[4];
	COMMAND_PACKET_DELTA cm_SecondaryPacketDelta;
	int cm_LastRequCount;
	unsigned int cm_SecondaryPacketBytes;
	char* cm_CommandQueueHead;
	unsigned int cm_LoadBufSize;
} COMMAND_FRONTSTORE;
typedef char check_command_FrontStore_size[sizeof(COMMAND_FRONTSTORE) == 1254732 ? 1 : -1];
typedef char
	check_command_FrontStore_cm_CommandQueuePool_off[offsetof(COMMAND_FRONTSTORE, cm_CommandQueuePool) == 0 ? 1 : -1];
typedef char
	check_command_FrontStore_cm_LastSyncCount_off[offsetof(COMMAND_FRONTSTORE, cm_LastSyncCount) == 1253376 ? 1 : -1];
typedef char check_command_FrontStore_cm_NextLocalTickDeadline_off
	[offsetof(COMMAND_FRONTSTORE, cm_NextLocalTickDeadline) == 1253380 ? 1 : -1];
typedef char check_command_FrontStore_cm_RawPacketPayloadBuf_off
	[offsetof(COMMAND_FRONTSTORE, cm_RawPacketPayloadBuf) == 1253408 ? 1 : -1];
typedef char check_command_FrontStore_cm_CommandQueueFreeHead_off
	[offsetof(COMMAND_FRONTSTORE, cm_CommandQueueFreeHead) == 1254432 ? 1 : -1];
typedef char
	check_command_FrontStore_cm_CommandSyncEnd_off[offsetof(COMMAND_FRONTSTORE, cm_CommandSyncEnd) == 1254436 ? 1 : -1];
typedef char check_command_FrontStore_cm_AttributePacketBytes_off
	[offsetof(COMMAND_FRONTSTORE, cm_AttributePacketBytes) == 1254440 ? 1 : -1];
typedef char check_command_FrontStore_cm_AttributePacketData_off
	[offsetof(COMMAND_FRONTSTORE, cm_AttributePacketData) == 1254464 ? 1 : -1];
typedef char check_command_FrontStore_cm_SecondaryPacketDelta_off
	[offsetof(COMMAND_FRONTSTORE, cm_SecondaryPacketDelta) == 1254592 ? 1 : -1];
typedef char
	check_command_FrontStore_cm_LastRequCount_off[offsetof(COMMAND_FRONTSTORE, cm_LastRequCount) == 1254716 ? 1 : -1];
typedef char check_command_FrontStore_cm_SecondaryPacketBytes_off
	[offsetof(COMMAND_FRONTSTORE, cm_SecondaryPacketBytes) == 1254720 ? 1 : -1];
typedef char check_command_FrontStore_cm_CommandQueueHead_off
	[offsetof(COMMAND_FRONTSTORE, cm_CommandQueueHead) == 1254724 ? 1 : -1];
typedef char
	check_command_FrontStore_cm_LoadBufSize_off[offsetof(COMMAND_FRONTSTORE, cm_LoadBufSize) == 1254728 ? 1 : -1];
extern COMMAND_FRONTSTORE command_FrontStore;

extern char* cm_AttrDeltaBase;
typedef char check_cm_AttrDeltaBase_size[sizeof(cm_AttrDeltaBase) == 4 ? 1 : -1];

extern int cm_StagedRawLen;
typedef char check_cm_StagedRawLen_size[sizeof(cm_StagedRawLen) == 4 ? 1 : -1];

extern int* cm_SecondarySource;
typedef char check_cm_SecondarySource_size[sizeof(cm_SecondarySource) == 4 ? 1 : -1];

typedef struct COMMAND_STATUSBLOCK {
	unsigned char cm_IncomingPacketData[1024];
	CLIENT_QUEUED_PACKET cm_ClientPacketPool[32768];
	char* cm_LoadBuf;
	int ai_SysMessageRoundFlag;
	unsigned char reserved_4c8408[24];
	CM_COMMAND_STATUS_SLOT cm_CommandStatusQueue[32768];
	CLIENT_QUEUED_PACKET* cm_ClientPacketQueueHead;
	int cm_ReassembledCommandLen;
	unsigned int cm_CommandTick;
	unsigned char reserved_51842c[20];
	CLIENT_QUEUED_PACKET cm_RecvCommandSlot;
	unsigned char reserved_5184d9[3];
	unsigned int cm_CommandSyncStart;
	unsigned int cm_LoadBufOffset;
} COMMAND_STATUSBLOCK;
typedef char check_command_StatusBlock_size[sizeof(COMMAND_STATUSBLOCK) == 5342436 ? 1 : -1];
typedef char check_command_StatusBlock_cm_IncomingPacketData_off
	[offsetof(COMMAND_STATUSBLOCK, cm_IncomingPacketData) == 0 ? 1 : -1];
typedef char check_command_StatusBlock_cm_ClientPacketPool_off
	[offsetof(COMMAND_STATUSBLOCK, cm_ClientPacketPool) == 1024 ? 1 : -1];
typedef char check_command_StatusBlock_cm_LoadBuf_off[offsetof(COMMAND_STATUSBLOCK, cm_LoadBuf) == 5014528 ? 1 : -1];
typedef char check_command_StatusBlock_ai_SysMessageRoundFlag_off
	[offsetof(COMMAND_STATUSBLOCK, ai_SysMessageRoundFlag) == 5014532 ? 1 : -1];
typedef char check_command_StatusBlock_cm_CommandStatusQueue_off
	[offsetof(COMMAND_STATUSBLOCK, cm_CommandStatusQueue) == 5014560 ? 1 : -1];
typedef char check_command_StatusBlock_cm_ClientPacketQueueHead_off
	[offsetof(COMMAND_STATUSBLOCK, cm_ClientPacketQueueHead) == 5342240 ? 1 : -1];
typedef char check_command_StatusBlock_cm_ReassembledCommandLen_off
	[offsetof(COMMAND_STATUSBLOCK, cm_ReassembledCommandLen) == 5342244 ? 1 : -1];
typedef char
	check_command_StatusBlock_cm_CommandTick_off[offsetof(COMMAND_STATUSBLOCK, cm_CommandTick) == 5342248 ? 1 : -1];
typedef char check_command_StatusBlock_cm_RecvCommandSlot_off
	[offsetof(COMMAND_STATUSBLOCK, cm_RecvCommandSlot) == 5342272 ? 1 : -1];
typedef char check_command_StatusBlock_cm_CommandSyncStart_off
	[offsetof(COMMAND_STATUSBLOCK, cm_CommandSyncStart) == 5342428 ? 1 : -1];
typedef char
	check_command_StatusBlock_cm_LoadBufOffset_off[offsetof(COMMAND_STATUSBLOCK, cm_LoadBufOffset) == 5342432 ? 1 : -1];
extern COMMAND_STATUSBLOCK command_StatusBlock;

typedef struct ERROR_STORAGE {
	char err_Buffer[8192];
	void* err_MainWindow;
} ERROR_STORAGE;
typedef char check_Error_Storage_size[sizeof(ERROR_STORAGE) == 8196 ? 1 : -1];
typedef char check_Error_Storage_err_Buffer_off[offsetof(ERROR_STORAGE, err_Buffer) == 0 ? 1 : -1];
typedef char check_Error_Storage_err_MainWindow_off[offsetof(ERROR_STORAGE, err_MainWindow) == 8192 ? 1 : -1];
extern ERROR_STORAGE Error_Storage;

#endif /* SRC_DEVELOP_DIEGILDEADDON_GAME_GAME_STORAGE_H */
