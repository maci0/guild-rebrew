#ifndef COMMAND_H
#define COMMAND_H

#include "../../game_common.h"
#include "../../game_structs.h"

/* Common command module declarations */
extern int srv_PutConnSCommand(unsigned int* player, unsigned char* data);
extern void cm_ClosePlayerConnection(char* player_ptr);

/* Lobby commands (lobbycommands.c) */
extern int lb_ExPlayerlist(unsigned int* cmd, unsigned char* result);
extern int lb_ExPlayerReadyStatus(unsigned int* cmd, unsigned char* result);
extern int lb_ExLobbyServerCommand(unsigned int* cmd, int result);
extern int lb_ExPlayerRecordBroadcast(unsigned int* player, unsigned char* msg);
#ifndef REBREW_SERVER
int cm_SendSlotReleaseById(int a1);
int cm_AppendDesireDelta(unsigned char kind, int value);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
void cm_PruneCompletedStraftaten(void);
void cm_RequestSellObjekt(char* e);
int cm_UpdateStraftatState(int a, int b, unsigned int st, int flag);
void cm_RequestSetEntityLevel(int entityId, char level);
#endif

#ifndef REBREW_SERVER
void* gv_PickRandomFieldEntry(unsigned char* e);
void cm_RequestPlayAnimation(int entity_id, int anim_name, char count);
int cm_FlushCommandQueue(void);
#endif


int cm_CheckCommandGroup(char* cmd_payload);
int cm_ExKillSpieler(int cmd);
extern unsigned char g_alchemy_entity_table[928];
extern int g_game_speed_value;

#ifndef REBREW_SERVER
int cm_AreQueuedCommandsDone(void);
extern char cm_AttributePacketData[];
void cm_BeginCommandSync(void);
void cm_BeginSecondaryPacketDelta(int* p);
extern int cm_CommandQueueCount;
extern char * cm_CommandQueueFreeHead;
extern char * cm_CommandQueueHead;
extern unsigned int cm_CommandSyncEnd;
extern unsigned int cm_CommandSyncStart;
extern unsigned int cm_CommandTick;
int cm_CountOccupiedBuildingStats(char* building);
void cm_DistributeStartingWares(int count, int size, int* faces);
void cm_EndCommandSync(void);
int cm_EnqueueCommand(char* src);
int cm_FindFreeCrimeSlot(void);
int cm_FlushPendingDataPackets(void);
extern char cm_GameSpeedSetting[];
int cm_GetBuildingSlotCount(unsigned char* cmd);
int cm_GetCommandStatus(int i);
extern unsigned char cm_IncomingPacketData[];
void cm_InitCommandQueue(void);
void cm_InitCommandQueuePool(void);
void cm_InitCrimeRecords(void);
extern char cm_LastBuildingId[];
extern int cm_LastCrimeId;
extern int cm_LastEntityId;
extern char cm_LastObjectId[];
extern char * cm_LoadBuf;
extern unsigned int cm_LoadBufOffset;
extern unsigned char cm_RawPacketPayloadBuf[1024];
extern int cm_ReassembledCommandLen;
int cm_RecvSceneInitPacket(void);
void cm_RecycleCommandQueueNode(char* node);
void cm_RequestCancelEntityEvent(int entity_id);
int cm_RequestChTalkAction(char* actorName, int arg1, int arg2, char* targetName);
void cm_RequestChangePlayerHe(int entity_id, int kind, int unused);
void cm_RequestChrMoveToUniverse(int a1, int a2, int a3, char* dummyName);
void cm_RequestChrWalkToDummy(int charId, int gebId, int objId, char* text);
void cm_RequestClearEvidenceLink(int key, int owner, int unused);
void cm_RequestClearLagerslot(int entity_id, unsigned short item_id);
void cm_RequestDestroyBuilding(int value);
void cm_RequestIncreaseGameSpeed(void);
void cm_RequestKillSpieler(int entityId, int flag);
void cm_RequestLinkEvidence(int evidenceKey, int ownerId);
void cm_RequestModifyEntityLevel(int entityId, int index, int delta);
void cm_RequestModifyHealth(int entityId, int delta);
void cm_RequestReduceLifespan(int entityId, int amount, int flag);
void cm_RequestRemoveCutscene(int cutsceneId);
void cm_RequestRemoveCutsceneParticipant(int cutsceneId, int participantId);
int cm_RequestSendCutInfo(int a1, int a2);
void cm_RequestSendGameHeader(int totalBytes);
void cm_RequestSetWohnsitz(int entity_id, int building_id);
void cm_RequestUpdateBuildingSmoke(int building_id);
void cm_RequestUpdateEconomyStats(void* src);
void cm_RequestUpdateResidenceDecor(int entityId);
void cm_RequestUpdateStraftatState(int actorId, int targetId, int actionId, int mode);
void cm_RequestUseGate(int actorId, int buildingId, int value);
void cm_RequestWalkOnPath(int entity_id, int x, int y, int target_id);
void cm_ResetCommandQueue(void);
int cm_ResolveSpecialEntityId(int a1, int value);
int cm_RunApsSparen(void);
int cm_RunDummyBeruf(void);
int cm_RunDummyUnversehrtheit(void);
extern int cm_SaveRequestSlot;
extern char cm_SecondaryPacketDelta[];
int cm_SendAllocClientSpieler(int a, int b, short c, char d, int e, char f, char g, char* s1, char* s2);
int cm_SendAllocCutscene(void* source);
void cm_SendBlockCharacter(int entityId, int delta, int vacateOffices);
void cm_SendCancelCharacterActions(int characterId);
void cm_SendChainRecordLookup(int target_id, char op, char mode, short slot, char flag, int param);
void cm_SendChangeDesire(void);
void cm_SendChangePlayerIdentity(int player_id, int identity_id);
int cm_SendChatMessage(int channel, char* text);
void cm_SendCommandQueueInit(void);
void cm_SendCreateAction0x38(int actor_id, int target_id);
int cm_SendCutCommand55(void* entity, int kind, void* data);
void cm_SendDecreaseGameSpeed(void);
void cm_SendEntityLookup(int entity_id);
int cm_SendExecuteOffice(char* data);
void cm_SendKillTransporter(int transporter_id);
void cm_SendLogAction(int source);
void cm_SendRemoveLinkedObject(int entityId, int slotKind, int nodeId);
void cm_SendRemoveStraftat(int crime_id, int entity_id);
void cm_SendSetAttribute(void);
void cm_SendSetGebUpgrade(int building_id);
int cm_SendSetHE(char mode, unsigned char* e);
void cm_SendSwapEntityModel(int entityId, char* modelName);
void cm_SendTraceEnd(int source);
void cm_SendUpdateCutsceneEntitySlot(int slotId, void* payload);
void cm_SendUpdateSlot80(char* data, char slot_kind);
int cm_StageRawPacketPayload(unsigned short n, void* src);
int cm_StartUseTrank(int a1, int a2, int a3, unsigned char* a4);
void cm_SubtractCrimeGrid(int key, unsigned char kind);
int cm_TestCommandResult(int cmd, int dummy, char* result);
extern int * cut_ActiveCutscene;
extern int cut_NextCutsceneId;
void lb_AppendChatLog(int a, int b, char* s);
int lb_RequestToggleReady(int a1);
extern char str_dummy_TUER[];
#endif


