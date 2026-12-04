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

#endif /* COMMAND_H */
