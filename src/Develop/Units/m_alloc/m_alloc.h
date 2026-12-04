#ifndef M_ALLOC_H
#define M_ALLOC_H

#include "../../game_common.h"

/* Memory Allocation Functions */
extern void* m_alloc(unsigned int size, const char* tag);
extern void m_FreeTracked(void* ptr);

/* Pool Functions */
extern void* m_PoolAlloc(void* head, int size, int max_items);
extern void m_PoolFree(void* pool, void* item);

#ifndef REBREW_SERVER
void ch_AssertValidCharacterSlot(char* p);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
int GetRndSubObjectHandle(int* a, char** name);
int KillEmitter(int* allocation);
int SetEmitterDirection(char** a, int* x, int* y, int* z);
int SetEmitterMaxTrigger(char** a, int* c);
void ch_FreeMap(int allocation);
int SetEmitterVelocity(char** obj, int* x, int* y, int* z);
int SetParticlePos(char** a, int* x, int* y, int* z);
unsigned int ch_BuildWalkPathBuffer(int self);
#endif

#ifndef REBREW_SERVER
char* d2_LoadObj(int idx, const char* path);
#endif

#ifndef REBREW_SERVER
char* d3_LoadCachedModel(char* path, char* name);
#endif

#ifndef REBREW_SERVER
void d3_ReleaseAGFMesh(char* e);
#endif

#ifndef REBREW_SERVER
void d3_SetSkyLayerTexture(void* a1, int assetName);
#endif

#ifndef REBREW_SERVER
int evt_FreeScript(char* script);
#endif

#ifndef REBREW_SERVER
struct VAL_OBJ;
void ch_ValidateActorPtrs(struct VAL_OBJ* o);
#endif

#ifndef REBREW_SERVER
struct Group;
void d2_ReleaseSurfaceGroup(struct Group* g);
#endif

#ifndef REBREW_SERVER
struct unk_436ff0;
void d3_LoadTextureFromFile(char* name, int format, struct unk_436ff0** tex, unsigned char mips, unsigned int width, unsigned int height);
#endif

#endif /* M_ALLOC_H */
