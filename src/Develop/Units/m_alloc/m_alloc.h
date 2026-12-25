#ifndef M_ALLOC_H
#define M_ALLOC_H

#include "../../game_common.h"

/* Memory Allocation Functions */
extern void* m_alloc(unsigned int size, const char* tag);
extern void m_FreeTracked(void* ptr);

/* Pool Functions. Native m_PoolAlloc (GOLDTL 0x41e1d0) reads/writes *head
 * and m_pool_free (0x41e2e0) reads/writes *pool, so both take the pool-head
 * storage address (the char[N] pool array decays to it). Prototypes stay
 * void*: callers pass char[N] pools and void* heads interchangeably.
 * No m_PoolFree symbol exists in any target; canonical free is m_pool_free. */
extern void* m_PoolAlloc(void* head, int size, int max_items);
extern void m_pool_free(void* pool, void* item);

#ifndef REBREW_SERVER
void ch_AssertValidCharacterSlot(char* p);

/* Client-only callers; declared in server sources these move server code. */
int GetRndSubObjectHandle(int* a, char** name);
int KillEmitter(int* allocation);
int SetEmitterDirection(char** a, int* x, int* y, int* z);
int SetEmitterMaxTrigger(char** a, int* c);
void ch_FreeMap(int allocation);
int SetEmitterVelocity(char** obj, int* x, int* y, int* z);
int SetParticlePos(char** a, int* x, int* y, int* z);
unsigned int ch_BuildWalkPathBuffer(int self);

char* d2_LoadObj(int idx, const char* path);

char* d3_LoadCachedModel(char* path, char* name);

void d3_ReleaseAGFMesh(char* e);

#if !defined(REBREW_GOLD)
void d3_SetSkyLayerTexture(void* owner, const char* name);
#endif

int evt_FreeScript(char* script);

struct VAL_OBJ;
void ch_ValidateActorPtrs(struct VAL_OBJ* o);

struct Group;
void d2_ReleaseSurfaceGroup(struct Group* g);

struct D3DTexture8Com;
void d3_LoadTextureFromFile(
	char* name,
	int format,
	struct D3DTexture8Com** tex,
	unsigned char mips,
	unsigned int width,
	unsigned int height
);

int SetEmitterAmplitude(char** a, int* x, int* y, int* z, int* w, int* v);
int SetEmitterColor(char** a, char* r, char* g, char* b, char* al);
int SetEmitterFlags(
	char** a,
	int* s,
	unsigned char* k,
	unsigned char* b5,
	unsigned char* b6,
	unsigned char* b7,
	unsigned char* c0
);
int SetEmitterIsTrigger(int* o, unsigned char* p);
int SetEmitterPhasespeed(char** a, int* x, int* y, int* z, int* w, int* v);
int SetEmitterTextureMode(char** a, unsigned char* k);
int SetEmitterTimeAndAlpha(char** a, int* x, int* y, int* z, int* w);
int SetEmitterTriggerOnce(char** a, unsigned char* v);
int TriggerEmitter(char** emitterRef);
void ahm_FreeAlchemyPrototypes(void);
int ahm_LoadAlchemyDataIni(void);
int bio_rd_array_quick(void* f, int count, void** out);
void* ch_Create(void);
void ch_FreeAuxData(char* p);
char* d2_BuildShapeBank(char* list);
void d2_DestroyAllHudPanels(void);
void d2_DestroyElement(int id);
void d2_DispatchDebugHotkey(void);
extern int d2_HudTopBarWindowId;
#if defined(REBREW_GOLD)
void d2_InitHudPanels(int resource_id);
#else
void d2_InitHudPanels(char* name);
#endif
void d2_LoadCityMapImage(void);
void d2_RefreshTownView(unsigned char a0, int a1);
void d2_ReleaseOverlaySprite(void* node);
int d2_Show(int idx, char* path);
void d2_UpdateFloatingStatTexts(void);
extern void* d3_ActiveLights;
char d3_CollectActiveMeshObjects(char* e, char* ctx);
char* d3_CollectObjectsInBounds(char* src, float* lo, float* hi);
int* d3_CreateRain(int count);
int d3_EnumerateDisplayAdapters(unsigned int minWidth, unsigned int minHeight, unsigned char windowed);
void d3snd_FreeSoundSources(void);
void d3_FreeMeshObject(char* o);
void d3_FreeQuadtreeNode(char** n);
void d3_InitLightBuffers(int nlist, int nactive);
extern int d3_LightSortCount;
extern void* d3_LightSortList;
extern int d3_MaxLightListCount;
void d3_ReadObjectEvents(void* r, char* o);
void d3_RebuildSceneQuadtree(void);
void d3_RemoveDisplayAdapter(int idx);
void d3_ResetLightBuffers(void);
void d3_SetEffectPosition(char* p, float* position);
char d3_SetObjectEvent(char* o, int idx, int id, char* name);
char d3e_RegisterSceneEvent(char* scene, int idx, int id, char* name);
void d3s_AllocCache(int count, int maxAge);
void d3s_CreateCache(int a, int b);
void d3s_FreeCache(void);
#if !defined(REBREW_GOLD)
char* d3sm_CreateMap(int* floor, int n, int mode);
#endif
void d3snd_Shutdown(void);
void d3snd_StopTrackedVoices(void);
void d3sndw_Shutdown(void);
int ecmd_SetPos(char** objectRef, int* posX, int* posY, int* posZ);
int evt_SetEmitterSize(char** objectRef, int* firstValue, int* secondValue, int* thirdValue);
extern int d3_LightBufferResetSlot;
void gm_AllocAmbientAnimals(void);
void gm_FreeAmbientAnimalSlots(void);
void hp_SyncProdSetting(char* p);
void ls_CaptureSavePreview(void);
struct HP_PROD_ENTRY;
void ls_FreeProdNodes(struct HP_PROD_ENTRY* p);
int m_UnlinkAndFreeNode(char* a);
int main_CreateGameWindowAndDevice(int topmost);
int main_InitRuntime(void);
int msx_OpenDigOutput(int* out, int channels, int bits, int rate);
int msx_ReleaseWaveDriver(int* waveDriver);
int sb_Init(int id, int count, int a, int b, int c);
int sb_ReleaseSampleBank(char* a0);
int sbs_RemoveSetSamples(char* set, char* name);
int shp_Convert24To16(char* raw);
int shp_Convert8To16(char* raw);
char* shp_EncodeSpriteBlock(int a1, int a2, int width, int height, int a5, unsigned char a8, int a7);
void snd_ReleaseAllSampleBanks(void);
extern char str_ch_Create_Character[20];
int tr_AllocTraceBuffer(unsigned short count);
void tr_FreeStartupBuffer(void);
int vfs_EvictOldestCacheEntry(void);
void vfs_ShutdownResources(void);
#endif

void m_pool_free_all(struct M_POOL_BLOCK** head);
void* m_pool_first(struct M_POOL_BLOCK* head, int* it);
void* m_pool_next(int* it);
extern char str_main[5];

#ifndef REBREW_SERVER
extern char* sb_Voices;
extern unsigned int tb_TimeCaps[2];
extern int tb_TimerId;
#endif

#endif /* M_ALLOC_H */
