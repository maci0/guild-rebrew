/* clang-format off */

#if defined(REBREW_GOLD)
#define d3_ReleaseMeshSlotTextures d3_ReleaseMeshSlotTextures_in_header
#endif

#if !defined(REBREW_GOLD)
#include <stdlib.h>
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/dd_vesa/dd_device.h"
#endif
#include <math.h>
#include <string.h>
#include "Develop/Units/d3/d3_shadow_textures.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/client_scene_resources.h"
#endif

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_shadow_patch.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_sorted_triangles.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_float_to_int.h"

#if !defined(REBREW_GOLD)
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#endif
#include "Develop/Units/d3/client_lighting.h"

#if defined(REBREW_GOLD)
#undef d3_ReleaseMeshSlotTextures
#endif
/* clang-format on */

#if !defined(REBREW_GOLD)
#define SET_MODE(f)                                                                                                    \
	(*(int(__stdcall**)(int, int, int, int, int, int, int))(*(int*) d3_Direct3D8 + 0x28))(                             \
		(int) d3_Direct3D8,                                                                                            \
		SHADOW_MODE_WIDTH,                                                                                             \
		SHADOW_MODE_HEIGHT,                                                                                            \
		d3_RenderPixelFormat,                                                                                          \
		1,                                                                                                             \
		3,                                                                                                             \
		(f)                                                                                                            \
	)
#endif

#if defined(REBREW_GOLDDETL)
#define SHADOW_MODE_WIDTH g_1473644
#define SHADOW_MODE_HEIGHT g_147362c
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define SHADOW_MODE_WIDTH g_14ce744
#define SHADOW_MODE_HEIGHT g_14ce72c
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
/* Flags of an object, and the four auxiliary slots of its draw data. */
#define OBJECT_AUX_FLAGS_OFF 0x211
#define OBJECT_AUX_FLAG 4
#define AUX_SLOT_OBJECT_OFF 0x754
#define AUX_SLOT_SIZE 0x80
#define AUX_SLOT_STATE_OFF 0x18
#endif

#if !defined(REBREW_GOLD)
/* Flags of an object, and the four auxiliary slots of its draw data. */
#define OBJECT_AUX_FLAGS_OFF 0x215
#define OBJECT_AUX_FLAG 1
#define AUX_SLOT_OBJECT_OFF 0x1384
#define AUX_SLOT_SIZE 0x9c
#define AUX_SLOT_STATE_OFF 0x1c
#endif

#if defined(REBREW_GOLD)
#define SHADOW_BOUNDS_LIMIT 16384.0
#define SUPERMAP (*(float**) ((char*) d3_TerrainLayerSurfaceTypes + 0x20))
#define NODE_CASTS_SHADOW 4
#define NODE_SHADOW_DECAL_SHIFT 3
#define NODE_DIRECTIONAL_LIGHT 0x10
#define GRID_CELL_STRIDE 100
#define GRID_CELL_LEVEL 0x13e
#endif

#if !defined(REBREW_GOLD)
#define NODE_CASTS_SHADOW 1
#define NODE_SHADOW_DECAL_SHIFT 1
#define NODE_DIRECTIONAL_LIGHT 4
#define GRID_CELL_STRIDE 500
#define GRID_CELL_LEVEL 0x28e
#endif

typedef struct Col {
	unsigned char a;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} Col;

typedef struct Tex {
	int h;
	int* owner;
	int x8;
	unsigned int id;
	char flag;
} Tex;

#if defined(REBREW_GOLD)
/* records of the shadow mesh: one point per grid corner, one uv triple per triangle */
typedef struct ShadowDecalPos {
	float x;
	float y;
	float z;
	float pad0c[3];
} ShadowDecalPos;

typedef struct ShadowDecalVert {
	char pad00[0x40];
	unsigned int color0;
	unsigned int color1;
	ShadowDecalPos* pos;
	int pad4c;
} ShadowDecalVert;

typedef struct ShadowDecalFaceUv {
	struct {
		float u;
		float v;
	} corner[3];
} ShadowDecalFaceUv;

typedef struct ShadowDecalFace {
	ShadowDecalVert* v[3];
	int pad0c;
	ShadowDecalFaceUv* uv;
	int tex;
	float f18;
	int pad1c[2];
	unsigned char pad24[2];
	unsigned char flag0 : 1;
	unsigned char steep : 1;
	unsigned char flags2 : 6;
	unsigned char pad27;
} ShadowDecalFace;

typedef struct ShadowDecalMesh {
	ShadowDecalVert* verts;
	ShadowDecalFace* faces;
	unsigned int vertCount;
	unsigned int faceCount;
} ShadowDecalMesh;

typedef struct ShadowDecalUv {
	float u;
	float du;
	float v;
	float dv;
} ShadowDecalUv;

#endif

#if !defined(REBREW_GOLD)
typedef struct IUnk IUnk;

typedef struct IUnkVtbl {
	long(__stdcall* QueryInterface)(IUnk*, void*, void**);
	unsigned long(__stdcall* AddRef)(IUnk*);
	unsigned long(__stdcall* Release)(IUnk*);
} IUnkVtbl;

struct IUnk {
	IUnkVtbl* v;
};

typedef int(__stdcall* Fn1)(void* self);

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

#if !defined(REBREW_GOLD)
typedef struct {
	void* pad[2];
	int(__stdcall* Release)(void*);
} D3S_CACHE_VTBL;

typedef long(__stdcall* D3_SET_TRANSFORM_FN)(D3D_DEVICE_VIEW*, int, void*);

typedef long(__stdcall* D3_SET_TEXTURE_FN)(D3D_DEVICE_VIEW*, int, void*);

#endif
typedef struct D3_SHADOW_PROJ_VEC4 {
	float x;
	float y;
	float z;
	float w;
} D3_SHADOW_PROJ_VEC4;

typedef struct D3_SHADOW_CAMERA {
	char pad0[0x4c];
	float x;
	float y;
	float z;
	char pad58[0x18c - 0x58];
	float m00;
	float m01;
	float m02;
	char pad98[0x19c - 0x198];
	float m10;
	float m11;
	float m12;
	char padd8[0x1ac - 0x1a8];
	float m20;
	float m21;
	float m22;
	char padb8[0x1bc - 0x1b8];
	float tx;
	float ty;
	float tz;
} D3_SHADOW_CAMERA;

typedef struct D3_SHADOW_QUERY_API {
	char pad0[0x1f0];
	float* (*query)(char*, char*, char*);
} D3_SHADOW_QUERY_API;

typedef struct D3_SHADOW_VEC4 {
	float x;
	float y;
	float z;
	float w;
} D3_SHADOW_VEC4;

/* SIZE 0x10 */
typedef struct D3_SHADOW_PLANE_ENTRY {
	int active;
	char pad4[0x18 - 4];
	float vectorX;
	float vectorY;
	float vectorZ;
	char pad24[0x58 - 0x24];
	float planeValue;
	char pad5c[0x80 - 0x5c];
} D3_SHADOW_PLANE_ENTRY;

typedef struct D3_SHADOW_OV {
	char pad0[0x754];
	D3_SHADOW_PLANE_ENTRY ents[4];
	float height;
} D3_SHADOW_OV;

typedef struct D3_SHADOW_OBJ {
	char pad0[0x4c];
	int x4c;
	char pad50[0x1ec - 0x50];
	D3_SHADOW_OV* ov;
	char pad1f0[0x1f8 - 0x1f0];
	struct D3_SHADOW_OBJ* parent;
	char pad1fc[0x211 - 0x1fc];
	unsigned char flags;
} D3_SHADOW_OBJ;

typedef struct D3_SHADOW_API {
	char pad0[0x1d4];
	float base;
	char pad1d8[0x1f4 - 0x1d8];
	struct D3_SHADOW_BOX* (*query)(D3_SHADOW_OBJ* o, void* ctx, char* data);
} D3_SHADOW_API;

typedef struct D3_SHADOW_BOX {
	float x;
	float y;
	char pad8[0x50 - 8];
} D3_SHADOW_BOX;

typedef struct D3_SHADOW_CTX {
	char pad0[0x10];
	D3_SHADOW_API* api;
} D3_SHADOW_CTX;

typedef struct D3_SHADOW_H_PLANE_ENTRY {
	int active;
	char pad4[0x1c - 4];
	float vectorX;
	float vectorY;
	float vectorZ;
	char pad28[0x5c - 0x28];
	float planeValue;
	char pad60[0x9c - 0x60];
} D3_SHADOW_H_PLANE_ENTRY;

typedef struct D3_SHADOW_OVERLAY {
	char pad0[0x1384];
	D3_SHADOW_H_PLANE_ENTRY ents[4];
	float height;
} D3_SHADOW_OVERLAY;

typedef struct D3_SHADOW_H_OBJ {
	char pad0[0x4c];
	int x4c;
	char pad50[0x1ec - 0x50];
	D3_SHADOW_OVERLAY* ov;
	char pad1f0[0x1fc - 0x1f0];
	struct D3_SHADOW_H_OBJ* parent;
	char pad200[0x215 - 0x200];
	unsigned char flags;
} D3_SHADOW_H_OBJ;

typedef struct D3_SHADOW_H_API {
	char pad0[0x1d4];
	float base;
	char pad1d8[0x1f0 - 0x1d8];
	struct D3_SHADOW_H_BOX* (*query)(D3_SHADOW_H_OBJ* node, void* ctx, char* data);
} D3_SHADOW_H_API;

typedef struct D3_SHADOW_H_BOX {
	float x;
	float y;
	char pad8[0x50 - 8];
} D3_SHADOW_H_BOX;

typedef struct D3_SHADOW_H_CTX {
	char pad0[0x318];
	D3_SHADOW_H_API* api;
} D3_SHADOW_H_CTX;

typedef struct D3_SHADOW_MAP_ITEM D3_SHADOW_MAP_ITEM;

typedef struct D3_SHADOW_MAP_MASTER D3_SHADOW_MAP_MASTER;

typedef struct D3_SHADOW_MAP_NODE D3_SHADOW_MAP_NODE;

typedef struct D3_SHADOW_MAP_SUB D3_SHADOW_MAP_SUB;

typedef struct D3_SHADOW_MAP_ENT D3_SHADOW_MAP_ENT;

typedef struct D3_SHADOW_MAP_TEX D3_SHADOW_MAP_TEX;

#if defined(REBREW_GOLD)
struct D3_SHADOW_MAP_TEX {
	char name[0x60];
	int f50;
};

#endif
struct D3_SHADOW_MAP_ENT {
	char pad000[0x1d8];
	int f1d8;
};

#if defined(REBREW_GOLD)
struct D3_SHADOW_MAP_SUB {
	char pad000[0x10];
	D3_SHADOW_MAP_ENT* p318;
	char pad14[0x194 - 0x14];
	unsigned char f4a0;
};

struct D3_SHADOW_MAP_ITEM {
	D3_SHADOW_MAP_TEX* f0;
	char* f8;
	char* fc;
	int f10;
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	char pad24[0x6c - 0x24];
	int f70;
	int f74;
	int f78;
	int f7c;
	unsigned char f98;
	char pad7d[0x80 - 0x7d];
};

struct D3_SHADOW_MAP_MASTER {
	char pad000[0x100];
	unsigned int f100;
	char pad104[0x5bc - 0x104];
	char shadow_mesh[0x5c4 - 0x5bc];
	int f11f0;
	int f11f4;
	char pad5cc[0x754 - 0x5cc];
	D3_SHADOW_MAP_ITEM items[4];
};

struct D3_SHADOW_MAP_NODE {
	char pad000[0x94];
	float f94;
	char pad098[0x1cc - 0x98];
	D3_SHADOW_MAP_SUB* p1cc;
	char pad1d0[0x1ec - 0x1d0];
	D3_SHADOW_MAP_MASTER* p1ec;
	char pad1f0[0x210 - 0x1f0];
	unsigned char f210;
	unsigned char flags;
	char pad212[0x218 - 0x212];
	int f218;
};

#endif
typedef struct D3_SHADOW_MAP_COLOR {
	unsigned char a;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} D3_SHADOW_MAP_COLOR;

#if !defined(REBREW_GOLD)
/* SIZE 0x70 */
struct D3_SHADOW_MAP_TEX {
	char name[0x50];
	int f50;
};

/* SIZE 0x4a4 */
struct D3_SHADOW_MAP_SUB {
	char pad000[0x318];
	D3_SHADOW_MAP_ENT* p318;
	char pad31c[0x4a0 - 0x31c];
	unsigned char f4a0;
};

/* SIZE 0x9c */
struct D3_SHADOW_MAP_ITEM {
	D3_SHADOW_MAP_TEX* f0;
	int f4;
	char* f8;
	char* fc;
	int f10;
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	char pad28[0x70 - 0x28];
	int f70;
	int f74;
	int f78;
	int f7c;
	char pad80[0x98 - 0x80];
	unsigned char f98;
	char pad99[0x9c - 0x99];
};

struct D3_SHADOW_MAP_MASTER {
	char pad000[0xee0];
	char shadow_mesh[0x11f0 - 0xee0];
	int f11f0;
	int f11f4;
	char pad11f8[0x1384 - 0x11f8];
	D3_SHADOW_MAP_ITEM items[4];
};

/* SIZE 0x21c */
struct D3_SHADOW_MAP_NODE {
	char pad000[0x94];
	float f94;
	char pad098[0x1cc - 0x98];
	D3_SHADOW_MAP_SUB* p1cc;
	char pad1d0[0x1ec - 0x1d0];
	D3_SHADOW_MAP_MASTER* p1ec;
	char pad1f0[0x215 - 0x1f0];
	unsigned char flags;
	char pad216[2];
	int f218;
};

typedef int(__stdcall* GOLDTL_BufferLock)(void*, int, int, void**, int);

typedef void(__stdcall* GOLDTL_BufferUnlock)(void*);

typedef unsigned long(__stdcall* GOLDTL_BufferRelease)(void*);

typedef unsigned long(__stdcall* GOLDTL_CreateBuffer)(void*, unsigned long, unsigned long, unsigned long, int, void**);

/* The buffer and device interfaces share this view; only the slots the
 * patch touches are named. */
typedef struct GOLDTL_BufferVtbl {
	char pad_00[0x08];
	GOLDTL_BufferRelease Release; /* 0x08 */
	char pad_0c[0x20];
	GOLDTL_BufferLock Lock;     /* 0x2c */
	GOLDTL_BufferUnlock Unlock; /* 0x30 */
} GOLDTL_BufferVtbl;

typedef struct GOLDTL_DeviceVtbl {
	char pad_00[0x5c];
	GOLDTL_CreateBuffer CreateVertexBuffer; /* 0x5c */
	GOLDTL_CreateBuffer CreateIndexBuffer;  /* 0x60 */
} GOLDTL_DeviceVtbl;

typedef struct GOLDTL_TerrainVertex {
	float x;               /* 0x00 */
	float y;               /* 0x04 */
	float z;               /* 0x08 */
	unsigned long diffuse; /* 0x0c */
	float u;               /* 0x10 */
	float v;               /* 0x14 */
} GOLDTL_TerrainVertex;

typedef struct GOLDTL_TileUv {
	float u;  /* 0x00 */
	float du; /* 0x04 */
	float v;  /* 0x08 */
	float dv; /* 0x0c */
} GOLDTL_TileUv;

typedef struct GOLDTL_BufferVtbl_d3_BuildShadowPatchFromMap {
	char pad_00[0x2c];
	GOLDTL_BufferLock Lock;     /* 0x2c */
	GOLDTL_BufferUnlock Unlock; /* 0x30 */
} GOLDTL_BufferVtbl_d3_BuildShadowPatchFromMap;

typedef struct GOLDTL_TileMap {
	int stride; /* 0x00, bytes per cell row */
	char pad_04[0x0c];
	unsigned char* cells; /* 0x10 */
	char pad_14[0x10];
	unsigned char* rows[11]; /* 0x24, row anchors indexed by half the step */
	float base_x;            /* 0x50 */
	float base_y;            /* 0x54 */
	float base_z;            /* 0x58 */
	char pad_5c[0x04];
	float cell_x; /* 0x60 */
	char pad_64[0x14];
	float cell_z; /* 0x78 */
	char pad_7c[0x08];
	float height_scale; /* 0x84 */
} GOLDTL_TileMap;

typedef struct GOLDTL_BufferVtbl_d3_BuildShadowPatchFromHeightGrid {
	char pad_00[0x2c];
	GOLDTL_BufferLock Lock;     /* 0x2c */
	GOLDTL_BufferUnlock Unlock; /* 0x30 */
} GOLDTL_BufferVtbl_d3_BuildShadowPatchFromHeightGrid;

typedef struct {
	float m[4][4];
} Mat;

typedef struct Ent Ent;

/* SIZE 0x218 */
struct Ent {
	char p0[0x4c];
	float x;
	float y;
	float z;
	char p58[0x134];
	Mat world;
	char p1cc[0x24];
	Ent* next;
	char p1f4[0x22];
	unsigned char flags;
	char p217;
};

typedef struct Device Device;

typedef struct {
	char p0[0x94];
	int(__stdcall* SetTransform)(Device*, int, Mat*);
	char p98[0x30];
	int(__stdcall* SetRenderState)(Device*, int, int);
	char pcc[0x64];
	int(__stdcall* SetVertexShader)(Device*, int);
} DeviceVtbl;

struct Device {
	DeviceVtbl* vtbl;
};

typedef long(__stdcall* D3_SHADOW_TEXTURE_FN)(D3D_DEVICE_VIEW*, int, void*);

