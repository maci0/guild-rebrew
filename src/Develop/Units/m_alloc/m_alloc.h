#ifndef M_ALLOC_H
#define M_ALLOC_H

#include "../../game_common.h"

/* Memory Allocation Functions */
extern void* __cdecl m_alloc(unsigned int size, const char* tag);
extern void __cdecl m_FreeTracked(void* ptr);

/* Pool Functions */
extern void* __cdecl m_PoolAlloc(void* head, int size, int max_items);
extern void __cdecl m_PoolFree(void* pool, void* item);

#ifndef REBREW_SERVER
void __cdecl ch_AssertValidCharacterSlot(char* p);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
int __cdecl GetRndSubObjectHandle(int* a, char** name);
int __cdecl KillEmitter(int* allocation);
int __cdecl SetEmitterDirection(char** a, int* x, int* y, int* z);
#endif

#endif /* M_ALLOC_H */
