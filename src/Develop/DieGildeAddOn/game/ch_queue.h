#ifndef CH_QUEUE_H
#define CH_QUEUE_H

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

/* Inferred occupancy view of a 0x194-byte action slot; payload remains opaque. */
typedef struct CH_QUEUE_SLOT {
	int belegt;
	unsigned char unbekannt_004[0x190];
} CH_QUEUE_SLOT;

CH_QUEUE_SLOT* ch_GetFreeQueueEntry(void);
struct CH_ACTION;
void ch_ExecFinishAnimation(struct CH_ACTION* task);
int ch_RemoveQueueEntry(char* task);
int ch_CancelActionQueue(char* object);
int ch_ClearActionQueue(void* object);
void ch_ValidateActionLinks(void* object, void* task);
char* ch_InsertAction(char* object, char* position, int kind, ...);

/* Native startup clears exactly 64 entries; declaration only, owner unresolved. */
/* ADDRESS: GOLDTL 0x014d0c40 */
/* ADDRESS: GOLD 0x01469700 */
extern CH_ACTION_DECLARATION ch_ActionDefinitions[64];

#ifndef REBREW_SERVER
unsigned int ch_BuildWalkPath(int rec, int gridContext);
#endif
void ch_ExecuteAttachAnimation(char* task);
void ch_RunWalkToRandomDummy(char* ev);
void ch_RunAnimationEvent(char* ev);

#endif
