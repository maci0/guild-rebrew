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
void ch_Null(struct CH_ACTION* task);
int ch_DeleteAction(char* task);
int ch_Abort(char* object);
int ch_DeleteActionQueue(void* object);
void ch_CheckActionDependencies(void* object, void* task);
char* ch_InsertAction(char* object, char* position, int kind, ...);

#ifndef REBREW_SERVER
unsigned int ch_WalkOnPathInit(int rec, int gridContext);
#endif
void ch_ChangeMesh(char* task);
void ch_WalkToRandomDummy(char* ev);
void ch_SittingDown(char* ev);

#endif
