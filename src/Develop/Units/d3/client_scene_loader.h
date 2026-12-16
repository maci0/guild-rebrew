#ifndef CLIENT_SCENE_LOADER_H
#define CLIENT_SCENE_LOADER_H

/* Inferred callback name; native calls pass three full-width integers. */
typedef void (*SCENE_PROGRESS)(int stage, int done, int total);

#ifdef REBREW_GOLD
void d3_ReloadAllTextures(int selector, SCENE_PROGRESS progress);
char d3_LoadSceneStream(const char* filename, void* stream, SCENE_PROGRESS progress);
#else
/* Inferred context names; native callback reads match these five slots. */
typedef struct SCENE_PROGRESS_CONTEXT {
	SCENE_PROGRESS fn;
	int id;
	int total;
	int count;
	char skip;
} SCENE_PROGRESS_CONTEXT;

void d3_ReloadSceneTextureSurfaces(SCENE_PROGRESS progress);
void d3_ConfigureSceneRenderQuality(
	unsigned char floor_mipmapping,
	int unused,
	unsigned char texture_mip_skip,
	unsigned int requested_shadow_texture_size,
	SCENE_PROGRESS progress
);
void d3_ReloadSceneResources(int mask, int id, SCENE_PROGRESS progress);
char d3_ReloadObjectResourcesCallback(char* object, SCENE_PROGRESS_CONTEXT* context);
char d3_LoadScene(const char* filename, void* stream, SCENE_PROGRESS progress);
#endif

void d2_UpdateSceneLoadProgress(int mode, int done, int total);
int d3_LoadSceneAndTerrain(void* stream);
int ecmd_LoadScene(char** filename);

#ifndef REBREW_SERVER
char d3_ApplyBuildingTextureSet(char* obj, unsigned char* ent);
#endif

#ifndef REBREW_SERVER
char d3_ClassifySceneLightNode(char* node, char* cam);
#endif

#ifndef REBREW_SERVER
char d3_CollectEscapePointsCallback(char* name, char** arr);
#endif

#ifndef REBREW_SERVER
char d3_CollectObjectCallback(int v, int* list);
#endif

#ifndef REBREW_SERVER
void d3_DetachEntitySceneSubtree(int sceneSlotId);
#endif

#ifndef REBREW_SERVER
char* d3_FindCachedModel(const char* name);
#endif

#ifndef REBREW_SERVER
int d3_GetTextureMemorySize(char* a, int unused);
#endif

#ifndef REBREW_SERVER
typedef struct D3_TERRAIN_TEX D3_TERRAIN_TEX;
int d3_GetTerrainMemorySize(D3_TERRAIN_TEX* terrain, char flag);
#endif

#ifndef REBREW_SERVER
void d3_PackTextureFlags(unsigned char* a, unsigned char* o1, unsigned char* o2);
#endif

#ifndef REBREW_SERVER
char d3_SelectMatchingTextureSet(void* self, void* other);
#endif

#ifndef REBREW_SERVER
void d3_SetNodeScale(char* p, int* v);
#endif

#ifndef REBREW_SERVER
char d3_SetupD3DLight(int index, char* e, float scale, float* m4, float* m7);
#endif

#ifndef REBREW_SERVER
#endif

#ifndef REBREW_SERVER
int d3_SpawnBlutlacheEffect(char* e);
#endif

#ifndef REBREW_SERVER
char d3_UpdateParticleSystem(unsigned char* P, int pos);
#endif

#ifndef REBREW_SERVER
int d2_TurnBookPages(void* book, signed char dir);
#endif

#ifndef REBREW_SERVER
void d3_ParseTextBlock(void* stream, void* tbl, int count, int user);
#endif

#ifndef REBREW_SERVER
void d3_ReloadFloorTextureSlots(void* o);
#endif

#ifndef REBREW_SERVER
struct D3_SCENE_CTX;
struct D3_SCENE_OBJ;
char d3_MoveObjectToScene(struct D3_SCENE_OBJ* o, struct D3_SCENE_CTX* from, struct D3_SCENE_CTX* to);
#endif

#ifndef REBREW_SERVER
struct Box;
struct Corner;
struct Corner* d3_TransformBoundsCorners(struct Box* b, float* o, float* m);
#endif

int d3_FreeRenderVertexBuffers(void);
char d3_MatchObjectNameCallback(int scene_object, int search_name);
int d3_ReloadFloorTextureSlot(char* floor, int name, int idx);
void d3_SetHighlightMode(unsigned char a);
void d3_SetTextureRootPath(int path);
char d3_SpawnCombatFlagObjects(char* dummy);
#endif