int __cdecl cm_CheckCommandGroup(char* cmd_payload);
int __cdecl cm_ExKillSpieler(int cmd);
extern unsigned char g_alchemy_entity_table[928];
extern int g_game_speed_value;

#ifndef REBREW_SERVER
int __cdecl cm_AreQueuedCommandsDone(void);
extern char cm_AttributePacketData[];
void __cdecl cm_BeginCommandSync(void);
void __cdecl cm_BeginSecondaryPacketDelta(int* p);
extern int cm_CommandQueueCount;
extern void * cm_CommandQueueFreeHead;
extern char * cm_CommandQueueHead;
extern unsigned int cm_CommandSyncEnd;
extern unsigned int cm_CommandSyncStart;
extern unsigned int cm_CommandTick;
int __cdecl cm_CountOccupiedBuildingStats(char* building);
void __cdecl cm_DistributeStartingWares(int count, int size, int* faces);
void __cdecl cm_EndCommandSync(void);
int __cdecl cm_EnqueueCommand(char* src);
int __cdecl cm_FindFreeCrimeSlot(void);
int __cdecl cm_FlushPendingDataPackets(void);
extern char cm_GameSpeedSetting[];
int __cdecl cm_GetBuildingSlotCount(unsigned char* cmd);
int __cdecl cm_GetCommandStatus(int i);
extern unsigned char cm_IncomingPacketData[];
void __cdecl cm_InitCommandQueue(void);
void __cdecl cm_InitCommandQueuePool(void);
void __cdecl cm_InitCrimeRecords(void);
extern char cm_LastBuildingId[];
extern int cm_LastCrimeId;
extern int cm_LastEntityId;
extern char cm_LastObjectId[];
extern char * cm_LoadBuf;
extern unsigned int cm_LoadBufOffset;
extern unsigned char cm_RawPacketPayloadBuf[1024];
extern int cm_ReassembledCommandLen;
int __cdecl cm_RecvSceneInitPacket(void);
void __cdecl cm_RecycleCommandQueueNode(char* node);
void __cdecl cm_RequestCancelEntityEvent(int entity_id);
int __cdecl cm_RequestChTalkAction(char* actorName, int arg1, int arg2, char* targetName);
void __cdecl cm_RequestChangePlayerHe(int entity_id, int kind, int unused);
void __cdecl cm_RequestChrMoveToUniverse(int a1, int a2, int a3, char* dummyName);
void __cdecl cm_RequestChrWalkToDummy(int charId, int gebId, int objId, char* text);
void __cdecl cm_RequestClearEvidenceLink(int key, int owner, int unused);
void __cdecl cm_RequestClearLagerslot(int entity_id, unsigned short item_id);
void __cdecl cm_RequestDestroyBuilding(int value);
void __cdecl cm_RequestIncreaseGameSpeed(void);
void __cdecl cm_RequestKillSpieler(int entityId, int flag);
void __cdecl cm_RequestLinkEvidence(int evidenceKey, int ownerId);
void __cdecl cm_RequestModifyEntityLevel(int entityId, int index, int delta);
void __cdecl cm_RequestModifyHealth(int entityId, int delta);
void __cdecl cm_RequestReduceLifespan(int entityId, int amount, int flag);
void __cdecl cm_RequestRemoveCutscene(int cutsceneId);
void __cdecl cm_RequestRemoveCutsceneParticipant(int cutsceneId, int participantId);
int __cdecl cm_RequestSendCutInfo(int a1, int a2);
void __cdecl cm_RequestSendGameHeader(int totalBytes);
void __cdecl cm_RequestSetWohnsitz(int entity_id, int building_id);
void __cdecl cm_RequestUpdateBuildingSmoke(int building_id);
void __cdecl cm_RequestUpdateEconomyStats(void* src);
void __cdecl cm_RequestUpdateResidenceDecor(int entityId);
void __cdecl cm_RequestUpdateStraftatState(int actorId, int targetId, int actionId, int mode);
void __cdecl cm_RequestUseGate(int actorId, int buildingId, int value);
void __cdecl cm_RequestWalkOnPath(int entity_id, int x, int y, int target_id);
void __cdecl cm_ResetCommandQueue(void);
int __cdecl cm_ResolveSpecialEntityId(int a1, int value);
int __cdecl cm_RunApsSparen(void);
int __cdecl cm_RunDummyBeruf(void);
int __cdecl cm_RunDummyUnversehrtheit(void);
extern int cm_SaveRequestSlot;
extern char cm_SecondaryPacketDelta[];
int __cdecl cm_SendAllocClientSpieler(int a, int b, short c, char d, int e, char f, char g, char* s1, char* s2);
int __cdecl cm_SendAllocCutscene(void* source);
void __cdecl cm_SendBlockCharacter(int entityId, int delta, int vacateOffices);
void __cdecl cm_SendCancelCharacterActions(int characterId);
void __cdecl cm_SendChainRecordLookup(int target_id, char op, char mode, short slot, char flag, int param);
void __cdecl cm_SendChangeDesire(void);
void __cdecl cm_SendChangePlayerIdentity(int player_id, int identity_id);
int __cdecl cm_SendChatMessage(int channel, char* text);
void __cdecl cm_SendCommandQueueInit(void);
void __cdecl cm_SendCreateAction0x38(int actor_id, int target_id);
int __cdecl cm_SendCutCommand55(void* entity, int kind, void* data);
void __cdecl cm_SendDecreaseGameSpeed(void);
void __cdecl cm_SendEntityLookup(int entity_id);
int __cdecl cm_SendExecuteOffice(char* data);
void __cdecl cm_SendKillTransporter(int transporter_id);
void __cdecl cm_SendLogAction(int source);
void __cdecl cm_SendRemoveLinkedObject(int entityId, int slotKind, int nodeId);
void __cdecl cm_SendRemoveStraftat(int crime_id, int entity_id);
void __cdecl cm_SendSetAttribute(void);
void __cdecl cm_SendSetGebUpgrade(int building_id);
int __cdecl cm_SendSetHE(char mode, unsigned char* e);
void __cdecl cm_SendSwapEntityModel(int entityId, char* modelName);
void __cdecl cm_SendTraceEnd(int source);
void __cdecl cm_SendUpdateCutsceneEntitySlot(int slotId, void* payload);
void __cdecl cm_SendUpdateSlot80(char* data, char slot_kind);
int __cdecl cm_StageRawPacketPayload(unsigned short n, void* src);
int __cdecl cm_StartUseTrank(int a1, int a2, int a3, unsigned char* a4);
void __cdecl cm_SubtractCrimeGrid(int key, unsigned char kind);
int __cdecl cm_TestCommandResult(int cmd, int dummy, char* result);
extern int * cut_ActiveCutscene;
extern int cut_NextCutsceneId;
void __cdecl lb_AppendChatLog(int a, int b, char* s);
int __cdecl lb_RequestToggleReady(int a1);
extern char str_dummy_TUER[];
#endif

#endif /* COMMAND_H */
