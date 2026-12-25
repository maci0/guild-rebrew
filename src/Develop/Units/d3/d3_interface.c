/* clang-format off */
#include <stdio.h>
#include "Develop/Units/d3/client_scene_loader.h"

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#include "Develop/Units/d3/d3_object_view_tl.h"
#endif
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include <string.h>
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/object_kinds.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_universe_view_gold.h"
#endif
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_d3d_device.h"
#include "Develop/Units/dd_vesa/dd_device.h"

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_mesh.h"
#endif
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_sorted_triangles.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/d3/d3_gold_scene_visit.h"
#include "Develop/Units/d3/d3_gold_scene_lookup.h"

#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#undef d3_FindSceneObject
#endif
/* clang-format on */

#if defined(REBREW_GOLD)
/* Offsets of the levels of detail of a model, their size and number, and of the part count of a mesh. */
#define MODEL_LODS 0x104
#define MODEL_LOD_SIZE 0x198
#define MODEL_LOD_COUNT 0x96c
#define MESH_PART_COUNT 0x1e0
#define LOAD_TEXTURE_SURFACE(texture) d3_LoadTextureSurface(texture, 0)
#endif

#if !defined(REBREW_GOLD)
/* Offsets of the levels of detail of a model, their size and number, and of the part count of a mesh. */
#define MODEL_LODS 0x40c
#define MODEL_LOD_SIZE 0x4a4
#define MODEL_LOD_COUNT 0x163c
#define MESH_PART_COUNT 0x1e4
#define LOAD_TEXTURE_SURFACE(texture) d3_LoadTextureSurface(texture)
#endif

#if defined(REBREW_GOLD)
/* Offsets in the drawing data of an object part and in its mesh. */
#define PART_MESH 0x10
#define PART_TEXTURES 0x14
#define PART_MATERIAL 0x18
#define PART_ANIMS 0x84
#define PART_ALPHA 0x190
#define MESH_TEXTURE_COUNT 0x1e0
#define MESH_RELEASE 0x1e8
#endif

#if !defined(REBREW_GOLD)
/* Offsets in the drawing data of an object part and in its mesh. */
#define PART_MESH 0x318
#define PART_TEXTURES 0x31c
#define PART_MATERIAL 0x320
#define PART_ANIMS 0x390
#define PART_ALPHA 0x49c
#define MESH_TEXTURE_COUNT 0x1e4
#define MESH_RELEASE 0x1ec
#endif

#if defined(REBREW_GOLD)
/* Offsets of the sibling, flags and child of an object and of the first mesh of a model. */
#define OBJECT_SIBLING 0x1f0
#define OBJECT_FLAGS 0x210
#define OBJECT_CHILD 0x1fc
#define MODEL_FIRST_MESH 0x104
#define RELOAD_TEXTURES() d3_ReloadAllTextures(0, 0)
#endif

#if !defined(REBREW_GOLD)
/* Offsets of the sibling, flags and child of an object and of the first mesh of a model. */
#define OBJECT_SIBLING 0x1f4
#define OBJECT_FLAGS 0x214
#define OBJECT_CHILD 0x200
#define MODEL_FIRST_MESH 0x40c
#define RELOAD_TEXTURES() d3_ReloadAllTextures(0)
#endif

#if defined(REBREW_GOLD)
#define d3_OWNER_OFFSET 0x10
#define d3_TABLE_OFFSET 0x14
#define d3_COUNT_OFFSET 0x1e0
#define d3_RESOURCE_OFFSET 0x64
#define d3_FLAG_OFFSET 0x68
#define d3_FLAG_BIT 0x80
#endif

#if !defined(REBREW_GOLD)
#define d3_OWNER_OFFSET 0x318
#define d3_TABLE_OFFSET 0x31c
#define d3_COUNT_OFFSET 0x1e4
#define d3_RESOURCE_OFFSET 0x50
#define d3_FLAG_OFFSET 0x54
#define d3_FLAG_BIT 0x40
#endif

#if defined(REBREW_GOLD)
#define SCENE_FOG_COLOR g_6334a0
#define d3_RenderedFaceCount g_fc2dcc
#endif

#if !defined(REBREW_GOLD)
#define SCENE_FOG_COLOR (*(int*) ((int) &d3_UniverseStateFlags + 4))
#endif
#define CTX_TABLE ((SceneCtx4432d0*) d3_Universes)

#if defined(REBREW_GOLD)
#define d3_SceneRenderListTail (*(int*) ((char*) d3_SceneRenderListTailSentinel + 0x318))
#define d3_TransferObjectSceneCallback d3_RefreshObjectEffects
#endif
#define PICK_CONTEXT_REQUIRED_MASK_OFFSET 0x4c

#if defined(REBREW_GOLD)
#define D3_ALIGN_FLAGS 0x210
#define ALIGN_TO_CAMERA 0x80
#define MESH_DEVICE_OBJECT 0x10
#define VTBL_GET_BOUNDS 0x1f4
#define CH_UPDATE_FLAG_OFF 0x96d
#endif

#if !defined(REBREW_GOLD)
#define D3_ALIGN_FLAGS 0x214
#define ALIGN_TO_CAMERA 0x20
#define MESH_DEVICE_OBJECT 0x318
#define VTBL_GET_BOUNDS 0x1f0
#define CH_UPDATE_FLAG_OFF 0x163d
#endif

#if defined(REBREW_GOLD)
#define CAM_VIS_OFF 0x211
#define CAM_VIS_MASK 0xfd
#endif

#if !defined(REBREW_GOLD)
#define CAM_VIS_OFF 0x214
#define CAM_VIS_MASK 0x7f
#endif

#if defined(REBREW_GOLD)
/* Offset of the link to the next object */
#define OBJECT_NEXT 0x1f0
#endif

#if !defined(REBREW_GOLD)
/* Offset of the link to the next object */
#define OBJECT_NEXT 0x1f4
#endif
#define LERP(a, b) (((b) - (a)) * t + (a))

#if defined(REBREW_GOLD)
/* Slot of the last blend. */
#define g_67a95c g_5fbcfc
#endif

#if defined(REBREW_GOLDDETL)
/* Slot of the last blend. */
#define g_67a95c g_62553c
#endif
#define SKY_COLOR (((Sky*) d3_ActiveSky)->color)
#define SLOT_COLOR ((Col*) d3_SceneLightingColors)

#if defined(REBREW_GOLD)
/* Gold computes the share of the next slot first. */
#define BLEND_SKY_CHANNEL(channel)                                                                                     \
	(f = SLOT_COLOR[n].channel * t, SKY_COLOR.channel = (int) (SLOT_COLOR[slot].channel * inv + f))
#endif

#if !defined(REBREW_GOLD)
/* Gold computes the share of the next slot first. */
#define BLEND_SKY_CHANNEL(channel)                                                                                     \
	(f = SLOT_COLOR[slot].channel * inv + SLOT_COLOR[n].channel * t, SKY_COLOR.channel = (int) f)
#endif

typedef struct MODEL_MESH {
	char pad0[MESH_PART_COUNT];
	unsigned int part_count;
} MODEL_MESH;

typedef struct MODEL_LOD {
	MODEL_MESH* mesh;
	int** textures;
	char pad8[MODEL_LOD_SIZE - 8];
} MODEL_LOD;

typedef struct MODEL_LOD_SET {
	char pad0[MODEL_LODS];
	MODEL_LOD lods[3];
	char pad1[MODEL_LOD_COUNT - MODEL_LODS - 3 * MODEL_LOD_SIZE];
	unsigned char count;
} MODEL_LOD_SET;

typedef struct MODEL_SCENE_OBJ {
	char pad0[0x1ec];
	MODEL_LOD_SET* model;
} MODEL_SCENE_OBJ;

#if defined(REBREW_GOLD)
typedef struct {
	char pad[0x28];
	int slot;
} SelectTexFace;

typedef struct {
	char pad0[0x10];
	SelectTexFace* face;
	SCENE_RESOURCE* tex;
	char pad18[0x10];
} SelectTexPoly;

typedef struct {
	char name[0x40];
} SelectTexCell;

typedef struct {
	char pad0[0x1e0];
	int count;
	int levels;
	char pad1e8[0x1c];
	SelectTexCell* cells;
} SelectTexMesh;

typedef struct {
	char pad0[0x04];
	SelectTexPoly* polys;
	char pad8[0x04];
	int poly_count;
	SelectTexMesh* mesh;
	SCENE_RESOURCE** tex;
	char pad18[0x17d];
	unsigned char lod;
} SelectTexObj;

typedef struct {
	char pad0[0x1ec];
	char* x1ec;
	char pad1f0[0x20];
	unsigned char flags;
} SelectTexEnt;

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x40 */
typedef struct {
	char used;
	char p1[0x3f];
} Cell;

/* SIZE 0x204 */
typedef struct {
	char p0[0x1e4];
	int count;
	int levels;
	char p1ec[0x14];
	Cell* cells;
} Mesh;

/* SIZE 0x5c */
typedef struct {
	char p0[0x58];
	int x58;
} Tex;

/* SIZE 0x4a2 */
typedef struct {
	char p0[0x318];
	Mesh* mesh;
	Tex** tex;
	char p320[0x181];
	unsigned char lod;
} Obj;

/* SIZE 0x215 */
typedef struct {
	char p0[0x1ec];
	int x1ec;
	char p1f0[0x24];
	unsigned char flags;
} Ent;

#endif
typedef struct D3_RELEASE_COL {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} D3_RELEASE_COL;

typedef struct D3_RELEASE_SLOT {
	char* name;
	int rest[30];
} D3_RELEASE_SLOT;

typedef void (*D3_MODEL_RELEASE_FN)(char*);

#if defined(REBREW_GOLD)
typedef struct D3_CLIP_VERTEX {
	float x;
	float y;
	float z;
	float w;
	char pad10[0x1c];
	float f2c;
	char pad30[0x10];
	unsigned char b40;
	unsigned char b41;
	unsigned char b42;
	unsigned char b43;
	char pad44[0xb];
	unsigned char b4f;
} D3_CLIP_VERTEX;

#endif
typedef VECTOR3 Vec3;

/* SIZE 0xc */
typedef Pal_1041d20 Pal;

/* SIZE 0x60 */
typedef struct {
	Vec3 a;
	Vec3 b;
	Pal pal[6];
} Slot;

/* SIZE 0x3dc, Gold 0x3e0 */
typedef struct {
	unsigned char b0;
	char p1[0x7f];
	int x80;
	int x84;
	char p88[0x34c];
	unsigned char b3d4;
	unsigned char b3d5;
	char p3d6[6];
#if defined(REBREW_GOLD)
	int x3dc;
#endif
} Level;

/* SIZE 0x3cc */
typedef struct {
	char p0[0x3c8];
	int x3c8;
} Cfg;

#if !defined(REBREW_GOLD)
/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} Vec3_d3_InitSceneLevel;

/* SIZE 0xc */
typedef struct {
	int color;
	float f4;
	float f8;
} Pal_d3_InitSceneLevel;

/* SIZE 0x60 */
typedef struct {
	Vec3_d3_InitSceneLevel a;
	Vec3_d3_InitSceneLevel b;
	Pal_d3_InitSceneLevel pal[6];
} Slot_d3_InitSceneLevel;

/* SIZE 0x218 */
typedef struct {
	char p0[0x1f4];
	void* next;
	void* prev;
	char p1fc[0x10];
	void* level;
	char p210[4];
	unsigned char flags;
	char p215[3];
} Ent_d3_InitSceneLevel;

/* SIZE 0x3dc */
typedef struct {
	char p0[0x80];
	Ent_d3_InitSceneLevel* e80;
	Ent_d3_InitSceneLevel* e84;
	Ent_d3_InitSceneLevel* e88;
	Vec3_d3_InitSceneLevel pos;
	Vec3_d3_InitSceneLevel rot;
	void* xa4;
	void* xa8;
	int xac;
	int xb0;
	int xb4;
	int xb8;
	Vec3_d3_InitSceneLevel amb;
	Vec3_d3_InitSceneLevel dir;
	Pal_d3_InitSceneLevel tmpl;
	Pal_d3_InitSceneLevel pal[6];
	Slot_d3_InitSceneLevel slots[7];
	char p3c8[4];
	int x3cc;
	int x3d0;
	char p3d4[4];
	int x3d8;
} Level_d3_InitSceneLevel;

typedef struct Item {
	char pad[0x54];
	unsigned char flags;
	char pad2[0x1b];
} Item;

#endif
typedef struct {
	char pad0[0x80];
	char* f80;
	char* f84;
	int f88;
	float f8c;
	float f90;
	float f94;
	float f98;
	float f9c;
	float fa0;
	char* fa4;
	char* fa8;
	int fac;
	char padb0[8];
	int fb8;
	float fbc;
	float fc0;
	float fc4;
	float fc8;
	float fcc;
	float fd0;
	int fd4;
	int fd8;
	int fdc;
	char fe0[0x48];
	char f128[0x2a0];
	char pad3c8[4];
	int f3cc;
	int f3d0;
	char pad3d4[4];
	int f3d8;
#ifdef REBREW_GOLD
	unsigned char f3dc;
#endif
} SceneCtx4432d0;

/* SIZE 0x3dc */
typedef struct {
	int used;
	char p4[0x344];
	int res;
#if defined(REBREW_GOLD)
	char p34c[0x94];
#else
	char p34c[0x90];
#endif
} Slot_d3_SelectSceneContext;

typedef struct D3_SCENE_OBJ {
#if defined(REBREW_GOLD)
	char pad000[0x1f0];
#else
	char pad000[0x1f4];
#endif
	struct D3_SCENE_OBJ* next;
	struct D3_SCENE_OBJ* prev;
	struct D3_SCENE_CTX* scene;
} D3_SCENE_OBJ;

/* SIZE 0x200 */
typedef struct D3_SCENE_CTX {
	char pad00[0x80];
	D3_SCENE_OBJ* head;
	D3_SCENE_OBJ* tail;
	char pad88[0xa4 - 0x88];
	void* fa4;
	void* fa8;
} D3_SCENE_CTX;

/* SIZE 0xac */
typedef struct {
	D3_SCENE_CTX* from;
	D3_SCENE_CTX* to;
} D3_SCENE_MOVE_CTX;

#if defined(REBREW_GOLD)
typedef union ResourceStyle {
	unsigned int value;
	struct {
		unsigned char alpha;
		unsigned char unused;
		unsigned char b0 : 1;
		unsigned char flag : 1;
		unsigned char rest : 6;
		unsigned char high;
	} bits;
} ResourceStyle;

typedef int(__stdcall* D3_QUAD_TEXTURE_METHOD)(void*, int, void*);

typedef int(__stdcall* D3_QUAD_DRAW_METHOD)(void*, int, unsigned int, void*, int, unsigned int);

typedef struct D3_TEXTURE_QUAD_VERTEX {
	float x, y, z, rhw;
	unsigned int diffuse, specular;
	float u, v;
} D3_TEXTURE_QUAD_VERTEX;

#endif
/* SIZE 0x8 */
typedef struct Hit {
	char* object;
	float screenDistanceSquared;
} Hit;

/* SIZE 0x58 */
typedef struct Ctx {
	Hit hits[9];
	char* camera;
	int objectMask;
	float projectedCursorX;
	float projectedCursorY;
} Ctx;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* SIZE 0x58 */
typedef struct Ctx_d3_FindObjectsAtScreenPoint {
	Hit hits[9];
	int camera;
	int objectMask;
	float projectedCursorX;
	float projectedCursorY;
} Ctx_d3_FindObjectsAtScreenPoint;

typedef struct Hit_d3_PickObject {
	char* e;
	float d;
} Hit_d3_PickObject;

/* SIZE 0x58 */
typedef struct Ctx_d3_PickObject {
	Hit_d3_PickObject hits[9];
	int cam;
	int mask;
	float x;
	float y;
} Ctx_d3_PickObject;

#endif
typedef struct Vec3_d3_GetObjectScreenRect {
	float x;
	float y;
	float z;
} Vec3_d3_GetObjectScreenRect;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	unsigned int w;
	unsigned int h;
	char pad8[0x4c - 8];
	int f4c;
	int f50;
	int f54;
} D3_INIT_CONFIG;

#endif

#if defined(REBREW_GOLD)
typedef struct {
	int p0;
	int p1;
	int p2;
	int p3;
	float sx;
	float sy;
} CornerVert;

typedef struct {
	int u;
	int v;
} CornerUv;

typedef struct {
	CornerVert* verts[3];
	int p0c;
	CornerUv* uv;
	int tex;
	char pad18[0x0c];
	unsigned char flags24;
	char pad25;
	unsigned char flags26;
	char pad27;
} CornerPoly;

typedef struct {
	int target_tex;
	int topLeftVertex[3];
	int p10;
	int topRightVertex[3];
	int p20;
	int bottomLeftVertex[3];
	int p30;
	int bottomRightVertex[3];
	int p40;
	int topLeftUv[2];
	int topRightUv[2];
	int bottomLeftUv[2];
	int bottomRightUv[2];
	int tl_x;
	int tl_y;
	int tr_x;
	int tr_y;
	int bl_x;
	int bl_y;
	int br_x;
	int br_y;
	char found;
	char pad85[3];
} D3_TEXTURE_CORNER_BOUNDS;

#endif
typedef struct {
	int x;
	int y;
} pick_point;

typedef struct {
	int obj;
	float pos[4][4];
	float uv[4][2];
	pick_point edge[4];
	unsigned char found;
} pick_ctx;

#if !defined(REBREW_GOLD)
typedef struct Vec3_d3_CollectObjectScreenCorners {
	float x;
	float y;
	float z;
} Vec3_d3_CollectObjectScreenCorners;

/* One blended mesh vertex: position first, 0x20 bytes. */
typedef struct BlendVertex {
	Vec3_d3_CollectObjectScreenCorners pos;
	float rest[5];
} BlendVertex;

typedef struct Mat4 {
	float m[4][4];
} Mat4;

/* Search context of d3_PickObjectSurfaceUV: the four extreme screen corners of one texture. */
typedef struct pick_ctx_d3_CollectObjectScreenCorners {
	int texture;     /* 0x00 */
	float pos[4][4]; /* 0x04 */
	float uv[4][2];  /* 0x44 */
	struct {
		int x;
		int y;
	} edge[4];  /* 0x64 */
	char found; /* 0x84 */
} pick_ctx_d3_CollectObjectScreenCorners;

#endif
typedef struct Mat04497f0 {
	float m[4][4];
} Mat04497f0;

/* SIZE 0x40 */
typedef struct Vec04497f0 {
	float x;
	float y;
	float z;
} Vec04497f0;

typedef struct Obj04497f0 {
	char pad0[0x1f8];
	struct Obj04497f0* parent;
} Obj04497f0;

/* The x/y rows group their first two products in parentheses and the z row */
/* does not; that grouping is what places each faddp as in the reference. */
typedef struct D3_MAT44 {
	float m[4][4];
} D3_MAT44;

