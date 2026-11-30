#ifndef COMMAND_H
#define COMMAND_H

#include "../../game_common.h"
#include "../../game_structs.h"

/* Common command module declarations */
extern int __cdecl srv_PutConnSCommand(unsigned int* player, unsigned char* data);
extern void __cdecl cm_ClosePlayerConnection(char* player_ptr);

/* Lobby commands (lobbycommands.c) */
extern int __cdecl lb_ExPlayerlist(unsigned int* cmd, unsigned char* result);
extern int __cdecl lb_ExPlayerReadyStatus(unsigned int* cmd, unsigned char* result);
extern int __cdecl lb_ExLobbyServerCommand(unsigned int* cmd, int result);
extern int __cdecl lb_ExPlayerRecordBroadcast(unsigned int* player, unsigned char* msg);
#ifndef REBREW_SERVER
int __cdecl cm_SendSlotReleaseById(int a1);
int __cdecl cm_AppendDesireDelta(unsigned char kind, int value);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
void __cdecl cm_PruneCompletedStraftaten(void);
void __cdecl cm_RequestSellObjekt(char* e);
int __cdecl cm_UpdateStraftatState(int a, int b, unsigned int st, int flag);
void __cdecl cm_RequestSetEntityLevel(int entityId, char level);
#endif

#ifndef REBREW_SERVER
void* __cdecl gv_PickRandomFieldEntry(unsigned char* e);
void __cdecl cm_RequestPlayAnimation(int entity_id, int anim_name, char count);
int __cdecl cm_FlushCommandQueue(void);
#endif

#endif /* COMMAND_H */
