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


#ifndef REBREW_SERVER
int SetEmitterAmplitude(char** a, int* x, int* y, int* z, int* w, int* v);
int SetEmitterColor(char** a, char* r, char* g, char* b, char* al);
int SetEmitterFlags(char** a, int* s, unsigned char* k, unsigned char* b5, unsigned char* b6, unsigned char* b7, unsigned char* c0);
int SetEmitterIsTrigger(int *o, unsigned char *p);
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
void d2_InitHudPanels(char* name);
void d2_LoadCityMapImage(void);
void d2_RefreshTownView(unsigned char a0, int a1);
void d2_ReleaseOverlaySprite(char* p);
int d2_Show(int idx, char* path);
void d2_UpdateFloatingStatTexts(void);
extern void * d3_ActiveLights;
char d3_CollectActiveMeshObjects(char* e, char* ctx);
char* d3_CollectObjectsInBounds(char* src, float* lo, float* hi);
int* d3_CreateRain(int count);
int d3_EnumerateDisplayAdapters(unsigned int minWidth, unsigned int minHeight, unsigned char windowed);
void d3_FreeBuffer6b5d08(void);
void d3_FreeMeshObject(char* o);
void d3_FreeQuadtreeNode(char** n);
void d3_InitLightBuffers(int nlist, int nactive);
extern int d3_LightSortCount;
extern void * d3_LightSortList;
extern int d3_MaxLightListCount;
void d3_ReadObjectEvents(void* r, char* o);
void d3_RebuildSceneQuadtree(void);
void d3_RemoveDisplayAdapter(int idx);
void d3_ResetLightBuffers(void);
void d3_SetEffectPosition(char* p, float* position);
char d3_SetObjectEvent(char* o, int idx, int id, char* name);
char d3e_RegisterSceneEvent(char* o, int idx, int id, char* name);
void d3s_AllocCache(int count, int maxAge);
void d3s_CreateCache(int a, int b);
void d3s_FreeCache(void);
char* d3sm_CreateMap(int a1, int n, int a3);
void d3snd_Shutdown(void);
void d3snd_StopTrackedVoices(void);
void d3sndw_Shutdown(void);
int ecmd_SetPos(char** objectRef, int* posX, int* posY, int* posZ);
int evt_SetEmitterSize(char** a1, int* a2, int* a3, int* a4);
extern int g_6b8700;
void gm_AllocAmbientAnimals(void);
void gm_FreeAmbientAnimalSlots(void);
char* hp_FindProdSettingNode(int key);
void hp_SyncProdSetting(char* p);
void ls_CaptureSavePreview(void);
void ls_FreeListNodes(void* p);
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
extern char str_ch_Create_Character[];
int tr_AllocTraceBuffer(unsigned short count);
void tr_FreeStartupBuffer(void);
int vfs_EvictOldestCacheEntry(void);
void vfs_ShutdownResources(void);
#endif


