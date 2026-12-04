#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern char str_renovieren[];

ENTITY_TABLE_ENTRY* __cdecl gm_GetEntityTableEntry(char* entity);
void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendTraceEnd(char* s);
void __cdecl cm_RequestMoveCredits(int a, int b, char c, int n);
void __cdecl cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLDTL 0x004978d0 */
/* ADDRESS: GOLDDE 0x00486350 */
int __cdecl ai_RunRepairBuilding(char* entity, char* repairReq, char* treasuryReq)
{
    char msg[0xf8];
    ENTITY_TABLE_ENTRY* entry;

    memset(msg, 0, sizeof(msg));
    msg[4] = 0x1c;
    ((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
    ((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
    msg[0x36] = 1;
    *(int*) (msg + 0x58) = *(int*) (repairReq + 4);
    *(int*) (msg + 0x5c) = *(int*) (repairReq + 0x10);
    cm_SendLogAction(str_renovieren);
    cm_RequestMoveCredits(-1, *(int*) (treasuryReq + 4), gm_ActiveTownIndex,
        (*(float*) (repairReq + 0x14)));
    cm_SendCopyEntityData(msg);
    cm_SendTraceEnd(str_renovieren);
    entry = gm_GetEntityTableEntry(entity);
    if (entry != 0) {
        entry->f_44 = entry->f_44 + *(float*) (repairReq + 0x14);
    }
    return 0xf;
}
