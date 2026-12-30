#ifndef CLIENT_SCENE_LOADER_H
#define CLIENT_SCENE_LOADER_H

/* Inferred callback name; native calls pass three full-width integers. */
typedef void (*SCENE_PROGRESS)(int stage, int done, int total);

/* Inferred context names; native callback reads match these five slots. */
typedef struct SCENE_PROGRESS_CONTEXT {
	SCENE_PROGRESS fn;
	int id;
	int total;
	int count;
	char skip;
} SCENE_PROGRESS_CONTEXT;

#ifdef REBREW_GOLD
void ts_ValidateAll(int selector, SCENE_PROGRESS progress);
char d3_LoadScene(const char* filename, void* stream, SCENE_PROGRESS progress);
#else
void ts_ValidateAll(SCENE_PROGRESS progress);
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

void main_HandleLoadingProgress(int mode, int done, int total);
int d3_LoadSceneAndTerrain(void* stream);
int ecmd_LoadScene(char** filename);

#ifndef REBREW_SERVER
char init_SelectUpgradeSet(char* obj, unsigned char* ent);

char d3_ClassifySceneRenderNode(char* node, char* cam);

char cmb_GetNearestEscapeHelper(char* name, char** arr);

char d3_CollectObjectCallback(int v, int* list);

void init_ObjectDestroyCallback(int sceneSlotId);

char* d3_GetStock(const char* name);

int d3_GetTextureMemorySize(char* a, int unused);

typedef struct D3_TERRAIN_TEX D3_TERRAIN_TEX;
int d3_GetTerrainMemorySize(D3_TERRAIN_TEX* terrain, char flag);

void ts_CreateLoadValues(unsigned char* a, unsigned char* o1, unsigned char* o2);

char SelectAllTextureSetsHelper(void* self, void* other);

void d3_SetNodeScale(char* p, int* v);

char d3_SetupD3DLight(int index, char* e, float scale, float* m4, float* m7);

int d3_SpawnBlutlacheEffect(char* e);

char d3t_PartUpdSphereFlow(unsigned char* P, int pos);

int sv_ChangeBookPage(void* book, signed char dir);

void d3_ParseTextBlock(void* stream, void* tbl, int count, int user);

void d3_ReloadFloorTextureSlots(void* o);

struct D3_SCENE_CTX;
struct D3_SCENE_OBJ;
char d3_MoveObject2Universe(struct D3_SCENE_OBJ* o, struct D3_SCENE_CTX* from, struct D3_SCENE_CTX* to);

struct Box;
struct Corner;
struct Corner* d3q_GetBBox(struct Box* b, float* o, float* m);
#endif

int d3_FreeRenderVertexBuffers(void);
char d3t_CheckName(int scene_object, int search_name);
int d3fl_ReplaceTexture(char* floor, int name, int idx);
void d3_SetHighlightMode(unsigned char a);
void ts_InitDir(int path);
char cmb_CreateEscapeFlagsHelper(char* dummy);
#endif