typedef long(__stdcall*
				 D3_SHADOW_DRAW_FN)(D3D_DEVICE_VIEW*, int, unsigned int, unsigned int, unsigned int, unsigned int);

typedef long(__stdcall* D3_SHADOW_STREAM_FN)(D3D_DEVICE_VIEW*, unsigned int, void*, unsigned int);

typedef long(__stdcall* D3_SHADOW_INDICES_FN)(D3D_DEVICE_VIEW*, void*, unsigned int);

#endif

extern unsigned int d3s_ShadowCacheCapacity;
extern unsigned int d3s_ShadowCacheSlotSize;

#if !defined(REBREW_GOLD)
int d3_CreateTexture(char*, unsigned int, int, int, Col, int, int, char);
#endif
extern float d3s_ShadowDecalVectorB[6];
extern int d3s_BuildingPointCount;
extern int d3s_BuildingPolyCount;
extern unsigned int d3s_ShadowCellCount;
extern unsigned int d3s_ShadowGridSize;
extern void* d3s_BuildingPolyBuffer;
extern char* d3_FlaggedObjects[];
extern int d3_FlaggedObjectCount;
extern int g_633dc4;
extern int g_633dc8;
extern void* d3_InteriorSupermap;
extern int g_fb91dc;
extern void* g_fb9218;
extern int g_fb9220;
extern void* g_fb9258;
extern int g_fb925c;
extern int g_fb9260;
extern void* g_633448;
extern char g_fb91f0;
extern int g_fb9240;

#if defined(REBREW_GOLDDETL)
extern int g_1473644;
extern int g_147362c;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int g_14ce744;
extern int g_14ce72c;
#endif

#if !defined(REBREW_GOLD)
extern unsigned long d3_LastReleaseRefCount;
#endif
extern char d3_ClipVertices[];
void d3_ChangeObjectTransparency(int, char*, D3_RELEASE_COL);

#if defined(REBREW_GOLD)
int d3_DisposeObject(int);
#endif

#if !defined(REBREW_GOLD)
void d3_DisposeObject(char*);
void d3_TraverseSceneObjects(int, int, int, int);
long __stdcall D3DXCreateRenderToSurface(void*, unsigned int, unsigned int, int, int, int, void**);
#endif

#if defined(REBREW_GOLD)
void d3_ReleaseMeshSlotTextures(int* holder);
#endif

#if !defined(REBREW_GOLD)
extern float d3_ProjectionMatrix[16];
#endif
extern float d3_UnitAxisVectors[3];
void d3_UpdateObjectCameraTransform(char*, char*, int);
void d3_TransformPoint(char*, char*, D3_SHADOW_PROJ_VEC4*);
void d3_TransformDirection(char*, float*, D3_SHADOW_PROJ_VEC4*);
unsigned char d3_TestBoxAgainstFrustum(float*, int, int);
extern int d3s_ShadowsDrawn;
extern void* dd_LockedPixels;
extern unsigned char g_633450;

#if defined(REBREW_GOLD)
void dd_FillSurfaceRect(int surf, int a, int b);
int d3_LockSurface(unsigned int surf, int flags);
void d3_BuildTextureMipMaps(unsigned int surf, int a);
void d3_RasterizeShadowTriangle(char* face, unsigned char depth, int size);
extern double dbl_0_0;
#endif

#if !defined(REBREW_GOLD)
extern char dbl_0_0[];
D3_SHADOW_MAP_TEX* d3_LoadOrReuseTexture(
	char* name,
	D3_SHADOW_MAP_COLOR style,
	unsigned int flags,
	unsigned int control
);
void d3_LoadTextureSurface(D3_SHADOW_MAP_TEX* texture);
#endif

#if defined(REBREW_GOLD)
int d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);
int d3_CollectFlaggedObjectCallback();
#endif

#if !defined(REBREW_GOLD)
int d3_BuildShadowPatchFromHeightGrid(
	void* vb,
	void* ib,
	int* rect,
	int stride,
	int base,
	float* offset,
	float* scale,
	GOLDTL_TileUv* uv,
	unsigned long diffuse
);
void* d3_GetObjectMesh(char* o, float* r);
void d3_FilterTextureMipMaps(int a);
void __stdcall D3DXPlaneFromPointNormal(float* plane, float* point, float* normal);
void __stdcall D3DXMatrixShadow(float* out, float* light, float* plane);
void __stdcall D3DXMatrixMultiply(float* out, float* a, float* b);
void __stdcall D3DXMatrixTranslation(float* out, float x, float y, float z);
void __stdcall D3DXMatrixRotationX(float* out, float angle);
void __stdcall D3DXMatrixOrthoOffCenterLH(float* out, float l, float r, float b, float t, float zn, float zf);
char d3_ClearMatchingAuxSlot(char* this, int id);
#endif

#if defined(REBREW_GOLD)
float d3_GetShadowPlaneHeight(D3_SHADOW_OBJ* o, D3_SHADOW_CTX* ctx);
#endif

#if !defined(REBREW_GOLD)
float d3_GetShadowPlaneHeight(D3_SHADOW_H_OBJ* node, D3_SHADOW_H_CTX* ctx);
#endif

#if defined(REBREW_GOLD)
char d3_UpdateNodeShadowMap(D3_SHADOW_MAP_NODE* node, D3_SHADOW_MAP_NODE* other, char* a2);
#endif

#if !defined(REBREW_GOLD)
char d3_UpdateNodeShadowMap(D3_SHADOW_MAP_NODE* node, D3_SHADOW_MAP_NODE* other, char* a2, char* a3);
char d3_SubmitShadowPatch(void* obj, void* map);
int d3_BuildShadowPatchFromMap(
	void* vb,
	void* ib,
	void* mapArg,
	int step,
	int* rect,
	void* uvArg,
	unsigned long diffuse
);
void d3_RenderProjectedShadow(
	char* object,
	char* subObj,
	char* renderObj,
	D3_FLOOR_TL* map,
	float* va,
	float* vb,
	char* node,
	int* rec,
	float height
);
void d3_DrawObjectShadowPatches(char* o);
#endif

const float d3_ShadowSizeThresholds[2] = {60.0f, 200.0f};
/* black and white */
const unsigned char d3_ShadowPalette[6] = {0, 0, 0, 0xff, 0xff, 0xff};
unsigned int d3s_ShadowCacheCapacity = 0;
unsigned int d3s_ShadowCacheSlotSize = 0;

#if defined(REBREW_GOLD)
int d3s_ShadowsDrawn = 0;
unsigned int d3s_ShadowCellCount = 0;
unsigned int d3s_ShadowGridSize = 0;
#endif
int d3_ShadowSupermapDepth = 0;
D3_SHADOW_TEX_CACHE_SLOT* d3s_ShadowCacheEntries = 0;

#if !defined(REBREW_GOLD)
int d3_ShadowTextureFormat = 0;
unsigned char d3_ShadowFormatHasAlpha = 0;
char d3_ShadowFormatSupported = 0;
#endif
char d3_ShadowMapEnabled[1];
unsigned int d3_ShadowMaxTextureSize;

#if defined(REBREW_GOLD)
char* d3_FlaggedObjects[8];
char g_fb91f0;
void* d3s_BuildingPolyBuffer;
#endif

#if !defined(REBREW_GOLD)
unsigned char d3_ShadowRenderEnabled;
#endif
char d3_ShadowFormatFlag[1];

#if defined(REBREW_GOLD)
int d3s_BuildingPointCount;
float d3s_ShadowDecalVectorB[6];
void* g_fb9258;
int d3s_BuildingPolyCount;
#endif

#if !defined(REBREW_GOLD)
void** d3_ShadowRenderToSurfaces[3];
#endif
unsigned int d3_ShadowTextureSize;