/* SIZE 0x40 */
typedef struct D3_VEC3 {
	float x;
	float y;
	float z;
} D3_VEC3;

typedef struct D3_NODE {
	char pad0[0x1fc];
	struct D3_NODE* parent;
} D3_NODE;

/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} Vec3_d3_ReparentObject;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4;

/* SIZE 0x40 */
typedef struct {
	float m[4][4];
} Mat;

/* SIZE 0x38 */
typedef struct {
	char p0[0xc];
	char xc[0x2c];
} Slot_d3_ReparentObject;

typedef struct Ent_d3_ReparentObject Ent_d3_ReparentObject;

/* SIZE 0x21c */
struct Ent_d3_ReparentObject {
	char p0[0x4c];
	Vec3_d3_ReparentObject pos;
	char p58[0x2c];
	Vec3_d3_ReparentObject x84;
	char p90[0x158];
	Slot_d3_ReparentObject* slots;
#if defined(REBREW_GOLD)
	char p1ec[4];
	Ent_d3_ReparentObject* next;
	char p1f4[8];
	Ent_d3_ReparentObject* child;
	char p200[0x18];
#else
	char p1ec[8];
	Ent_d3_ReparentObject* next;
	char p1f8[8];
	Ent_d3_ReparentObject* child;
	char p204[0x14];
#endif
	int kind;
};

typedef struct {
	float pos[3];
	float rot[3];
	float vec[3];
	float fov;
	float g28;
	float g2c;
	int unk[2];
} KEY;

typedef struct {
	KEY key[7];
	char pad[0x1c];
	float offset;
} KEYS;

typedef struct {
	char pad0[0x5c];
	float vec[3];
	char pad1[0x28];
	float g90;
	float fov;
	float g98;
	char pad2[0x14c];
	KEYS* keys;
	char pad3[0x2c];
	int state;
} OBJ;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct Rec {
	int v[14];
} Rec;

/* SIZE 0xc */
typedef struct {
	int a;
	int b;
	int c;
} Trip;

/* SIZE 0x60 */
typedef struct {
	int hdr[6];
	char data[0x48];
} Slot_d3_SaveSceneLightingPreset;

#endif
typedef struct {
	unsigned char c0;
	unsigned char c1;
	unsigned char c2;
	unsigned char c3;
	float f4;
	float f8;
} Pal_d3_BlendSceneLightingPreset;

typedef struct {
	VECTOR3 a;
	VECTOR3 b;
	Pal_d3_BlendSceneLightingPreset pal[6];
} LIGHTING_SLOT;

typedef struct {
	unsigned char c0;
	unsigned char c1;
	unsigned char c2;
	unsigned char c3;
} Col;

typedef struct {
#ifdef REBREW_GOLD
	char pad0[0xaa4];
#else
	char pad0[8];
#endif
	Col color;
} Sky;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	char p0[0x18];
	float a;
	float b;
	float c;
	float d;
	float e;
	char p2c[0xc];
} Slot_d3_CheckObjectHasActiveSlot;

typedef struct {
	char p0[0x1e8];
	Slot_d3_CheckObjectHasActiveSlot* slots;
	char p1ec[0x2c];
	int kind;
} Obj_d3_CheckObjectHasActiveSlot;

#endif
/* SIZE 0xc */
typedef struct {
	unsigned char c0;
	unsigned char c1;
	unsigned char c2;
	unsigned char c3;
	float f4;
	float f8;
} Pal_d3_InterpolateSceneFog;

void d3_AttachSceneNode(MODEL_SCENE_OBJ* parent, MODEL_SCENE_OBJ* object);
void d3_LoadModel(const char* name, const char* path);

#if !defined(REBREW_GOLD)
void d3_LoadTextureSurface(int* texture);
#endif
void d3_SetNodePosition(MODEL_SCENE_OBJ* object, float* position);
void d3_SetObjectRotation(MODEL_SCENE_OBJ* object, float* rotation);

#if !defined(REBREW_GOLD)
void d3_RegisterSceneObject(MODEL_SCENE_OBJ* object);
#endif
void d3_DisposeObject(MODEL_SCENE_OBJ* object);

#if !defined(REBREW_GOLD)
Tex* d3_LoadOrReuseTexture(Cell* name, int style, int flags, int control);
#endif
extern char d3_ClipVertices[];
void d3_ChangeObjectTransparency(int, char*, D3_RELEASE_COL);

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int mask, char (*fn)(void*, int), int arg);
#endif
extern VECTOR3 d3_SceneLightingVec;
extern Pal_1041d20 d3_ActiveFogPalette[6];
extern char* d3_MegaCamera;
extern char* d3_SideViewCamera;
extern char* d3_FrontViewCamera;
extern char* d3_TopViewCamera;
extern char d3_Universes[];

#if !defined(REBREW_GOLD)
void d3_ReleaseRenderDeviceContext(char*);
#endif

#if defined(REBREW_GOLD)
extern char d3_SceneRenderListHeadSentinel[788];
extern unsigned char g_633450;
#endif

#if !defined(REBREW_GOLD)
extern char d3_SceneRenderListHeadSentinel[];
#endif

#if defined(REBREW_GOLD)
int d3_TraverseSceneObjects(int, int, int, void*);
int d3_BuildFloorTileTextures(int);
#endif

#if !defined(REBREW_GOLD)
void d3_TraverseSceneObjects(int, int, int, void*);
#endif
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
extern int d3_InteriorSupermap;
void d3sm_Rebuild(void*, int);

#if defined(REBREW_GOLD)
extern int g_fb9900;
extern int g_fb9904;
extern int g_fb9908;
extern int g_6334a0;
extern int g_fc2dc8;
extern unsigned int g_6339dc;
void d3_FreeObjectLightNodes(void);
void* d3sm_CreateMap(int, int, int);
#endif
char d3_GetObjectBoundingSphere(char*, char*, float*, float*);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern Ctx_d3_FindObjectsAtScreenPoint d3_ScreenPickContext;
#endif
void d3_TransformPointToRef(
	char* object,
	char* camera,
	Vec3_d3_GetObjectScreenRect* position,
	Vec3_d3_GetObjectScreenRect* out
);
void d3_UpdateObjectCameraTransform(char* object, char* parent, int force);
void d3_SetObjectEulerRotation(char* o, float x, float y, float z);
void d3_RenderFrame(int, int, int);

#if defined(REBREW_GOLD)
void d3_ClearViewport(void*);
void d3_ClearSoftwareViewport(void*, unsigned char, unsigned char, unsigned char);
extern char d3_GoldInitialized;
extern unsigned char g_631222;
extern int g_fc2930[4];
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_SetViewport(float, float, float, float, int, int, int, unsigned int, unsigned int);
void d3_RenderScene(int, int);
int d3_UpdateScene(int, int, int, int);
extern char d3_RenderSubViewFlag;
extern char d3_RenderSceneCamerasBusy;
extern D3_INIT_CONFIG d3_InitConfig;
#endif
void d3_TransformPoint(char* src, char* pos, float* out);
extern float d3_UnitAxisVectors[3];

#if !defined(REBREW_GOLD)
extern float d3_ProjectionMatrix[];
extern void d3_BlendMeshVertices(int device, int* flags, void* bbox, int mode);
extern void* __stdcall D3DXVec3TransformCoord(void* dst, void* src, Mat4* m);
extern void* __stdcall D3DXVec3Project(void* dst, void* src, void* vp, Mat4* proj, Mat4* view, Mat4* world);
#endif
int d3_FindSceneObjectMatchCallback(char*, char**);
void d3_BuildViewMatrix(Obj04497f0* o, int a, int b, Mat04497f0* out);
void d3_InvertMatrix4x4(Mat04497f0*, Mat04497f0*);
void d3_ComposeObserverMatrix(D3_NODE* o, char* a, int b, D3_MAT44* out);
D3_MAT44* __stdcall D3DXMatrixInverse(D3_MAT44* out, float* det, D3_MAT44* in);
D3_MAT44* __stdcall D3DXMatrixTranspose(D3_MAT44* out, D3_MAT44* in);
void* __stdcall D3DXMatrixMultiply(void* out, void* in, D3_MAT44* m);

#if !defined(REBREW_GOLD)
char SelectTextureSet(Ent* e, Obj* o, unsigned char lod, char refresh);
unsigned char d3_CollectObjectScreenCorners(int sceneObject, int* selectionBounds);
void d3_TransformWorldToParent(D3_NODE* node, D3_VEC3* in, void* dir, D3_VEC3* out, int outAngles);
#endif

int d3_SceneFogMode = 4;
int d3_SceneFogFlags = 15;

#if defined(REBREW_GOLDDETL)
/* Slot of the last blend. */
int g_62553c = -1;
#endif

#if defined(REBREW_GOLD)
int g_5fbcfc = -1;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* Slot of the last blend. */
int g_67a95c = -1;
#endif
int d3_ActiveFogPaletteIndex = -1;
float d3_FogDistanceScale = 1.0f;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
Ctx_d3_FindObjectsAtScreenPoint d3_ScreenPickContext = {0};
#endif
char* d3_TopViewCamera = 0;
char* d3_FrontViewCamera = 0;
char* d3_SideViewCamera = 0;
char* d3_MegaCamera = 0;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char d3_RenderSubViewFlag = 0;
#endif
char d3_SceneContextSwitched = 0;

#if defined(REBREW_GOLD)
unsigned int g_6339dc = 0;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char d3_QuadViewEnabled = 0;
char d3_RenderSceneCamerasBusy = 0;
#endif
int d3_DebugSelectedNode;
Pal_1041d20 d3_ActiveFogPalette[6];

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int d3_DebugLightAxisMode;
char d3_ObjectHasActiveSlotFound;
#endif
char d3_CurrentLightingPreset[672];

#if defined(REBREW_GOLD)
#define d3_LoadTextureSurface ((void (*)(int*, int)) d3_LoadTextureSurface)
#endif
#if defined(REBREW_GOLD)
#define d3_RegisterSceneObject ((void (*)(MODEL_SCENE_OBJ*)) d3_RegisterSceneObject)
#endif
/* ADDRESS: GOLD 0x00446e10 */
/* ADDRESS: GOLDDETL 0x0043ad60 */
/* ADDRESS: GOLDDE 0x00446e10 */
MODEL_SCENE_OBJ* d3_CreateSceneModelObject(MODEL_SCENE_OBJ* parent, float* position, float* rotation, const char* name)
{
	MODEL_SCENE_OBJ* object;
	MODEL_LOD_SET* model;
	int** texture;
	unsigned int n;
	unsigned int i;

	object = d3_SpawnObject(4, name);
	if (object == 0) {
		return 0;
	}
	if (parent != 0) {
		d3_AttachSceneNode(parent, object);
	}
	if (d3_FindCachedModel(name) == 0) {
		d3_LoadModel(name, name);
	}
	d3_AttachCachedModelParts(object, 0, name);
	model = object->model;
	if (model != 0 && model->lods[0].mesh != 0) {
		for (i = 0; i < model->count; i++) {
			if (model->lods[i].mesh != 0) {
				n = model->lods[i].mesh->part_count;
				texture = model->lods[i].textures;
				for (; n > 0; n--) {
					if (*texture != 0) {
						LOAD_TEXTURE_SURFACE(*texture);
					}
					texture++;
				}
			}
			model = object->model;
		}
		d3_SetNodePosition(object, position);
		d3_SetObjectRotation(object, rotation);
		if (parent == 0) {
			d3_RegisterSceneObject(object);
		}
		return object;
	}
	d3_DisposeObject(object);
	return 0;
}
#if defined(REBREW_GOLD)
#undef d3_RegisterSceneObject
#endif
#if defined(REBREW_GOLD)
#undef d3_LoadTextureSurface
#endif

#if defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define d3_LoadTextureSurface ((void (*)(Tex*)) d3_LoadTextureSurface)
#endif
#if !defined(REBREW_GOLD)
#define d3_ReleaseTexture ((void (*)(Tex*)) d3_ReleaseTexture)
#endif
/* ADDRESS: GOLD 0x00446f30 */
/* ADDRESS: GOLDDE 0x00446f30 */
char SelectTextureSet(SelectTexEnt* e, SelectTexObj* o, unsigned char lod, char refresh)
{
	char ok;
	unsigned int control;
	unsigned int flags;
	SCENE_RESOURCE* r;
	char buf1[0x100];
	char buf2[0x100];
	SelectTexMesh* m;
	SelectTexCell* d;
	SCENE_RESOURCE* t;
	int i;
	int k;
	SelectTexPoly* poly;
	int found;

	ok = 1;
	if (e == 0 || e->x1ec == 0 || o == 0) {
		return 0;
	}
	if (lod == o->lod) {
		return 1;
	}
	e->flags |= 4;
	*(int*) (e->x1ec + 0x968) = 0;
	if (*(void**) (e->x1ec + 0x960) != 0) {
		m_FreeTracked(*(void**) (e->x1ec + 0x960));
		*(int*) (e->x1ec + 0x960) = 0;
	}
	if (*(void**) (e->x1ec + 0x964) != 0) {
		m_FreeTracked(*(void**) (e->x1ec + 0x964));
		*(int*) (e->x1ec + 0x964) = 0;
	}
	m = o->mesh;
	if ((int) lod < m->levels) {
		for (i = 0; i < m->count; i++) {
			o->lod = lod;
			d = &m->cells[m->count * (int) lod + i];
			if (d->name[0] != 0) {
				t = o->tex[i];
				if (t != 0) {
					d3_PackTextureFlags((unsigned char*) t, (unsigned char*) &flags, (unsigned char*) &control);
					r = d3_LoadOrReuseTexture(d->name, *(unsigned int*) ((char*) t + 0x6c), flags, control);
					if (r != 0) {
						found = 0;
						if (refresh) {
							d3_LoadTextureSurface(r, 0);
						}
						o->tex[i] = r;
						for (k = 0, poly = o->polys; k < o->poly_count; k++, poly++) {
							if (poly->face->slot == i) {
								poly->tex = r;
								found++;
							}
						}
						if (found == 0) {
							sprintf(buf1, "SelectTextureSet: no polys w/ %s found to replace w/ %s in %s", t, d, e);
						}
						d3_ReleaseTexture(t);
					}
					else {
						sprintf(buf2, "SelectTextureSet: cannot replace %s with %s (new not found) in %s", t, d, e);
						ok = 0;
					}
				}
			}
		}
	}
	else {
		ok = 0;
	}
	return ok;
}
#if !defined(REBREW_GOLD)
#undef d3_ReleaseTexture
#endif
#if !defined(REBREW_GOLD)
#undef d3_LoadTextureSurface
#endif

#endif

#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define d3_LoadTextureSurface ((void (*)(Tex*)) d3_LoadTextureSurface)
#endif
#if !defined(REBREW_GOLD)
#define d3_ReleaseTexture ((void (*)(Tex*)) d3_ReleaseTexture)
#endif
/* ADDRESS: GOLDTL 0x00442a30 */
/* ADDRESS: GOLDDETL 0x0043ae80 */
char SelectTextureSet(Ent* e, Obj* o, unsigned char lod, char refresh)
{
	char ok;
	int flags;
	int control;
	Tex* r;
	char buf[0x100];
	Mesh* m;
	Cell* d;
	Tex* t;
	int i;

	ok = 1;
	if (e == 0 || e->x1ec == 0 || o == 0) {
		return 0;
	}
	if (lod == o->lod) {
		return 1;
	}
	e->flags |= 4;
	m = o->mesh;
	if (lod < m->levels) {
		for (i = 0; i < m->count; i++) {
			o->lod = lod;
			d = &m->cells[m->count * lod + i];
			if (d->used != 0) {
				t = o->tex[i];
				if (t != 0) {
					d3_PackTextureFlags(t, (unsigned char*) &flags, (unsigned char*) &control);
					r = d3_LoadOrReuseTexture(d, t->x58, flags, control);
					if (r != 0) {
						if (refresh) {
							d3_LoadTextureSurface(r);
						}
						o->tex[i] = r;
						o->tex[m->count + i] = r;
						d3_ReleaseTexture(t);
					}
					else {
						sprintf(buf, "SelectTextureSet: cannot replace %s with %s (new not found) in %s", t, d, e);
						ok = 0;
					}
				}
			}
		}
	}
	else {
		ok = 0;
	}
	return ok;
}
#if !defined(REBREW_GOLD)
#undef d3_ReleaseTexture
#endif
#if !defined(REBREW_GOLD)
#undef d3_LoadTextureSurface
#endif

#endif
#if defined(REBREW_GOLD)
#define d3_DisposeObject ((int (*)(int)) d3_DisposeObject)
#endif
#if !defined(REBREW_GOLD)
#define d3_DisposeObject ((void (*)(char*)) d3_DisposeObject)
#endif
/* ADDRESS: GOLDDETL 0x0043b030 */
/* ADDRESS: GOLDDE 0x00447190 */
char d3_DestroyObject(D3_OBJECT* object)
{
	if (object != 0) {
		d3_UnlinkObject(object);
#ifdef REBREW_GOLD
		d3_DisposeObject((int) object);
#else
		d3_DisposeObject((char*) object);
#endif
		return 1;
	}
	return 0;
}
#if !defined(REBREW_GOLD)
#undef d3_DisposeObject
#endif
#if defined(REBREW_GOLD)
#undef d3_DisposeObject
#endif

