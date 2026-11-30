#ifndef CH_QUEUE_H
#define CH_QUEUE_H

#include "Develop/client_types.h"

/* Inferred occupancy view of a 0x194-byte action slot; payload remains opaque. */
typedef struct CH_QUEUE_SLOT {
    int belegt;
    unsigned char unbekannt_004[0x190];
} CH_QUEUE_SLOT;

CH_QUEUE_SLOT* __cdecl ch_GetFreeQueueEntry(void);
struct CH_ACTION;
void __cdecl ch_ExecFinishAnimation(struct CH_ACTION* task);
int __cdecl ch_RemoveQueueEntry(char* task);
int __cdecl ch_CancelActionQueue(char* object);
int __cdecl ch_ClearActionQueue(void* object);
void __cdecl ch_ValidateActionLinks(void* object, void* task);
char* __cdecl ch_InsertAction(char* object, char* position, int kind, ...);

/* Native startup clears exactly 64 entries; declaration only, owner unresolved. */
/* ADDRESS: GOLDTL 0x014d0c40 */
/* ADDRESS: GOLD 0x01469700 */
extern CH_ACTION_DECLARATION ch_ActionDefinitions[64];

#ifndef REBREW_SERVER
unsigned int __cdecl ch_BuildWalkPath(int rec, int gridContext);
#endif
void __cdecl ch_ExecuteAttachAnimation(char* task);
void __cdecl ch_RunWalkToRandomDummy(char* ev);
void __cdecl ch_RunAnimationEvent(char* ev);

#endif