#if defined(REBREW_GOLD)
int d3_FlaggedObjectCount;
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0045ab50 */
/* ADDRESS: GOLDDE 0x0045ab60 */
void d3s_CreateCache(int a, int b)
{
	*(int*) &d3s_ShadowCacheCapacity = a;
	*(int*) &d3s_ShadowCacheSlotSize = b;
	*(void**) &d3s_ShadowCacheEntries = m_alloc(a * 20, "d3s:Cache");
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00456530 */
/* ADDRESS: GOLDDETL 0x0044bcf0 */
void d3s_AllocCache(int count, int maxAge)
{
	*(int*) &d3s_ShadowCacheCapacity = count;
	*(int*) &d3s_ShadowCacheSlotSize = maxAge;
	*(void**) &d3s_ShadowCacheEntries = m_alloc(count * 20, "d3s:Cache");
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0045ab80 */
/* ADDRESS: GOLDDE 0x0045ab90 */
void d3s_FreeCache(void)
{
	void* p;

	p = *(void**) &d3s_ShadowCacheEntries;
	*(int*) &d3s_ShadowCacheSlotSize = 0;
	*(int*) &d3s_ShadowCacheCapacity = 0;
	m_FreeTracked(p);
	*(int*) &d3s_ShadowCacheEntries = 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00456560 */
/* ADDRESS: GOLDDETL 0x0044bd20 */
void d3s_FreeCache(void)
{
	void* p;

	p = *(void**) &d3s_ShadowCacheEntries;
	*(int*) &d3s_ShadowCacheSlotSize = 0;
	*(int*) &d3s_ShadowCacheCapacity = 0;
	m_FreeTracked(p);
	*(int*) &d3s_ShadowCacheEntries = 0;
}

#endif
#if defined(REBREW_GOLD)
#define d3_ReleaseTexture ((void (*)(int)) d3_ReleaseTexture)
#endif
/* ADDRESS: GOLD 0x0045abb0 */
/* ADDRESS: GOLDTL 0x00456590 */
/* ADDRESS: GOLDDETL 0x0044bd50 */
/* ADDRESS: GOLDDE 0x0045abc0 */
int d3_BindShadowMapTexture(Tex* t, int* owner, char flag, unsigned int id, int x8)
{
	Col c;

	t->x8 = x8;
#if defined(REBREW_GOLD)
	owner[2] = (int) t;
#else
	owner[3] = (int) t;
#endif
	if (t->id > 0 && t->owner != 0) {
		*t->owner = 0;
	}
	t->owner = owner;
	if (t->id != id || t->flag != flag) {
		if (t->h != 0) {
			d3_ReleaseTexture(t->h);
		}
		memset(&c, 0, sizeof(c));
#if defined(REBREW_GOLD)
		c.a = 0x7f;
#endif
		c.c1 = 1;
		t->id = id;
		t->flag = flag;
#if !defined(REBREW_GOLD)
		c.a = 0x7f;
#endif
#if defined(REBREW_GOLD)
		t->h = d3_CreateSceneTexture("*shadow", id, 1, *(int*) &c, 0, 0, 2, (int) d3_ShadowPalette, flag);
#else
		t->h = d3_CreateTexture("*shadow", id, d3_ShadowTextureFormat, d3_ShadowFormatSupported != 0, c, 0, 0, flag);
#endif
	}
	return t->h;
}
#if defined(REBREW_GOLD)
#undef d3_ReleaseTexture
#endif

/* ADDRESS: GOLD 0x0045ac50 */
/* ADDRESS: GOLDTL 0x00456630 */
/* ADDRESS: GOLDDETL 0x0044bdf0 */
/* ADDRESS: GOLDDE 0x0045ac60 */
int d3_AcquireCachedShadowTexture(int a, char b, unsigned int key, unsigned int stamp, int unused)
{
	D3_SHADOW_TEX_CACHE_SLOT* s;
	D3_SHADOW_TEX_CACHE_SLOT* best;
	unsigned int i;
	unsigned int bs;

	best = 0;
	bs = stamp;
	s = d3s_ShadowCacheEntries;
	for (i = 0; i < d3s_ShadowCacheCapacity; i++, s++) {
		if (s->key == key && s->b == b && s->stamp < bs) {
			bs = s->stamp;
			best = s;
		}
		if (s->key == 0) {
			return d3_BindShadowMapTexture(s, a, b, key, stamp);
		}
	}
	if (best != 0 && stamp - bs > d3s_ShadowCacheSlotSize) {
		return d3_BindShadowMapTexture(best, a, b, key, stamp);
	}
	best = 0;
	bs = stamp;
	s = d3s_ShadowCacheEntries;
	for (i = d3s_ShadowCacheCapacity; i > 0; i--, s++) {
		if (s->key > 0 && s->b == b && s->stamp < bs) {
			bs = s->stamp;
			best = s;
		}
	}
	if (best != 0 && stamp - bs > 1) {
		return d3_BindShadowMapTexture(best, a, b, key, stamp);
	}
	return 0;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define m_alloc ((void* (*)(int, int) ) m_alloc)
#endif
#if defined(REBREW_GOLD)
#define d3_ShadowFormatFlag (*(char*) d3_ShadowFormatFlag)
#endif
#if defined(REBREW_GOLD)
#define d3_ShadowMapEnabled (*(unsigned char*) d3_ShadowMapEnabled)
#endif
/* ADDRESS: GOLD 0x0045ad70 */
/* ADDRESS: GOLDDE 0x0045ad80 */
void d3_InitShadowSystem(
	unsigned int minSize,
	unsigned int maxSize,
	int cacheCount,
	int cacheAge,
	char flag,
	unsigned int gridSize,
	int gridParam
)
{
	d3_ShadowMaxTextureSize = maxSize < d3d_UsedCard.info.maxTextureWidth ? maxSize : d3d_UsedCard.info.maxTextureWidth;
	d3_ShadowTextureSize = minSize;
	if (d3_ShadowTextureSize >= d3_ShadowMaxTextureSize) {
		d3_ShadowTextureSize = d3_ShadowMaxTextureSize;
	}
	d3s_ShadowGridSize = gridSize;
	d3s_ShadowCellCount = d3s_ShadowGridSize * d3s_ShadowGridSize;
	d3_ShadowSupermapDepth = gridParam;
	d3s_BuildingPolyBuffer = m_alloc(d3s_ShadowCellCount * 48, (int) "d3s:BuildingPolyBuffer(Shadow)");
	d3s_BuildingPolyCount = 0;
	g_fb9258 = m_alloc((d3s_ShadowCellCount >> 4) * 600, (int) "d3s:BuildingPointBuffer(Shadow)");
	d3s_BuildingPointCount = 0;
	g_fb91f0 = 1;
	d3_ShadowMapEnabled = 1;
	((float*) &d3_RasterHeightParam)[0] = 0.0f;
	((float*) &d3_RasterHeightParam)[1] = 1.0f;
	((float*) &d3_RasterHeightParam)[2] = 1.0f;
	((float*) &d3_RasterHeightParam)[3] = 1.0f;
	((float*) &d3_RasterHeightParam)[4] = 0.0f;
	((float*) &d3_RasterHeightParam)[5] = 0.0f;
	d3s_ShadowDecalVectorB[0] = 1.0f;
	d3s_ShadowDecalVectorB[1] = 1.0f;
	d3s_ShadowDecalVectorB[2] = 1.0f;
	d3s_ShadowDecalVectorB[3] = 0.0f;
	d3s_ShadowDecalVectorB[4] = 0.0f;
	d3s_ShadowDecalVectorB[5] = 0.0f;
	d3_ShadowFormatFlag = flag;
	d3s_CreateCache(cacheCount, cacheAge);
	d3_FlaggedObjectCount = 0;
	memset(d3_FlaggedObjects, 0, 4 * sizeof(d3_FlaggedObjects[0]));
}
#if defined(REBREW_GOLD)
#undef d3_ShadowMapEnabled
#endif
#if defined(REBREW_GOLD)
#undef d3_ShadowFormatFlag
#endif
#if defined(REBREW_GOLD)
#undef m_alloc
#endif

#if defined(REBREW_GOLD)
#define d3sm_Destroy ((void (*)(void*)) d3sm_Destroy)
#endif
/* ADDRESS: GOLD 0x0045aed0 */
/* ADDRESS: GOLDDE 0x0045aee0 */
void d3_ShutdownShadowSystem(void)
{
	g_fb91dc = 0;
	g_fb9260 = 0;
	g_633dc8 = 0;
	g_633dc4 = 0;
	g_fb925c = 0;
	m_FreeTracked(g_fb9218);
	g_fb9218 = 0;
	g_fb9220 = 0;
	m_FreeTracked(g_fb9258);
	g_fb9258 = 0;
	d3s_FreeCache();
	if (d3_InteriorSupermap != 0) {
		d3sm_Destroy(d3_InteriorSupermap);
		d3_InteriorSupermap = 0;
	}
}
#if defined(REBREW_GOLD)
#undef d3sm_Destroy
#endif

/* bounds is x0, x1, z0, z1; samples each floor chunk in it at the chunk's current step.
   Bit 7 of the subdivision map picks the diagonal of a cell. */
/* ADDRESS: GOLD 0x0045af40 */
/* ADDRESS: GOLDDE 0x0045af50 */
char d3_BuildShadowLodMesh(
	D3_FLOOR_GOLD* floor,
	int* bounds,
	ShadowDecalUv* uv,
	ShadowDecalMesh* mesh,
	int tex,
	unsigned int color
)
{
	float origin[4];
	float start[4];
	ShadowDecalUv cell;
	float sx;
	float sy;
	float sz;
	float dx;
	float dz;
	float px;
	float u;
	float v;
	float u0;
	float v0;
	float h;
	unsigned int width;
	unsigned char* heights;
	unsigned char* flags;
	unsigned int step;
	unsigned int rowCells;
	int bx;
	int bz;
	int bx0;
	int bx1;
	int bz1;
	int xStart;
	int xEnd;
	int zStart;
	int zEnd;
	int x;
	int z;
	int rows;
	int cols;
	int rowVerts;
	char built;
	ShadowDecalVert* verts;
	ShadowDecalVert* vert;
	ShadowDecalFace* face;
	ShadowDecalPos* pos;
	ShadowDecalFaceUv* faceUv;

	origin[0] = floor->origin[0];
	origin[1] = floor->origin[1];
	origin[2] = floor->origin[2];
	sx = floor->horizontalCellSize.f32;
	sy = floor->heightUnitScale.f32;
	sz = floor->negativeCellStep;
	heights = floor->heightMap.up;
	width = floor->heightGridSide.u32;
	built = 0;
	bz1 = bounds[3] / floor->floorCellSpan.s32;
	bx1 = bounds[1] / floor->floorCellSpan.s32;
	bx0 = bounds[0] / floor->floorCellSpan.s32;
	v = uv->v;
	zStart = bounds[2];
	for (bz = zStart / floor->floorCellSpan.s32; bz <= bz1; bz++) {
		if (bz == bz1) {
			zEnd = bounds[3];
		}
		else {
			zEnd = (bz + 1) * floor->floorCellSpan.s32;
		}
		u = uv->u;
		xStart = bounds[0];
		for (bx = bx0; bx <= bx1; bx++) {
			if (bz >= 0 && bz < 8 && bx >= 0 && bx < 8 && floor->chunks[bz][bx].step > 0) {
				step = floor->chunks[bz][bx].step;
				rowCells = width / step;
				built = 1;
				flags = ((unsigned char**) &floor->fullResolutionSubdivision)[step >> 1];
				cell.du = (float) step * uv->du;
				cell.dv = (float) step * uv->dv;
				dx = (float) step * sx;
				dz = (float) step * sz;
				if (bx == bx1) {
					xEnd = bounds[1];
				}
				else {
					xEnd = (bx + 1) * floor->floorCellSpan.s32;
				}
				face = &mesh->faces[mesh->faceCount];
				vert = &mesh->verts[mesh->vertCount];
				pos = &((ShadowDecalPos*) g_fb9258)[d3s_BuildingPointCount];
				verts = vert;
				faceUv = &((ShadowDecalFaceUv*) d3s_BuildingPolyBuffer)[d3s_BuildingPolyCount];
				start[0] = (float) xStart * sx + origin[0];
				start[1] = origin[1] + 1.0f;
				start[2] = (float) zStart * sz + origin[2];
				for (z = zStart; z <= zEnd; z += step) {
					px = start[0];
					for (x = xStart; x <= xEnd; x += step) {
						h = (float) heights[z * width + x];
						pos->x = px;
						pos->y = h * sy + start[1];
						pos->z = start[2];
						vert->color1 = color;
						vert->pos = pos;
						vert++;
						pos++;
						d3s_BuildingPointCount++;
						mesh->vertCount++;
						px += dx;
					}
					start[2] += dz;
				}
				rows = (zEnd - zStart) / step;
				cols = (xEnd - xStart) / step;
				flags = &flags[zStart / step * rowCells + xStart / step];
				rowVerts = cols + 1;
				v0 = v;
				for (z = 0; z < rows; z++) {
					u0 = u;
					for (x = 0; x < cols; x++) {
						if (flags[x] & 0x80) {
							face[0].v[1] = &verts[z * rowVerts + x + 1];
							face[0].v[2] = &verts[(z + 1) * rowVerts + x];
							faceUv[0].corner[1].v = v0;
							face[1].v[0] = &verts[z * rowVerts + x + 1];
							face[1].v[1] = &verts[(z + 1) * rowVerts + x + 1];
							face[1].v[2] = &verts[(z + 1) * rowVerts + x];
							faceUv[1].corner[0].u = u0 + cell.du;
							faceUv[1].corner[2].u = u0;
							faceUv[1].corner[1].v = v0 + cell.dv;
						}
						else {
							face[0].v[1] = &verts[(z + 1) * rowVerts + x + 1];
							face[0].v[2] = &verts[(z + 1) * rowVerts + x];
							faceUv[0].corner[1].v = v0 + cell.dv;
							face[1].v[0] = &verts[z * rowVerts + x];
							face[1].v[1] = &verts[z * rowVerts + x + 1];
							face[1].v[2] = &verts[(z + 1) * rowVerts + x + 1];
							faceUv[1].corner[1].v = v0;
							faceUv[1].corner[0].u = u0;
							faceUv[1].corner[2].u = u0 + cell.du;
						}
						face[0].steep = face[1].steep = 0;
						face[0].v[0] = &verts[z * rowVerts + x];
						face[0].uv = &faceUv[0];
						face[1].uv = &faceUv[1];
						face[0].f18 = face[1].f18 = -1.0f;
						face[0].tex = face[1].tex = tex;
						faceUv[0].corner[0].u = u0;
						faceUv[0].corner[0].v = v0;
						faceUv[0].corner[1].u = u0 + cell.du;
						faceUv[0].corner[2].u = u0;
						faceUv[0].corner[2].v = v0 + cell.dv;
						faceUv[1].corner[0].v = v0;
						faceUv[1].corner[1].u = u0 + cell.du;
						faceUv[1].corner[2].v = v0 + cell.dv;
						face += 2;
						faceUv += 2;
						d3s_BuildingPolyCount += 2;
						mesh->faceCount += 2;
						u0 += cell.du;
					}
					v0 += cell.dv;
					flags += rowCells;
				}
			}
			u += (float) ((bx + 1) * floor->floorCellSpan.s32 - xStart) * uv->du;
			xStart = (xStart + floor->floorCellSpan.s32) / floor->floorCellSpan.s32 * floor->floorCellSpan.s32;
		}
		v += (float) ((bz + 1) * floor->floorCellSpan.s32 - zStart) * uv->dv;
		zStart = (zStart + floor->floorCellSpan.s32) / floor->floorCellSpan.s32 * floor->floorCellSpan.s32;
	}
	return built;
}

/* bounds is x0, x1, z0, z1; every grid corner in it becomes a point, every cell two triangles */
/* ADDRESS: GOLD 0x0045b500 */
/* ADDRESS: GOLDDE 0x0045b510 */
char d3_BuildShadowGridMesh(
	int* bounds,
	int stride,
	unsigned char* heights,
	float* origin,
	float* step,
	ShadowDecalUv* uv,
	ShadowDecalMesh* mesh,
	int tex,
	unsigned int color
)
{
	ShadowDecalVert* verts;
	ShadowDecalVert* vert;
	ShadowDecalFace* face;
	ShadowDecalPos* pos;
	ShadowDecalFaceUv* faceUv;
	int cols;
	int rows;
	int rowVerts;
	int x;
	int z;
	float bias;
	float start[4];
	float px;
	float u;
	float v;
	float y0;
	float y1;
	float y2;

	cols = bounds[1] - bounds[0];
	rows = bounds[3] - bounds[2];
	face = &mesh->faces[mesh->faceCount];
	vert = &mesh->verts[mesh->vertCount];
	pos = &((ShadowDecalPos*) g_fb9258)[d3s_BuildingPointCount];
	verts = vert;
	faceUv = &((ShadowDecalFaceUv*) d3s_BuildingPolyBuffer)[d3s_BuildingPolyCount];
	bias = d3_WBufferEnabled ? 2.0f : 1.0f;

	start[0] = (float) bounds[0] * step[0] + origin[0];
	start[1] = bias + origin[1];
	start[2] = (float) bounds[2] * step[2] + origin[2];
	for (z = bounds[2]; z <= bounds[3]; z++) {
		px = start[0];
		for (x = bounds[0]; x <= bounds[1]; x++) {
			pos->y = ((float) heights[z * stride + x] + bias) * step[1] + start[1];
			pos->x = px;
			pos->z = start[2];
			vert->color1 = color;
			vert->pos = pos;
			vert++;
			pos++;
			d3s_BuildingPointCount++;
			mesh->vertCount++;
			px += step[0];
		}
		start[2] += step[2];
	}

	rowVerts = cols + 1;
	v = uv->v;
	for (z = 0; z < rows; z++) {
		u = uv->u;
		for (x = 0; x < cols; x++) {
			face->v[0] = &verts[z * rowVerts + x];
			y0 = verts[z * rowVerts + x].pos->y;
			face->v[1] = &verts[z * rowVerts + x + 1];
			y1 = verts[z * rowVerts + x + 1].pos->y;
			face->v[2] = &verts[(z + 1) * rowVerts + x];
			y2 = verts[(z + 1) * rowVerts + x].pos->y;
			face->uv = faceUv;
			face->tex = tex;
			face->f18 = -1.0f;
			face->steep = fabs(y0 - y1) > 25.0 || fabs(y0 - y2) > 25.0;
			faceUv->corner[0].u = u;
			faceUv->corner[0].v = v;
			faceUv->corner[1].u = u + uv->du;
			faceUv->corner[1].v = v;
			faceUv->corner[2].u = u;
			faceUv->corner[2].v = v + uv->dv;
			face++;
			faceUv++;
			d3s_BuildingPolyCount++;
			mesh->faceCount++;

			face->v[0] = &verts[z * rowVerts + x + 1];
			face->v[1] = &verts[(z + 1) * rowVerts + x + 1];
			y0 = verts[(z + 1) * rowVerts + x + 1].pos->y;
			face->v[2] = &verts[(z + 1) * rowVerts + x];
			face->uv = faceUv;
			face->tex = tex;
			face->f18 = -1.0f;
			face->steep = fabs(y0 - y1) > 25.0 || fabs(y0 - y2) > 25.0;
			faceUv->corner[0].u = u + uv->du;
			faceUv->corner[0].v = v;
			faceUv->corner[1].u = u + uv->du;
			faceUv->corner[1].v = v + uv->dv;
			faceUv->corner[2].u = u;
			faceUv->corner[2].v = v + uv->dv;
			face++;
			faceUv++;
			d3s_BuildingPolyCount++;
			mesh->faceCount++;
			u += uv->du;
		}
		v += uv->dv;
	}
	return 1;
}

/* ADDRESS: GOLD 0x0045b8c0 */
/* ADDRESS: GOLDDE 0x0045b8d0 */
char d3_SubmitShadowDecal(int* decal, D3_FLOOR_GOLD* floor)
{
	typedef struct ShadowDecal {
		int tex;
		char* light;
		int pad08;
		unsigned char* heights;
		int gridSize;
		int pad14[5];
		float step[4];
		float origin[4];
		float quadX0;
		float quadX1;
		float quadZ1;
		float quadZ0;
		float quadY;
		int gridX0;
		int gridX1;
		int gridZ0;
		int gridZ1;
		int pad6c[4];
		char flat;
	} ShadowDecal;
	ShadowDecal* s;
	ShadowDecalMesh* mesh;
	ShadowDecalVert* vert;
	ShadowDecalFace* face;
	ShadowDecalPos* pos;
	char* light;
	int tex;
	unsigned char c[4];
	char ok;
	unsigned char* heights;
	int gridSize;
	int x0;
	int x1;
	int z0;
	int z1;
	float u0;
	float du;
	float v0;
	float dv;
	int w;
	int h;
	float f;
	unsigned int vertNeed;
	unsigned int vertMax;
	int lod;
	int rect[4];
	ShadowDecalUv uv;

	s = (ShadowDecal*) decal;
	ok = 0;
	mesh = (ShadowDecalMesh*) (*(char**) ((char*) g_633448 + 0x1ec) + 0xf4);
	light = s->light;
	tex = s->tex;
	c[2] = (unsigned char) (int) *(float*) (light + 0x5c);
	c[1] = (unsigned char) (int) *(float*) (light + 0x60);
	c[0] = (unsigned char) (int) *(float*) (light + 0x64);
	c[3] = (unsigned char) (int) (*(float*) (light + 0x94) * 0.5f);

	if (g_fb91f0 != 0 && (heights = s->heights) != 0 && (gridSize = s->gridSize) != 0 && s->flat == 0) {
		if (s->gridX0 < gridSize && s->gridX1 >= 0 && s->gridZ0 < gridSize && s->gridZ1 >= 0 &&
			s->gridX1 - s->gridX0 > 0 && s->gridZ1 - s->gridZ0 > 0) {
			x0 = s->gridX0;
			x1 = s->gridX1;
			z0 = s->gridZ0;
			z1 = s->gridZ1;
			u0 = 0.0f;
			v0 = 0.0f;
			du = 1.0f / (float) (x1 - x0);
			dv = 1.0f / (float) (z1 - z0);
			if (x0 < 0) {
				u0 = (float) (0 - x0) / (float) (x1 - x0);
				x0 = 0;
			}
			if (x1 >= gridSize) {
				x1 = gridSize - 1;
			}
			if (z0 < 0) {
				v0 = (float) (0 - z0) / (float) (z1 - z0);
				z0 = 0;
			}
			if (z1 >= gridSize) {
				z1 = gridSize - 1;
			}
			w = x1 - x0;
			h = z1 - z0;
			if (mesh->faceCount + (h << 1) * w < (unsigned int) g_633dc4 * 2) {
				vertNeed = (h + 1) * (w + 1);
				vertMax = ((unsigned int) g_633dc4 >> 4) * 25;
				if (mesh->vertCount + vertNeed < vertMax) {
					uv.u = u0;
					uv.du = du;
					uv.v = v0;
					uv.dv = dv;
					rect[0] = x0;
					rect[1] = x1;
					rect[2] = z0;
					rect[3] = z1;
					if (floor != 0) {
						lod = floor->floorCellSpan.s32;
						if (mesh->vertCount + (w / lod + 1) * h + (h / lod + 1) * w + vertNeed < vertMax) {
							ok = d3_BuildShadowLodMesh(floor, rect, &uv, mesh, tex, *(unsigned int*) c);
						}
					}
					else {
						ok = d3_BuildShadowGridMesh(
							rect,
							gridSize,
							heights,
							s->origin,
							s->step,
							&uv,
							mesh,
							tex,
							*(unsigned int*) c
						);
					}
				}
			}
			return ok;
		}
		return 0;
	}
	else if (mesh->faceCount < (unsigned int) g_633dc4 * 2 - 2) {
		face = &mesh->faces[mesh->faceCount];
		vert = &mesh->verts[mesh->vertCount];
		pos = &((ShadowDecalPos*) g_fb9258)[g_fb9220];
		face->v[0] = vert;
		face->v[1] = vert + 1;
		face->v[2] = vert + 2;
		face->uv = (ShadowDecalFaceUv*) &d3_RasterHeightParam;
		face->tex = tex;
		face++;
		face->v[0] = vert + 1;
		face->v[1] = vert + 3;
		face->v[2] = vert + 2;
		face->uv = (ShadowDecalFaceUv*) &g_fb9240;
		face->tex = tex;
		mesh->faceCount += 2;

		vert->pos = pos;
		f = s->quadX0;
		pos->x = f;
		f = s->quadY;
		pos->y = f;
		f = s->quadZ0;
		pos->z = f;
		vert->color0 = *(unsigned int*) c;
		vert->color1 = *(unsigned int*) c;
		pos++;
		vert++;
		vert->pos = pos;
		f = s->quadX1;
		pos->x = f;
		f = s->quadY;
		pos->y = f;
		f = s->quadZ0;
		pos->z = f;
		vert->color0 = *(unsigned int*) c;
		vert->color1 = *(unsigned int*) c;
		pos++;
		vert++;
		vert->pos = pos;
		f = s->quadX0;
		pos->x = f;
		f = s->quadY;
		pos->y = f;
		f = s->quadZ1;
		pos->z = f;
		vert->color0 = *(unsigned int*) c;
		vert->color1 = *(unsigned int*) c;
		pos++;
		vert++;
		vert->pos = pos;
		f = s->quadX1;
		pos->x = f;
		f = s->quadY;
		pos->y = f;
		f = s->quadZ1;
		pos->z = f;
		vert->color0 = *(unsigned int*) c;
		vert->color1 = *(unsigned int*) c;
		ok = 1;
		mesh->vertCount += 4;
		g_fb9220 += 4;
	}
	return ok;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0044bf10 */
/* ADDRESS: GOLDTL 0x00456750 */
void d3_SelectShadowTextureFormat(
	unsigned int minSize,
	unsigned int maxSize,
	int unused2,
	int unused3,
	char formatFlag,
	char tryAdditionalModes,
	int shadowDepth
)
{
	int r;
	unsigned int h;

	h = maxSize;
	if (h >= d3_MaxTextureWidth) {
		maxSize = d3_MaxTextureWidth;
	}
	d3_ShadowMaxTextureSize = maxSize;
	d3_ShadowTextureSize = minSize;
	if (minSize >= maxSize) {
		d3_ShadowTextureSize = maxSize;
	}
	d3_ShadowSupermapDepth = shadowDepth;
	d3_ShadowRenderEnabled = 1;
	d3_ShadowFormatFlag[0] = formatFlag;
	d3_ShadowMapEnabled[0] = 1;
	d3s_AllocCache(unused2, unused3);
	r = 0;
	d3_ShadowTextureFormat = r;
	if (tryAdditionalModes) {
		r = SET_MODE(0x1c);
		if (r >= 0) {
			r = 0x1c;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
		if (r != 0) {
			goto chosen;
		}
		r = SET_MODE(0x19);
		if (r >= 0) {
			r = 0x19;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
		if (r != 0) {
			goto chosen;
		}
		r = SET_MODE(0x1a);
		if (r >= 0) {
			r = 0x1a;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
		if (r != 0) {
			goto chosen;
		}
		r = SET_MODE(0x1d);
		if (r >= 0) {
			r = 0x1d;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
		if (r != 0) {
			goto chosen;
		}
		r = SET_MODE(0x15);
		if (r >= 0) {
			r = 0x15;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
		if (r != 0) {
			goto chosen;
		}
		r = SET_MODE(0x1f);
		if (r >= 0) {
			r = 0x1f;
			d3_ShadowTextureFormat = r;
			goto chosen;
		}
		r = d3_ShadowTextureFormat;
	}
chosen:
	d3_ShadowFormatHasAlpha = r != 0;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x1b);
	if (r >= 0) {
		r = 0x1b;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x17);
	if (r >= 0) {
		r = 0x17;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x18);
	if (r >= 0) {
		r = 0x18;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x1e);
	if (r >= 0) {
		r = 0x1e;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x14);
	if (r >= 0) {
		r = 0x14;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = SET_MODE(0x16);
	if (r >= 0) {
		r = 0x16;
		goto store;
	}
	r = d3_ShadowTextureFormat;
	if (r != 0) {
		goto second;
	}
	r = d3_RenderPixelFormat;
store:
	d3_ShadowTextureFormat = r;
second:
	r = SET_MODE(r);
	d3_ShadowFormatSupported = r >= 0;
	d3_AllocShadowTextures();
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0045cc80 */
/* ADDRESS: GOLDDE 0x0045cc90 */
void d3_ReleaseMeshSlotTextures(int* holder)
{
	int* p;

	if (*holder == 0) {
		return;
	}
	p = (int*) holder[2];
	if (p != 0) {
		p[1] = 0;
		p[0] = 0;
		p[3] = 0;
	}
	d3_ReleaseTexture((SCENE_RESOURCE*) *holder);
	holder[0] = 0;
	holder[2] = 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00456b10 */
/* ADDRESS: GOLDDETL 0x0044c2d0 */
void d3_ReleaseMeshSlotTextures(char* s)
{
	int* p;

	if (*(int*) s != 0) {
		p = *(int**) (s + 0xc);
		if (p != 0) {
			p[1] = 0;
			p[0] = 0;
			p[3] = 0;
		}
		d3_ReleaseTexture(*(int*) s);
		*(int*) s = 0;
		*(int**) (s + 0xc) = 0;
	}
	if (*(IUnk**) (s + 0x80) != 0) {
		d3_LastReleaseRefCount = (*(IUnk**) (s + 0x80))->v->Release(*(IUnk**) (s + 0x80));
		*(IUnk**) (s + 0x80) = 0;
	}
	if (*(IUnk**) (s + 0x84) != 0) {
		d3_LastReleaseRefCount = (*(IUnk**) (s + 0x84))->v->Release(*(IUnk**) (s + 0x84));
		*(IUnk**) (s + 0x84) = 0;
	}
	*(int*) (s + 0x8c) = 0;
	*(int*) (s + 0x88) = 0;
}

#endif
#if defined(REBREW_GOLD)
#define d3_ReleaseMeshSlotTextures ((void (*)(char*)) d3_ReleaseMeshSlotTextures)
#endif
#if defined(REBREW_GOLD)
#define d3_ReleaseMeshSlotTextures ((void (*)(char*)) d3_ReleaseMeshSlotTextures)
#endif
/* ADDRESS: GOLDDETL 0x0044c340 */
/* ADDRESS: GOLDDE 0x0045ccd0 */
void d3_CleanupObjectAuxSlots(D3_OBJECT* object)
{
	int i;
	if (object->zusatz_flag && object->zeichendaten != 0) {
		for (i = 0; i < 4; i++) {
			if (object->zeichendaten->zusatz[i].unbekannt_000 != 0) {
				d3_ReleaseMeshSlotTextures((char*) &object->zeichendaten->zusatz[i]);
				object->zeichendaten->zusatz[i].objekt = 0;
				object->zeichendaten->zusatz[i].unbekannt_a = 0;
				object->zeichendaten->zusatz[i].unbekannt_b = 0;
				object->zeichendaten->zusatz[i].unbekannt_c = 0;
			}
		}
	}
}
#if defined(REBREW_GOLD)
#undef d3_ReleaseMeshSlotTextures
#endif
#if defined(REBREW_GOLD)
#undef d3_ReleaseMeshSlotTextures
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00456c10 */
/* ADDRESS: GOLDDETL 0x0044c3d0 */
void d3_ReleaseAllShadowTextures(void)
{
	unsigned int i;
	unsigned int s;

	for (i = 0, s = d3_ShadowTextureSize; s <= d3_ShadowMaxTextureSize && i <= 2; i++, s += s) {
		if (d3_ShadowRenderToSurfaces[i] != 0) {
			(*(int*) &d3_LastReleaseRefCount) =
				((Fn1) ((void**) *d3_ShadowRenderToSurfaces[i])[2])(d3_ShadowRenderToSurfaces[i]);
			d3_ShadowRenderToSurfaces[i] = 0;
		}
	}
}

/* ADDRESS: GOLDDETL 0x0044c420 */
void d3_ResetSceneAuxSlots(void)
{
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, (int) d3_CleanupObjectAuxSlots);
}

/* ADDRESS: GOLDDETL 0x0044c440 */
void d3_AllocShadowTextures(void)
{
	unsigned int s;
	unsigned int i;

	s = d3_ShadowTextureSize;
	if (s > 0 && d3_ShadowMaxTextureSize > 0) {
		for (i = 0; s <= d3_ShadowMaxTextureSize; s += s) {
			if (i > 2) {
				return;
			}
			D3DXCreateRenderToSurface(
				d3_Direct3DDevice8,
				s,
				s,
				d3_ShadowTextureFormat,
				0,
				0,
				&((void**) d3_ShadowRenderToSurfaces)[i]
			);
			i++;
		}
	}
	else {
		i = 0;
	}
	for (; i <= 2; i++) {
		((void**) d3_ShadowRenderToSurfaces)[i] = 0;
	}
}

/* ADDRESS: GOLDTL 0x00456cf0 */
/* ADDRESS: GOLDDETL 0x0044c4b0 */
void d3s_ReleaseCache(void)
{
	int a;
	void* o;

	for (a = ((int) &d3_ShadowMaxTextureSize + 0x14); a <= ((int) &d3_ShadowMaxTextureSize + 0x1c); a += 4) {
		o = *(void**) a;
		if (o != 0) {
			(*(int*) &d3_LastReleaseRefCount) = (*(D3S_CACHE_VTBL**) o)->Release(o);
			*(void**) a = 0;
		}
	}
	(*(int*) &d3_ShadowMaxTextureSize) = 0;
	(*(int*) &d3_ShadowTextureSize) = 0;
	d3s_FreeCache();
	if (((int*) d3_InteriorSupermap) != 0) {
		d3sm_Destroy(((int*) d3_InteriorSupermap));
		(*(int**) &d3_InteriorSupermap) = 0;
	}
}

#endif

#if defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define d3_ReleaseMeshSlotTextures ((void (*)(void*)) d3_ReleaseMeshSlotTextures)
#endif
/* ADDRESS: GOLD 0x0045cd50 */
/* ADDRESS: GOLDDE 0x0045cd60 */
char d3_ClearMatchingAuxSlot(char* this, int id)
{
	int i;

	if ((*(unsigned char*) (this + 0x211) & 4) != 0 && *(int*) (this + 0x1ec) != 0) {
		for (i = 0; i < 0x200; i += 0x80) {
			if (*(int*) (*(int*) (this + 0x1ec) + i + 0x754) != 0 &&
				*(int*) (*(int*) (this + 0x1ec) + i + 0x758) == id) {
				d3_ReleaseMeshSlotTextures((int*) (*(int*) (this + 0x1ec) + i + 0x754));
				*(int*) (*(int*) (this + 0x1ec) + i + 0x758) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x76c) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x770) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x774) = 0;
			}
		}
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_ReleaseMeshSlotTextures
#endif

#endif

#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define d3_ReleaseMeshSlotTextures ((void (*)(void*)) d3_ReleaseMeshSlotTextures)
#endif
/* ADDRESS: GOLDTL 0x00456d50 */
/* ADDRESS: GOLDDETL 0x0044c510 */
char d3_ClearMatchingAuxSlot(char* this, int id)
{
	int i;

	if ((*(unsigned char*) (this + 0x215) & 1) != 0 && *(int*) (this + 0x1ec) != 0) {
		for (i = 0; i < 0x270; i += 0x9c) {
			if (*(int*) (*(int*) (this + 0x1ec) + i + 0x1384) != 0 &&
				*(int*) (*(int*) (this + 0x1ec) + i + 0x138c) == id) {
				d3_ReleaseMeshSlotTextures((void*) (*(int*) (this + 0x1ec) + i + 0x1384));
				*(int*) (*(int*) (this + 0x1ec) + i + 0x138c) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x13a0) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x13a4) = 0;
				*(int*) (*(int*) (this + 0x1ec) + i + 0x13a8) = 0;
			}
		}
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_ReleaseMeshSlotTextures
#endif

#endif
/* ADDRESS: GOLD 0x0045cdf0 */
/* ADDRESS: GOLDTL 0x00456df0 */
/* ADDRESS: GOLDDETL 0x0044c5b0 */
/* ADDRESS: GOLDDE 0x0045ce00 */
void d3_ClearAuxSlotState(char* object)
{
	int i;

	if ((object[OBJECT_AUX_FLAGS_OFF] & OBJECT_AUX_FLAG) != 0 && *(char**) (object + 0x1ec) != 0) {
		for (i = 0; i < 4; i++) {
			if (*(int*) (*(char**) (object + 0x1ec) + i * AUX_SLOT_SIZE + AUX_SLOT_OBJECT_OFF) != 0) {
				*(int*) (*(char**) (object + 0x1ec) + i * AUX_SLOT_SIZE + AUX_SLOT_OBJECT_OFF + AUX_SLOT_STATE_OFF) = 0;
				*(int*) (*(char**) (object + 0x1ec) + i * AUX_SLOT_SIZE + AUX_SLOT_OBJECT_OFF + AUX_SLOT_STATE_OFF +
						 4) = 0;
				*(int*) (*(char**) (object + 0x1ec) + i * AUX_SLOT_SIZE + AUX_SLOT_OBJECT_OFF + AUX_SLOT_STATE_OFF +
						 8) = 0;
			}
		}
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0044c610 */
void d3_BuildSceneShadows(void)
{
	char* p;

	((void (*)(int, int, int, int, int)) d3_SetRenderMaterialState)(0xff, 0, 0, 0, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 7, 0);
	((D3_SET_TEXTURE_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		 ->vtbl->before_texture_stage_state[10])((d3_Direct3DDevice8), 0, 0);
	if (d3_ShadowRenderEnabled != 0) {
		for (p = d3_VisibleObjectListHead; p != 0; p = *(char**) (p + 0x1f0)) {
			d3_ProjectNodeShadows(p);
		}
		for (p = d3_CulledObjectListHead; p != 0; p = *(char**) (p + 0x1f0)) {
			d3_ProjectNodeShadows(p);
		}
	}
	((D3_SET_TRANSFORM_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		 ->vtbl->SetTransform)((d3_Direct3DDevice8), 3, ((char*) d3_ProjectionMatrix));
}

#endif
#if defined(REBREW_GOLD)
#define d3_UpdateNodeShadowMap ((void (*)(char*, char*, int)) d3_UpdateNodeShadowMap)
#endif
#if !defined(REBREW_GOLD)
#define d3_UpdateNodeShadowMap ((void (*)(char*, char*, int, float)) d3_UpdateNodeShadowMap)
#endif
/* ADDRESS: GOLDTL 0x00456ef0 */
/* ADDRESS: GOLDDETL 0x0044c6b0 */
/* ADDRESS: GOLDDE 0x0045ca60 */
void d3_ProjectNodeShadows(char* node)
{
	D3_SHADOW_PROJ_VEC4 position;
	D3_SHADOW_PROJ_VEC4 direction;
	D3_SHADOW_PROJ_VEC4 r;
	float h;
	D3_SHADOW_PROJ_VEC4 d;
	float t;
	D3_SHADOW_CAMERA* cam;
	float* base;
	float* q;
	char* s;
	char* ctx;
	int i;

#if defined(REBREW_GOLD)
	unsigned int light_index;

	*(unsigned char*) (node + 0x213) &= 0xfd;
	if (!(*(unsigned char*) (node + 0x212) & 0x80)) {
		d3_UpdateObjectCameraTransform(node, (*(unsigned char*) (node + 0x210) & 0x80) ? 0 : d3_ActiveCamera, 0);
	}
	for (light_index = 0; light_index < *(unsigned int*) &d3_FlaggedObjectCount; light_index++) {
		ctx = *(char**) (node + 0x1cc);
		s = ((char**) d3_FlaggedObjects)[light_index];
		if (ctx == 0) {
			break;
		}
		d3_TransformPoint(s, s + 0x4c, &position);
		d3_TransformDirection(s, d3_UnitAxisVectors, &direction);
		h = ((float (*)(char*, char*, char*)) d3_GetShadowPlaneHeight)(node, ctx, s);
		base = (*(float* (**)(char*, char*, char*) )(*(char**) (ctx + 0x10) + 0x1f4))(
			node,
			ctx,
			*(char**) (node + 0x1ec) + 8
		);
		q = base;
		i = 8;
		do {
			if (*(unsigned char*) (s + 0x211) & 0x10) {
				t = -((q[1] - h) / direction.y);
				r.x = direction.x * t + q[0];
				r.y = direction.y * t + q[1];
				r.z = direction.z * t + q[2];
			}
			else {
				d.x = position.x - q[0];
				d.y = position.y - q[1];
				d.z = position.z - q[2];
				t = -((position.y - h) / d.y);
				r.x = d.x * t + position.x;
				r.y = d.y * t + position.y;
				r.z = d.z * t + position.z;
			}
			cam = (D3_SHADOW_CAMERA*) d3_ActiveCamera;
			d.x = r.x - cam->x;
			d.y = r.y - cam->y;
			d.z = r.z - cam->z;
			q[0] = d.z * cam->m20 + d.y * cam->m10 + d.x * cam->m00 + cam->tx;
			cam = (D3_SHADOW_CAMERA*) d3_ActiveCamera;
			q[1] = d.z * cam->m21 + d.y * cam->m11 + d.x * cam->m01 + cam->ty;
			cam = (D3_SHADOW_CAMERA*) d3_ActiveCamera;
			q[2] = d.z * cam->m22 + d.y * cam->m12 + d.x * cam->m02 + cam->tz;
			q += 0x14;
			i--;
		} while (i != 0);
		if (!(d3_TestBoxAgainstFrustum(base, 0, 0) & 0x40)) {
			*(unsigned char*) (node + 0x213) |= 2;
			d3_UpdateNodeShadowMap(node, s, d3_CurrentFloor);
		}
	}
#else
	*(unsigned char*) (node + 0x216) &= 0x7f;
	if (!(*(unsigned char*) (node + 0x215) & 1)) {
		return;
	}
	if (*(char**) (node + 0x1ec) == 0) {
		return;
	}
	if (!(*(unsigned char*) (node + 0x216) & 0x20)) {
		d3_UpdateObjectCameraTransform(node, (*(unsigned char*) (node + 0x214) & 0x20) ? 0 : d3_ActiveCamera, 0);
	}
	for (s = d3_ShadowLightListHead; s != 0; s = *(char**) (s + 0x1f0)) {
		ctx = *(char**) (node + 0x1cc);
		if (ctx == 0) {
			break;
		}
		d3_TransformPoint(s, s + 0x4c, &position);
		d3_TransformDirection(s, d3_UnitAxisVectors, &direction);
		h = ((float (*)(char*, char*, char*)) d3_GetShadowPlaneHeight)(node, ctx, s);
		base = ((D3_SHADOW_QUERY_API*) *(char**) (ctx + 0x318))->query(node, ctx, *(char**) (node + 0x1ec) + 8);
		q = base;
		i = 8;
		do {
			if (*(unsigned char*) (s + 0x215) & 4) {
				t = -((q[1] - h) / direction.y);
				r.x = direction.x * t + q[0];
				r.y = direction.y * t + q[1];
				r.z = direction.z * t + q[2];
			}
			else {
				d.x = position.x - q[0];
				d.y = position.y - q[1];
				d.z = position.z - q[2];
				t = -((position.y - h) / d.y);
				r.x = d.x * t + position.x;
				r.y = d.y * t + position.y;
				r.z = d.z * t + position.z;
			}
			cam = (D3_SHADOW_CAMERA*) d3_ActiveCamera;
			d.x = r.x - cam->x;
			d.y = r.y - cam->y;
			d.z = r.z - cam->z;
			q[0] = d.z * cam->m20 + d.y * cam->m10 + d.x * cam->m00 + cam->tx;
			cam = (D3_SHADOW_CAMERA*) d3_ActiveCamera;
			q[1] = d.z * cam->m21 + d.y * cam->m11 + d.x * cam->m01 + cam->ty;
			cam = (D3_SHADOW_CAMERA*) d3_ActiveCamera;
			q[2] = d.z * cam->m22 + d.y * cam->m12 + d.x * cam->m02 + cam->tz;
			q += 0x14;
			i--;
		} while (i != 0);
		if (!(d3_TestBoxAgainstFrustum(base, 0, 0) & 0x40)) {
			*(unsigned char*) (node + 0x216) |= 0x80;
			d3_UpdateNodeShadowMap(node, s, d3_CurrentFloor, h);
		}
	}
#endif
}
#if !defined(REBREW_GOLD)
#undef d3_UpdateNodeShadowMap
#endif
#if defined(REBREW_GOLD)
#undef d3_UpdateNodeShadowMap
#endif

static const float flt_1_0000ep10 = 1.0e10f;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0045bcc0 */
/* ADDRESS: GOLDDE 0x0045bcd0 */
float d3_GetShadowPlaneHeight(D3_SHADOW_OBJ* o, D3_SHADOW_CTX* ctx)
{
	D3_SHADOW_OBJ* p;
	D3_SHADOW_OV* ov;
	D3_SHADOW_BOX* b;
	float res;
	double m;
	D3_SHADOW_VEC4 pos;
	char found;
	int i;

	res = 0.0f;
	found = 0;
	d3_TransformPoint(o, &o->x4c, &pos);
	if (o->parent != 0) {
		for (p = o->parent; p != 0; p = p->parent) {
			if ((p->flags & 4) && p->ov != 0) {
				ov = p->ov;
				for (i = 0; i < 4; i++) {
					if (found) {
						break;
					}
					if (ov->ents[i].active != 0 && ov->ents[i].vectorX * ov->ents[i].vectorX +
														   ov->ents[i].vectorY * ov->ents[i].vectorY +
														   ov->ents[i].vectorZ * ov->ents[i].vectorZ >
													   0.0f) {
						res = ov->ents[i].planeValue;
						found = 1;
					}
				}
			}
		}
		if (found) {
			goto done;
		}
	}
	if (o->ov != 0) {
		if (o->flags & 0x20) {
			return pos.y - ctx->api->base + o->ov->height;
		}
		b = ctx->api->query(o, ctx, (char*) o->ov + 8);
		m = flt_1_0000ep10;
		for (i = 0; i < 8; i++) {
			if (!(m < b[i].y)) {
				m = b[i].y;
			}
		}
		res = m + o->ov->height;
	}
done:
	return res;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00457140 */
/* ADDRESS: GOLDDETL 0x0044c900 */
float d3_GetShadowPlaneHeight(D3_SHADOW_H_OBJ* node, D3_SHADOW_H_CTX* ctx)
{
	D3_SHADOW_H_OBJ* p;
	D3_SHADOW_OVERLAY* ov;
	D3_SHADOW_H_BOX* b;
	float res;
	double m;
	D3_SHADOW_VEC4 pos;
	char found;
	int i;

	res = 0.0f;
	found = 0;
	d3_TransformPoint(node, &node->x4c, &pos);
	if (node->parent != 0) {
		for (p = node->parent; p != 0; p = p->parent) {
			if ((p->flags & 1) && p->ov != 0) {
				ov = p->ov;
				for (i = 0; i < 4; i++) {
					if (found) {
						break;
					}
					if (ov->ents[i].active != 0 && ov->ents[i].vectorX * ov->ents[i].vectorX +
														   ov->ents[i].vectorY * ov->ents[i].vectorY +
														   ov->ents[i].vectorZ * ov->ents[i].vectorZ >
													   0.0f) {
						res = ov->ents[i].planeValue;
						found = 1;
					}
				}
			}
		}
		if (found) {
			goto done;
		}
	}
	if (node->ov != 0) {
		if (node->flags & 0x10) {
			return pos.y - ctx->api->base + node->ov->height;
		}
		b = ctx->api->query(node, ctx, (char*) node->ov + 8);
		m = flt_1_0000ep10;
		for (i = 0; i < 8; i++) {
			if (!(m < b[i].y)) {
				m = b[i].y;
			}
		}
		res = (m + node->ov->height);
	}
done:
	return res;
}

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_UnlockSurface ((void (*)(unsigned int)) d3_UnlockSurface)
#endif
#if defined(REBREW_GOLD)
#define d3_AcquireCachedSurface ((void (*)(int, int, char*)) d3_AcquireCachedSurface)
#endif
/* ADDRESS: GOLD 0x0045be00 */
/* ADDRESS: GOLDDE 0x0045be10 */
void d3_RenderObjectShadowMap(
	void* obj,
	void* ctx,
	unsigned int* meshBuf,
	int* lodMap,
	float* lightDir,
	float* lightPos,
	void* lightObj,
	int* decal
)
{
	int tex;
	float planeY;
	float minX, maxX, minZ, maxZ;
	float pt[4];
	float* v;
	int i;
	float t;
	float step;
	int bx0, bx1, by0, by1, bx, by;
	int maxStep;
	float scaleX, scaleZ;
	char* facePtr;

	tex = decal[0];
	(d3s_ShadowsDrawn)++;
	decal[6] = ((int*) lightDir)[0];
	decal[7] = ((int*) lightDir)[1];
	decal[8] = ((int*) lightDir)[2];
	planeY = ((float (*)(D3_SHADOW_OBJ*, D3_SHADOW_CTX*, void*)) d3_GetShadowPlaneHeight)(obj, ctx, lightObj);
	minZ = 1e+10f;
	minX = 1e+10f;
	maxZ = -1e+10f;
	maxX = -1e+10f;
	if (*(char*) &decal[0x1f] != 0) {
		d3_TransformPoint(obj, (int*) ((char*) obj + 0x4c), pt);
		planeY += 3.0f;
		minX = pt[0] - 16.0f;
		maxX = pt[0] + 16.0f;
		minZ = pt[2] - 16.0f;
		maxZ = pt[2] + 16.0f;
	}
	else {
		(*(void (**)(void*, unsigned int*, int))(meshBuf[4] + 0x1f0))(obj, meshBuf, ((int*) obj)[0x7b] + 8);
		((unsigned char*) obj)[0x210] |= 0x10;
		if (((unsigned char*) lightObj)[0x211] & 0x10) {
			v = (float*) meshBuf[0];
			step = -lightDir[1];
			for (i = 0; i < (int) meshBuf[2]; i++, v += 0x14) {
				t = (v[1] - planeY) * (1.0f / step);
				v[0] = t * lightDir[0] + v[0];
				v[1] = t * lightDir[1] + v[1];
				v[2] = t * lightDir[2] + v[2];
				if (!(minZ < v[2])) {
					minZ = v[2];
				}
				if (!(maxZ > v[2])) {
					maxZ = v[2];
				}
				if (!(minX < v[0])) {
					minX = v[0];
				}
				if (!(maxX > v[0])) {
					maxX = v[0];
				}
			}
		}
		else {
			v = (float*) meshBuf[0];
			for (i = 0; i < (int) meshBuf[2]; i++, v += 0x14) {
				pt[0] = lightPos[0] - v[0];
				pt[1] = lightPos[1] - v[1];
				pt[2] = lightPos[2] - v[2];
				t = -((lightPos[1] - planeY) / pt[1]);
				v[0] = pt[0] * t + lightPos[0];
				v[1] = pt[1] * t + lightPos[1];
				v[2] = pt[2] * t + lightPos[2];
				if (!(minZ < v[2])) {
					minZ = v[2];
				}
				if (!(maxZ > v[2])) {
					maxZ = v[2];
				}
				if (!(minX < v[0])) {
					minX = v[0];
				}
				if (!(maxX > v[0])) {
					maxX = v[0];
				}
			}
		}
	}
	if (fabs(maxX) > SHADOW_BOUNDS_LIMIT || fabs(minX) > SHADOW_BOUNDS_LIMIT || fabs(maxZ) > SHADOW_BOUNDS_LIMIT ||
		fabs(minZ) > SHADOW_BOUNDS_LIMIT || fabs(maxX - minX) > SHADOW_BOUNDS_LIMIT ||
		fabs(maxZ - minZ) > SHADOW_BOUNDS_LIMIT) {
		return;
	}
	decal[0x1b] = -1;
	decal[3] = 0;
	decal[4] = 0;
	if (*(unsigned char*) ((char*) d3_FlaggedObjects + 0x10) != 0) {
		if (lodMap != 0 && *(char*) &decal[0x1f] == 0) {
			decal[0x17] = (int) ((minX - ((float*) lodMap)[0x24]) / ((float*) lodMap)[0x28]);
			decal[0x18] = (int) ((maxX - ((float*) lodMap)[0x24]) / ((float*) lodMap)[0x28] + 1.0);
			decal[0x19] = (int) ((maxZ - ((float*) lodMap)[0x26]) / ((float*) lodMap)[0x2e]);
			decal[0x1a] = (int) ((minZ - ((float*) lodMap)[0x26]) / ((float*) lodMap)[0x2e] + 1.0);
			if (decal[0x17] < lodMap[0] && decal[0x18] > 0 && decal[0x19] < lodMap[0] && decal[0x1a] > 0) {
				maxStep = 0;
				bx0 = decal[0x17] < 0 ? 0 : decal[0x17];
				bx1 = lodMap[0] - 1 < decal[0x18] ? lodMap[0] - 1 : decal[0x18];
				by0 = decal[0x19] < 0 ? 0 : decal[0x19];
				by1 = lodMap[0] - 1 < decal[0x1a] ? lodMap[0] - 1 : decal[0x1a];
				decal[0x1c] = bx0 / lodMap[1];
				decal[0x1e] = bx1 / lodMap[1];
				decal[0x1b] = by0 / lodMap[1];
				by1 = by1 / lodMap[1];
				decal[0x1d] = by1;
				for (i = decal[0x1b]; i <= by1; i++) {
					for (bx = decal[0x1c]; bx <= decal[0x1e]; bx++) {
						if (maxStep <= ((unsigned char*) lodMap)[(bx + i * 8) * 100 + 0x13e]) {
							maxStep = ((unsigned char*) lodMap)[(bx + i * 8) * 100 + 0x13e];
						}
					}
				}
				decal[5] = maxStep;
				if (maxStep > 1) {
					int mask = ~(maxStep - 1);
					decal[0x17] &= mask;
					decal[0x18] = (decal[0x18] & (maxStep - 1u)) ? (decal[0x18] + maxStep) & mask : decal[0x18];
					decal[0x19] &= mask;
					decal[0x1a] = (decal[0x1a] & (maxStep - 1u)) ? (decal[0x1a] + maxStep) & mask : decal[0x1a];
				}
				decal[3] = lodMap[4];
				decal[4] = lodMap[0];
				decal[10] = lodMap[0x28];
				decal[11] = lodMap[0x31];
				decal[12] = lodMap[0x2e];
				decal[14] = lodMap[0x24];
				decal[15] = lodMap[0x25];
				decal[16] = lodMap[0x26];
				minX = decal[0x17] * ((float*) lodMap)[0x28] + ((float*) lodMap)[0x24];
				maxX = decal[0x18] * ((float*) lodMap)[0x28] + ((float*) lodMap)[0x24];
				minZ = decal[0x19] * ((float*) lodMap)[0x2e] + ((float*) lodMap)[0x26];
				maxZ = decal[0x1a] * ((float*) lodMap)[0x2e] + ((float*) lodMap)[0x26];
			}
		}
		else if (SUPERMAP != 0 && *(char*) &decal[0x1f] == 0) {
			decal[0x17] = (int) ((minX - SUPERMAP[0]) / SUPERMAP[4]);
			decal[0x18] = (int) ((maxX - SUPERMAP[0]) / SUPERMAP[4] + 1.0);
			decal[0x19] = (int) ((maxZ - SUPERMAP[2]) / SUPERMAP[6]);
			decal[0x1a] = (int) ((minZ - SUPERMAP[2]) / SUPERMAP[6] + 1.0);
			if (decal[0x17] < ((int*) SUPERMAP)[8] && decal[0x18] > 0 && decal[0x19] < ((int*) SUPERMAP)[8] &&
				decal[0x1a] > 0) {
				decal[3] = ((int*) SUPERMAP)[10];
				decal[4] = ((int*) SUPERMAP)[8];
				decal[10] = ((int*) SUPERMAP)[4];
				decal[11] = ((int*) SUPERMAP)[5];
				decal[12] = ((int*) SUPERMAP)[6];
				decal[14] = ((int*) SUPERMAP)[0];
				decal[15] = ((int*) SUPERMAP)[1];
				decal[16] = ((int*) SUPERMAP)[2];
				minX = decal[0x17] * SUPERMAP[4] + SUPERMAP[0];
				maxX = decal[0x18] * SUPERMAP[4] + SUPERMAP[0];
				minZ = decal[0x19] * SUPERMAP[6] + SUPERMAP[2];
				maxZ = decal[0x1a] * SUPERMAP[6] + SUPERMAP[2];
			}
		}
	}
	*(float*) &decal[0x12] = minX;
	*(float*) &decal[0x13] = maxX;
	*(float*) &decal[0x14] = minZ;
	*(float*) &decal[0x15] = maxZ;
	*(float*) &decal[0x16] = planeY;
	if (*(char*) &decal[0x1f] != 0) {
		return;
	}
	scaleX = *(unsigned int*) (tex + 0x74) / (maxX - minX);
	scaleZ = *(unsigned int*) (tex + 0x74) / (maxZ - minZ);
	v = (float*) meshBuf[0];
	for (i = 0; i < (int) meshBuf[2]; i++, v += 0x14) {
		v[4] = (v[0] - minX) * scaleX;
		v[5] = (v[2] - minZ) * scaleZ;
	}
	if (*(int*) (tex + 0x60) == 0 && g_633450 != 0) {
		d3_AcquireCachedSurface(tex, 2, (char*) d3_ShadowPalette);
	}
	if (*(int*) (tex + 0x60) != 0) {
		dd_FillSurfaceRect(*(int*) (tex + 0x60), 0, 0);
		*(int*) &dd_LockedPixels = d3_LockSurface(*(unsigned int*) (tex + 0x60), 0x20);
		facePtr = (char*) meshBuf[1];
		for (i = 0; i < (int) meshBuf[3]; i++, facePtr += 0x28) {
			d3_RasterizeShadowTriangle(facePtr, *(unsigned char*) (tex + 0x7c), *(int*) (tex + 0x74));
		}
		d3_UnlockSurface(*(unsigned int*) (tex + 0x60));
		*(int*) &dd_LockedPixels = 0;
		if (*(char*) (decal[2] + 0x10) != 0) {
			d3_BuildTextureMipMaps(*(unsigned int*) (tex + 0x60), 0);
		}
	}
}
#if defined(REBREW_GOLD)
#undef d3_AcquireCachedSurface
#endif
#if defined(REBREW_GOLD)
#undef d3_UnlockSurface
#endif

#if defined(REBREW_GOLD)
#define g_633dc4 (*(unsigned int*) &g_633dc4)
#endif
#if defined(REBREW_GOLD)
#define d3_LoadOrReuseTexture                                                                                          \
	((D3_SHADOW_MAP_TEX * (*)(char*, D3_SHADOW_MAP_COLOR, unsigned int, unsigned int) ) d3_LoadOrReuseTexture)
#endif
#if defined(REBREW_GOLD)
#define d3_LoadTextureSurface ((void (*)(D3_SHADOW_MAP_TEX*, int)) d3_LoadTextureSurface)
#endif
#if defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, float*, float*)) d3_TransformPoint)
#endif
#if defined(REBREW_GOLD)
#define d3_TransformDirection ((void (*)(char*, float*, float*)) d3_TransformDirection)
#endif
#if defined(REBREW_GOLD)
#define d3_RenderObjectShadowMap                                                                                       \
	((void (*)(char*, char*, char*, char*, float*, float*, char*, D3_SHADOW_MAP_ITEM*)) d3_RenderObjectShadowMap)
#endif
#if defined(REBREW_GOLD)
#define d3_SubmitShadowDecal ((char (*)(D3_SHADOW_MAP_ITEM*, int)) d3_SubmitShadowDecal)
#endif
#if !defined(REBREW_GOLD)
#define d3_UnitAxisVectors (*(char (*)[1]) d3_UnitAxisVectors)
#endif
#if !defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, float*, float*)) d3_TransformPoint)
#endif
#if !defined(REBREW_GOLD)
#define d3_TransformDirection ((void (*)(char*, float*, float*)) d3_TransformDirection)
#endif
/* ADDRESS: GOLD 0x0045c610 */
/* ADDRESS: GOLDDE 0x0045c620 */
char d3_UpdateNodeShadowMap(D3_SHADOW_MAP_NODE* node, D3_SHADOW_MAP_NODE* other, char* a2)
{
	D3_SHADOW_MAP_MASTER* m;
	D3_SHADOW_MAP_ITEM* rec;
	D3_SHADOW_MAP_SUB* q;
	float tol;
	char* p1;
	float va[4];
	float vb[4];
	float vc[4];
	unsigned char b;
	int i;
	int r;

	rec = 0;
	if (d3_ShadowTextureSize != 0 && node->f218 < 5 && (node->flags & NODE_CASTS_SHADOW) != 0 && node->p1ec != 0 &&
		(other->flags & NODE_CASTS_SHADOW) != 0 && ((D3_SHADOW_MAP_NODE*) g_633448)->p1ec->f100 < g_633dc4 * 2 - 2 &&
		other->f94 != dbl_0_0) {
		m = node->p1ec;
		i = 0;
		do {
			if (m->items[i].f0 != 0 && m->items[i].f8 == (char*) other) {
				rec = &m->items[i];
				break;
			}
		} while (++i < 4);
		if (i == 4) {
			i = 0;
			do {
				if (m->items[i].f0 == 0) {
					goto alloc;
				}
			} while (++i < 4);
			return 0;
		alloc:
			rec = &m->items[i];
			rec->f8 = (char*) other;
			rec->f10 = 0;
			rec->f14 = 0;
			rec->f18 = 0;
			rec->f70 = -1;
			rec->f98 = ((node->flags >> NODE_SHADOW_DECAL_SHIFT) & 1);
			rec->f1c = 0;
			rec->f20 = 0;
			rec->f24 = 0;
			if (rec->f98 != 0) {
				D3_SHADOW_MAP_COLOR c;
				D3_SHADOW_MAP_TEX* t;

				memset(&c, 0, sizeof(c));
				c.a = 0x7f;
				c.c1 = 1;
				t = d3_LoadOrReuseTexture("Schatten", c, 0, 0);
				rec->f0 = t;
				if (t != 0 && t->f50 == 0) {
					d3_LoadTextureSurface(t, 0);
				}
			}
			else {
				D3_SHADOW_MAP_ENT* e;
				unsigned int lim;
				unsigned int off;
				float v;

				q = node->p1cc;
				lim = d3_ShadowTextureSize;
				e = q->p318;
				if (e != 0 && *(char*) &d3_ShadowMapEnabled != 0) {
					v = *(float*) ((char*) e + 0x1d8);
					off = 0;
					do {
						if (v < *(float*) ((int) &d3_ShadowSizeThresholds + off)) {
							break;
						}
						off += 4;
						lim += lim;
					} while (off < 8);
					if (lim >= d3_ShadowMaxTextureSize) {
						lim = d3_ShadowMaxTextureSize;
					}
				}
				rec->f0 = (D3_SHADOW_MAP_TEX*) d3_AcquireCachedShadowTexture(
					(int) rec,
					*(char*) &d3_ShadowFormatFlag,
					lim,
					(unsigned int) d3_CurrentTick,
					(int) &rec->fc
				);
			}
		}
		if (rec == 0) {
			goto end;
		}
		if (rec->f0 == 0) {
			goto end;
		}
		if (rec->fc != 0) {
			*(int*) (rec->fc + 8) = d3_CurrentTick;
		}
		m = node->p1ec;
		p1 = (char*) node->p1cc;
		q = (D3_SHADOW_MAP_SUB*) p1;
		if (m->f11f4 > 0 && m->f11f0 > 0) {
			p1 = m->shadow_mesh;
		}
		d3_TransformPoint((char*) other, (float*) ((char*) other + 0x4c), vb);
		if ((other->flags & NODE_DIRECTIONAL_LIGHT) != 0) {
			tol = 0.01f;
			d3_TransformDirection((char*) other, d3_UnitAxisVectors, va);
		}
		else {
			tol = 1.0f;
			d3_TransformPoint((char*) node, (float*) ((char*) node + 0x4c), vc);
			va[0] = vc[0] - vb[0];
			va[1] = vc[1] - vb[1];
			va[2] = vc[2] - vb[2];
		}
		r = CompareVector3WithinTolerance(va, (float*) &rec->f1c, tol);
		b = (r != 0 && q->f4a0 == 0) ? 0 : 1;
		if (a2 != 0) {
			unsigned char mx;
			unsigned char cv;
			int x;
			int y;

			if (b != 0) {
				goto submit;
			}
			if (rec->f70 == -1) {
				goto unchanged;
			}
			if (rec->f98 != 0) {
				goto unchanged;
			}
			mx = 0;
			for (y = rec->f70; y <= rec->f78; y++) {
				for (x = rec->f74; x <= rec->f7c; x++) {
					cv = *(unsigned char*) (a2 + GRID_CELL_LEVEL + (y * 8 + x) * GRID_CELL_STRIDE);
					mx = (mx > cv) ? mx : cv;
				}
			}
			if (mx == 0) {
				goto end;
			}
			if (mx == rec->f18) {
				goto unchanged;
			}
		}
		else {
			if (b == 0) {
				goto unchanged;
			}
		}
	submit:
		d3_RenderObjectShadowMap((char*) node, (char*) q, p1, a2, va, vb, (char*) other, rec);
	unchanged:
		if (d3_SubmitShadowDecal(rec, d3_CurrentFloor)) {
			((D3_SHADOW_MAP_NODE*) g_633448)->f210 |= 4;
		}
	}
end:
	return 0;
}
#if !defined(REBREW_GOLD)
#undef d3_TransformDirection
#endif
#if !defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif
#if !defined(REBREW_GOLD)
#undef d3_UnitAxisVectors
#endif
#if defined(REBREW_GOLD)
#undef d3_SubmitShadowDecal
#endif
#if defined(REBREW_GOLD)
#undef d3_RenderObjectShadowMap
#endif
#if defined(REBREW_GOLD)
#undef d3_TransformDirection
#endif
#if defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif
#if defined(REBREW_GOLD)
#undef d3_LoadTextureSurface
#endif
#if defined(REBREW_GOLD)
#undef d3_LoadOrReuseTexture
#endif
#if defined(REBREW_GOLD)
#undef g_633dc4
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define g_633dc4 (*(unsigned int*) &g_633dc4)
#endif
#if defined(REBREW_GOLD)
#define d3_LoadOrReuseTexture                                                                                          \
	((D3_SHADOW_MAP_TEX * (*)(char*, D3_SHADOW_MAP_COLOR, unsigned int, unsigned int) ) d3_LoadOrReuseTexture)
#endif
#if defined(REBREW_GOLD)
#define d3_LoadTextureSurface ((void (*)(D3_SHADOW_MAP_TEX*, int)) d3_LoadTextureSurface)
#endif
#if defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, float*, float*)) d3_TransformPoint)
#endif
#if defined(REBREW_GOLD)
#define d3_TransformDirection ((void (*)(char*, float*, float*)) d3_TransformDirection)
#endif
#if defined(REBREW_GOLD)
#define d3_RenderObjectShadowMap                                                                                       \
	((void (*)(char*, char*, char*, char*, float*, float*, char*, D3_SHADOW_MAP_ITEM*)) d3_RenderObjectShadowMap)
#endif
#if defined(REBREW_GOLD)
#define d3_SubmitShadowDecal ((char (*)(D3_SHADOW_MAP_ITEM*, int)) d3_SubmitShadowDecal)
#endif
#if !defined(REBREW_GOLD)
#define d3_UnitAxisVectors (*(char (*)[1]) d3_UnitAxisVectors)
#endif
#if !defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, float*, float*)) d3_TransformPoint)
#endif
#if !defined(REBREW_GOLD)
#define d3_TransformDirection ((void (*)(char*, float*, float*)) d3_TransformDirection)
#endif
#if !defined(REBREW_GOLD)
#define d3_RenderProjectedShadow                                                                                       \
	((int (*)(char*, char*, char*, char*, float*, float*, char*, D3_SHADOW_MAP_ITEM*, char*)) d3_RenderProjectedShadow)
#endif
#if !defined(REBREW_GOLD)
#define d3_SubmitShadowPatch ((int (*)(D3_SHADOW_MAP_ITEM*, unsigned int)) d3_SubmitShadowPatch)
#endif
/* ADDRESS: GOLDTL 0x00457290 */
/* ADDRESS: GOLDDETL 0x0044ca50 */
char d3_UpdateNodeShadowMap(D3_SHADOW_MAP_NODE* node, D3_SHADOW_MAP_NODE* other, char* a2, char* a3)
{
	D3_SHADOW_MAP_MASTER* m;
	D3_SHADOW_MAP_ITEM* rec;
	D3_SHADOW_MAP_SUB* q;
	float tol;
	char* p1;
	float va[4];
	float vb[4];
	float vc[4];
	unsigned char b;
	int i;
	int r;

	rec = 0;
	if (*(int*) &d3_ShadowTextureSize != 0 && node->f218 < 5 && (node->flags & NODE_CASTS_SHADOW) != 0 &&
		node->p1ec != 0 && (other->flags & NODE_CASTS_SHADOW) != 0 &&
#if defined(REBREW_GOLD)
		((D3_SHADOW_MAP_NODE*) g_633448)->p1ec->f100 < g_633dc4 * 2 - 2 &&
#endif
		other->f94 != *(double*) &dbl_0_0) {
		m = node->p1ec;
		i = 0;
		do {
			if (m->items[i].f0 != 0 && m->items[i].f8 == (char*) other) {
				rec = &m->items[i];
				break;
			}
		} while (++i < 4);
		if (i == 4) {
			i = 0;
			do {
				if (m->items[i].f0 == 0) {
					goto alloc;
				}
			} while (++i < 4);
			return 0;
		alloc:
			rec = &m->items[i];
			rec->f8 = (char*) other;
			rec->f10 = 0;
			rec->f14 = 0;
			rec->f18 = 0;
			rec->f70 = -1;
			rec->f98 = ((node->flags >> NODE_SHADOW_DECAL_SHIFT) & 1);
			rec->f1c = 0;
			rec->f20 = 0;
			rec->f24 = 0;
			if (rec->f98 != 0) {
				D3_SHADOW_MAP_COLOR c;
				D3_SHADOW_MAP_TEX* t;

				memset(&c, 0, sizeof(c));
				c.a = 0x7f;
				c.c1 = 1;
#if defined(REBREW_GOLD)
				t = d3_LoadOrReuseTexture("Schatten", c, 0, 0);
				rec->f0 = t;
				if (t != 0 && t->f50 == 0) {
					d3_LoadTextureSurface(t, 0);
				}
#else
				t = d3_LoadOrReuseTexture("Schatten", c, 0, 0);
				rec->f0 = t;
				if (t != 0 && t->f50 == 0) {
					d3_LoadTextureSurface(t);
				}
#endif
			}
			else {
				D3_SHADOW_MAP_ENT* e;
				unsigned int lim;
				unsigned int off;
				float v;

				q = node->p1cc;
				lim = *(unsigned int*) ((int) &d3_ShadowTextureSize);
				e = q->p318;
				if (e != 0 && *(char*) &d3_ShadowMapEnabled != 0) {
					v = *(float*) ((char*) e + 0x1d8);
					off = 0;
					do {
						if (v < *(float*) ((int) &d3_ShadowSizeThresholds + off)) {
							break;
						}
						off += 4;
						lim += lim;
					} while (off < 8);
					if (lim >= *&d3_ShadowMaxTextureSize) {
						lim = *&d3_ShadowMaxTextureSize;
					}
				}
				rec->f0 = (D3_SHADOW_MAP_TEX*) d3_AcquireCachedShadowTexture(
					(int) rec,
					*(char*) &d3_ShadowFormatFlag,
					lim,
					*(unsigned int*) ((int) &d3_CurrentTick),
					(int) &rec->fc
				);
			}
		}
		if (rec == 0) {
			goto end;
		}
		if (rec->f0 == 0) {
			goto end;
		}
#if !defined(REBREW_GOLD)
		if (rec->f0->f50 == 0) {
			goto end;
		}
#endif
		if (rec->fc != 0) {
			*(int*) (rec->fc + 8) = *&d3_CurrentTick;
		}
		m = node->p1ec;
		p1 = (char*) node->p1cc;
		q = (D3_SHADOW_MAP_SUB*) p1;
		if (m->f11f4 > 0 && m->f11f0 > 0) {
			p1 = m->shadow_mesh;
		}
		d3_TransformPoint((char*) other, (float*) ((char*) other + 0x4c), vb);
		if ((other->flags & NODE_DIRECTIONAL_LIGHT) != 0) {
			tol = 0.01f;
			d3_TransformDirection((char*) other, (float*) &d3_UnitAxisVectors, va);
		}
		else {
			tol = 1.0f;
			d3_TransformPoint((char*) node, (float*) ((char*) node + 0x4c), vc);
			va[0] = vc[0] - vb[0];
			va[1] = vc[1] - vb[1];
			va[2] = vc[2] - vb[2];
		}
		r = CompareVector3WithinTolerance(va, (float*) &rec->f1c, tol);
		b = (r != 0 && q->f4a0 == 0) ? 0 : 1;
		if (a2 != 0) {
			unsigned char mx;
			unsigned char cv;
			int x;
			int y;

			if (b != 0) {
				goto submit;
			}
			if (rec->f70 == -1) {
				goto unchanged;
			}
			if (rec->f98 != 0) {
				goto unchanged;
			}
			mx = 0;
			for (y = rec->f70; y <= rec->f78; y++) {
				for (x = rec->f74; x <= rec->f7c; x++) {
					cv = *(unsigned char*) (a2 + GRID_CELL_LEVEL + (y * 8 + x) * GRID_CELL_STRIDE);
					if (mx <= cv) {
						mx = cv;
					}
				}
			}
			if (mx == 0) {
				goto end;
			}
			if (mx == rec->f18) {
				goto unchanged;
			}
		}
		else {
			if (b == 0) {
				goto unchanged;
			}
		}
	submit:
#if defined(REBREW_GOLD)
		d3_RenderObjectShadowMap((char*) node, (char*) q, p1, a2, va, vb, (char*) other, rec);
	unchanged:
		/* Gold submits the decal even when the shadow map was not re-rendered. */
		if (d3_SubmitShadowDecal(rec, d3_CurrentFloor)) {
			((D3_SHADOW_MAP_NODE*) g_633448)->f210 |= 4;
		}
#else
		d3_RenderProjectedShadow((char*) node, (char*) q, p1, a2, va, vb, (char*) other, rec, a3);
		d3_SubmitShadowPatch(rec, *(unsigned int*) ((int) &d3_CurrentTick + 0x2f8));
	unchanged:;
#endif
	}
end:
	return 0;
}
#if !defined(REBREW_GOLD)
#undef d3_SubmitShadowPatch
#endif
#if !defined(REBREW_GOLD)
#undef d3_RenderProjectedShadow
#endif
#if !defined(REBREW_GOLD)
#undef d3_TransformDirection
#endif
#if !defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif
#if !defined(REBREW_GOLD)
#undef d3_UnitAxisVectors
#endif
#if defined(REBREW_GOLD)
#undef d3_SubmitShadowDecal
#endif
#if defined(REBREW_GOLD)
#undef d3_RenderObjectShadowMap
#endif
#if defined(REBREW_GOLD)
#undef d3_TransformDirection
#endif
#if defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif
#if defined(REBREW_GOLD)
#undef d3_LoadTextureSurface
#endif
#if defined(REBREW_GOLD)
#undef d3_LoadOrReuseTexture
#endif
#if defined(REBREW_GOLD)
#undef g_633dc4
#endif

#endif

#if defined(REBREW_GOLD)
/* Appends the object to the list when it is flagged; returns 0 once four are collected. */
/* ADDRESS: GOLD 0x0045c9b0 */
/* ADDRESS: GOLDDE 0x0045c9c0 */
int d3_CollectFlaggedObjectCallback(char* object)
{
	if (object[0x211] & 4) {
		d3_FlaggedObjects[d3_FlaggedObjectCount] = object;
		d3_FlaggedObjectCount++;
	}
	return (unsigned int) d3_FlaggedObjectCount < 4;
}

/* GOLD 0x0045c9b0, GOLDDE 0x0045c9c0 */
/* ADDRESS: GOLDDE 0x0045c9f0 */
void d3_CollectFlaggedObjects(void)
{
	int self;

	self = d3_ActiveScene;
	d3_FlaggedObjectCount = 0;
	d3_VisitSceneObjects(self, 0, 0x10, (int) d3_CollectFlaggedObjectCallback, 0);
}

/* ADDRESS: GOLD 0x0045ca10 */
/* ADDRESS: GOLDDE 0x0045ca20 */
void d3_UpdateObjectShadowMaps(int obj)
{
	unsigned int i;

	if ((*(unsigned char*) (obj + 0x211) & 4) == 0) {
		return;
	}
	i = 0;
	if (*(unsigned int*) &d3_FlaggedObjectCount > 0) {
		do {
			d3_UpdateNodeShadowMap(obj, *(int*) (((int) d3_FlaggedObjects) + i * 4), d3_CurrentFloor);
			i++;
		} while (i < *(unsigned int*) &d3_FlaggedObjectCount);
	}
}

#endif

#if !defined(REBREW_GOLD)
/* Patch layout: 0x00 texture, 0x04 diffuse, 0x08 entity, 0x10 base,
 * 0x14 stride, 0x18 step, 0x2c scale, 0x3c offset, 0x4c..0x5c quad corners,
 * 0x60..0x6c cell rectangle, 0x80 vertex buffer, 0x84 index buffer,
 * 0x88/0x8c buffer capacities, 0x90/0x94 written counts, 0x98 skip flag.
 * The byte return matches the original: only al is defined on the 0 path. */
/* ADDRESS: GOLDTL 0x00457630 */
/* ADDRESS: GOLDDETL 0x0044cdf0 */
char d3_SubmitShadowPatch(void* obj, void* map)
{
	char* s;
	void* vb;
	void* ib;
	void* verts;
	void* idxs;
	int x0;
	int z0;
	int x1;
	int z1;
	float u0;
	float texV;
	float du;
	float dv;
	float q;
	float scale;
	float n;
	int w;
	int h;
	int rect[4];
	GOLDTL_TileUv uv;
	unsigned char c[4];
	unsigned long color;
	GOLDTL_BufferVtbl* ops;
	GOLDTL_DeviceVtbl* device;
	unsigned char* entity;
	int count;

	s = (char*) obj;
	verts = 0;
	idxs = 0;
	if (map != 0 && ((D3_SHADOW_PATCH*) s)->f18 == 0 && ((D3_SHADOW_PATCH*) s)->f98 == 0) {
		return 0;
	}
	entity = ((D3_SHADOW_PATCH*) s)->f8;

	if (d3_ShadowFormatHasAlpha == 0) {
		scale = *(float*) (entity + 0x94);
		scale = scale * 0.5f;
		scale = scale * 0.003921569f;
		c[2] = (unsigned char) (int) ((255.0f - *(float*) (entity + 0x5c)) * scale);
		c[1] = (unsigned char) (int) ((255.0f - *(float*) (entity + 0x60)) * scale);
		c[0] = (unsigned char) (int) ((255.0f - *(float*) (entity + 0x64)) * scale);
		c[3] = 0xff;
	}
	else {
		c[2] = (unsigned char) (int) *(float*) (entity + 0x5c);
		c[1] = (unsigned char) (int) *(float*) (entity + 0x60);
		c[0] = (unsigned char) (int) *(float*) (entity + 0x64);
		scale = *(float*) (entity + 0x94);
		c[3] = (unsigned char) (int) (scale * 0.5f);
	}
	color = *(unsigned long*) c;
	((D3_SHADOW_PATCH*) s)->vertex_count.s32 = 0;
	((D3_SHADOW_PATCH*) s)->packed_color = color;
	((D3_SHADOW_PATCH*) s)->triangle_count.s32 = 0;

	if (d3_ShadowRenderEnabled != 0 && ((D3_SHADOW_PATCH*) s)->f10 != 0 && ((D3_SHADOW_PATCH*) s)->f14 != 0 &&
		((D3_SHADOW_PATCH*) s)->f98 == 0) {
		if (!(((D3_SHADOW_PATCH*) s)->grid_x0 < ((D3_SHADOW_PATCH*) s)->f14 && ((D3_SHADOW_PATCH*) s)->grid_x1 >= 0 &&
			  ((D3_SHADOW_PATCH*) s)->grid_z0 < ((D3_SHADOW_PATCH*) s)->f14 && ((D3_SHADOW_PATCH*) s)->grid_z1 >= 0 &&
			  ((D3_SHADOW_PATCH*) s)->grid_x1 - ((D3_SHADOW_PATCH*) s)->grid_x0 > 0 &&
			  ((D3_SHADOW_PATCH*) s)->grid_z1 - ((D3_SHADOW_PATCH*) s)->grid_z0 > 0)) {
			return 0;
		}
		x0 = ((D3_SHADOW_PATCH*) s)->grid_x0;
		x1 = ((D3_SHADOW_PATCH*) s)->grid_x1;
		z0 = ((D3_SHADOW_PATCH*) s)->grid_z0;
		z1 = ((D3_SHADOW_PATCH*) s)->grid_z1;
		q = 0.5f / (float) (unsigned long) *(int*) (((D3_SHADOW_PATCH*) s)->f0 + 0x64);
		u0 = q;
		texV = 1.0f - q;
		n = 1.0f - (q + q);
		du = n / (float) (x1 - x0);
		dv = -(n / (float) (z1 - z0));

		if (x0 < 0) {
			u0 = (float) (0 - x0) / (float) (x1 - x0);
			x0 = 0;
		}
		if (x1 >= ((D3_SHADOW_PATCH*) s)->f14) {
			x1 = ((D3_SHADOW_PATCH*) s)->f14 - 1;
		}
		if (z0 < 0) {
			texV = (float) z0 / (float) (z1 - z0);
			z0 = 0;
		}
		if (z1 >= ((D3_SHADOW_PATCH*) s)->f14) {
			z1 = ((D3_SHADOW_PATCH*) s)->f14 - 1;
		}
		w = x1 - x0;
		h = z1 - z0;

		ib = ((D3_SHADOW_PATCH*) s)->index_buffer;
		if (ib != 0 && (((D3_SHADOW_PATCH*) s)->vertex_capacity < (h + 1) * (w + 1) ||
						((D3_SHADOW_PATCH*) s)->triangle_capacity < h * w * 2)) {
			d3_LastReleaseRefCount = (*(GOLDTL_BufferVtbl**) ib)->Release(ib);
			((D3_SHADOW_PATCH*) s)->index_buffer = 0;
			vb = ((D3_SHADOW_PATCH*) s)->vertex_buffer;
			d3_LastReleaseRefCount = (*(GOLDTL_BufferVtbl**) vb)->Release(vb);
			((D3_SHADOW_PATCH*) s)->vertex_buffer = 0;
		}
		if (((D3_SHADOW_PATCH*) s)->index_buffer == 0) {
			count = (h + 1) * (w + 1);
			((D3_SHADOW_PATCH*) s)->vertex_capacity = count;
			((D3_SHADOW_PATCH*) s)->triangle_capacity = h * w * 2;
			device = *(GOLDTL_DeviceVtbl**) d3_Direct3DDevice8;
			device->CreateVertexBuffer(
				d3_Direct3DDevice8,
				(unsigned long) count * 0x18,
				0x208,
				0x142,
				0,
				(void**) (s + 0x80)
			);
			device = *(GOLDTL_DeviceVtbl**) d3_Direct3DDevice8;
			device->CreateIndexBuffer(
				d3_Direct3DDevice8,
				(unsigned long) ((D3_SHADOW_PATCH*) s)->triangle_capacity * 6,
				0x208,
				0x65,
				0,
				(void**) (s + 0x84)
			);
		}
		ib = ((D3_SHADOW_PATCH*) s)->index_buffer;
		if (ib != 0) {
			((D3_SHADOW_PATCH*) s)->vertex_count.s32 = (w + 1) * (h + 1);
			uv.u = u0;
			uv.du = du;
			uv.v = texV;
			rect[0] = x0;
			uv.dv = dv;
			rect[1] = x1;
			rect[2] = z0;
			rect[3] = z1;
			if (map != 0) {
				((D3_SHADOW_PATCH*) s)->triangle_count.s32 = (int) d3_BuildShadowPatchFromMap(
					((D3_SHADOW_PATCH*) s)->vertex_buffer,
					ib,
					map,
					((D3_SHADOW_PATCH*) s)->f18,
					rect,
					&uv,
					color
				);
			}
			else {
				((D3_SHADOW_PATCH*) s)->triangle_count.s32 = d3_BuildShadowPatchFromHeightGrid(
					((D3_SHADOW_PATCH*) s)->vertex_buffer,
					ib,
					rect,
					((D3_SHADOW_PATCH*) s)->f14,
					((D3_SHADOW_PATCH*) s)->f10,
					(float*) (s + 0x3c),
					(float*) (s + 0x2c),
					&uv,
					color
				);
			}
		}
		return ((D3_SHADOW_PATCH*) s)->triangle_count.s32 > 0;
	}

	ib = ((D3_SHADOW_PATCH*) s)->index_buffer;
	if (ib != 0 && (((D3_SHADOW_PATCH*) s)->vertex_capacity < 4 || ((D3_SHADOW_PATCH*) s)->triangle_capacity < 2)) {
		d3_LastReleaseRefCount = (*(GOLDTL_BufferVtbl**) ib)->Release(ib);
		((D3_SHADOW_PATCH*) s)->index_buffer = 0;
		vb = ((D3_SHADOW_PATCH*) s)->vertex_buffer;
		d3_LastReleaseRefCount = (*(GOLDTL_BufferVtbl**) vb)->Release(vb);
		((D3_SHADOW_PATCH*) s)->vertex_buffer = 0;
	}
	if (((D3_SHADOW_PATCH*) s)->index_buffer == 0) {
		((D3_SHADOW_PATCH*) s)->vertex_capacity = 4;
		((D3_SHADOW_PATCH*) s)->triangle_capacity = 2;
		device = *(GOLDTL_DeviceVtbl**) d3_Direct3DDevice8;
		device->CreateVertexBuffer(d3_Direct3DDevice8, 0x60, 0x208, 0x142, 0, (void**) (s + 0x80));
		device = *(GOLDTL_DeviceVtbl**) d3_Direct3DDevice8;
		device->CreateIndexBuffer(
			d3_Direct3DDevice8,
			(unsigned long) ((D3_SHADOW_PATCH*) s)->triangle_capacity * 6,
			0x208,
			0x65,
			0,
			(void**) (s + 0x84)
		);
	}
	vb = ((D3_SHADOW_PATCH*) s)->vertex_buffer;
	((D3_SHADOW_PATCH*) s)->vertex_count.s32 = 4;
	((D3_SHADOW_PATCH*) s)->triangle_count.s32 = 2;
	ops = *(GOLDTL_BufferVtbl**) vb;
	ops->Lock(vb, 0, 0x60, &verts, 0x2000);
	ib = ((D3_SHADOW_PATCH*) s)->index_buffer;
	ops = *(GOLDTL_BufferVtbl**) ib;
	ops->Lock(ib, 0, ((D3_SHADOW_PATCH*) s)->triangle_count.s32 * 6, &idxs, 0x2000);

	((GOLDTL_TerrainVertex*) verts)[0].x = ((D3_SHADOW_PATCH*) s)->quad_x0;
	((GOLDTL_TerrainVertex*) verts)[0].y = ((D3_SHADOW_PATCH*) s)->quad_y;
	((GOLDTL_TerrainVertex*) verts)[0].z = ((D3_SHADOW_PATCH*) s)->quad_z0;
	((GOLDTL_TerrainVertex*) verts)[0].diffuse = color;
	((GOLDTL_TerrainVertex*) verts)[0].u = 0.0f;
	((GOLDTL_TerrainVertex*) verts)[0].v = 1.0f;
	((GOLDTL_TerrainVertex*) verts)[1].x = ((D3_SHADOW_PATCH*) s)->quad_x1;
	((GOLDTL_TerrainVertex*) verts)[1].y = ((D3_SHADOW_PATCH*) s)->quad_y;
	((GOLDTL_TerrainVertex*) verts)[1].z = ((D3_SHADOW_PATCH*) s)->quad_z0;
	((GOLDTL_TerrainVertex*) verts)[1].diffuse = color;
	((GOLDTL_TerrainVertex*) verts)[1].u = 1.0f;
	((GOLDTL_TerrainVertex*) verts)[1].v = 1.0f;
	((GOLDTL_TerrainVertex*) verts)[2].x = ((D3_SHADOW_PATCH*) s)->quad_x0;
	((GOLDTL_TerrainVertex*) verts)[2].y = ((D3_SHADOW_PATCH*) s)->quad_y;
	((GOLDTL_TerrainVertex*) verts)[2].z = ((D3_SHADOW_PATCH*) s)->quad_z1;
	((GOLDTL_TerrainVertex*) verts)[2].diffuse = color;
	((GOLDTL_TerrainVertex*) verts)[2].u = 0.0f;
	((GOLDTL_TerrainVertex*) verts)[2].v = 0.0f;
	((GOLDTL_TerrainVertex*) verts)[3].x = ((D3_SHADOW_PATCH*) s)->quad_x1;
	((GOLDTL_TerrainVertex*) verts)[3].y = ((D3_SHADOW_PATCH*) s)->quad_y;
	((GOLDTL_TerrainVertex*) verts)[3].z = ((D3_SHADOW_PATCH*) s)->quad_z1;
	((GOLDTL_TerrainVertex*) verts)[3].diffuse = color;
	((GOLDTL_TerrainVertex*) verts)[3].u = 1.0f;
	((GOLDTL_TerrainVertex*) verts)[3].v = 0.0f;

	((unsigned short*) idxs)[0] = 0;
	((unsigned short*) idxs)[1] = 1;
	((unsigned short*) idxs)[2] = 2;
	((unsigned short*) idxs)[3] = 1;
	((unsigned short*) idxs)[4] = 3;
	((unsigned short*) idxs)[5] = 2;

	if (verts != 0) {
		vb = ((D3_SHADOW_PATCH*) s)->vertex_buffer;
		ops = *(GOLDTL_BufferVtbl**) vb;
		ops->Unlock(vb);
	}
	if (idxs != 0) {
		ib = ((D3_SHADOW_PATCH*) s)->index_buffer;
		ops = *(GOLDTL_BufferVtbl**) ib;
		ops->Unlock(ib);
	}
	return ((D3_SHADOW_PATCH*) s)->triangle_count.s32 > 0;
}

/* ADDRESS: GOLDTL 0x00457c10 */
/* ADDRESS: GOLDDETL 0x0044d3d0 */
int d3_BuildShadowPatchFromMap(
	void* vb,
	void* ib,
	void* mapArg,
	int step,
	int* rect,
	void* uvArg,
	unsigned long diffuse
)
{
	GOLDTL_TileMap* map = (GOLDTL_TileMap*) mapArg;
	GOLDTL_TileUv* uv = (GOLDTL_TileUv*) uvArg;
	float hf;
	float u2;
	float u;
	float base_z;
	float base_x;
	float p[4];
	float scale[4];
	float fs;
	unsigned char* tile;
	int wp;
	int i;
	int y;
	int x;
	int h;
	int w;
	int count;
	void* idxs;
	GOLDTL_TerrainVertex* verts;
	GOLDTL_BufferVtbl_d3_BuildShadowPatchFromMap* ops;

	w = (rect[1] - rect[0]) / step;
	h = (rect[3] - rect[2]) / step;
	verts = 0;
	idxs = 0;
	count = 0;
	wp = w + 1;
	ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromMap**) vb;
	ops->Lock(vb, 0, (h + 1) * wp * 0x18, (void**) &verts, 0x2000);
	ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromMap**) ib;
	ops->Lock(ib, 0, h * w * 0xc, &idxs, 0x2000);
	if (verts != 0 && idxs != 0) {
		fs = step;
		scale[0] = map->cell_x * fs;
		scale[1] = map->height_scale;
		scale[2] = map->cell_z * fs;
		uv->du = uv->du * fs;
		uv->dv = uv->dv * fs;
		p[0] = (float) rect[0] * scale[0] + map->base_x;
		p[1] = map->base_y + 0.5f;
		base_z = (float) rect[2] * scale[2] + map->base_z;
		u2 = uv->v;
		y = rect[2];
		while (y <= rect[3]) {
			x = rect[0];
			base_x = p[0];
			u = uv->u;
			while (x <= rect[1]) {
				hf = (float) map->cells[map->stride * y + x];
				verts->x = base_x;
				verts->y = hf * scale[1] + p[1];
				verts->z = base_z;
				verts->diffuse = diffuse;
				verts->u = u;
				verts->v = u2;
				verts++;
				base_x += scale[0];
				u += uv->du;
				x += step;
			}
			base_z += scale[2];
			u2 += uv->dv;
			y += step;
		}
		ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromMap**) vb;
		ops->Unlock(vb);
		verts = 0;
		tile = map->rows[step >> 1] + (rect[2] / step * map->stride) / step;
		tile += rect[0] / step;
		i = 0;
		while (i < h) {
			wp = w + 1;
			x = 0;
			while (x < w) {
				if (tile[x] & 0x80) {
					((unsigned short*) idxs)[0] = i * wp + x;
					((unsigned short*) idxs)[1] = i * wp + x + 1;
					((unsigned short*) idxs)[2] = (i + 1) * wp + x;
					((unsigned short*) idxs)[3] = (i + 1) * wp + x;
					((unsigned short*) idxs)[4] = i * wp + x + 1;
					((unsigned short*) idxs)[5] = (i + 1) * wp + x + 1;
					idxs = (char*) idxs + 0xc;
					count += 2;
				}
				else {
					((unsigned short*) idxs)[0] = (i + 1) * wp + x;
					((unsigned short*) idxs)[1] = i * wp + x;
					((unsigned short*) idxs)[2] = (i + 1) * wp + x + 1;
					((unsigned short*) idxs)[3] = (i + 1) * wp + x + 1;
					((unsigned short*) idxs)[4] = i * wp + x;
					((unsigned short*) idxs)[5] = i * wp + x + 1;
					idxs = (char*) idxs + 0xc;
					count += 2;
				}
				x++;
			}
			tile += map->stride / step;
			i++;
		}
		ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromMap**) ib;
		ops->Unlock(ib);
		idxs = 0;
	}
	if (verts != 0) {
		ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromMap**) vb;
		ops->Unlock(vb);
	}
	if (idxs != 0) {
		ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromMap**) ib;
		ops->Unlock(ib);
	}
	return count;
}

/* ADDRESS: GOLDTL 0x00457f40 */
/* ADDRESS: GOLDDETL 0x0044d700 */
int d3_BuildShadowPatchFromHeightGrid(
	void* vb,
	void* ib,
	int* rect,
	int stride,
	int base,
	float* offset,
	float* scale,
	GOLDTL_TileUv* uv,
	unsigned long diffuse
)
{
	GOLDTL_BufferVtbl_d3_BuildShadowPatchFromHeightGrid* ops;

	void* verts;
	void* idxs;
	int count;
	int w;
	int h;
	int x;
	int y;
	int i;
	int j;
	int height;
	int h0;
	int h1;
	int h2;
	int h3;
	int th;
	int wp;
	int hp;
	float p[4];
	float fz;
	float sx;
	float su;
	float u2;
	float sz;
	float sv;
	float hf;
	int vbytes;
	int ibytes;

	w = rect[1] - rect[0];
	h = rect[3] - rect[2];
	verts = 0;
	idxs = 0;
	count = 0;
	wp = w + 1;
	hp = h + 1;
	vbytes = hp * wp * 0x18;
	ibytes = h * w * 0xc;
	ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromHeightGrid**) vb;
	ops->Lock(vb, 0, vbytes, &verts, 0x2000);
	ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromHeightGrid**) ib;
	ops->Lock(ib, 0, ibytes, &idxs, 0x2000);
	if (verts == 0) {
		goto cleanup;
	}
	if (idxs == 0) {
		goto cleanup;
	}

	p[0] = (float) rect[0] * scale[0] + offset[0];
	p[1] = (d3_WBufferEnabled ? 2.5f : 1.5f) + offset[1];
	fz = (float) rect[2] * scale[2] + offset[2];
	u2 = uv->v;
	sz = fz;
	sv = uv->v;
	y = rect[2];

	while (y <= rect[3]) {
		x = rect[0];
		sx = p[0];
		su = uv->u;
		while (x <= rect[1]) {
			height = *(unsigned char*) (base + y * stride + x);
			hf = (float) height;
			((GOLDTL_TerrainVertex*) verts)->x = sx;
			((GOLDTL_TerrainVertex*) verts)->y = hf * scale[1] + p[1];
			((GOLDTL_TerrainVertex*) verts)->z = sz;
			((GOLDTL_TerrainVertex*) verts)->diffuse = diffuse;
			((GOLDTL_TerrainVertex*) verts)->u = su;
			((GOLDTL_TerrainVertex*) verts)->v = sv;
			verts = (GOLDTL_TerrainVertex*) verts + 1;
			sx += scale[0];
			su += uv->du;
			x++;
		}
		fz += scale[2];
		sz += scale[2];
		u2 += uv->dv;
		sv += uv->dv;
		y++;
	}

	ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromHeightGrid**) vb;
	ops->Unlock(vb);
	verts = 0;
	th = (25.0f / scale[1]);

	i = 0;
	while (i < h) {
		j = 0;
		if (w > 0) {
			do {
				h0 = *(unsigned char*) (base + (rect[2] + i) * stride + rect[0] + j);
				h1 = *(unsigned char*) (base + (rect[2] + i) * stride + rect[0] + j + 1);
				h2 = *(unsigned char*) (base + (rect[2] + i + 1) * stride + rect[0] + j);
				if (abs(h0 - h1) <= th && abs(h0 - h2) <= th && abs(h1 - h2) <= th) {
					((unsigned short*) idxs)[0] = (i * wp + j);
					((unsigned short*) idxs)[1] = (i * wp + j + 1);
					((unsigned short*) idxs)[2] = ((i + 1) * wp + j);
					idxs = (char*) idxs + 6;
					count++;
				}
				h3 = *(unsigned char*) (base + (rect[2] + i + 1) * stride + rect[0] + j + 1);
				if (abs(h3 - h1) <= th && abs(h3 - h2) <= th && abs(h1 - h2) <= th) {
					((unsigned short*) idxs)[0] = (i * wp + j + 1);
					((unsigned short*) idxs)[1] = ((i + 1) * wp + j + 1);
					((unsigned short*) idxs)[2] = ((i + 1) * wp + j);
					idxs = (char*) idxs + 6;
					count++;
				}
				j++;
			} while (j < w);
		}
		i++;
	}

	ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromHeightGrid**) ib;
	ops->Unlock(ib);
	idxs = 0;
cleanup:
	if (verts != 0) {
		ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromHeightGrid**) vb;
		ops->Unlock(vb);
	}
	if (idxs != 0) {
		ops = *(GOLDTL_BufferVtbl_d3_BuildShadowPatchFromHeightGrid**) ib;
		ops->Unlock(ib);
	}
done:
	return count;
}

/* ADDRESS: GOLDTL 0x004582d0 */
/* ADDRESS: GOLDDETL 0x0044da90 */
void d3_RenderProjectedShadow(
	char* object,
	char* subObj,
	char* renderObj,
	D3_FLOOR_TL* map,
	float* va,
	float* vb,
	char* node,
	int* rec,
	float height
)
{
	float minx;
	float maxx;
	float minz;
	float maxz;
	int idx;
	float size;
	float d[4];
	float light[4];
	char* tex;
	float point[3];
	float normal[3];
	int vp[6];
	float plane[4];
	float m[16];
	float t[16];
	float* v;
	float k;
	int i;
	int x;
	int z;
	int x0;
	int x1;
	int z0;
	int z1;
	int w;
	int top;
	int mask;
	void* mesh;
	unsigned int n;

	tex = (char*) rec[0];
	rec[7] = *(int*) &va[0];
	rec[8] = *(int*) &va[1];
	rec[9] = *(int*) &va[2];
	minz = 1.0e10f;
	minx = 1.0e10f;
	maxz = -1.0e10f;
	maxx = -1.0e10f;
	if (*(unsigned char*) &rec[0x26] != 0) {
		d3_TransformPoint(object, (float*) (object + 0x4c), d);
		height = height + 5.0f;
		minx = d[0] - 16.0f;
		maxx = d[0] + 16.0f;
		minz = d[2] - 16.0f;
		maxz = d[2] + 16.0f;
	}
	else {
		v =
			((float* (*)(char*, char*, char*) ) *
			 (void**) (*(char**) (subObj + 0x318) +
					   0x1f0))(object, subObj, ((D3_OBJECT_VIEW_TL*) object)->zeichendaten.p + 8);
		for (i = 8; i != 0; i--) {
			float pz;

			if (((D3_OBJECT_VIEW_TL*) node)->zusatz_flag.u8 & 4) {
				k = -((v[1] - height) / va[1]);
				v[0] = k * va[0] + v[0];
				v[1] = k * va[1] + v[1];
				v[2] = k * va[2] + v[2];
			}
			else {
				d[0] = vb[0] - v[0];
				d[1] = vb[1] - v[1];
				d[2] = vb[2] - v[2];
				k = -((vb[1] - height) / d[1]);
				v[0] = d[0] * k + vb[0];
				v[1] = d[1] * k + vb[1];
				v[2] = k * d[2] + vb[2];
			}
			if (!(v[2] > minz)) {
				pz = v[2];
				minz = pz;
			}
			if (!(v[2] < maxz)) {
				pz = v[2];
				maxz = pz;
			}
			if (!(minx < v[0])) {
				minx = v[0];
			}
			if (!(maxx > v[0])) {
				maxx = v[0];
			}
			v += 0x14;
		}
	}
	if (fabs(maxx) > 16384.0 || fabs(minx) > 16384.0 || fabs(maxz) > 16384.0 || fabs(minz) > 16384.0 ||
		fabs(maxx - minx) > 16384.0 || fabs(maxz - minz) > 16384.0) {
		return;
	}
	rec[0x1c] = -1;
	rec[4] = 0;
	rec[5] = 0;
	if (d3_ShadowRenderEnabled != 0) {
		if (map != 0 && *(unsigned char*) &rec[0x26] == 0) {
			rec[0x18] = ((minx - map->floorOriginX.f32) / map->cellXAxisX.f32);
			rec[0x19] = ((maxx - map->floorOriginX.f32) / map->cellXAxisX.f32 + 1.0);
			rec[0x1a] = ((maxz - map->floorOriginZ.f32) / map->cellYAxisZ.f32);
			rec[0x1b] = ((minz - map->floorOriginZ.f32) / map->cellYAxisZ.f32 + 1.0);
			w = map->heightGridSide;
			if (rec[0x18] < w && rec[0x19] > 0 && rec[0x1a] < w && rec[0x1b] > 0) {
				mask = 0;
				x0 = rec[0x18] < 0 ? 0 : rec[0x18];
				x1 = w - 1 < rec[0x19] ? w - 1 : rec[0x19];
				z0 = rec[0x1a] < 0 ? 0 : rec[0x1a];
				z1 = w - 1 < rec[0x1b] ? w - 1 : rec[0x1b];
				rec[0x1d] = x0 / map->floorCellSpan;
				rec[0x1f] = x1 / map->floorCellSpan;
				rec[0x1c] = z0 / map->floorCellSpan;
				rec[0x1e] = z1 / map->floorCellSpan;
				for (z = rec[0x1c]; z <= rec[0x1e]; z++) {
					for (x = rec[0x1d]; x <= rec[0x1f]; x++) {
						top = *(unsigned char*) (((char*) map) + (x + z * 8) * 500 + 0x28e);
						if (mask <= top) {
							mask = top;
						}
					}
				}
				rec[6] = mask;
				if (mask > 1) {
					int keep;

					keep = ~(mask - 1);
					rec[0x18] = rec[0x18] & ~(mask - 1);
					rec[0x19] = (rec[0x19] & ((unsigned int) mask - 1)) ? (rec[0x19] + mask) & keep : rec[0x19];
					rec[0x1a] = rec[0x1a] & keep;
					rec[0x1b] = (rec[0x1b] & ((unsigned int) mask - 1)) ? (rec[0x1b] + mask) & keep : rec[0x1b];
				}
				rec[4] = map->heightMap.s32;
				rec[5] = map->heightGridSide - 1;
				rec[0xb] = map->cellXAxisX.s32;
				rec[0xc] = map->cellZAxisY.s32;
				rec[0xd] = map->cellYAxisZ.s32;
				rec[0xf] = map->floorOriginX.s32;
				rec[0x10] = map->floorOriginY.s32;
				rec[0x11] = map->floorOriginZ.s32;
				minx = (float) rec[0x18] * map->cellXAxisX.f32 + map->floorOriginX.f32;
				maxx = (float) rec[0x19] * map->cellXAxisX.f32 + map->floorOriginX.f32;
				minz = (float) rec[0x1a] * map->cellYAxisZ.f32 + map->floorOriginZ.f32;
				maxz = (float) rec[0x1b] * map->cellYAxisZ.f32 + map->floorOriginZ.f32;
			}
		}
		else if (((float*) d3_InteriorSupermap) != 0 && *(unsigned char*) &rec[0x26] == 0) {
			rec[0x18] = ((minx - ((float*) d3_InteriorSupermap)[0]) / ((float*) d3_InteriorSupermap)[4]);
			rec[0x19] = ((maxx - ((float*) d3_InteriorSupermap)[0]) / ((float*) d3_InteriorSupermap)[4] + 1.0);
			rec[0x1a] = ((maxz - ((float*) d3_InteriorSupermap)[2]) / ((float*) d3_InteriorSupermap)[6]);
			rec[0x1b] = ((minz - ((float*) d3_InteriorSupermap)[2]) / ((float*) d3_InteriorSupermap)[6] + 1.0);
			if (rec[0x18] < *(int*) &((float*) d3_InteriorSupermap)[8] && rec[0x19] > 0 &&
				rec[0x1a] < *(int*) &((float*) d3_InteriorSupermap)[8] && rec[0x1b] > 0) {
				rec[4] = *(int*) &((float*) d3_InteriorSupermap)[10];
				rec[5] = *(int*) &((float*) d3_InteriorSupermap)[8];
				rec[0xb] = *(int*) &((float*) d3_InteriorSupermap)[4];
				rec[0xc] = *(int*) &((float*) d3_InteriorSupermap)[5];
				rec[0xd] = *(int*) &((float*) d3_InteriorSupermap)[6];
				rec[0xf] = *(int*) &((float*) d3_InteriorSupermap)[0];
				rec[0x10] = *(int*) &((float*) d3_InteriorSupermap)[1];
				rec[0x11] = *(int*) &((float*) d3_InteriorSupermap)[2];
				minx = (float) rec[0x18] * ((float*) d3_InteriorSupermap)[4] + ((float*) d3_InteriorSupermap)[0];
				maxx = (float) rec[0x19] * ((float*) d3_InteriorSupermap)[4] + ((float*) d3_InteriorSupermap)[0];
				minz = (float) rec[0x1a] * ((float*) d3_InteriorSupermap)[6] + ((float*) d3_InteriorSupermap)[2];
				maxz = (float) rec[0x1b] * ((float*) d3_InteriorSupermap)[6] + ((float*) d3_InteriorSupermap)[2];
			}
		}
	}
	*(float*) &rec[0x13] = minx;
	*(float*) &rec[0x14] = maxx;
	*(float*) &rec[0x15] = minz;
	*(float*) &rec[0x16] = maxz;
	*(float*) &rec[0x17] = height;
	if (*(unsigned char*) &rec[0x26] != 0) {
		return;
	}
	{
		void* surf;

		size = *(unsigned int*) ((char*) rec[0] + 0x64);
		point[0] = 0.0f;
		point[1] = height;
		point[2] = 0.0f;
		normal[0] = 0.0f;
		normal[1] = 1.0f;
		normal[2] = 0.0f;
		D3DXPlaneFromPointNormal(plane, point, normal);
		if (((D3_OBJECT_VIEW_TL*) node)->zusatz_flag.u8 & 4) {
			light[0] = -va[0];
			light[1] = -va[1];
			light[2] = -va[2];
			light[3] = 0.0f;
		}
		else {
			light[3] = 1.0f;
			light[0] = vb[0];
			light[1] = vb[1];
			light[2] = vb[2];
		}
		D3DXMatrixShadow(m, light, plane);
		D3DXMatrixMultiply(m, (float*) (((D3_OBJECT_VIEW_TL*) object)->zeichendaten.p + 8), m);
		D3DXMatrixTranslation(t, 0.0f, -height - 1.0f, 0.0f);
		D3DXMatrixMultiply(m, m, t);
		D3DXMatrixRotationX(t, -1.5707964f);
		D3DXMatrixMultiply(m, m, t);
		vp[2] = size;
		vp[3] = vp[2];
		*(float*) &vp[4] = 0.0f;
		*(float*) &vp[5] = 1.0f;
		vp[1] = 0;
		vp[0] = 0;
		(*(int(__stdcall**)(void*, int, void**))(**(char***) ((char*) rec[0] + 0x50) + 0x3c))(
			*(void**) ((char*) rec[0] + 0x50),
			0,
			&surf
		);
		idx = 0;
		n = d3_ShadowTextureSize;
		while (n != *(unsigned int*) ((char*) rec[0] + 0x64)) {
			n += n;
			idx++;
		}
		if ((*(int(__stdcall**)(void*, void*, int*))((char*) *d3_ShadowRenderToSurfaces[idx] + 0x14))(
				d3_ShadowRenderToSurfaces[idx],
				surf,
				vp
			) >= 0) {
			(*(int(__stdcall**)(void*, int, float*))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x94))(
				d3_Direct3DDevice8,
				0x100,
				m
			);
			D3DXMatrixOrthoOffCenterLH(t, minx, maxx, minz, maxz, 0.5f, 1.5f);
			(*(int(__stdcall**)(void*, int, float*))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x94))(
				d3_Direct3DDevice8,
				3,
				t
			);
			(*(int(__stdcall**)(void*, int, void*, int, int, float, int))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x90))(
				d3_Direct3DDevice8,
				0,
				0,
				1,
				0,
				1.0f,
				0
			);
			mesh = d3_GetObjectMesh(renderObj, 0);
			for (i = 0; i < *(unsigned int*) (*(char**) (renderObj + 0x318) + 0x1e4); i++) {
				(*(int(__stdcall**)(void*, unsigned int))(*(char**) mesh + 0xc))(mesh, i);
			}
			(*(int(__stdcall**)(void*))((char*) *d3_ShadowRenderToSurfaces[idx] + 0x18))(
				d3_ShadowRenderToSurfaces[idx]
			);
		}
		d3_LastReleaseRefCount = (*(unsigned long(__stdcall**)(void*))(*(char**) surf + 8))(surf);
		surf = 0;
		if (*(unsigned char*) ((char*) rec[3] + 0x10) != 0) {
			d3_FilterTextureMipMaps(*(int*) (tex + 0x50));
		}
	}
}

/* ADDRESS: GOLDTL 0x00458bf0 */
/* ADDRESS: GOLDDETL 0x0044e3b0 */
void d3_RenderShadowPatches(Ent* n)
{
	Mat m;
	Ent* e;

	D3DXMatrixTranslation(&m, -n->x, -n->y, -n->z);
	D3DXMatrixMultiply(&m, &m, &n->world);
	((Device*) d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 0x100, &m);
	((Device*) d3_Direct3DDevice8)->vtbl->SetVertexShader((d3_Direct3DDevice8), 0x142);
	((void (*)(int, int, int, int, int)) d3_SetRenderMaterialState)(0x7f, 0, 0, 1, 0);
	if (!(*(char*) &d3_ShadowFormatHasAlpha)) {
		((Device*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x13, 1);
		((Device*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x14, 4);
	}
	for (e = ((Ent*) d3_VisibleObjectListHead); e != 0; e = e->next) {
		if (e->flags & 0x80) {
			d3_DrawObjectShadowPatches(e);
		}
	}
	for (e = ((Ent*) d3_CulledObjectListHead); e != 0; e = e->next) {
		if (e->flags & 0x80) {
			d3_DrawObjectShadowPatches(e);
		}
	}
	if (!(*(char*) &d3_ShadowFormatHasAlpha)) {
		((Device*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x13, 5);
		((Device*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x14, 6);
	}
}

/* ADDRESS: GOLDDETL 0x0044e4e0 */
void d3_DrawObjectShadowPatches(char* o)
{
	int i;
	char* e;

	for (i = 0; i < 4; i++) {
		e = *(char**) (o + 0x1ec) + i * 0x9c + 0x1384;
		if (((D3_SHADOW_PATCH*) e)->f0 != 0 && ((D3_SHADOW_PATCH*) e)->triangle_count.s32 > 0) {
			((D3_SHADOW_STREAM_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x14c / 4])(
				(d3_Direct3DDevice8),
				0,
				((D3_SHADOW_PATCH*) e)->vertex_buffer,
				0x18
			);
			((D3_SHADOW_INDICES_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x154 / 4])(
				(d3_Direct3DDevice8),
				((D3_SHADOW_PATCH*) e)->index_buffer,
				0
			);
			((D3_SHADOW_TEXTURE_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xf4 / 4])(
				(d3_Direct3DDevice8),
				0,
				*(void**) (((D3_SHADOW_PATCH*) e)->f0 + 0x50)
			);
			((D3_SHADOW_DRAW_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x11c / 4])(
				(d3_Direct3DDevice8),
				4,
				0,
				((D3_SHADOW_PATCH*) e)->vertex_count.u32,
				0,
				((D3_SHADOW_PATCH*) e)->triangle_count.u32
			);
			d3_RenderedVertexCount += ((D3_SHADOW_PATCH*) e)->vertex_count.s32;
			d3_RenderedFaceCount += ((D3_SHADOW_PATCH*) e)->triangle_count.s32;
		}
	}
}

/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")

/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")

/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")

/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")

#endif
