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
int __cdecl SetEmitterMaxTrigger(char** a, int* c);
void __cdecl ch_FreeMap(int allocation);
int __cdecl SetEmitterVelocity(char** obj, int* x, int* y, int* z);
int __cdecl SetParticlePos(char** a, int* x, int* y, int* z);
unsigned int __cdecl ch_BuildWalkPathBuffer(int self);
#endif

#ifndef REBREW_SERVER
char* __cdecl d2_LoadObj(int idx, const char* path);
#endif

#ifndef REBREW_SERVER
char* __cdecl d3_LoadCachedModel(char* path, char* name);
#endif

#ifndef REBREW_SERVER
void __cdecl d3_ReleaseAGFMesh(char* e);
#endif

#ifndef REBREW_SERVER
void __cdecl d3_SetSkyLayerTexture(void* a1, int assetName);
#endif

#ifndef REBREW_SERVER
int __cdecl evt_FreeScript(char* script);
#endif

#endif /* M_ALLOC_H */