/* ADDRESS: GOLDDETL 0x0043b050 */
/* ADDRESS: GOLDDE 0x004471b0 */
char d3_SetObjectVisible(char* o, char on)
{
	char buf[0x40];

	if (o != 0) {
		if (on != 0) {
			if (*(int*) (o + 0x218) == d3_OBJECT_HIDDEN) {
				if (o[0] == '!') {
					strcpy(buf, o + 1);
					strcpy(o, buf);
				}
				if (*(int*) (o + 0x21c) == 5 || *(int*) (o + 0x21c) == 6) {
					UpdateSceneLighting(0);
				}
				*(int*) (o + 0x218) = *(int*) (o + 0x21c);
			}
		}
		else if (*(int*) (o + 0x218) != d3_OBJECT_HIDDEN) {
			*(int*) (o + 0x21c) = *(int*) (o + 0x218);
			*(int*) (o + 0x218) = d3_OBJECT_HIDDEN;
		}
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0043b100 */
/* ADDRESS: GOLDDE 0x00447260 */
char d3_SetSubObjectVisibleCallback(char* o, char on)
{
	char buf[0x40];

	if (on != 0) {
		if (*(int*) (o + 0x218) == d3_OBJECT_HIDDEN) {
			if (o[0] == '!') {
				strcpy(buf, o + 1);
				strcpy(o, buf);
			}
			if (*(int*) (o + 0x21c) == 5) {
				UpdateSceneLighting(0);
			}
			*(int*) (o + 0x218) = *(int*) (o + 0x21c);
		}
	}
	else if (*(int*) (o + 0x218) != d3_OBJECT_HIDDEN) {
		*(int*) (o + 0x21c) = *(int*) (o + 0x218);
		*(int*) (o + 0x218) = d3_OBJECT_HIDDEN;
	}
	return 1;
}

#if defined(REBREW_GOLD)
/* Gold 0x438d40 follows children at +0x1fc and siblings at +0x1f0. */
#define d3_VisitSceneObjects(scene, node, flags, callback, context)                                                    \
	d3_VisitSceneObjects(                                                                                              \
		(char*) (scene),                                                                                               \
		(char*) (node),                                                                                                \
		(flags),                                                                                                       \
		(char (*)(char*, void*))(callback),                                                                            \
		(void*) (context)                                                                                              \
	)
#endif
/* ADDRESS: GOLDTL 0x00442d50 */
/* ADDRESS: GOLDDETL 0x0043b1a0 */
/* ADDRESS: GOLDDE 0x00447300 */
char d3_SetSubtreeVisible(int a, unsigned char b)
{
	if (a != 0) {
		d3_VisitSceneObjects(d3_ActiveScene, a, 0x3ff, d3_SetSubObjectVisibleCallback, b);
		return 1;
	}
	return 0;
}
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif

/* ADDRESS: GOLD 0x00447340 */
/* ADDRESS: GOLDDETL 0x0043b1e0 */
/* ADDRESS: GOLDDE 0x00447340 */
char d3_ReplaceObjectModel(char* object, int name)
{
	char* sibling;
	char* model;
	char* next;

	if (object == 0) {
		return 0;
	}
	if (*(char**) (object + OBJECT_CHILD) != 0) {
		d3_DisposeObject(*(char**) (object + OBJECT_CHILD));
		*(char**) (object + OBJECT_CHILD) = 0;
	}
	sibling = *(char**) (object + OBJECT_SIBLING);
	if (sibling != 0 && (sibling[OBJECT_FLAGS] & 1) == 0) {
		next = d3_GetNextSceneNode(object);
		d3_DisposeObject(sibling);
		*(char**) (object + OBJECT_SIBLING) = next;
	}
	d3_CleanupObjectDrawData((void*) object);
	d3_LoadModel(name, name);
	d3_AttachCachedModelParts(object, 0, (char*) name);
	RELOAD_TEXTURES();
	model = *(char**) (object + 0x1ec);
	if (model != 0 && *(int*) (model + MODEL_FIRST_MESH) != 0) {
#ifdef REBREW_GOLD
		d3_UpdateObjectLighting((void*) object);
#endif
		return 1;
	}
	return 0;
}

#if defined(REBREW_GOLD)
#define d3_ReleaseRenderDeviceContext d3_DestroyFloor
#endif
/* ADDRESS: GOLDDE 0x004473f0 */
/* ADDRESS: GOLD 0x004473f0 */
/* ADDRESS: GOLDTL 0x00442e30 */
/* ADDRESS: GOLDDETL 0x0043b280 */
void d3_ClearSceneState(void)
{
	int i;
	char* d;
	int n;

	while ((*(void**) &d3_ObjectListHead) != &(*d3_SceneRootSentinel)) {
		d3_DisposeObject((*(void**) &d3_ObjectListHead));
	}
	while (((void*) d3_SceneRenderListHead) != &(*d3_SceneRenderListTailSentinel)) {
		d3_FreeMeshObject((char*) d3_SceneRenderListHead);
	}
	if (d3_CurrentFloor != 0) {
		d3_ReleaseRenderDeviceContext((char*) d3_CurrentFloor);
		d3_CurrentFloor = 0;
	}
	if (d3_ActiveSky != 0) {
		d3_FreeSkyDome((char*) d3_ActiveSky);
		d3_ActiveSky = 0;
	}
	if (((Cfg*) d3_ActiveScene)->x3c8 != 0) {
		m_FreeTracked((void*) ((Cfg*) d3_ActiveScene)->x3c8);
		((Cfg*) d3_ActiveScene)->x3c8 = 0;
	}
	(*(void**) &d3_ObjectListHead) = &(*d3_SceneRootSentinel);
	(*(void**) &d3_SceneRootSentinelTail) = &d3_SceneObjectHeadSentinel;
	d3_SceneLightingVec.x = 0.0f;
	d3_SceneLightingVec.y = 0.0f;
	d3_SceneLightingVec.z = 0.0f;
#if defined(REBREW_GOLD)
	d3_SceneFogDistance = 200.0f;
#endif
	d3_SceneAmbientColor.x = 200.0f;
	d3_SceneAmbientColor.y = 200.0f;
	d3_SceneAmbientColor.z = 200.0f;
	for (i = 0; i < 6; i++) {
		d3_ActiveFogPalette[i].color = 0;
		d3_ActiveFogPalette[i].f8 = 0.0f;
		d3_ActiveFogPalette[i].f4 = 0.0f;
	}
	n = 0x48;
	for (i = 0; i < 7; i++) {
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.x = d3_SceneAmbientColor.x;
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.y = d3_SceneAmbientColor.y;
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.z = d3_SceneAmbientColor.z;
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b.x = d3_SceneLightingVec.x;
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b.y = d3_SceneLightingVec.y;
		((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b.z = d3_SceneLightingVec.z;
		d = (char*) ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal;
		/*
		 * TODO: replace this inline-asm copy with proper C once a spelling is
		 * found; recorded C copy probes did not emit the prelude
		 * (archived docs/codegen-walls.md section 6b).
		 */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (d);
			const char* copy_src_ = (const char*) (&d3_ActiveFogPalette);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, d                          ; edi = destination
			mov esi, offset d3_ActiveFogPalette ; esi = source
			mov ebx, n                          ; ebx = byte count
			lea ecx, [edi+edi*2]                ; ecx = 3 * destination
			and ecx, 3                          ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                        ; bytes left after the head
			jle short L1                        ; too short for the aligned path: do it all bytewise
			rep movsb                           ; copy one byte at a time
			mov ecx, ebx                        ; ecx = bytes after the head
			and ebx, 3                          ; ebx = tail bytes
			shr ecx, 2                          ; ecx = whole dwords
			rep movsd                           ; copy four bytes at a time
		L1:
			add ecx, ebx                        ; ecx = remaining bytes
			rep movsb                           ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	d3_MegaCamera = 0;
	d3_SideViewCamera = 0;
	d3_FrontViewCamera = 0;
	d3_TopViewCamera = 0;
	d3_CreateSceneCameras();
	d3_UniverseStateFlags = 0;
	d3_SceneFogMode = 4;
	d3_SceneFogFlags = 0xf;
	((Level*) d3_Universes)[d3_CurrentContextIndex].x84 = 0;
	((Level*) d3_Universes)[d3_CurrentContextIndex].x80 = 0;
	((Level*) d3_Universes)[d3_CurrentContextIndex].b3d5 = 0;
	((Level*) d3_Universes)[d3_CurrentContextIndex].b3d4 = 0;
	((Level*) d3_Universes)[d3_CurrentContextIndex].b0 = 0;
}
#if defined(REBREW_GOLD)
#undef d3_ReleaseRenderDeviceContext
#endif

#if defined(REBREW_GOLD)
/* Inferred Gold level initialization; object and effect lists start at
 * sentinels. */
/* ADDRESS: GOLD 0x004475f0 */
/* ADDRESS: GOLDDE 0x004475f0 */
char d3_InitializeSceneLevel(D3_UNIVERSE_VIEW_GOLD* level)
{
	char *slot, *camera, *dst;
	char* src;
	int n;
	int i;
	char flags, glow;
	if (!level || level->f_80 || level->f_a4) {
		return 0;
	}
	camera = d3_SpawnObject(3, "MegaCam");
	*(char**) (((char*) level) + 0x8c) = 0;
	*(char**) (((char*) level) + 0x90) = 0;
	*(char**) (((char*) level) + 0x94) = (char*) 0xc3800000;
	d3_SetNodePosition(camera, (float*) (((char*) level) + 0x8c));
	*(char**) (((char*) level) + 0x9c) = 0;
	*(char**) (((char*) level) + 0x98) = 0;
	*(char**) (((char*) level) + 0xa0) = 0;
	d3_SetObjectRotation(camera, (float*) (((char*) level) + 0x98));
	flags = camera[0x210];
	*(char**) (camera + 0x208) = (char*) level;
	*(void**) (camera + 0x1f0) = ((void*) d3_SceneRootSentinel);
	*(void**) (camera + 0x1f4) = (void*) &d3_SceneObjectHeadSentinel;
	camera[0x210] = flags | 3;
	level->f_80 = level->f_84 = level->f_88 = camera;
	level->f_a4 = ((void*) d3_SceneRenderListTailSentinel);
	level->f_a8 = (void*) d3_SceneRenderListHeadSentinel;
	glow = *(char*) &g_633450;
	level->f_3d8 = 0;
	level->f_3dc = glow;
	*(int*) (((char*) level) + 0xbc) = 0x43480000;
	*(int*) (((char*) level) + 0xc0) = 0x43480000;
	*(int*) (((char*) level) + 0xc4) = 0x43480000;
	level->f_ac = 0;
	level->f_b8 = 0;
	level->f_b4 = 0;
	level->f_b0 = 0;
	level->f_c8 = 0;
	level->f_cc = 0;
	level->f_d0 = 0;
	level->f_d4 = 0;
	level->f_dc = 0;
	level->f_d8 = 0;
	slot = ((char*) level) + 0xe4;
	for (i = 0; i < 6; ++i) {
		*(int*) (slot - 4) = *(int*) (((char*) level) + 0xd4);
		*(int*) slot = *(int*) (((char*) level) + 0xd8);
		*(int*) (slot + 4) = *(int*) (((char*) level) + 0xdc);
		slot += 12;
	}
	n = 0x48;
	src = ((char*) level) + 0xe0;
	slot = ((char*) level) + 0x12c;
	for (i = 0; i < 7; ++i) {
		*(int*) (slot - 4) = *(int*) (((char*) level) + 0xbc);
		*(int*) slot = *(int*) (((char*) level) + 0xc0);
		*(int*) (slot + 4) = *(int*) (((char*) level) + 0xc4);
		*(int*) (slot + 8) = *(int*) (((char*) level) + 0xc8);
		*(int*) (slot + 0xc) = *(int*) (((char*) level) + 0xcc);
		*(int*) (slot + 0x10) = *(int*) (((char*) level) + 0xd0);
		dst = slot + 0x14;
		{
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		slot += 0x60;
	}
	level->f_3cc = 4;
	level->f_3d0 = 15;
	return 1;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00443030 */
/* ADDRESS: GOLDDETL 0x0043b480 */
char d3_InitSceneLevel(Level_d3_InitSceneLevel* lv)
{
	Ent_d3_InitSceneLevel* e;
	int i;
	char* d;
	char* s;
	int n;

	if (lv == 0 || lv->e80 != 0 || lv->xa4 != 0) {
		return 0;
	}
	e = d3_SpawnObject(3, "MegaCam");
	lv->pos.x = 0.0f;
	lv->pos.y = 0.0f;
	lv->pos.z = -256.0f;
	d3_SetNodePosition(e, &lv->pos);
	lv->rot.y = 0.0f;
	lv->rot.x = 0.0f;
	lv->rot.z = 0.0f;
	d3_SetObjectRotation(e, &lv->rot);
	e->level = lv;
	e->flags |= 3;
	e->next = &(*d3_SceneRootSentinel);
	e->prev = &d3_SceneObjectHeadSentinel;
	lv->amb.x = 200.0f;
	lv->amb.y = 200.0f;
	lv->amb.z = 200.0f;
	lv->e88 = e;
	lv->e84 = e;
	lv->e80 = e;
	lv->xa4 = &(*d3_SceneRenderListTailSentinel);
	lv->xa8 = &(*d3_SceneRenderListHeadSentinel);
	lv->x3d8 = 0;
	lv->xac = 0;
	lv->xb8 = 0;
	lv->xb4 = 0;
	lv->xb0 = 0;
	lv->dir.x = 0.0f;
	lv->dir.y = 0.0f;
	lv->dir.z = 0.0f;
	lv->tmpl.color = 0;
	lv->tmpl.f8 = 0.0f;
	lv->tmpl.f4 = 0.0f;
	for (i = 0; i < 6; i++) {
		lv->pal[i].color = lv->tmpl.color;
		lv->pal[i].f4 = lv->tmpl.f4;
		lv->pal[i].f8 = lv->tmpl.f8;
	}
	n = 0x48;
	s = (char*) lv->pal;
	for (i = 0; i < 7; i++) {
		lv->slots[i].a.x = lv->amb.x;
		lv->slots[i].a.y = lv->amb.y;
		lv->slots[i].a.z = lv->amb.z;
		lv->slots[i].b.x = lv->dir.x;
		lv->slots[i].b.y = lv->dir.y;
		lv->slots[i].b.z = lv->dir.z;
		d = (char*) lv->slots[i].pal;
		/*
		 * TODO: replace this inline-asm copy with proper C once a spelling is
		 * found; recorded C copy probes did not emit the prelude
		 * (archived docs/codegen-walls.md section 6b).
		 */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (d);
			const char* copy_src_ = (const char*) (s);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, d           ; edi = destination
			mov esi, s           ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	lv->x3cc = 4;
	lv->x3d0 = 0xf;
	return 1;
}

#endif

#if defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define d3_TextureBank (*(char**) &d3_TextureBank)
#endif
/* ADDRESS: GOLD 0x00447860 */
/* ADDRESS: GOLDDE 0x00447860 */
void d3_PrecacheAllSceneTextures(char buildFloor)
{
	unsigned int i;
	void* obj;
	typedef void(__stdcall * method_t)(void*);

	for (i = 0; i < d3_TextureBankCount; i++) {
		d3_TextureBank[i].flags &= 0x7f;
	}
	obj = d3d_Device;
	((method_t) (*(void**) (*(char**) obj + 0x24)))(obj);
	d3_TraverseSceneObjects((int) d3_ActiveScene, 0, 0x40, (void*) d3_PrecacheObjectTextures);
	obj = *(void**) &d3_CurrentFloor;
	if (obj != 0 && buildFloor != 0) {
		d3_BuildFloorTileTextures((int) obj);
	}
	obj = d3d_Device;
	((method_t) (*(void**) (*(char**) obj + 0x28)))(obj);
}
#if !defined(REBREW_GOLD)
#undef d3_TextureBank
#endif

#endif

#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define d3_TextureBank (*(char**) &d3_TextureBank)
#endif
/* ADDRESS: GOLDDETL 0x0043b680 */
void d3_PrecacheAllSceneTextures(int flag)
{
	unsigned int i;

	for (i = 0; i < d3_TextureBankCount; i++) {
		((Item*) d3_TextureBank)[i].flags &= 0xbf;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x40, d3_PrecacheObjectTextures);
}
#if !defined(REBREW_GOLD)
#undef d3_TextureBank
#endif

#endif
/* Inferred name, source home and context/texture access views. */
/* ADDRESS: GOLD 0x00447800 */
/* ADDRESS: GOLDTL 0x00443270 */
/* ADDRESS: GOLDDETL 0x0043b6c0 */
/* ADDRESS: GOLDDE 0x00447800 */
void d3_PrecacheObjectTextures(char* object)
{
	char* context;
	char* owner;
	unsigned char** table;
	unsigned char* texture;
	void* resource;
	int count;
	int i;

	context = ((D3_OBJECT*) object)->kontext;
	if (context != 0) {
		owner = *(char**) (context + d3_OWNER_OFFSET);
		if (owner != 0) {
			count = *(int*) (owner + d3_COUNT_OFFSET);
			table = *(unsigned char***) (context + d3_TABLE_OFFSET);
			for (i = 0; i < count; i++) {
				texture = table[i];
				if (texture != 0) {
					resource = *(void**) (texture + d3_RESOURCE_OFFSET);
					if (resource != 0 && !(texture[d3_FLAG_OFFSET] & d3_FLAG_BIT)) {
#ifdef REBREW_GOLD
						d3_PrecacheTexture(resource);
#else
						((int(__stdcall*)(void*))(*(void***) resource)[9])(resource);
#endif
						table[i][d3_FLAG_OFFSET] |= d3_FLAG_BIT;
					}
				}
			}
		}
	}
}

#pragma optimize("y", off)
#if defined(REBREW_GOLD)
#define d3_InitSceneLevel(ctx) d3_InitializeSceneLevel((char*) (ctx))
#endif
#if defined(REBREW_GOLD)
/* SIZE 0x8 */
#define d3_ObjectListHead (*(int*) ((char*) &d3_SceneObjectHeadSentinel + 0x1f0))
#endif
#if defined(REBREW_GOLD)
#define d3_SceneRootSentinelTail (*(int*) &d3_SceneRootSentinelTail)
#endif
#if defined(REBREW_GOLD)
#define g_fc2de0 (*(int*) &g_fc2de0)
#endif
#if defined(REBREW_GOLD)
#define d3_InitializeSceneLevel ((void (*)(char*)) d3_InitializeSceneLevel)
#endif
#if !defined(REBREW_GOLD)
#define d3_InitSceneLevel ((void (*)(void*)) d3_InitSceneLevel)
#endif
/* ADDRESS: GOLD 0x004478e0 */
/* ADDRESS: GOLDDE 0x004478e0 */
/* ADDRESS: GOLDTL 0x004432d0 */
/* ADDRESS: GOLDDETL 0x0043b720 */
char d3_SelectSceneContext(int index, char force)
{
	if (index >= 0x40) {
		return 0;
	}
	if (index != d3_CurrentContextIndex) {
#ifdef REBREW_GOLD
		if (!force && g_fb9900 != 0 && g_fb9908 != 0) {
			m_FreeTracked((void*) g_fb9908);
			g_fb9908 = 0;
			g_fb9900 = 0;
			g_fb9904 = 0;
		}
#endif
		CTX_TABLE[d3_CurrentContextIndex].f80 = d3_ObjectListHead;
		CTX_TABLE[d3_CurrentContextIndex].f84 = d3_SceneRootSentinelTail;
		if (CTX_TABLE[d3_CurrentContextIndex].f80 == d3_SceneRootSentinel &&
			CTX_TABLE[d3_CurrentContextIndex].f84 == d3_SceneRootSentinel) {
			CTX_TABLE[d3_CurrentContextIndex].f84 = 0;
			CTX_TABLE[d3_CurrentContextIndex].f80 = 0;
		}
		CTX_TABLE[d3_CurrentContextIndex].fa4 = d3_SceneRenderListHead;
		CTX_TABLE[d3_CurrentContextIndex].fa8 = d3_SceneRenderListTail;
		if (CTX_TABLE[d3_CurrentContextIndex].fa4 == d3_SceneRenderListTailSentinel &&
			CTX_TABLE[d3_CurrentContextIndex].fa8 == d3_SceneRenderListTailSentinel) {
			CTX_TABLE[d3_CurrentContextIndex].fa8 = 0;
			CTX_TABLE[d3_CurrentContextIndex].fa4 = 0;
		}
		CTX_TABLE[d3_CurrentContextIndex].fac = d3_CurrentFloor;
		CTX_TABLE[d3_CurrentContextIndex].fb8 = d3_ActiveSky;
		CTX_TABLE[d3_CurrentContextIndex].f3d8 = d3_UniverseStateFlags;
		CTX_TABLE[d3_CurrentContextIndex].fbc = d3_SceneAmbientColor.x;
		CTX_TABLE[d3_CurrentContextIndex].fc0 = d3_SceneAmbientColor.y;
		CTX_TABLE[d3_CurrentContextIndex].fc4 = d3_SceneAmbientColor.z;
		CTX_TABLE[d3_CurrentContextIndex].fc8 = d3_SceneLightingVec.x;
		CTX_TABLE[d3_CurrentContextIndex].fcc = d3_SceneLightingVec.y;
		CTX_TABLE[d3_CurrentContextIndex].fd0 = d3_SceneLightingVec.z;
		{
			int cn = 0x2a0;
			char* cp = CTX_TABLE[d3_CurrentContextIndex].f128;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (cp);
				const char* copy_src_ = (const char*) (&d3_CurrentLightingPreset);
				int copy_len_ = (int) (cn);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler
			 * saves the ebx, esi and edi it sees used. Asm because the original likely used an
			 * inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, cp                              ; edi = destination
				mov esi, offset d3_CurrentLightingPreset ; esi = source
				mov ebx, cn                              ; ebx = byte count
				lea ecx, [edi+edi*2]                     ; ecx = 3 * destination
				and ecx, 3                               ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                             ; bytes left after the head
				jle short L58                            ; too short for the aligned path: do it all bytewise
				rep movsb                                ; copy one byte at a time
				mov ecx, ebx                             ; ecx = bytes after the head
				and ebx, 3                               ; ebx = tail bytes
				shr ecx, 2                               ; ecx = whole dwords
				rep movsd                                ; copy four bytes at a time
			L58:
				add ecx, ebx                             ; ecx = remaining bytes
				rep movsb                                ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		CTX_TABLE[d3_CurrentContextIndex].fd4 = SCENE_FOG_COLOR;
		CTX_TABLE[d3_CurrentContextIndex].fd8 = *(int*) &d3_SceneFogStart;
		CTX_TABLE[d3_CurrentContextIndex].fdc = *(int*) &d3_SceneFogEnd;
		{
			char* cp = CTX_TABLE[d3_CurrentContextIndex].fe0;
			int cn = 0x48;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (cp);
				const char* copy_src_ = (const char*) (&d3_ActiveFogPalette);
				int copy_len_ = (int) (cn);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler
			 * saves the ebx, esi and edi it sees used. Asm because the original likely used an
			 * inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, cp                         ; edi = destination
				mov esi, offset d3_ActiveFogPalette ; esi = source
				mov ebx, cn                         ; ebx = byte count
				lea ecx, [edi+edi*2]                ; ecx = 3 * destination
				and ecx, 3                          ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                        ; bytes left after the head
				jle short L65                       ; too short for the aligned path: do it all bytewise
				rep movsb                           ; copy one byte at a time
				mov ecx, ebx                        ; ecx = bytes after the head
				and ebx, 3                          ; ebx = tail bytes
				shr ecx, 2                          ; ecx = whole dwords
				rep movsd                           ; copy four bytes at a time
			L65:
				add ecx, ebx                        ; ecx = remaining bytes
				rep movsb                           ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		CTX_TABLE[d3_CurrentContextIndex].f3cc = d3_SceneFogMode;
		CTX_TABLE[d3_CurrentContextIndex].f3d0 = d3_SceneFogFlags;
#ifdef REBREW_GOLD
		CTX_TABLE[d3_CurrentContextIndex].f3dc = g_633450;
#endif
		CTX_TABLE[d3_CurrentContextIndex].f88 = ((int) d3_MegaCamera);
		if (((int) d3_MegaCamera) != 0) {
			CTX_TABLE[d3_CurrentContextIndex].f8c = *(float*) (((int) d3_MegaCamera) + 0x4c);
			CTX_TABLE[d3_CurrentContextIndex].f90 = *(float*) (((int) d3_MegaCamera) + 0x50);
			CTX_TABLE[d3_CurrentContextIndex].f94 = *(float*) (((int) d3_MegaCamera) + 0x54);
			CTX_TABLE[d3_CurrentContextIndex].f98 = *(float*) (((int) d3_MegaCamera) + 0x84);
			CTX_TABLE[d3_CurrentContextIndex].f9c = *(float*) (((int) d3_MegaCamera) + 0x88);
			CTX_TABLE[d3_CurrentContextIndex].fa0 = *(float*) (((int) d3_MegaCamera) + 0x8c);
		}
		if (CTX_TABLE[index].f80 == 0) {
			d3_InitSceneLevel(&CTX_TABLE[index]);
		}
		d3_ObjectListHead = CTX_TABLE[index].f80;
		d3_SceneRootSentinelTail = CTX_TABLE[index].f84;
		d3_SceneRenderListHead = CTX_TABLE[index].fa4;
		d3_SceneRenderListTail = CTX_TABLE[index].fa8;
		d3_CurrentFloor = CTX_TABLE[index].fac;
		d3_ActiveSky = CTX_TABLE[index].fb8;
		d3_SceneFogMode = CTX_TABLE[index].f3cc;
		d3_SceneFogFlags = CTX_TABLE[index].f3d0;
		d3_UniverseStateFlags = CTX_TABLE[index].f3d8;
		d3_SceneAmbientColor.x = CTX_TABLE[index].fbc;
		d3_SceneAmbientColor.y = CTX_TABLE[index].fc0;
		d3_SceneAmbientColor.z = CTX_TABLE[index].fc4;
		d3_SceneLightingVec.x = CTX_TABLE[index].fc8;
		d3_ActiveCamera = 0;
		d3_SceneLightingVec.y = CTX_TABLE[index].fcc;
		d3_SceneLightingVec.z = CTX_TABLE[index].fd0;
#ifdef REBREW_GOLD
		d3_SceneFogDistance =
			d3_SceneAmbientColor.x * 0.3f + d3_SceneAmbientColor.y * 0.59f + d3_SceneAmbientColor.z * 0.11f;
#endif
		{
			int cn = 0x48;
			char* cp = CTX_TABLE[index].fe0;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (&d3_ActiveFogPalette);
				const char* copy_src_ = (const char*) (cp);
				int copy_len_ = (int) (cn);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler
			 * saves the ebx, esi and edi it sees used. Asm because the original likely used an
			 * inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, offset d3_ActiveFogPalette ; edi = destination
				mov esi, cp                         ; esi = source
				mov ebx, cn                         ; ebx = byte count
				lea ecx, [edi+edi*2]                ; ecx = 3 * destination
				and ecx, 3                          ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                        ; bytes left after the head
				jle short L105                      ; too short for the aligned path: do it all bytewise
				rep movsb                           ; copy one byte at a time
				mov ecx, ebx                        ; ecx = bytes after the head
				and ebx, 3                          ; ebx = tail bytes
				shr ecx, 2                          ; ecx = whole dwords
				rep movsd                           ; copy four bytes at a time
			L105:
				add ecx, ebx                        ; ecx = remaining bytes
				rep movsb                           ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		{
			char* cp = CTX_TABLE[index].f128;
			int cn = 0x2a0;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (&d3_CurrentLightingPreset);
				const char* copy_src_ = (const char*) (cp);
				int copy_len_ = (int) (cn);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler
			 * saves the ebx, esi and edi it sees used. Asm because the original likely used an
			 * inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, offset d3_CurrentLightingPreset ; edi = destination
				mov esi, cp                              ; esi = source
				mov ebx, cn                              ; ebx = byte count
				lea ecx, [edi+edi*2]                     ; ecx = 3 * destination
				and ecx, 3                               ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                             ; bytes left after the head
				jle short L108                           ; too short for the aligned path: do it all bytewise
				rep movsb                                ; copy one byte at a time
				mov ecx, ebx                             ; ecx = bytes after the head
				and ebx, 3                               ; ebx = tail bytes
				shr ecx, 2                               ; ecx = whole dwords
				rep movsd                                ; copy four bytes at a time
			L108:
				add ecx, ebx                             ; ecx = remaining bytes
				rep movsb                                ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		d3_CurrentContextIndex = index;
		d3_ActiveScene = (int) &CTX_TABLE[index];
		if (d3_DebugSelectedNode == ((int) d3_MegaCamera)) {
			d3_DebugSelectedNode = CTX_TABLE[index].f88;
		}
		(*(int*) &d3_MegaCamera) = CTX_TABLE[index].f88;
		if (((int) d3_MegaCamera) != 0) {
			d3_SetNodePosition((char*) ((int) d3_MegaCamera), &CTX_TABLE[index].f8c);
			d3_SetObjectRotation((char*) ((int) d3_MegaCamera), &CTX_TABLE[index].f98);
			d3_SetActiveCamera((char*) ((int) d3_MegaCamera));
		}
		if (force == 0) {
			if (d3_CurrentFloor == 0) {
				if (d3_InteriorSupermap != 0) {
					d3sm_Rebuild((void*) d3_InteriorSupermap, 0);
				}
				else {
					d3_InteriorSupermap = (int) d3sm_CreateMap(0, -d3_ShadowSupermapDepth, 1);
					d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0xc0, (void*) d3_ClearAuxSlotState);
				}
			}
			else if (d3_InteriorSupermap != 0) {
				d3sm_Destroy((void*) d3_InteriorSupermap);
				d3_InteriorSupermap = 0;
			}
#ifdef REBREW_GOLD
			g_fc2dc8 = g_fc2de0;
#endif
			d3_RenderedFaceCount = 0;
			((void (*)(int, int, int)) d3_SetFog)(CTX_TABLE[index].fd8, CTX_TABLE[index].fdc, CTX_TABLE[index].fd4);
		}
	}
	if (force == 0) {
#ifdef REBREW_GOLD
		d3_SceneContextSwitched = 0;
		if (g_633450 != 0) {
			if (d3d_D3D != 0 && d3_SceneRenderLock <= 0) {
				if ((g_6339dc++ & 0xf) == 0) {
					d3d_LastResult = (*(int(__stdcall**)(void*))(*(char**) d3d_D3D + 0x2c))(d3d_D3D);
					if (d3d_LastResult != 0) {
						d3d_LogResultError(
							"D:\\develop\\Units\\d3\\d3_interface.c",
							0x2aa,
							"d3d_D3D->lpVtbl->EvictManagedTextures(d3d_D3D)"
						);
					}
				}
			}
		}
#endif
		d3_SceneContextSwitched = 1;
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_InitSceneLevel
#endif
#if defined(REBREW_GOLD)
#undef d3_InitializeSceneLevel
#endif
#if defined(REBREW_GOLD)
#undef g_fc2de0
#endif
#if defined(REBREW_GOLD)
#undef d3_SceneRootSentinelTail
#endif
#if defined(REBREW_GOLD)
#undef d3_ObjectListHead
#endif
#if defined(REBREW_GOLD)
#undef d3_InitSceneLevel
#endif
#pragma optimize("", on)

#if defined(REBREW_GOLD)
#define d3_ReleaseRenderDeviceContext(value) d3_DestroyFloor((char*) (value))
#endif
#if defined(REBREW_GOLD)
#define d3_FreeSkyDome(value) d3_FreeSkyDome((char*) (value))
#endif
#if defined(REBREW_GOLD)
/* SIZE 0x8 */
#define d3_ObjectListHead (*(int*) ((char*) &d3_SceneObjectHeadSentinel + 0x1f0))
#endif
#if !defined(REBREW_GOLD)
#define d3_ReleaseRenderDeviceContext ((void (*)(int)) d3_ReleaseRenderDeviceContext)
#endif
#if !defined(REBREW_GOLD)
#define d3_FreeSkyDome ((void (*)(int)) d3_FreeSkyDome)
#endif
/* ADDRESS: GOLD 0x00447e60 */
/* ADDRESS: GOLDTL 0x004437a0 */
/* ADDRESS: GOLDDETL 0x0043bbf0 */
/* ADDRESS: GOLDDE 0x00447e60 */
char d3_DisposeSceneContext(int idx)
{
	int prev;
	char ok;

	ok = 0;
	if (idx >= 0 && idx < 0x40) {
		if (idx != d3_CurrentContextIndex) {
			if (((Slot_d3_SelectSceneContext*) d3_SceneContextSlots)[idx].used != 0) {
				prev = d3_CurrentContextIndex;
				d3_SelectSceneContext(idx, 1);
				while (((void*) d3_ObjectListHead) != &(*d3_SceneRootSentinel)) {
					d3_DisposeObject((d3_ObjectListHead));
				}
				while (((void*) d3_SceneRenderListHead) != &(*d3_SceneRenderListTailSentinel)) {
					d3_FreeMeshObject(d3_SceneRenderListHead);
				}
				if (d3_CurrentFloor != 0) {
					d3_ReleaseRenderDeviceContext(d3_CurrentFloor);
					d3_CurrentFloor = 0;
				}
				if (d3_ActiveSky != 0) {
					d3_FreeSkyDome(d3_ActiveSky);
					d3_ActiveSky = 0;
				}
				if (((Slot_d3_SelectSceneContext*) d3_SceneContextSlots)[idx].res != 0) {
					m_FreeTracked((void*) ((Slot_d3_SelectSceneContext*) d3_SceneContextSlots)[idx].res);
					((Slot_d3_SelectSceneContext*) d3_SceneContextSlots)[idx].res = 0;
				}
				d3_UniverseStateFlags = 0;
				(*(int*) &d3_MegaCamera) = 0;
				if (prev != d3_CurrentContextIndex) {
					d3_SelectSceneContext(prev, 1);
				}
			}
		}
		else {
			d3_ClearSceneState();
		}
		ok = 1;
	}
	return ok;
}
#if !defined(REBREW_GOLD)
#undef d3_FreeSkyDome
#endif
#if !defined(REBREW_GOLD)
#undef d3_ReleaseRenderDeviceContext
#endif
#if defined(REBREW_GOLD)
#undef d3_ObjectListHead
#endif
#if defined(REBREW_GOLD)
#undef d3_FreeSkyDome
#endif
#if defined(REBREW_GOLD)
#undef d3_ReleaseRenderDeviceContext
#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_VisitSceneObjects(s, o, mask, fn, ctx)                                                                      \
	d3_VisitSceneObjects((char*) (s), (char*) (o), (mask), (char (*)(char*, void*))(fn), (ctx))
#endif
#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((void (*)(D3_SCENE_CTX*, D3_SCENE_OBJ*, int, void*, void*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLD 0x00447f70 */
/* ADDRESS: GOLDDE 0x00447f70 */
unsigned char d3_RefreshObjectEffects(int obj, int* pair)
{
	int p;
	int n;

	d3_VisitSceneObjects((char*) *pair, 0, 7, (char (*)(char*, void*)) d3_FreeObjectLightNodes, (void*) obj);
	*(int*) (obj + 0x208) = pair[1];
	p = *(int*) (*pair + 0xa4);
	while (p != ((int) d3_SceneRenderListTailSentinel)) {
		n = *(int*) (p + 0x314);
		if (*(int*) (p + 0x2e0) == obj) {
			d3_FreeMeshObject((char*) p);
		}
		p = n;
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004438b0 */
/* ADDRESS: GOLDDETL 0x0043bd00 */
char d3_TransferObjectSceneCallback(char* node, char** moveCtx)
{
	char* p;
	char* n;

	*(int*) (node + 0x20c) = (int) moveCtx[1];
	p = *(char**) (moveCtx[0] + 0xa4);
	while (p != d3_SceneRenderListTailSentinel) {
		n = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e4) == node) {
			d3_FreeMeshObject(p);
		}
		p = n;
	}
	return 1;
}

#endif
#if defined(REBREW_GOLD)
#define d3_InitSceneLevel(ctx) d3_InitializeSceneLevel((char*) (ctx))
#endif
#if defined(REBREW_GOLD)
/* SIZE 0x8 */
#define d3_ObjectListHead (*(int*) ((char*) &d3_SceneObjectHeadSentinel + 0x1f0))
#endif
#if defined(REBREW_GOLD)
#define d3_SceneRootSentinelTail (*(int*) &d3_SceneRootSentinelTail)
#endif
#if defined(REBREW_GOLD)
#define d3_VisitSceneObjects(s, o, mask, fn, ctx)                                                                      \
	d3_VisitSceneObjects((char*) (s), (char*) (o), (mask), (char (*)(char*, void*))(fn), (ctx))
#endif
#if defined(REBREW_GOLD)
#define d3_InitializeSceneLevel ((void (*)(char*)) d3_InitializeSceneLevel)
#endif
#if !defined(REBREW_GOLD)
#define d3_InitSceneLevel ((void (*)(void*)) d3_InitSceneLevel)
#endif
#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((void (*)(D3_SCENE_CTX*, D3_SCENE_OBJ*, int, void*, void*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLD 0x00447fd0 */
/* ADDRESS: GOLDTL 0x00443900 */
/* ADDRESS: GOLDDETL 0x0043bd50 */
/* ADDRESS: GOLDDE 0x00447fd0 */
char d3_MoveObjectToScene(D3_SCENE_OBJ* o, D3_SCENE_CTX* from, D3_SCENE_CTX* to)
{
	D3_SCENE_OBJ* p;
	D3_SCENE_MOVE_CTX ctx;

	if (o == 0 || from == 0 || to == 0 || o->scene != 0) {
		return 0;
	}
	if (from == to) {
		return 1;
	}
	if (from == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		from->head = (*(D3_SCENE_OBJ**) &d3_ObjectListHead);
		from->tail = (*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail);
		from->fa4 = (*(void**) &d3_SceneRenderListHead);
		from->fa8 = (*(void**) &d3_SceneRenderListTail);
	}
	for (p = from->head; p != &(*(D3_SCENE_OBJ*) d3_SceneRootSentinel); p = p->next) {
		if (p == o) {
			break;
		}
	}
	if (p != o) {
		return 0;
	}
	if (o->prev == &(*(D3_SCENE_OBJ*) &d3_SceneObjectHeadSentinel)) {
		from->head = o->next;
	}
	else {
		o->prev->next = o->next;
	}
	if (o->next == &(*(D3_SCENE_OBJ*) d3_SceneRootSentinel)) {
		from->tail = o->prev;
	}
	else {
		o->next->prev = o->prev;
	}
	if (from == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		(*(D3_SCENE_OBJ**) &d3_ObjectListHead) = from->head;
		(*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail) = from->tail;
		(*(void**) &d3_SceneRenderListHead) = from->fa4;
		(*(void**) &d3_SceneRenderListTail) = from->fa8;
	}
	ctx.from = from;
	ctx.to = to;
	d3_VisitSceneObjects(from, o, 0x3ff, (void*) d3_TransferObjectSceneCallback, &ctx);
	if (to == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		to->head = (*(D3_SCENE_OBJ**) &d3_ObjectListHead);
		to->tail = (*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail);
		to->fa4 = (*(void**) &d3_SceneRenderListHead);
		to->fa8 = (*(void**) &d3_SceneRenderListTail);
	}
	else if (to->head == 0) {
		d3_InitSceneLevel(to);
	}
	o->next = &(*(D3_SCENE_OBJ*) d3_SceneRootSentinel);
	p = to->tail;
	p->next = o;
	o->prev = p;
	to->tail = o;
#if defined(REBREW_GOLD)
	d3_InflateObject((char*) o);
#endif
	if (to == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		(*(D3_SCENE_OBJ**) &d3_ObjectListHead) = to->head;
		(*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail) = to->tail;
		(*(void**) &d3_SceneRenderListHead) = to->fa4;
		(*(void**) &d3_SceneRenderListTail) = to->fa8;
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if !defined(REBREW_GOLD)
#undef d3_InitSceneLevel
#endif
#if defined(REBREW_GOLD)
#undef d3_InitializeSceneLevel
#endif
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_SceneRootSentinelTail
#endif
#if defined(REBREW_GOLD)
#undef d3_ObjectListHead
#endif
#if defined(REBREW_GOLD)
#undef d3_InitSceneLevel
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004481e0 */
/* ADDRESS: GOLDDE 0x004481e0 */
void d3_ReleaseSceneResource(SCENE_RESOURCE* resource)
{
	if (resource != 0) {
		d3_ReleaseTexture(resource);
	}
}

/* ADDRESS: GOLD 0x00448200 */
/* ADDRESS: GOLDDE 0x00448200 */
SCENE_RESOURCE* d3_CreateSceneResource(const char* name, unsigned char flag)
{
	ResourceStyle style;
	SCENE_RESOURCE* resource;

	style.value = 0;
	style.bits.alpha = 0x7f;
	style.bits.flag = flag;
	if (d3d_Device != 0 && d3d_UsedCard.info.alphaShade) {
		resource = d3_LoadOrReuseTexture(name, style.value, 0, 0);
		if (resource != 0) {
			d3_LoadTextureSurface(resource, 0);
		}
		return resource;
	}
	return 0;
}

/* Inferred: draw a rotated texture quad and restore the caller's viewport. */
/* ADDRESS: GOLD 0x00448270 */
/* ADDRESS: GOLDDE 0x00448270 */
char d3_DrawRotatedTextureQuad(
	void* textureArg,
	int centerX,
	int centerY,
	int angleArg,
	float width,
	float height,
	float alpha
)
{
	SCENE_RESOURCE* texture = (SCENE_RESOURCE*) textureArg;
	D3_TEXTURE_QUAD_VERTEX vertices[4];
	float corners[4][4];
	float sine, cosine;
	unsigned int color;
	unsigned char opacity;
	float oldWidth, oldHeight, oldX, oldY, textureSize;
	int i;
	int zero;
	int vertexBytes;
	D3_TEXTURE_QUAD_VERTEX* vertexPointer;

	opacity = (int) (alpha * 255.0);
	if (!texture || texture->level <= 0 || !d3d_Device || !g_633450 || d3_SceneRenderLock > 0) {
		return 0;
	}

	++d3_SceneRenderLock;
	oldWidth = d3d_ViewportWidth;
	oldHeight = d3d_ViewportHeight;
	oldX = d3d_ViewportX;
	oldY = d3d_ViewportY;

	d3d_SetViewportProjection(
		(float) d3_ScreenWidth,
		(float) d3_ScreenHeight,
		0,
		0,
		d3d_ViewportNearClip,
		d3d_ViewportFarClip
	);
	d3d_BeginScene(0, 0, 0);

	vertexBytes = sizeof vertices;
	vertexPointer = vertices;
	{
#ifdef NOASM
		{
			char* fill_dst_ = (char*) vertexPointer;
			int fill_len_ = (int) vertexBytes;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, vertexPointer ; edi = destination
			mov ebx, vertexBytes ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	zero = 0;

	d3d_LastResult = ((D3_QUAD_TEXTURE_METHOD) (*(void***) d3d_Device)[38])(d3d_Device, zero, texture->com64);
	if (d3d_LastResult != zero) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_interface.c",
			0x3cd,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, t->surftext)"
		);
	}

	d3d_SetBlendAndAlphaState(texture->alpha < 0xff, texture->color_flags & 1, (texture->color_flags >> 1) & 1);

	width *= 0.5f;
	height *= 0.5f;
	textureSize = (float) texture->shifted;

	corners[0][0] = textureSize * width;
	corners[0][1] = textureSize * height;
	corners[0][2] = 1;
	corners[0][3] = 1;
	corners[1][0] = -(textureSize * width);
	corners[1][1] = textureSize * height;
	corners[1][2] = 0;
	corners[1][3] = 1;
	corners[2][0] = -(textureSize * width);
	corners[2][1] = -(textureSize * height);
	corners[2][2] = 0;
	corners[2][3] = 0;
	corners[3][0] = textureSize * width;
	corners[3][1] = -(textureSize * height);
	corners[3][2] = 1;
	corners[3][3] = 0;

	color = ((unsigned int) opacity << 24) | 0xffffff;
	sine = sin((*(float*) &angleArg));
	cosine = cos((*(float*) &angleArg));

	for (i = 0; i < 4; ++i) {
		vertices[i].x = cosine * corners[i][0] - sine * corners[i][1] + centerX;
		vertices[i].y = sine * corners[i][0] + cosine * corners[i][1] + centerY;
		*(int*) &vertices[i].z = zero;
		vertices[i].rhw = 1;
		vertices[i].diffuse = color;
		vertices[i].u = corners[i][2];
		vertices[i].v = corners[i][3];
	}

	d3d_LastResult = ((D3_QUAD_DRAW_METHOD) (*(void***) d3d_Device)[28])(d3d_Device, 6, 0x1c4, vertices, 4, 1);
	if (d3d_LastResult != zero) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_interface.c",
			0x3f0,
			"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLEFAN, D3D_VERTEX_STRUCT, (void*) &TurboBuffer, "
			"4, D3DDP_WAIT)"
		);
	}

	d3d_EndScene();
	d3d_SetViewportProjection(oldWidth, oldHeight, oldX, oldY, d3d_ViewportNearClip, d3d_ViewportFarClip);
	--d3_SceneRenderLock;
	return 1;
}

/* ADDRESS: GOLD 0x00448540 */
/* ADDRESS: GOLDDE 0x00448540 */
char d3_PickClosestObjectCallback(char* scene_object, char* pick_context)
{
	float view_center[4];
	float projected_radius;
	float inverse_depth;
	float screen_delta_x;
	float screen_delta_y;
	float distance_squared;
	char* draw_data;
	float* closest_hit_slot;

	if (*(int*) (pick_context + PICK_CONTEXT_REQUIRED_MASK_OFFSET) != 0 &&
		(((D3_OBJECT*) scene_object)->pick_mask & *(int*) (pick_context + PICK_CONTEXT_REQUIRED_MASK_OFFSET)) == 0) {
		return 1;
	}
	draw_data = *(char**) (scene_object + 0x1ec);
	if (draw_data != 0 && (draw_data[0x96d] & 0x40) != 0 && *(int*) (draw_data + 4) == *(int*) (pick_context + 0x48)) {
		return 1;
	}
	if (*(int*) (scene_object + 0x218) == 4 && draw_data == 0) {
		return 1;
	}
	if (d3_GetObjectBoundingSphere(scene_object, *(char**) (pick_context + 0x48), view_center, &projected_radius)) {
		inverse_depth = 1.0f / view_center[2];
		closest_hit_slot = (float*) (pick_context + *(int*) (scene_object + 0x218) * 8);
		projected_radius = d3_ProjectionDist * inverse_depth * projected_radius;
		screen_delta_x = d3_ProjectionDist * view_center[0] * inverse_depth + *(float*) (pick_context + 0x50);
		screen_delta_y = d3_ProjectionScaleY * view_center[1] * inverse_depth + *(float*) (pick_context + 0x54);
		distance_squared = screen_delta_x * screen_delta_x + screen_delta_y * screen_delta_y;
		if (distance_squared < closest_hit_slot[1] && (float) sqrt(distance_squared) < projected_radius) {
			closest_hit_slot[1] = distance_squared;
			*(char**) closest_hit_slot = scene_object;
		}
	}
	return 1;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00443b00 */
/* ADDRESS: GOLDDETL 0x0043bf50 */
char d3_PickClosestObjectCallback(char* scene_object, char* pick_context)
{
	float view_center[4];
	float projected_radius;
	float inverse_depth;
	float screen_delta_x;
	float screen_delta_y;
	float distance_squared;
	char* draw_data;
	float* closest_hit_slot;

	if (*(int*) (pick_context + PICK_CONTEXT_REQUIRED_MASK_OFFSET) != 0 &&
		(((D3_OBJECT*) scene_object)->pick_mask & *(int*) (pick_context + PICK_CONTEXT_REQUIRED_MASK_OFFSET)) == 0) {
		return 1;
	}
	draw_data = *(char**) (scene_object + 0x1ec);
	if (draw_data != 0 && (draw_data[0x163d] & 0x40) != 0 &&
		*(char**) (draw_data + 4) == *(char**) (pick_context + 0x48)) {
		return 1;
	}
	if (*(int*) (scene_object + 0x218) == 4 && draw_data == 0) {
		return 1;
	}
	if (d3_GetObjectBoundingSphere(scene_object, *(char**) (pick_context + 0x48), view_center, &projected_radius)) {
		inverse_depth = 1.0f / view_center[2];
		closest_hit_slot = (float*) (pick_context + *(int*) (scene_object + 0x218) * 8);
		projected_radius = d3_ProjectionDist * inverse_depth * projected_radius;
		screen_delta_x = d3_ProjectionDist * view_center[0] * inverse_depth + *(float*) (pick_context + 0x50);
		screen_delta_y = d3_ProjectionScaleY * view_center[1] * inverse_depth + *(float*) (pick_context + 0x54);
		distance_squared = screen_delta_x * screen_delta_x + screen_delta_y * screen_delta_y;
		if (distance_squared < closest_hit_slot[1] && (float) sqrt(distance_squared) < projected_radius) {
			closest_hit_slot[1] = distance_squared;
			*(char**) closest_hit_slot = scene_object;
		}
	}
	return 1;
}

#endif
#if defined(REBREW_GOLD)
/* Gold 0x438d40 follows children at +0x1fc and siblings at +0x1f0. */
#define d3_VisitSceneObjects(scene, node, flags, callback, context)                                                    \
	d3_VisitSceneObjects(                                                                                              \
		(char*) (scene),                                                                                               \
		(char*) (node),                                                                                                \
		(flags),                                                                                                       \
		(char (*)(char*, void*))(callback),                                                                            \
		(void*) (context)                                                                                              \
	)
#endif
#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((void (*)(int, int, int, void*, void*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLDDETL 0x0043c040 */
/* ADDRESS: GOLDDE 0x00448630 */
char* d3_FindSceneObjectAtScreenPoint(float a, float b, int flags, int mask)
{
	float best;
	Ctx ctx;
	char* r = 0;
	unsigned int i;

	best = 1.0e10f;
	for (i = 0; i < 9; i++) {
		ctx.hits[i].screenDistanceSquared = 1.0e10f;
		ctx.hits[i].object = 0;
	}
	ctx.projectedCursorX = d3_ViewportCenterX - a;
	ctx.camera = d3_ActiveCamera;
	ctx.objectMask = mask;
	ctx.projectedCursorY = d3_ViewportCenterY - b;
	d3_VisitSceneObjects(d3_ActiveScene, 0, flags, d3_PickClosestObjectCallback, &ctx);
	for (i = 0; i < 9; i++) {
		if (ctx.hits[i].object != 0 && ctx.hits[i].screenDistanceSquared < best) {
			r = ctx.hits[i].object;
			best = ctx.hits[i].screenDistanceSquared;
		}
	}
	return r;
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define d3_VisitSceneObjects ((void (*)(int, int, int, void*, void*)) d3_VisitSceneObjects)
#endif
Ctx_d3_FindObjectsAtScreenPoint* d3_FindObjectsAtScreenPoint(float a, float b, int flags, int mask, int cam)
{
	unsigned int i;

	for (i = 0; i < 9; i++) {
		d3_ScreenPickContext.hits[i].screenDistanceSquared = 1.0e10f;
		d3_ScreenPickContext.hits[i].object = 0;
	}
	d3_ScreenPickContext.camera = cam;
	d3_ScreenPickContext.objectMask = mask;
	d3_ScreenPickContext.projectedCursorX = d3_ViewportCenterX - a;
	d3_ScreenPickContext.projectedCursorY = d3_ViewportCenterY - b;
	d3_VisitSceneObjects(d3_ActiveScene, 0, flags, d3_PickClosestObjectCallback, &d3_ScreenPickContext);
	return &d3_ScreenPickContext;
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef d3_VisitSceneObjects
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define d3_VisitSceneObjects ((void (*)(int, int, int, void*, void*)) d3_VisitSceneObjects)
#endif
char* d3_PickObject(int cam, float a, float b, int flags)
{
	float best;
	Ctx_d3_PickObject ctx;
	char* r = 0;
	unsigned int i;

	best = 1.0e10f;
	for (i = 0; i < 9; i++) {
		ctx.hits[i].d = 1.0e10f;
		ctx.hits[i].e = 0;
	}
	ctx.mask = 0;
	ctx.cam = cam;
	if (d3_QuadViewEnabled != 0) {
		ctx.x = (d3_ViewportRight - d3_ViewportLeft) * 0.5f - a;
		ctx.y = (d3_ViewportBottom - d3_ViewportTop) * 0.5f - b;
	}
	else {
		ctx.x = d3_ViewportCenterX - a;
		ctx.y = d3_ViewportCenterY - b;
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, flags, d3_PickClosestObjectCallback, &ctx);
	for (i = 0; i < 9; i++) {
		if (ctx.hits[i].e != 0 && ctx.hits[i].d < best) {
			r = ctx.hits[i].e;
			best = ctx.hits[i].d;
		}
	}
	return r;
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef d3_VisitSceneObjects
#endif

#endif
/* ADDRESS: GOLD 0x004486e0 */
/* ADDRESS: GOLDDE 0x004486e0 */
/* ADDRESS: GOLDDETL 0x0043c0f0 */
/* ADDRESS: GOLDTL 0x00443e10 */
unsigned char d3_GetObjectScreenRect(char* e, int* rect)
{
	float v[4];
	float inv;
	float x;
	float y;
	float r;
	char* d;
	char* owner;
	char* camera;
	float* p;
	float* pts;
	int n;
	int px;
	int py;
	int x0;
	int x1;
	int y0;
	int y1;
	int t;

	if (rect == 0 || e == 0) {
		return 0;
	}
	if (*(int*) (e + 0x218) == 0) {
		d3_TransformPointToRef(
			e,
			d3_ActiveCamera,
			(Vec3_d3_GetObjectScreenRect*) (e + 0x4c),
			(Vec3_d3_GetObjectScreenRect*) v
		);
		inv = 1.0f / v[2];
		x = d3_ProjectionDist * v[0] * inv + d3_ViewportCenterX;
		y = d3_ProjectionScaleY * v[1] * inv + d3_ViewportCenterY;
		r = d3_ProjectionDist * *(float*) (e + 0x68) * inv * 0.5f;
		rect[0] = (x - r);
		rect[2] = (r + x);
		rect[1] = (y - r);
		rect[3] = (r + y);
		return 1;
	}
	d = *(char**) (e + 0x1ec);
	if (d == 0 || (d[CH_UPDATE_FLAG_OFF] & 0x40) != 0) {
		return 0;
	}
	owner = *(char**) (e + 0x1cc);
	if (owner == 0 || *(int*) (owner + MESH_DEVICE_OBJECT) == 0) {
		return 0;
	}
	camera = d3_ActiveCamera;
	d3_UpdateObjectCameraTransform(e, (e[D3_ALIGN_FLAGS] & ALIGN_TO_CAMERA) ? 0 : camera, 0);
	pts = (float*) (*(int (**)(char*, char*, char*))(*(char**) (owner + MESH_DEVICE_OBJECT) + VTBL_GET_BOUNDS))(
		e,
		owner,
		*(char**) (e + 0x1ec) + 0x48
	);
	rect[1] = 0x10000;
	rect[0] = 0x10000;
	rect[3] = -0x10000;
	rect[2] = -0x10000;
	p = pts + 1;
	n = 8;
	do {
		double w = 1.0f / p[1];

		x = d3_ProjectionDist * p[-1] * w + d3_ViewportCenterX;
		px = x;
		x0 = rect[0] < px ? rect[0] : px;
		rect[0] = x0;
		x1 = rect[2] > px ? rect[2] : px;
		rect[2] = x1;
		y = d3_ProjectionScaleY * p[0] * w + d3_ViewportCenterY;
		py = y;
		y0 = rect[1] < py ? rect[1] : py;
		rect[1] = y0;
		y1 = rect[3] > py ? rect[3] : py;
		rect[3] = y1;
		p += 0x14;
	} while (--n);
	t = *(int*) d3_ViewportRect;
	if (x0 > t) {
		t = x0;
	}
	rect[0] = t;
	t = *(int*) ((char*) d3_ViewportRect + 0x8) - 1;
	if (x1 < t) {
		t = x1;
	}
	rect[2] = t;
	y0 = y0 > *(int*) ((char*) d3_ViewportRect + 0x4) ? y0 : *(int*) ((char*) d3_ViewportRect + 0x4);
	rect[1] = y0;
	t = *(int*) ((char*) d3_ViewportRect + 0xc) - 1;
	y1 = y1 < t ? y1 : t;
	rect[3] = y1;
	return 1;
}

#if !defined(REBREW_GOLD)
#define d3_RegisterSceneObject ((void (*)(char*)) d3_RegisterSceneObject)
#endif
/* ADDRESS: GOLD 0x00448910 */
/* ADDRESS: GOLDTL 0x00444040 */
/* ADDRESS: GOLDDETL 0x0043c320 */
/* ADDRESS: GOLDDE 0x00448910 */
void d3_CreateSceneCameras(void)
{
	d3_MegaCamera = d3_SpawnObject(3, "MegaCam");
	((void (*)(char*, float, float, float)) d3_SetNodePositionXYZ)(d3_MegaCamera, 0.0f, 0.0f, -256.0f);
	d3_SetObjectEulerRotation(d3_MegaCamera, 0.0f, 0.0f, 0.0f);
	d3_RegisterSceneObject(d3_MegaCamera);
	if (d3_EditorModeEnabled != 0) {
		d3_TopViewCamera = d3_SpawnObject(3, "Oben");
		((void (*)(char*, float, float, float)) d3_SetNodePositionXYZ)(d3_TopViewCamera, 0.0f, 256.0f, 0.0f);
		d3_SetObjectEulerRotation(d3_TopViewCamera, -1.5707964f, 0.0f, 0.0f);
		d3_RegisterSceneObject(d3_TopViewCamera);
		d3_TopViewCamera[CAM_VIS_OFF] &= CAM_VIS_MASK;
		d3_FrontViewCamera = d3_SpawnObject(3, "Vorne");
		((void (*)(char*, float, float, float)) d3_SetNodePositionXYZ)(d3_FrontViewCamera, 0.0f, 0.0f, -256.0f);
		d3_SetObjectEulerRotation(d3_FrontViewCamera, 0.0f, 0.0f, 0.0f);
		d3_RegisterSceneObject(d3_FrontViewCamera);
		d3_FrontViewCamera[CAM_VIS_OFF] &= CAM_VIS_MASK;
		d3_SideViewCamera = d3_SpawnObject(3, "Seite");
		((void (*)(char*, float, float, float)) d3_SetNodePositionXYZ)(d3_SideViewCamera, 256.0f, 0.0f, 0.0f);
		d3_SetObjectEulerRotation(d3_SideViewCamera, 0.0f, 1.5707964f, 0.0f);
		d3_RegisterSceneObject(d3_SideViewCamera);
		d3_SideViewCamera[CAM_VIS_OFF] &= CAM_VIS_MASK;
	}
}
#if !defined(REBREW_GOLD)
#undef d3_RegisterSceneObject
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00444180 */
void d3_LeaveSceneCamerasUnchanged(void)
{
}

#endif
#if defined(REBREW_GOLD)
#define d3_Initialized d3_GoldInitialized
#endif
#if defined(REBREW_GOLD)
#define g_6334a0 (*(unsigned int*) &g_6334a0)
#endif
/* ADDRESS: GOLDDETL 0x0043c460 */
/* ADDRESS: GOLD 0x00448a50 */
/* ADDRESS: GOLDDE 0x00448a50 */
void d3_RenderDefaultFrame(void)
{
	if (d3_Initialized == 0) {
		return;
	}
	if (*&d3_SceneRenderLock > 0) {
		return;
	}
#if defined(REBREW_GOLD)
	if (g_633450) {
		d3_ClearViewport(g_fc2930);
	}
	else if (!g_631222) {
		d3_ClearSoftwareViewport(
			g_fc2930,
			(unsigned char) (g_6334a0 >> 16),
			(unsigned char) (((unsigned short) g_6334a0) >> 8),
			(unsigned char) g_6334a0
		);
	}
#endif
	d3_RenderFrame(0x40, 1, 1);
}
#if defined(REBREW_GOLD)
#undef g_6334a0
#endif
#if defined(REBREW_GOLD)
#undef d3_Initialized
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004441c0 */
void d3_RenderSceneCameras(void)
{
	char v4;
	unsigned int displayValue;
	int* p;
	char formatBuffer[256];

	if (!d3_RenderSceneCamerasBusy && d3_Initialized && d3_SceneRenderLock <= 0) {
		v4 = d3_QuadViewEnabled;
		displayValue = d3_InitConfig.f54;
		d3_RenderSceneCamerasBusy = 1;
		if (v4) {
			d3_SetViewport(
				((d3_InitConfig.w >> 1) - 1),
				(d3_InitConfig.h >> 1),
				0,
				0,
				d3_InitConfig.f4c,
				d3_InitConfig.f50,
				displayValue,
				d3_InitConfig.w,
				d3_InitConfig.h
			);
			d3_SetActiveCamera(((int) d3_TopViewCamera));
			d3_RenderScene(0x17e, 0);
			d3_SetViewport(
				(d3_InitConfig.w >> 1),
				(d3_InitConfig.h >> 1),
				(d3_InitConfig.w >> 1),
				0,
				d3_InitConfig.f4c,
				d3_InitConfig.f50,
				d3_InitConfig.f54,
				d3_InitConfig.w,
				d3_InitConfig.h
			);
			d3_SetActiveCamera(((int) d3_FrontViewCamera));
			d3_RenderScene(0x17e, 0);
			displayValue = d3_InitConfig.h >> 1;
			d3_SetViewport(
				(d3_InitConfig.w >> 1),
				(displayValue - 1),
				0,
				(displayValue + 1),
				d3_InitConfig.f4c,
				d3_InitConfig.f50,
				d3_InitConfig.f54,
				d3_InitConfig.w,
				d3_InitConfig.h
			);
			d3_SetActiveCamera(((int) d3_SideViewCamera));
			d3_RenderScene(0x17e, 0);
			d3_SetViewport(
				(d3_InitConfig.w >> 1),
				((d3_InitConfig.h >> 1) - 1),
				(d3_InitConfig.w >> 1),
				((d3_InitConfig.h >> 1) + 1),
				d3_InitConfig.f4c,
				d3_InitConfig.f50,
				d3_InitConfig.f54,
				d3_InitConfig.w,
				d3_InitConfig.h
			);
			d3_SetActiveCamera(((int) d3_MegaCamera));
			((void (*)(int, char)) d3_RenderScene)(0x17e, d3_RenderSubViewFlag);
			((int (*)(int, char, int, int)) d3_UpdateScene)(0x17e, d3_RenderSubViewFlag, 1, 1);
		}
		else {
			d3_SetViewport(
				d3_InitConfig.w,
				d3_InitConfig.h,
				0,
				0,
				d3_InitConfig.f4c,
				d3_InitConfig.f50,
				displayValue,
				d3_InitConfig.w,
				d3_InitConfig.h
			);
			if (d3_DebugSelectedNode && *(int*) (d3_DebugSelectedNode + 0x218) == 3) {
				d3_SetActiveCamera(d3_DebugSelectedNode);
			}
			((void (*)(int, char)) d3_RenderScene)(0x17e, d3_RenderSubViewFlag);
			((int (*)(int, char, int, int)) d3_UpdateScene)(0x17e, d3_RenderSubViewFlag, 1, 1);
		}
		p = (int*) d3_DebugSelectedNode;
		if (p) {
			switch (p[0x86]) {
			case 1:
			case 2:
			case 3:
			case 4:
				sprintf(
					formatBuffer,
					"Pos: [ %6.2f %6.2f %6.2f ] Ang: [ %3.2f %3.2f %3.2f ] %s",
					(double) *((float*) p + 0x13),
					(double) *((float*) p + 0x14),
					(double) *((float*) p + 0x15),
					(double) (*((float*) p + 0x21) * 57.2957764f),
					(double) (*((float*) p + 0x22) * 57.2957764f),
					(double) (*((float*) p + 0x23) * 57.2957764f),
					p
				);
				d3_RenderSceneCamerasBusy = 0;
				return;
			case 5:
			case 6:
				sprintf(
					formatBuffer,
					"Pos: [ %6.2f %6.2f %6.2f ] Radius: %i Intensity: %i FallOff: %1.4f %s",
					(double) *((float*) p + 0x13),
					(double) *((float*) p + 0x14),
					(double) *((float*) p + 0x15),
					(int) *((float*) p + 0x24),
					(int) *((float*) p + 0x25),
					(double) *((float*) p + 0x26),
					p
				);
				d3_RenderSceneCamerasBusy = 0;
				return;
			case 0:
				displayValue = *((float*) p + 0x1a);
				sprintf(
					formatBuffer,
					"Pos: [ %6.2f %6.2f %6.2f ] Radius: %i %s",
					(double) *((float*) p + 0x13),
					(double) *((float*) p + 0x14),
					(double) *((float*) p + 0x15),
					displayValue,
					p
				);
				d3_RenderSceneCamerasBusy = 0;
				return;
			case 8:
				if (*((unsigned char*) p + 0x215) & 4) {
					displayValue = *((float*) p + 0x25);
					sprintf(
						formatBuffer,
						"Pos: [ %6.2f %6.2f %6.2f ] Ang: [ %3.2f %3.2f %3.2f ] Intensity: %i %s",
						(double) *((float*) p + 0x13),
						(double) *((float*) p + 0x14),
						(double) *((float*) p + 0x15),
						(double) (*((float*) p + 0x21) * 57.2957764f),
						(double) (*((float*) p + 0x22) * 57.2957764f),
						(double) (*((float*) p + 0x23) * 57.2957764f),
						displayValue,
						p
					);
					d3_RenderSceneCamerasBusy = 0;
					return;
				}
				displayValue = *((float*) p + 0x25);
				sprintf(
					formatBuffer,
					"Pos: [ %6.2f %6.2f %6.2f ] Intensity: %i %s",
					(double) *((float*) p + 0x13),
					(double) *((float*) p + 0x14),
					(double) *((float*) p + 0x15),
					displayValue,
					p
				);
				d3_RenderSceneCamerasBusy = 0;
				return;
			case 7:
				displayValue = *((float*) p + 0x25);
				sprintf(
					formatBuffer,
					"Pos: [ %6.2f %6.2f %6.2f ] Ang: [ %3.2f %3.2f %3.2f ] Intensity: %i %s",
					(double) *((float*) p + 0x13),
					(double) *((float*) p + 0x14),
					(double) *((float*) p + 0x15),
					(double) (*((float*) p + 0x21) * 57.2957764f),
					(double) (*((float*) p + 0x22) * 57.2957764f),
					(double) (*((float*) p + 0x23) * 57.2957764f),
					displayValue,
					p
				);
				break;
			}
		}
		d3_RenderSceneCamerasBusy = 0;
	}
	return;
}

#endif
/* ADDRESS: GOLD 0x00448ac0 */
/* ADDRESS: GOLDTL 0x00444700 */
/* ADDRESS: GOLDDETL 0x0043c490 */
/* ADDRESS: GOLDDE 0x00448ac0 */
float d3_ComputeYawToTarget(char* obj, float* target)
{
	float pos[4];
	float td[4];
	float a[4];
	float r[4];
	float y;
	float dot;
	float ang;
	float s;
	float c;

	d3_TransformToObjectSpace(obj, d3_UnitAxisVectors, a);
	d3_TransformPoint(obj, obj + 0x4c, pos);
	a[0] -= pos[0];
	a[2] -= pos[2];
	a[1] = 0.0f;
	td[0] = target[0] - pos[0];
	td[2] = target[2] - pos[2];
	td[1] = 0.0f;
	d3_NormalizeVector(td);
	d3_NormalizeVector(a);
	y = td[1] * a[1];
	dot = (td[0] * a[0] + td[2] * a[2]) + y;
	ang = (float) acos(((-1.0f > dot ? -1.0f : dot) < 1.0f) ? (-1.0f > dot ? -1.0f : dot) : 1.0f);
	s = (float) sin(1.5707964f);
	c = (float) cos(1.5707964f);
	r[0] = s * a[2] + c * a[0];
	r[2] = c * a[2] - s * a[0];
	if ((td[2] * r[2] + td[0] * r[0]) + y > 0.0f) {
		ang = -ang;
	}
	return ang;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x00448c20 */
/* ADDRESS: GOLD 0x00448c20 */
char d3_CollectPolyScreenCorners(char* node, D3_TEXTURE_CORNER_BOUNDS* out)
{
	int result;
	D3_TEXTURE_CORNER_BOUNDS* out_local = out;
	char* obj;
	char* mesh;
	int* texs;
	int count;
	int target;
	int i;
	int n;
	CornerPoly* poly;
	int k;
	int x;
	int y;

	obj = *(char**) (node + 0x1cc);
	if (obj == 0) {
		result = 1;
		goto done;
	}
	mesh = *(char**) (obj + 0x10);
	texs = *(int**) (obj + 0x14);
	count = *(int*) (mesh + 0x1e0);
	target = out_local->target_tex;
	for (i = 0; i < count; i++) {
		if (texs[i] == target) {
			break;
		}
	}
	if (i >= count) {
		result = 1;
		goto done;
	}
	n = *(int*) (obj + 0x0c);
	poly = *(CornerPoly**) (obj + 0x04);
	if (n <= 0) {
		result = 1;
		goto done;
	}
	for (; n != 0; n--, poly++) {
		if ((poly->flags24 & 0x80) != 0 && (poly->flags26 & 2) == 0 && poly->tex == target) {
			out_local->found = 1;
			for (k = 0; k < 3; k++) {
				x = poly->verts[k]->sx;
				y = poly->verts[k]->sy;
				if (x + y < out_local->tl_y + out_local->tl_x) {
					out_local->tl_x = x;
					out_local->tl_y = y;
					out_local->topLeftUv[0] = poly->uv[k].u;
					out_local->topLeftUv[1] = poly->uv[k].v;
					out_local->topLeftVertex[0] = poly->verts[k]->p0;
					out_local->topLeftVertex[1] = poly->verts[k]->p1;
					out_local->topLeftVertex[2] = poly->verts[k]->p2;
				}
				if ((d3_ScreenWidth - 1 - x) + y < (d3_ScreenWidth - 1 - out_local->tr_x) + out_local->tr_y) {
					out_local->tr_x = x;
					out_local->tr_y = y;
					out_local->topRightUv[0] = poly->uv[k].u;
					out_local->topRightUv[1] = poly->uv[k].v;
					out_local->topRightVertex[0] = poly->verts[k]->p0;
					out_local->topRightVertex[1] = poly->verts[k]->p1;
					out_local->topRightVertex[2] = poly->verts[k]->p2;
				}
				if (d3_ScreenHeight - y + x - 1 < out_local->bl_x - out_local->bl_y + d3_ScreenHeight - 1) {
					out_local->bl_x = x;
					out_local->bl_y = y;
					out_local->bottomLeftUv[0] = poly->uv[k].u;
					out_local->bottomLeftUv[1] = poly->uv[k].v;
					out_local->bottomLeftVertex[0] = poly->verts[k]->p0;
					out_local->bottomLeftVertex[1] = poly->verts[k]->p1;
					out_local->bottomLeftVertex[2] = poly->verts[k]->p2;
				}
				if ((d3_ScreenHeight - y - x) + d3_ScreenWidth - 2 <
					(d3_ScreenHeight - out_local->br_y - out_local->br_x) + d3_ScreenWidth - 2) {
					out_local->br_x = x;
					out_local->br_y = y;
					out_local->bottomRightUv[0] = poly->uv[k].u;
					out_local->bottomRightUv[1] = poly->uv[k].v;
					out_local->bottomRightVertex[0] = poly->verts[k]->p0;
					out_local->bottomRightVertex[1] = poly->verts[k]->p1;
					out_local->bottomRightVertex[2] = poly->verts[k]->p2;
				}
			}
		}
	}
	result = 1;
done:
	return result;
}

#endif
#if defined(REBREW_GOLD)
#define d3_CollectObjectScreenCorners d3_CollectPolyScreenCorners
#endif
#if defined(REBREW_GOLD)
#define d3_CollectPolyScreenCorners ((int (*)(int, int*)) d3_CollectPolyScreenCorners)
#endif
#if !defined(REBREW_GOLD)
#define d3_CollectObjectScreenCorners ((int (*)(int, int*)) d3_CollectObjectScreenCorners)
#endif
#if defined(REBREW_GOLD)
#define d3_CollectPolyScreenCorners ((int (*)(int, int*)) d3_CollectPolyScreenCorners)
#endif
#define d3_VisitSceneObjects ((void (*)(int, int, int, void*, void*)) d3_VisitSceneObjects)
/* ADDRESS: GOLDTL 0x00444860 */
/* ADDRESS: GOLDDETL 0x0043c5f0 */
/* ADDRESS: GOLD 0x00448e60 */
/* ADDRESS: GOLDDE 0x00448e60 */
unsigned char d3_PickObjectSurfaceUV(float x, float y, int obj, int index, float* outx, float* outy)
{
	float r;
	float t;
	float w;
	float e1[4];
	float e2[4];
	float q[4];
	float mn[2];
	int ic;
	int ib;
	int ia;
	float d[4];
	float a[4];
	float tv[4];
	pick_ctx ctx;
	float sum;
	float diff;
	float n1;
	float n2;
	float n3;
	float den;
	int i;
	int j;
	int id;
	float o[4];
	float k;
	float s;
	float u;
	float fx;
	float fy;
	double v;

	if (!index) {
		return 0;
	}
	ctx.obj = index;
	ctx.edge[0].x = ctx.edge[2].x = d3_ScreenWidth - 1;
	ctx.edge[1].x = ctx.edge[3].x = 0;
	ctx.edge[0].y = ctx.edge[1].y = d3_ScreenHeight - 1;
	ctx.edge[2].y = ctx.edge[3].y = 0;
	ctx.found = 0;
	d3_VisitSceneObjects(d3_ActiveScene, obj, 0x40, d3_CollectObjectScreenCorners, &ctx);
	if (!ctx.found) {
		return 0;
	}

	mn[0] = 1.0e10f;
	mn[1] = 1.0e10f;
	for (i = 0; i < 4; i++) {
		if (!(ctx.uv[i][0] > mn[0])) {
			u = ctx.uv[i][0];
			mn[0] = u;
		}
		mn[1] = (double) ctx.uv[i][1] > mn[1] ? mn[1] : ctx.uv[i][1];
	}
	for (i = 0; i < 4; i++) {
		for (j = 0; j < 2; j++) {
			ctx.uv[i][j] -= mn[j];
		}
		ctx.uv[i][1] = 1.0f - ctx.uv[i][1];
	}

	r = 1.0e10f;
	t = -1.0e10f;
	w = -1.0e10f;
	ia = ib = ic = -1;
	for (i = 0; i < 4; i++) {
		fy = fabs(ctx.uv[i][1]);
		fx = fabs(ctx.uv[i][0]);
		diff = fy - fx;
		if ((double) w < diff) {
			w = diff;
			ia = i;
		}
		sum = fx + fy;
		if ((double) t < sum) {
			t = sum;
			ib = i;
		}
		if ((double) r > sum) {
			r = sum;
			ic = i;
		}
	}
	if (ia == -1 || ib == -1 || ic == -1) {
		return 0;
	}
	if (ia == ib || ia == ic || ib == ic) {
		return 0;
	}
	for (id = 0; id == ib || id == ia || id == ic; id++)
		;

	a[0] = ctx.pos[ia][0];
	a[1] = ctx.pos[ia][1];
	a[2] = ctx.pos[ia][2];
	e1[0] = a[0] - ctx.pos[ib][0];
	e1[1] = a[1] - ctx.pos[ib][1];
	e1[2] = a[2] - ctx.pos[ib][2];
	e2[0] = a[0] - ctx.pos[ic][0];
	e2[1] = a[1] - ctx.pos[ic][1];
	e2[2] = a[2] - ctx.pos[ic][2];
	n1 = e2[2] * e1[1] - e2[1] * e1[2];
	n2 = e2[0] * e1[2] - e2[2] * e1[0];
	w = e2[1] * e1[0];
	r = e2[0] * e1[1];
	n3 = w - r;
	o[0] = 0.0f;
	o[1] = 0.0f;
	o[2] = 0.0f;
	d[0] = x - d3_ViewportCenterX;
	d[1] = -(y - d3_ViewportCenterY);
	d[2] = d3_ProjectionDist;
	den = d[2] * n3 + d[1] * n2 + d[0] * n1;
	if (fabs(den) > 1e-7f) {
		k = ((n1 * a[0] + n2 * a[1] + n3 * a[2]) + (n1 * o[0] + n2 * o[1] + n3 * o[2])) / den;
		tv[0] = k * d[0];
		tv[1] = k * d[1];
		tv[2] = k * d[2];
		tv[0] = tv[0] + o[0];
		tv[1] = tv[1] + o[1];
		tv[2] = tv[2] + o[2];
		q[0] = a[0] - tv[0];
		q[1] = a[1] - tv[1];
		q[2] = a[2] - tv[2];
		r = (q[0] * e1[1] - q[1] * e1[0]) / (r - w);
		s = -r;
		q[0] = s * e2[0] + q[0];
		q[1] = s * e2[1] + q[1];
		q[2] = s * e2[2] + q[2];
		t = (q[0] / e1[0] + q[1] / e1[1] + q[2] / e1[2]) * (1.0f / 3.0f);
		if (t + r > 1.0) {
			a[0] = ctx.pos[id][0];
			a[1] = ctx.pos[id][1];
			a[2] = ctx.pos[id][2];
			e2[0] = a[0] - ctx.pos[ib][0];
			e2[1] = a[1] - ctx.pos[ib][1];
			e2[2] = a[2] - ctx.pos[ib][2];
			e1[0] = a[0] - ctx.pos[ic][0];
			e1[1] = a[1] - ctx.pos[ic][1];
			e1[2] = a[2] - ctx.pos[ic][2];
			n1 = e2[2] * e1[1] - e2[1] * e1[2];
			n2 = e2[0] * e1[2] - e2[2] * e1[0];
			w = e2[1] * e1[0];
			r = e2[0] * e1[1];
			n3 = w - r;
			den = d[2] * n3 + d[1] * n2 + d[0] * n1;
			if (fabs(den) > 1e-7f) {
				k = ((n1 * a[0] + n2 * a[1] + n3 * a[2]) + (n1 * o[0] + n2 * o[1] + n3 * o[2])) / den;
				tv[0] = k * d[0];
				tv[1] = k * d[1];
				tv[2] = k * d[2];
				tv[0] = tv[0] + o[0];
				tv[1] = tv[1] + o[1];
				tv[2] = tv[2] + o[2];
				q[0] = a[0] - tv[0];
				q[1] = a[1] - tv[1];
				q[2] = a[2] - tv[2];
				r = (q[0] * e1[1] - q[1] * e1[0]) / (r - w);
				s = -r;
				q[0] = s * e2[0] + q[0];
				q[1] = s * e2[1] + q[1];
				q[2] = s * e2[2] + q[2];
				t = (q[0] / e1[0] + q[1] / e1[1] + q[2] / e1[2]) * (1.0f / 3.0f);
				if (!(t >= 0.0f)) {
					return 0;
				}
				if (!(t <= 1.0f)) {
					return 0;
				}
				if (!(r >= 0.0f)) {
					return 0;
				}
				if (!(r <= 1.0f)) {
					return 0;
				}
				*outx = (fabs(ctx.uv[ib][0]) - fabs(ctx.uv[ia][0])) * (1.0f - t) + fabs(ctx.uv[ia][0]);
				*outy = 1.0 - ((fabs(ctx.uv[ic][1]) - fabs(ctx.uv[ia][1])) * (1.0f - r) + fabs(ctx.uv[ia][1]));
				return 1;
			}
		}
		else {
			if (t >= 0.0f && t <= 1.0f && r >= 0.0f && r <= 1.0f) {
				v = (fabs(ctx.uv[ib][0]) - fabs(ctx.uv[ia][0])) * t + fabs(ctx.uv[ia][0]);
				*outx = v;
				*outy = (float) (1.0 - ((fabs(ctx.uv[ic][1]) - fabs(ctx.uv[ia][1])) * r + fabs(ctx.uv[ia][1])));
				return 1;
			}
		}
	}
	return 0;
}
#undef d3_VisitSceneObjects
#if defined(REBREW_GOLD)
#undef d3_CollectPolyScreenCorners
#endif
#if !defined(REBREW_GOLD)
#undef d3_CollectObjectScreenCorners
#endif
#if defined(REBREW_GOLD)
#undef d3_CollectPolyScreenCorners
#endif
#if defined(REBREW_GOLD)
#undef d3_CollectObjectScreenCorners
#endif

#if !defined(REBREW_GOLD)
/* d3dx8math.inl */
__inline static Mat4* D3DXMatrixIdentity(Mat4* out)
{
	out->m[0][1] = out->m[0][2] = out->m[0][3] = out->m[1][0] = out->m[1][2] = out->m[1][3] = out->m[2][0] =
		out->m[2][1] = out->m[2][3] = out->m[3][0] = out->m[3][1] = out->m[3][2] = 0.0f;
	out->m[0][0] = out->m[1][1] = out->m[2][2] = out->m[3][3] = 1.0f;
	return out;
}

/* ADDRESS: GOLDTL 0x00444ff0 */
/* ADDRESS: GOLDDETL 0x0043cd80 */
unsigned char d3_CollectObjectScreenCorners(int sceneObject, int* selectionBounds)
{
	pick_ctx_d3_CollectObjectScreenCorners* ctx;
	D3_MESH* mesh;
	float* verts;
	BlendVertex* bbox;
	int* flags;
	Mat4 view;
	float* p;
	double rhw;
	double scale;
	int index;
	int i;
	int j;
	int idx;
	int px;
	int py;
	int val;
	int count;

	ctx = *(pick_ctx_d3_CollectObjectScreenCorners**) &selectionBounds;
	if (*(int*) (*(char**) &sceneObject + 0x1ec) != 0 && *(char**) (sceneObject + 0x1cc) != 0) {
		mesh = *(D3_MESH**) (*(char**) (sceneObject + 0x1cc) + 0x318);
		if (mesh != 0) {
			for (index = 0; index < mesh->f_1e4; index++) {
				if (((int*) mesh->textures)[index] == ctx->texture) {
					break;
				}
			}
			if (index < mesh->f_1e4) {
				D3DXMatrixIdentity(&view);
				d3_UpdateObjectCameraTransform(sceneObject, d3_ActiveCamera, 0);
				verts = m_alloc(mesh->vertexCount * 6 * sizeof(float), "!d3:TransformedPoints");
				if (*(char*) (*(int*) (sceneObject + 0x1cc) + 0x4a0) != 0 && (mesh->flags & 2) != 0) {
					bbox = m_alloc(mesh->vertexCount * sizeof(*bbox), "!d3int:GetTextureBBoxVertices");
					flags = m_alloc(mesh->vertexCount * sizeof(int), "!d3int:GetTextureBBoxRepeat");
					for (i = 0; i < mesh->vertexCount; i++) {
						flags[i] = 1;
					}
					d3_BlendMeshVertices(*(int*) (sceneObject + 0x1cc), flags, bbox, 0);
					m_FreeTracked(flags);
					for (i = 0; i < mesh->vertexCount; i++) {
						Vec3_d3_CollectObjectScreenCorners pos = {bbox[i].pos.x, bbox[i].pos.y, bbox[i].pos.z};

						D3DXVec3TransformCoord(
							&((Vec3_d3_CollectObjectScreenCorners*) verts)[i * 2 + 1],
							&pos,
							(Mat4*) (*(int*) (sceneObject + 0x1ec) + 0x48)
						);
						rhw = 1.0f / ((Vec3_d3_CollectObjectScreenCorners*) verts)[i * 2 + 1].z;
						scale = d3_ProjectionDist * rhw;
						((Vec3_d3_CollectObjectScreenCorners*) verts)[i * 2].x =
							scale * ((Vec3_d3_CollectObjectScreenCorners*) verts)[i * 2 + 1].x + d3_ViewportCenterX;
						((Vec3_d3_CollectObjectScreenCorners*) verts)[i * 2].y =
							d3_ProjectionScaleY * ((Vec3_d3_CollectObjectScreenCorners*) verts)[i * 2 + 1].y * rhw +
							d3_ViewportCenterY;
					}
					m_FreeTracked(bbox);
				}
				else {
					for (i = 0; i < mesh->vertexCount; i++) {
						Vec3_d3_CollectObjectScreenCorners pos = {
							((Vec3_d3_CollectObjectScreenCorners*) mesh->vertexPositions)[i].x,
							((Vec3_d3_CollectObjectScreenCorners*) mesh->vertexPositions)[i].y,
							((Vec3_d3_CollectObjectScreenCorners*) mesh->vertexPositions)[i].z
						};

						D3DXVec3Project(
							&verts[i * 6],
							&pos,
							d3_D3DViewport,
							(Mat4*) d3_ProjectionMatrix,
							&view,
							(Mat4*) (*(int*) (sceneObject + 0x1ec) + 0x48)
						);
						D3DXVec3TransformCoord(&verts[i * 6 + 3], &pos, (Mat4*) (*(int*) (sceneObject + 0x1ec) + 0x48));
					}
				}
				for (i = 0; i < mesh->triangleCount; i++) {
					if (((int*) mesh->faceTextureIndices)[i] == index) {
						ctx->found = 1;
						for (j = 0; j < 3; j++) {
							idx = ((unsigned short (*)[3]) mesh->triangleIndices)[i][j] * 2;
							p = verts + idx * 3;
							px = p[0];
							py = p[1];
							count = ctx->edge[0].x + ctx->edge[0].y;
							if (px + py < count) {
								ctx->edge[0].x = px;
								ctx->edge[0].y = py;
								ctx->uv[0][0] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][0];
								ctx->uv[0][1] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][1];
								ctx->pos[0][0] = verts[idx * 3 + 3];
								ctx->pos[0][1] = p[4];
								ctx->pos[0][2] = p[5];
							}
							if (py + ((unsigned int) d3_ScreenWidth - 1 - px) <
								selectionBounds[0x1c] + ((unsigned int) d3_ScreenWidth - 1 - selectionBounds[0x1b])) {
								ctx->edge[1].x = px;
								ctx->edge[1].y = py;
								ctx->uv[1][0] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][0];
								ctx->uv[1][1] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][1];
								ctx->pos[1][0] = verts[idx * 3 + 3];
								ctx->pos[1][1] = p[4];
								ctx->pos[1][2] = p[5];
							}
							if (px + ((unsigned int) d3_ScreenHeight - 1 - py) <
								ctx->edge[2].x + ((unsigned int) d3_ScreenHeight - 1 - ctx->edge[2].y)) {
								ctx->edge[2].x = px;
								ctx->edge[2].y = py;
								ctx->uv[2][0] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][0];
								ctx->uv[2][1] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][1];
								ctx->pos[2][0] = verts[idx * 3 + 3];
								ctx->pos[2][1] = p[4];
								ctx->pos[2][2] = p[5];
							}
							if (((unsigned int) d3_ScreenWidth - 1 - px) + ((unsigned int) d3_ScreenHeight - 1 - py) <
								((unsigned int) d3_ScreenWidth - 1 - ctx->edge[3].x) +
									((unsigned int) d3_ScreenHeight - 1 - ctx->edge[3].y)) {
								ctx->edge[3].x = px;
								ctx->edge[3].y = py;
								ctx->uv[3][0] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][0];
								ctx->uv[3][1] = ((float (*)[3][2]) mesh->faceCornerUVs)[i][j][1];
								ctx->pos[3][0] = verts[idx * 3 + 3];
								ctx->pos[3][1] = p[4];
								ctx->pos[3][2] = p[5];
							}
						}
					}
				}
				m_FreeTracked(verts);
			}
		}
	}
	return 1;
}

#endif
/* ADDRESS: GOLD 0x004495f0 */
/* ADDRESS: GOLDTL 0x00445560 */
/* ADDRESS: GOLDDETL 0x0043d2f0 */
/* ADDRESS: GOLDDE 0x004495f0 */
int d3_MatchSceneObjectCallback(char* obj, char** state)
{
	char* trimmedName;

	if (state[0] != 0) {
		trimmedName = obj[0] == '!' ? obj + 1 : obj;
		if (state[1] != 0) {
			if (strcmp(trimmedName, state[0]) == 0 && state[1] == obj) {
				state[2] = obj;
			}
		}
		else if (strcmp(trimmedName, state[0]) == 0) {
			state[2] = obj;
		}
	}
	else if (state[1] == obj) {
		state[2] = obj;
	}
	return state[2] != obj;
}

#define d3_VisitSceneObjects ((void (*)(int, char*, int, void*, void*)) d3_VisitSceneObjects)
/* ADDRESS: GOLDTL 0x00445600 */
/* ADDRESS: GOLDDETL 0x0043d390 */
/* ADDRESS: GOLD 0x00449690 */
/* ADDRESS: GOLDDE 0x00449690 */
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName)
{
	char* state[3];
	int saved;

	if (matchPtr == 0 && matchName == 0) {
		return 0;
	}
	state[1] = matchPtr;
	state[0] = matchName;
	state[2] = 0;
	if (rootObj != 0) {
		saved = *(int*) (rootObj + OBJECT_NEXT);
		*(int*) (rootObj + OBJECT_NEXT) = 0;
	}
	d3_VisitSceneObjects(d3_ActiveScene, rootObj, flags | 0x200, d3_MatchSceneObjectCallback, state);
	if (rootObj != 0) {
		*(int*) (rootObj + OBJECT_NEXT) = saved;
	}
	return state[2];
}
#undef d3_VisitSceneObjects

/* ADDRESS: GOLD 0x00449710 */
/* ADDRESS: GOLDTL 0x00445680 */
/* ADDRESS: GOLDDETL 0x0043d410 */
/* ADDRESS: GOLDDE 0x00449710 */
int d3_FindSceneObjectMatchCallback(char* s, char** st)
{
	char* p;

	if (st[0] != 0) {
		p = s[0] == '!' ? s + 1 : s;
		if (st[1] != 0) {
			if (strcmpi(p, st[0]) == 0 && st[1] == s) {
				st[2] = s;
			}
		}
		else if (strcmpi(p, st[0]) == 0) {
			st[2] = s;
		}
	}
	else if (st[1] == s) {
		st[2] = s;
	}
	return st[2] != s;
}

#define d3_VisitSceneObjects ((void (*)(int, char*, int, void*, void*)) d3_VisitSceneObjects)
/* ADDRESS: GOLD 0x00449770 */
/* ADDRESS: GOLDTL 0x004456e0 */
/* ADDRESS: GOLDDETL 0x0043d470 */
/* ADDRESS: GOLDDE 0x00449770 */
char* d3_FindSceneObjectByPtrOrName(char* o, int flags, char* ptr, char* name)
{
	char* st[3];
	D3_OBJECT* saved;

	if (ptr == 0 && name == 0) {
		return 0;
	}
	st[1] = ptr;
	st[0] = name;
	st[2] = 0;
	if (o != 0) {
		saved = ((D3_OBJECT*) o)->naechstes;
		((D3_OBJECT*) o)->naechstes = 0;
	}
	d3_VisitSceneObjects(d3_ActiveScene, o, flags | 0x200, d3_FindSceneObjectMatchCallback, st);
	if (o != 0) {
		((D3_OBJECT*) o)->naechstes = saved;
	}
	return st[2];
}
#undef d3_VisitSceneObjects

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004497f0 */
/* ADDRESS: GOLDDE 0x004497f0 */
void d3_TransformWorldToParent(
	Obj04497f0* object,
	Vec04497f0* worldPosition,
	void* direction,
	Vec04497f0* parentPosition,
	int outAngles
)
{
	Obj04497f0* parentObject;
	Mat04497f0 inv;
	Mat04497f0 m;

	parentObject = object->parent;
	if (parentObject == 0) {
		parentPosition->x = worldPosition->x;
		parentPosition->y = worldPosition->y;
		parentPosition->z = worldPosition->z;
		d3_MatrixToEulerAngles(direction, outAngles);
		return;
	}
	d3_BuildViewMatrix(parentObject, 0, 0, &m);
	d3_InvertMatrix4x4(&m, &inv);
	parentPosition->x =
		inv.m[1][0] * worldPosition->y + inv.m[0][0] * worldPosition->x + inv.m[2][0] * worldPosition->z + inv.m[3][0];
	parentPosition->y =
		inv.m[1][1] * worldPosition->y + inv.m[0][1] * worldPosition->x + inv.m[2][1] * worldPosition->z + inv.m[3][1];
	parentPosition->z =
		inv.m[1][2] * worldPosition->y + inv.m[0][2] * worldPosition->x + inv.m[2][2] * worldPosition->z + inv.m[3][2];
	d3_BuildViewMatrix(parentObject, 0, 1, &m);
	d3_TransposeMatrix4x4(&m, &inv);
	d3_MultiplyAffineMatrices(direction, &inv, &m);
	d3_MatrixToEulerAngles(&m, outAngles);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00445760 */
/* ADDRESS: GOLDDETL 0x0043d4f0 */
void d3_TransformWorldToParent(D3_NODE* node, D3_VEC3* in, void* dir, D3_VEC3* out, int outAngles)
{
	D3_NODE* p;
	D3_MAT44 inv;
	D3_MAT44 m;

	p = node->parent;
	if (p == 0) {
		out->x = in->x;
		out->y = in->y;
		out->z = in->z;
		d3_MatrixToEulerAngles(dir, outAngles);
		return;
	}
	d3_ComposeObserverMatrix(p, 0, 0, &m);
	D3DXMatrixInverse(&inv, 0, &m);
	out->x = (inv.m[1][0] * in->y + inv.m[0][0] * in->x) + inv.m[2][0] * in->z + inv.m[3][0];
	out->y = (inv.m[1][1] * in->y + inv.m[0][1] * in->x) + inv.m[2][1] * in->z + inv.m[3][1];
	out->z = inv.m[1][2] * in->y + inv.m[0][2] * in->x + inv.m[2][2] * in->z + inv.m[3][2];
	d3_ComposeObserverMatrix(p, 0, 1, &m);
	D3DXMatrixTranspose(&inv, &m);
	D3DXMatrixMultiply(&m, dir, &inv);
	d3_MatrixToEulerAngles(&m, outAngles);
}

#endif
/* ADDRESS: GOLDDETL 0x0043d630 */
/* ADDRESS: GOLDDE 0x00449920 */
void d3_ApplyWorldTransformToObject(int object, int pos, int rotMatrix)
{
	char a[0xc];
	char b[0x10];

	d3_TransformWorldToParent(object, pos, rotMatrix, b, a);
	d3_SetNodePosition((char*) object, b);
	d3_SetObjectRotation((char*) object, a);
}

#if defined(REBREW_GOLD)
/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif
#if defined(REBREW_GOLD)
#define d3_ComposeObserverMatrix d3_BuildViewMatrix
#endif
#if defined(REBREW_GOLD)
#define d3_BuildViewMatrix ((void (*)(Ent_d3_ReparentObject*, char*, int, Mat*)) d3_BuildViewMatrix)
#endif
#if !defined(REBREW_GOLD)
#define d3_ComposeObserverMatrix ((void (*)(Ent_d3_ReparentObject*, char*, int, Mat*)) d3_ComposeObserverMatrix)
#endif
#if defined(REBREW_GOLD)
#define d3_BuildViewMatrix ((void (*)(Ent_d3_ReparentObject*, char*, int, Mat*)) d3_BuildViewMatrix)
#endif
/* ADDRESS: GOLDTL 0x004458e0 */
/* ADDRESS: GOLD 0x00449960 */
/* ADDRESS: GOLDDETL 0x0043d670 */
/* ADDRESS: GOLDDE 0x00449960 */
char d3_ReparentObject(Ent_d3_ReparentObject* e, Ent_d3_ReparentObject* parent)
{
	Vec3_d3_ReparentObject v;
	Vec4 wpos;
	Mat wm;
	Vec4 tmp[7];
	Mat mats[7];
	Ent_d3_ReparentObject* p;
	int i;

	if (e == parent || e == 0) {
		return 0;
	}
	if (parent != 0) {
		for (p = parent->child; p != 0; p = p->next) {
			if (p == e) {
				return 1;
			}
		}
		if ((int) d3_FindSceneObject((char*) e, 0x1ff, (char*) parent, 0) != 0) {
			return 0;
		}
	}
	if (e->kind >= 5 && e->slots != 0) {
		v.x = e->x84.x;
		v.y = e->x84.y;
		v.z = e->x84.z;
		for (i = 0; i < 7; i++) {
			d3_TransformPoint(e, &e->slots[i], &tmp[i]);
			d3_SetObjectRotation(e, e->slots[i].xc);
			d3_ComposeObserverMatrix(e, 0, 1, &mats[i]);
		}
		d3_SetObjectRotation(e, &v);
	}
	d3_TransformPoint(e, &e->pos, &wpos);
	d3_ComposeObserverMatrix(e, 0, 1, &wm);
	d3_UnlinkObject((D3_OBJECT*) (e));
	if (parent == 0) {
		d3_RegisterSceneObject((char*) e);
	}
	else {
		d3_AttachSceneNode(parent, e);
	}
	d3_ApplyWorldTransformToObject(e, &wpos, &wm);
	if (e->kind >= 5 && e->slots != 0) {
		for (i = 0; i < 7; i++) {
			d3_TransformWorldToParent(e, &tmp[i], &mats[i], &e->slots[i], e->slots[i].xc);
		}
	}
	return 1;
}
#if defined(REBREW_GOLD)
#undef d3_BuildViewMatrix
#endif
#if !defined(REBREW_GOLD)
#undef d3_ComposeObserverMatrix
#endif
#if defined(REBREW_GOLD)
#undef d3_BuildViewMatrix
#endif
#if defined(REBREW_GOLD)
#undef d3_ComposeObserverMatrix
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

/* ADDRESS: GOLDTL 0x00445aa0 */
/* ADDRESS: GOLD 0x00449b20 */
/* ADDRESS: GOLDDETL 0x0043d830 */
/* ADDRESS: GOLDDE 0x00449b20 */
char d3_InterpolateObjectKeyframe(char* interpObj, unsigned int keyIndex, float keyFraction)
{
	OBJ* obj = (OBJ*) interpObj;
	float newPosition[4];
	float newRotation[4];
	KEYS* keys;
	float t;
	unsigned int idx;
	unsigned int idx2;
	unsigned int u;
	KEY* first;
	int flag;
	int hasFirst;
	int hasNext;

	if (obj == 0 || keyIndex >= 7 || !(keyFraction >= 0.0f) || !(keyFraction <= 1.0f) || obj->state < 5 ||
		(keys = obj->keys) == 0) {
		return 0;
	}
	t = keyFraction + keys->offset;
	if (t > 1.0f) {
		t = t - 1.0f;
		idx = (keyIndex + 1) % 7;
	}
	else if (t < -1.0f) {
		t = t + 1.0f;
		idx = (keyIndex - 1) % 7;
	}
	else {
		idx = keyIndex;
	}
	idx2 = (idx + 1) % 7;
	flag = keys->key[(idx - 1) % 7].fov != 0.0f || obj->state == 8;
	first = &keys->key[idx];
	if (first->fov != 0.0f || obj->state == 8) {
		hasFirst = 1;
	}
	else {
		hasFirst = 0;
	}
	if (keys->key[idx2].fov != 0.0f || obj->state == 8) {
		hasNext = 1;
	}
	else {
		hasNext = 0;
	}
	if (flag && hasFirst && hasNext) {
		obj->fov = LERP(first->fov, keys->key[idx2].fov);
		goto L;
	}
	if (hasFirst && t < 0.5f) {
		obj->fov = first->fov;
		goto L;
	}
	if (hasNext && t >= 0.5f) {
		obj->fov = keys->key[idx2].fov;
	}
	else {
		obj->fov = 0.0f;
	}
L:
	obj->g90 = LERP(keys->key[idx].g28, keys->key[idx2].g28);
	obj->g98 = LERP(keys->key[idx].g2c, keys->key[idx2].g2c);
	u = 0;
	do {
		newPosition[u] = LERP(keys->key[idx].pos[u], keys->key[idx2].pos[u]);
		obj->vec[u] = LERP(keys->key[idx].vec[u], keys->key[idx2].vec[u]);
		newRotation[u] = LERP(keys->key[idx].rot[u], keys->key[idx2].rot[u]);
		u++;
	} while (u < 3);
	d3_SetNodePosition((char*) obj, newPosition);
	d3_SetObjectRotation((char*) obj, newRotation);
	return 1;
}

/* ADDRESS: GOLDTL 0x00445d00 */
/* ADDRESS: GOLDDETL 0x0043da90 */
/* ADDRESS: GOLDDE 0x00449d80 */
char d3_ScaleNodeIntensityCallback(char* p, float* q)
{
	*(float*) (p + 0x94) = *q * *(float*) (p + 0x94);
	return 1;
}

/* ADDRESS: GOLDTL 0x00445d20 */
/* ADDRESS: GOLDDETL 0x0043dab0 */
/* ADDRESS: GOLDDE 0x00449da0 */
char d3_InterpolateObjectSlotCallback(int obj, float* slotPos)
{
	float x;
	unsigned int i;

	x = *slotPos;
	i = x;
	d3_InterpolateObjectKeyframe(obj, i, x - i);
	return 1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char d3_SaveObjectKeyframe(char* o, int i)
{
	if (i >= 0 && i < 7 && *(Rec**) (o + 0x1e8) != 0) {
		(*(Rec**) (o + 0x1e8))[i].v[10] = ((D3_OBJECT_VIEW_TL*) o)->lightRange.s32;
		(*(Rec**) (o + 0x1e8))[i].v[9] = ((D3_OBJECT_VIEW_TL*) o)->lightIntensity.s32;
		(*(Rec**) (o + 0x1e8))[i].v[11] = ((D3_OBJECT_VIEW_TL*) o)->lightAttenuationScale.s32;
		(*(Rec**) (o + 0x1e8))[i].v[0] = ((D3_OBJECT_VIEW_TL*) o)->positionX.s32;
		(*(Rec**) (o + 0x1e8))[i].v[1] = ((D3_OBJECT_VIEW_TL*) o)->positionY.s32;
		(*(Rec**) (o + 0x1e8))[i].v[2] = ((D3_OBJECT_VIEW_TL*) o)->positionZ.s32;
		(*(Rec**) (o + 0x1e8))[i].v[6] = ((D3_OBJECT_VIEW_TL*) o)->lightColorRed.s32;
		(*(Rec**) (o + 0x1e8))[i].v[7] = ((D3_OBJECT_VIEW_TL*) o)->lightColorGreen.s32;
		(*(Rec**) (o + 0x1e8))[i].v[8] = ((D3_OBJECT_VIEW_TL*) o)->lightColorBlue.s32;
		(*(Rec**) (o + 0x1e8))[i].v[3] = ((D3_OBJECT_VIEW_TL*) o)->rotationX.s32;
		(*(Rec**) (o + 0x1e8))[i].v[4] = ((D3_OBJECT_VIEW_TL*) o)->rotationY.s32;
		(*(Rec**) (o + 0x1e8))[i].v[5] = ((D3_OBJECT_VIEW_TL*) o)->rotationZ.s32;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00445e40 */
void d3_SaveSceneLightingPreset(int idx)
{
	char* dst;
	int n;

	if (d3_ActiveFogPaletteIndex >= 0) {
		((Trip*) d3_ActiveFogPalette)[d3_ActiveFogPaletteIndex].a = d3_FogColor;
		((Trip*) d3_ActiveFogPalette)[d3_ActiveFogPaletteIndex].b = (*(int*) &d3_SceneFogStart);
		((Trip*) d3_ActiveFogPalette)[d3_ActiveFogPaletteIndex].c = (*(int*) &d3_SceneFogEnd);
	}
	n = 0x48;
	dst = (char*) ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[idx].pal;
	/*
	 * TODO: replace this inline-asm copy with proper C once a spelling is
	 * found; recorded C copy probes did not emit the prelude
	 * (archived docs/codegen-walls.md section 6b).
	 */
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (dst);
		const char* copy_src_ = (const char*) (&d3_ActiveFogPalette);
		int copy_len_ = (int) (n);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary,
	 * then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi
	 * and edi it sees used. Asm because the original likely used an inline asm copy macro, and no
	 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dst                        ; edi = destination
		mov esi, offset d3_ActiveFogPalette ; esi = source
		mov ebx, n                          ; ebx = byte count
		lea ecx, [edi+edi*2]                ; ecx = 3 * destination
		and ecx, 3                          ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                        ; bytes left after the head
		jle short L1                        ; too short for the aligned path: do it all bytewise
		rep movsb                           ; copy one byte at a time
		mov ecx, ebx                        ; ecx = bytes after the head
		and ebx, 3                          ; ebx = tail bytes
		shr ecx, 2                          ; ecx = whole dwords
		rep movsd                           ; copy four bytes at a time
	L1:
		add ecx, ebx                        ; ecx = remaining bytes
		rep movsb                           ; copy one byte at a time
	}
	/* clang-format on */
#endif
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define d3_VisitSceneObjects ((int (*)(int, int, int, int, int)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLDTL 0x00445ec0 */
void d3_CaptureSceneLightingPreset(unsigned presetIndex, int visitFilter, char savePreset)
{
	int base;
	int t1;
	int t2;

	if (presetIndex >= 7) {
		return;
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, visitFilter, (int) d3_SaveObjectKeyframe, presetIndex);
	base = presetIndex * 96;
	t1 = *(int*) &d3_SceneAmbientColor.x;
	t2 = *(int*) &d3_SceneAmbientColor.y;
	*(int*) (base + ((int) d3_CurrentLightingPreset)) = t1;
	t1 = *(int*) &d3_SceneAmbientColor.z;
	*(int*) (base + ((int) d3_CurrentLightingPreset + 0x4)) = t2;
	t2 = *(int*) &d3_SceneLightingVec.x;
	*(int*) (base + ((int) d3_CurrentLightingPreset + 0x8)) = t1;
	t1 = *(int*) ((char*) &d3_SceneLightingVec + 0x4);
	*(int*) (base + ((int) d3_CurrentLightingPreset + 0xc)) = t2;
	t2 = *(int*) ((char*) &d3_SceneLightingVec + 0x8);
	*(int*) (base + ((int) d3_CurrentLightingPreset + 0x10)) = t1;
	*(int*) (base + ((int) d3_CurrentLightingPreset + 0x14)) = t2;
	if (savePreset) {
		d3_SaveSceneLightingPreset(presetIndex);
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef d3_VisitSceneObjects
#endif

#endif
#define d3_VisitSceneObjects ((void (*)(int, int, int, void*, void*)) d3_VisitSceneObjects)
/* ADDRESS: GOLD 0x00449de0 */
/* ADDRESS: GOLDTL 0x00445f50 */
/* ADDRESS: GOLDDETL 0x0043daf0 */
/* ADDRESS: GOLDDE 0x00449de0 */
char d3_BlendSceneLightingPreset(unsigned int slot, float t, float scale, int updateLighting)
{
	float pos;
	int i;
	VECTOR3* light;
	float inv;
	float f;
	float c[4];
	unsigned int n;

	if (slot < 7) {
	}
	else {
		return 0;
	}
	if (!(t >= 0.0f)) {
		return 0;
	}
	if (!(t <= 1.0f)) {
		return 0;
	}
	pos = (float) slot + t;
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1e, (void*) d3_InterpolateObjectSlotCallback, &pos);
	if (scale != 1.0f) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 8, (void*) d3_ScaleNodeIntensityCallback, &scale);
	}
	n = (slot + 1) % 7;
	c[0] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].a.x - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].a.x;
	c[1] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].a.y - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].a.y;
	c[2] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].a.z - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].a.z;
	d3_SceneAmbientColor.x = c[0] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].a.x;
	d3_SceneAmbientColor.y = c[1] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].a.y;
	d3_SceneAmbientColor.z = c[2] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].a.z;
	d3_SceneAmbientColor.x *= scale;
	d3_SceneAmbientColor.y *= scale;
	d3_SceneAmbientColor.z *= scale;
#ifdef REBREW_GOLD
	d3_SceneFogDistance =
		d3_SceneAmbientColor.x * 0.3f + d3_SceneAmbientColor.y * 0.59f + d3_SceneAmbientColor.z * 0.11f;
#endif
	c[0] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.x - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.x;
	c[1] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.y - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.y;
	c[2] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.z - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.z;
	light = &d3_SceneLightingVec;
	light->x = c[0] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.x;
	light->y = c[1] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.y;
	light->z = c[2] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.z;
	inv = 1.0f - t;
	for (i = 0; i < 6; i++) {
		((Pal_d3_BlendSceneLightingPreset*) d3_ActiveFogPalette)[i].c2 =
			(int) (((LIGHTING_SLOT*) d3_CurrentLightingPreset)[slot].pal[i].c2 * inv +
				   ((LIGHTING_SLOT*) d3_CurrentLightingPreset)[n].pal[i].c2 * t);
		((Pal_d3_BlendSceneLightingPreset*) d3_ActiveFogPalette)[i].c1 =
			(int) (((LIGHTING_SLOT*) d3_CurrentLightingPreset)[slot].pal[i].c1 * inv +
				   ((LIGHTING_SLOT*) d3_CurrentLightingPreset)[n].pal[i].c1 * t);
		((Pal_d3_BlendSceneLightingPreset*) d3_ActiveFogPalette)[i].c0 =
			(int) (((LIGHTING_SLOT*) d3_CurrentLightingPreset)[slot].pal[i].c0 * inv +
				   ((LIGHTING_SLOT*) d3_CurrentLightingPreset)[n].pal[i].c0 * t);
		((Pal_d3_BlendSceneLightingPreset*) d3_ActiveFogPalette)[i].f4 =
			((LIGHTING_SLOT*) d3_CurrentLightingPreset)[slot].pal[i].f4 * inv +
			((LIGHTING_SLOT*) d3_CurrentLightingPreset)[n].pal[i].f4 * t;
		((Pal_d3_BlendSceneLightingPreset*) d3_ActiveFogPalette)[i].f8 =
			((LIGHTING_SLOT*) d3_CurrentLightingPreset)[slot].pal[i].f8 * inv +
			((LIGHTING_SLOT*) d3_CurrentLightingPreset)[n].pal[i].f8 * t;
	}
	((void (*)(int)) UpdateSceneLighting)(updateLighting);
	g_67a95c = slot;
	if (d3_ActiveSky != 0) {
		BLEND_SKY_CHANNEL(c2);
		BLEND_SKY_CHANNEL(c1);
		BLEND_SKY_CHANNEL(c0);
	}
	return 1;
}
#undef d3_VisitSceneObjects

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004462b0 */
char d3_CheckObjectHasActiveSlot(Obj_d3_CheckObjectHasActiveSlot* o, int i)
{
	Slot_d3_CheckObjectHasActiveSlot* s;

	switch (o->kind) {
	case 5:
	case 6:
		s = o->slots;
		if (s[i].a > 0.0f || s[i].b != 0.0f || s[i].c != 0.0f) {
			if (s[i].d > 0.0f || s[i].e > 0.0f) {
				d3_ObjectHasActiveSlotFound = 1;
				return 0;
			}
		}
		break;
	case 7:
		s = o->slots;
		if (s[i].a > 0.0f || s[i].b != 0.0f || s[i].c != 0.0f) {
			if (s[i].d > 0.0f) {
				d3_ObjectHasActiveSlotFound = 1;
				return 0;
			}
		}
		break;
	case 8:
		return 1;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004463b0 */
char d3_HasAnySceneObjectSlot(unsigned int n)
{
	d3_ObjectHasActiveSlotFound = 0;
	if (n < 7) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1e, d3_CheckObjectHasActiveSlot, n);
		return d3_ObjectHasActiveSlotFound;
	}
	return 0;
}

#endif
/* ADDRESS: GOLDTL 0x004463f0 */
/* ADDRESS: GOLDDETL 0x0043de50 */
/* ADDRESS: GOLDDE 0x0044a170 */
char d3_InterpolateSceneFog(unsigned int slotA, unsigned int slotB, float t)
{
	Col col;

	if (slotA >= 6 || slotB >= 6 || !(t >= 0.0f) || !(t <= 1.0f)) {
		return 0;
	}
	col.c2 = (int) ((((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotB].c2 -
					 ((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotA].c2) *
						t +
					((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotA].c2);
	col.c1 = (int) ((((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotB].c1 -
					 ((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotA].c1) *
						t +
					((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotA].c1);
	col.c0 = (int) ((((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotB].c0 -
					 ((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotA].c0) *
						t +
					((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotA].c0);
	((void (*)(float, float, Col)) d3_SetFog)(
		((((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotB].f4 -
		  ((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotA].f4) *
			 t +
		 ((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotA].f4) *
			d3_FogDistanceScale,
		((((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotB].f8 -
		  ((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotA].f8) *
			 t +
		 ((Pal_d3_InterpolateSceneFog*) d3_ActiveFogPalette)[slotA].f8) *
			d3_FogDistanceScale,
		col
	);
	d3_ActiveFogPaletteIndex = slotA;
	return 1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")

#endif
/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")