#ifndef REBREW_SERVER
int __cdecl SetEmitterAmplitude(char** a, int* x, int* y, int* z, int* w, int* v);
int __cdecl SetEmitterColor(char** a, char* r, char* g, char* b, char* al);
int __cdecl SetEmitterFlags(char** a, int* s, unsigned char* k, unsigned char* b5, unsigned char* b6, unsigned char* b7, unsigned char* c0);
int __cdecl SetEmitterIsTrigger(int *o, unsigned char *p);
int __cdecl SetEmitterPhasespeed(char** a, int* x, int* y, int* z, int* w, int* v);
int __cdecl SetEmitterTextureMode(char** a, unsigned char* k);
int __cdecl SetEmitterTimeAndAlpha(char** a, int* x, int* y, int* z, int* w);
int __cdecl SetEmitterTriggerOnce(char** a, unsigned char* v);
int __cdecl TriggerEmitter(char** emitterRef);
void __cdecl ahm_FreeAlchemyPrototypes(void);
int __cdecl ahm_LoadAlchemyDataIni(void);
int __cdecl bio_rd_array_quick(void* f, int count, void** out);
void* __cdecl ch_Create(void);
void __cdecl ch_FreeAuxData(char* p);
char* __cdecl d2_BuildShapeBank(char* list);
void __cdecl d2_DestroyAllHudPanels(void);
void __cdecl d2_DestroyElement(int id);
void __cdecl d2_DispatchDebugHotkey(void);
extern int d2_HudTopBarWindowId;
void __cdecl d2_InitHudPanels(char* name);
void __cdecl d2_LoadCityMapImage(void);
void __cdecl d2_RefreshTownView(unsigned char a0, int a1);
void __cdecl d2_ReleaseOverlaySprite(char* p);
int __cdecl d2_Show(int idx, char* path);
void __cdecl d2_UpdateFloatingStatTexts(void);
extern void * d3_ActiveLights;
void __cdecl d3_AttachCachedModelParts(char* o, void* part, char* name);
char __cdecl d3_CollectActiveMeshObjects(char* e, char* ctx);
char* __cdecl d3_CollectObjectsInBounds(char* src, float* lo, float* hi);
int* __cdecl d3_CreateRain(int count);
int __cdecl d3_EnumerateDisplayAdapters(unsigned int minWidth, unsigned int minHeight, unsigned char windowed);
void __cdecl d3_FreeBuffer6b5d08(void);
void __cdecl d3_FreeMeshObject(char* o);
void __cdecl d3_FreeQuadtreeNode(char** n);
void __cdecl d3_InitLightBuffers(int nlist, int nactive);
extern int d3_LightSortCount;
extern void * d3_LightSortList;
extern int d3_MaxLightListCount;
void __cdecl d3_ReadObjectEvents(void* r, char* o);
void __cdecl d3_RebuildSceneQuadtree(void);
void __cdecl d3_RemoveDisplayAdapter(int idx);
void __cdecl d3_ResetLightBuffers(void);
void __cdecl d3_SetEffectPosition(char* p, float* position);
char __cdecl d3_SetObjectEvent(char* o, int idx, int id, char* name);
char __cdecl d3e_RegisterSceneEvent(char* o, int idx, int id, char* name);
void __cdecl d3s_AllocCache(int count, int maxAge);
void __cdecl d3s_CreateCache(int a, int b);
void __cdecl d3s_FreeCache(void);
char* __cdecl d3sm_CreateMap(int a1, int n, int a3);
void __cdecl d3snd_Shutdown(void);
void __cdecl d3snd_StopTrackedVoices(void);
void __cdecl d3sndw_Shutdown(void);
int __cdecl ecmd_SetPos(char** objectRef, int* posX, int* posY, int* posZ);
int __cdecl evt_SetEmitterSize(char** a1, int* a2, int* a3, int* a4);
extern int g_6b8700;
void __cdecl gm_AllocAmbientAnimals(void);
void __cdecl gm_FreeAmbientAnimalSlots(void);
char* __cdecl hp_FindProdSettingNode(int key);
void __cdecl hp_SyncProdSetting(char* p);
void __cdecl ls_CaptureSavePreview(void);
void __cdecl ls_FreeListNodes(void* p);
int __cdecl m_UnlinkAndFreeNode(char* a);
int __cdecl main_CreateGameWindowAndDevice(int topmost);
int __cdecl main_InitRuntime(void);
int __cdecl msx_OpenDigOutput(int* out, int channels, int bits, int rate);
int __cdecl msx_ReleaseWaveDriver(int* waveDriver);
int __cdecl sb_Init(int id, int count, int a, int b, int c);
int __cdecl sb_ReleaseSampleBank(char* a0);
int __cdecl sbs_RemoveSetSamples(char* set, char* name);
int __cdecl shp_Convert24To16(char* raw);
int __cdecl shp_Convert8To16(char* raw);
char* __cdecl shp_EncodeSpriteBlock(int a1, int a2, int width, int height, int a5, unsigned char a8, int a7);
void __cdecl snd_ReleaseAllSampleBanks(void);
extern char str_ch_Create_Character[];
int __cdecl tr_AllocTraceBuffer(unsigned short count);
void __cdecl tr_FreeStartupBuffer(void);
int __cdecl vfs_EvictOldestCacheEntry(void);
void __cdecl vfs_ShutdownResources(void);
#endif

#endif /* M_ALLOC_H */
