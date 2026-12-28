/* clang-format off */
#include "Develop/Units/d3/d3_anim.h"
#include "Units/d3/d3_storage.h"
#include "Develop/Units/d3/d3_building_anim_slot.h"
#include <string.h>
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_mesh.h"
#include <math.h>
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/client_input.h"
#include "Develop/Units/d3/d3_d3d.h"
#include <stdio.h>
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_d3_dialog.h"
#include "Develop/Units/d3/d3_d3d_device.h"
#include "Develop/Units/d3/d3_texture_formats.h"
#include "Develop/Units/dd_vesa/dd_device.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/vfs/vfs.h"
#include <stdlib.h>
#include <windows.h>
#include "Develop/Units/d3/d3_triangle_neighbors.h"
#include "Develop/Units/d3/object_kinds.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_draw_part.h"
#include "Develop/Units/d3/d3_object_view.h"
#include "Develop/Units/d3/d3_object_view.h"
#include "Develop/Units/d3/d3_scene_visit.h"
#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_sorted_triangles.h"
#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/Units/d3/scene_event_entry.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_floor_chunk.h"
#include "Develop/Units/d3/d3_floor_water.h"
#include "Develop/Units/d3/d3_floor_material.h"
#include "Develop/Units/d3/d3_floor_spec.h"
#include "Develop/Units/d3/d3_floor.h"
/* clang-format on */

/* --- d3_floor.c --- */

typedef struct D3_MESH_INTERFACE D3_MESH_INTERFACE;
long __stdcall D3DXCreateMeshFVF(int nfaces, int nverts, int opts, int fvf, void* dev, D3_MESH_INTERFACE** out);
float* __stdcall D3DXMatrixMultiply(float* out, const float* a, const float* b);

#if !defined(REBREW_GOLDDETL)
#include "Develop/Units/d3/d3_floor_chunk.h"
#endif

#if defined(REBREW_GOLD)
#ifdef __clang__
__inline static void _mm_empty(void)
{
	__asm emms
}
#else
#include <mmintrin.h>
#endif

extern int d3_CurrentTick;
extern unsigned int d3_FloorCacheCapacity;
extern int d3_FloorCacheSlots;

/* SIZE 0x44 */
typedef struct {
	void* texture;
	unsigned int last_used_tick;
	unsigned int extent;
	unsigned int checksum;
	char pad10[0x14];
	char patches[25];
	char pad3d[3];
	unsigned char f40;
	char pad41[3];
} FLOOR_TILE_SLOT;

/* Sets up a water face over the grid corners a, b and c. */
#define WATER_FACE(face, xa, ya, xb, yb, xc, yc, coords)                                                               \
	(face)->material = regions[index];                                                                                 \
	(face)->texture = 0;                                                                                               \
	(face)->v_scroll = 0.0f;                                                                                           \
	(face)->u_scroll = 0.0f;                                                                                           \
	(face)->flags = 0;                                                                                                 \
	(face)->f18 = 16.0f;                                                                                               \
	(face)->vertices[0] = (D3_FLOOR_VERTEX*) d3_FindMappedVertex((char*) chunk, xa, ya, (face)->material);             \
	(face)->vertices[1] = (D3_FLOOR_VERTEX*) d3_FindMappedVertex((char*) chunk, xb, yb, (face)->material);             \
	(face)->vertices[2] = (D3_FLOOR_VERTEX*) d3_FindMappedVertex((char*) chunk, xc, yc, (face)->material);             \
	(face)->uv = (coords)
#define TILE_BOUNDS_AT 0x13c
#define TILE_SIZE 0x64
#define D3_FLOOR_LIGHT_FLAG_OFFSET 0x211
#define D3_FLOOR_LIGHT_FLAG_MASK 0x10
#define d3_FindTextureVariant(index, frame) ((int) d3_FindTextureVariant((index), (char) (frame)))
#define FLOOR_TEXTURE_RECORD_SIZE 0x80
#define FLOOR_TEXTURE_INDEX(exp) ((exp) >> 7)
#define FLOOR_FRAME_COUNT(texture) (*(unsigned char*) ((texture) + 0x70))
#define FLOOR_RATE_FLAGS(texture) (*(unsigned char*) ((texture) + 0x72))
#define VEC_SCALE(out, scale, v)                                                                                       \
	(out)[0] = (scale) * (v)[0];                                                                                       \
	(out)[1] = (scale) * (v)[1];                                                                                       \
	(out)[2] = (scale) * (v)[2]
#define VEC_ADD(out, a, b)                                                                                             \
	{                                                                                                                  \
		float* out_ = (out);                                                                                           \
		const float* a_ = (a);                                                                                         \
		const float* b_ = (b);                                                                                         \
                                                                                                                       \
		out_[0] = a_[0] + b_[0];                                                                                       \
		out_[1] = a_[1] + b_[1];                                                                                       \
		out_[2] = a_[2] + b_[2];                                                                                       \
	}

/* Weights of the four source rows for one pixel. */
/* SIZE 0x04 */
typedef struct {
	unsigned char row[4];
} FLOOR_WEIGHTS;

typedef void (*BLIT_FN)(short*, int*, int**, unsigned int);

typedef struct D3_FLOOR_CACHE_SLOT {
	char* record;
	char pad4[0x3c];
	char flag;
} D3_FLOOR_CACHE_SLOT;

/* A fourth element pads each point to 16 bytes. */
typedef struct D3_ATLAS_POINT {
	float x;
	float y;
	float z;
	float w;
} D3_ATLAS_POINT;

typedef struct ColorKey {
	unsigned char c[4];
} ColorKey;
#else
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/Units/d3/d3_floor_cell.h"
#include "Develop/Units/d3/d3_texture.h"

#define TILE_BOUNDS_AT 0x28c
#define TILE_SIZE 0x1f4
/* Index of the grid point at row r and column c of cell x, y. */
#define POINT(r, c) ((y * floor->floorCellSpan + (r)) * floor->heightGridSide + x * floor->floorCellSpan + (c))
/* A texture coordinate moved by up to jitter in both directions. */
#define JITTERED(point, jitter) ((point) * floor->textureStep + (jitter) * (rand() * 3.051851e-5f) * 2 - (jitter))
/* Sets the texture coordinates of a grid point. Points on the edge of the cell keep their place. */
#define SET_TEXTURE_COORDS(r, c, on_u_edge, on_v_edge)                                                                 \
	u = (on_u_edge) ? 0 : floor->textureJitter;                                                                        \
	v = (on_v_edge) ? 0 : floor->textureJitter;                                                                        \
	floor->textureCoords[POINT(r, c)].u = JITTERED(x * floor->floorCellSpan + (c), u);                                 \
	floor->textureCoords[POINT(r, c)].v = JITTERED(y * floor->floorCellSpan + (r), v)
#define SET_TEXTURE_COORDS2(r, c, on_u_edge, on_v_edge)                                                                \
	u_jitter = (on_u_edge) ? 0 : floor->textureJitter;                                                                 \
	v_jitter = (on_v_edge) ? 0 : floor->textureJitter;                                                                 \
	floor->textureCoords[POINT(r, c)].u = JITTERED(x * floor->floorCellSpan + (c), u_jitter);                          \
	floor->textureCoords[POINT(r, c)].v = JITTERED(y * floor->floorCellSpan + (r), v_jitter)
#define D3_FLOOR_LIGHT_FLAG_OFFSET 0x215
#define D3_FLOOR_LIGHT_FLAG_MASK 4
#if defined(REBREW_GOLDDETL)
#define FLOOR_AXIS_YX d3_floor_Globals.d3_FloorCellAxisYX
#define FLOOR_AXIS_Z d3_floor_Globals.d3_FloorCellAxisZ
#define FLOOR_ORIGIN_X d3_floor_Globals.d3_FloorCellOriginX[0]
#define FLOOR_AXIS_XX d3_floor_Globals.d3_FloorCellAxisXX[0]
#else
#define FLOOR_AXIS_YX d3_FloorCellAxisYX
#define FLOOR_AXIS_Z d3_floor_Globals.d3_FloorCellAxisZ
#define FLOOR_ORIGIN_X d3_floor_Globals.d3_FloorCellOriginX
#define FLOOR_AXIS_XX d3_floor_Globals.d3_FloorCellAxisXX
#endif
/* Project one corner of the cell box. */
#define PROJECT_CORNER(out, xs, ys)                                                                                    \
	q.x = FLOOR_AXIS_XX * (xs);                                                                                        \
	q.x += FLOOR_ORIGIN_X;                                                                                             \
	q.y = (*(float*) ((char*) &FLOOR_AXIS_XX + 0x4)) * (xs);                                                           \
	q.y += (*(float*) ((char*) &FLOOR_ORIGIN_X + 0x4));                                                                \
	q.z = (*(float*) ((char*) &FLOOR_AXIS_XX + 0x8)) * (xs);                                                           \
	q.z += (*(float*) ((char*) &FLOOR_ORIGIN_X + 0x8));                                                                \
	t.x = FLOOR_AXIS_YX[0] * (ys) + q.x;                                                                               \
	t.y = FLOOR_AXIS_YX[1] * (ys) + q.y;                                                                               \
	t.z = FLOOR_AXIS_YX[2] * (ys) + q.z;                                                                               \
	(out)[0] = FLOOR_AXIS_Z[0] * z + t.x;                                                                              \
	(out)[1] = FLOOR_AXIS_Z[1] * z + t.y;                                                                              \
	(out)[2] = FLOOR_AXIS_Z[2] * z + t.z
#define FLOOR_FRAME_COUNT(texture) (((D3_TEXTURE_TL*) (texture))->animation_frame_count)
#define FLOOR_RATE_FLAGS(texture) (((D3_TEXTURE_TL*) (texture))->animation_rate_flags)
#define FLOOR_TEXTURE_RECORD_SIZE ((int) sizeof(D3_TEXTURE_TL))
#define FLOOR_TEXTURE_INDEX(exp) ((exp) / FLOOR_TEXTURE_RECORD_SIZE)
#endif

#if !defined(REBREW_GOLD)
typedef struct IUnk IUnk;

/* SIZE 0xc */
typedef struct IUnkVtbl {
	long(__stdcall* QueryInterface)(IUnk*, void*, void**);
	unsigned long(__stdcall* AddRef)(IUnk*);
	unsigned long(__stdcall* Release)(IUnk*);
} IUnkVtbl;

/* SIZE 0x4 */
struct IUnk {
	IUnkVtbl* v;
};

/* SIZE 0x34 */
typedef struct Sub {
	int head[4];
	IUnk* a;
	IUnk* b;
	int rest[7];
} Sub;

/* SIZE 0x1f4 */
typedef struct Cell {
	Sub sub[8];
	IUnk* main;
	char pad[0x14];
	char on;
	char pad2[0x3b];
} Cell;

#endif

/* SIZE 0x1 */
typedef struct State {
	unsigned char lo : 2;
	unsigned char st : 3;
	unsigned char hi : 3;
} State;

#if !defined(REBREW_GOLD)
typedef struct {
	int (*f0)(void);
	int (*f1)(void);
	int(__stdcall* release)(void*);
} D3_RENDER_CTX_VTBL;

typedef struct D3_WATER_RANGE_RECORD {
	int mappedRangeBase;
	int rangeId;
	int rangeStart;
	int rangeEnd;
	unsigned char rangeTag;
	char pad11[3];
} D3_WATER_RANGE_RECORD;

#endif
typedef union WATER_TEXTURE_STYLE {
	unsigned int value;
	unsigned char alpha;
} WATER_TEXTURE_STYLE;

#if !defined(REBREW_GOLD)
/* The fields of a texture this function reads. */
typedef struct WATER_TEXTURE {
	char pad00[0x58];
	unsigned int style;
} WATER_TEXTURE;

typedef struct WATER_DEVICE_VIEW WATER_DEVICE_VIEW;

typedef struct WATER_DEVICE_VTABLE {
	void* methods00[24];
	long(__stdcall* CreateIndexBuffer)(WATER_DEVICE_VIEW*, unsigned int, unsigned long, int, int, D3_INDEX_BUFFER**);
} WATER_DEVICE_VTABLE;

struct WATER_DEVICE_VIEW {
	WATER_DEVICE_VTABLE* vtbl;
};

#endif
/* The start of the floor record, the same in Gold and T&L. */
typedef struct {
	int size; /* 0x00: squares per side */
	int span; /* 0x04: squares per side of a tile */
	unsigned char pad08[4];
	int mask;                 /* 0x0c: size - 1 */
	unsigned char* heights;   /* 0x10 */
	unsigned char* textures;  /* 0x14 */
	unsigned char* water;     /* 0x18: water heights, or 0 */
	void* light;              /* 0x1c */
	void* offsets;            /* 0x20 */
	unsigned char* divide[3]; /* 0x24: one map per detail level */
} D3_FLOOR_HEAD;

typedef struct {
	unsigned char lowest;
	unsigned char highest;
	unsigned char pad02;
	unsigned char previous_step; /* name from the Gold chunk, role in T&L unconfirmed */
	unsigned char rest[TILE_SIZE - 4];
} D3_TILE_BOUNDS;

typedef struct LightIter {
	char* obj;
	char* item;
} LightIter;

typedef struct Scene {
	int width;
	int pad4;
	char pad8[0x14];
	unsigned char* data;
#if defined(REBREW_GOLD)
	char pad20[0x80]; /* Gold native 441757 reads the scale at +0xa0. */
#else
	char pad20[0x40];
#endif
	float f60;
} Scene;

#if defined(REBREW_GOLD)
/* The handler stores the first light it finds. */
typedef struct {
	D3_FLOOR_GOLD* floor;
	char* light;
} D3C_87_LIGHT_SEARCH;

#endif

#if !defined(REBREW_GOLD)
/* Vertex of the floor meshes. */
typedef struct {
	float x, y, z;
	unsigned int color;
	D3_TEXTURE_COORD texture;
} FLOOR_VERTEX;

/* The entries of the ID3DXMesh table that give access to the vertices. */
typedef struct {
	void* methods00[14];
	int(__stdcall* LockVertexBuffer)(D3_X_MESH*, unsigned int, FLOOR_VERTEX**); /* 0x38 */
	int(__stdcall* UnlockVertexBuffer)(D3_X_MESH*);                             /* 0x3c */
} FLOOR_MESH_VTABLE;

/* The handler stores the first light it finds. */
typedef struct {
	D3_FLOOR_TL* floor;
	char* light;
} D3C_87_LIGHT_SEARCH;

typedef struct {
	unsigned int n;
	int x4;
	char p8[0x14];
	void* light;
	void* uvs;
	void* div0;
	void* div1;
	void* div2;
	char p30[0x70];
	char cells[8][8][0x1f4];
	char p7da0[0x294];
	unsigned char x8034;
	char p8035;
	unsigned char x8036;
	unsigned char x8037;
} Grid;

typedef struct {
	unsigned char level;
	unsigned char pad1;
	unsigned char pad2;
	unsigned char pad3;
} D3_FLOOR_TINT;

/* Camera/projection matrix builder: combines a translation step with the
   basis rows from the constant block at 0x1042180 and stores the four
   resulting columns at 0x6b8080. */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} PROJECTED_VECTOR;

#endif

#if defined(REBREW_GOLD)
typedef struct FLOOR {
	unsigned int side;
	unsigned int span;
	unsigned int mask;
	int f0c;
	unsigned char* heights;
	unsigned char* textures;
	void* water_heights;
	unsigned char* lights;
	void* light_offsets;
	unsigned char* subdivision[3];
	char pad30[0x60];
	float position[4];
	float axis_x[4];
	float axis_y[4];
	float axis_z[4];
	float light[4];
	D3_FLOOR_CHUNK chunks[8][8];
	char* water_regions;
	char pad19e4[0x288];
	unsigned char water_texture_slot;
	unsigned char water_region_count;
	char pad1c6e[2];
	unsigned char geometry_changed : 1;
	unsigned char unlit : 1;
	unsigned char render_flags : 6;
} FLOOR;

#endif

#if !defined(REBREW_GOLD)
typedef struct IDev IDev;

/* SIZE 0x158 */
typedef struct IDevVtbl {
	void* s0[11];
	long(__stdcall* Lock)(IDev*, int, int, void**, int);
	long(__stdcall* Unlock)(IDev*);
	void* s1[37];
	long(__stdcall* SetRenderState)(IDev*, int, int);
	void* s2[10];
	long(__stdcall* SetTexture)(IDev*, int, int);
	void* s3[9];
	long(__stdcall* DrawIndexedPrimitive)(IDev*, int, int, int, int, int);
	void* s4[4];
	long(__stdcall* SetVertexShader)(IDev*, int);
	void* s5[6];
	long(__stdcall* SetStreamSource)(IDev*, int, void*, int);
	void* s6[1];
	long(__stdcall* SetIndices)(IDev*, void*, int);
} IDevVtbl;

struct IDev {
	IDevVtbl* v;
};

/* SIZE 0x1f4 */
typedef struct Cell_d3_RenderWaterFloorCells {
	char pad[0x1ee];
	char water_surface_enabled;
	char pad2[5];
} Cell_d3_RenderWaterFloorCells;

typedef int(__stdcall* D3_MESH_QUERY_FN)(void*);

typedef struct Device Device;

typedef struct Mesh Mesh;

typedef struct Texture {
	char pad[0x50];
	int handle;
} Texture;

typedef struct Camera {
	char pad0[0x4c];
	float pos[3];
	char pad1[0x134];
	float matrix[16];
} Camera;

typedef struct DeviceVtbl {
	void* pad0[0x94 / 4];
	long(__stdcall* SetTransform)(Device*, int, float*);
	void* pad1[(0xc8 - 0x98) / 4];
	long(__stdcall* SetRenderState)(Device*, int, int);
	void* pad2[(0xf4 - 0xcc) / 4];
	long(__stdcall* SetTexture)(Device*, int, int);
} DeviceVtbl;

struct Device {
	DeviceVtbl* v;
};

typedef struct D3C_87_MeshVtbl {
	void* pad[3];
	void(__stdcall* draw)(Mesh*, int);
} D3C_87_MeshVtbl;

struct Mesh {
	D3C_87_MeshVtbl* v;
};

typedef struct Occupancy {
	Mesh* a;
	Mesh* b;
	int state;
	char pad0[8];
	unsigned flag;
	char pad1[0x1c];
} Occupancy;

typedef struct Cell_d3_RenderFloorTerrain {
	char pad0[0x14];
	Occupancy occ[8];
	char pad1[0x3a];
	unsigned char on;
	char pad2[5];
} Cell_d3_RenderFloorTerrain;

typedef struct Terrain {
	char pad0[0x30];
	Texture* textures[8];
	float pos[3];
	char pad1[0x44];
	Cell_d3_RenderFloorTerrain cells[8][8];
} Terrain;

typedef struct D3_PICK_VIEWPORT {
	unsigned long x;
	unsigned long y;
	unsigned long width;
	unsigned long height;
	float min_z;
	float max_z;
} D3_PICK_VIEWPORT;

typedef struct D3_FLOOR_PICK_CELL {
	char pad[0x1ee];
	unsigned char active;
	char pad2[5];
} D3_FLOOR_PICK_CELL;

#endif
/* SIZE 0x14 */
typedef struct D3_WATER_TYPE_RUN {
	int a;
	int y;
	int first_x;
	int last_x;
	unsigned char water_type;
} D3_WATER_TYPE_RUN;

#if !defined(REBREW_GOLD)
typedef struct Nibbles {
	unsigned char lo : 4;
	unsigned char hi : 4;
} Nibbles;

#endif

#if defined(REBREW_GOLD)
/* MMX floor-row blitter. Asm because MSVC 6 emits no MMX instructions from C
 * and the body uses ebp as a pointer (docs/handwritten-asm.md). */
extern unsigned char dd_CpuHasMmx;
extern void d3_BlitWeightedFloorRows16NoMMX(
	char* output,
	unsigned char* weights,
	unsigned char** sources,
	unsigned int size
);
char* d3_FindFloorTileCacheEntry(
	unsigned char* grid,
	unsigned int dimension,
	unsigned int x,
	unsigned int y,
	unsigned int extent,
	unsigned int* checksum
);
void* d3_AcquireFloorTextureCacheSlot(void);
int* d3_CreateHardwareTexture(
	char* name,
	int texSize,
	ColorKey colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	char noMipmaps
);
extern void dd_BuildPixelChannelTables(unsigned int red, unsigned int green, unsigned int blue, unsigned int* table);
#endif

char* d3_FindTextureByName(const char* name);

#if !defined(REBREW_GOLD)
int d3_LoadOrReuseTexture(char* name, unsigned int style, unsigned int flags, unsigned int control);
void d3_LoadTextureSurface(void* obj);
#endif
void d3_AddRefTexture(void* tex, char all);

/* forward decl removed: d3_RebuildFloorMeshes defined above */

void d3_TransformPoint(char* object, float* in, float* out);
extern float d3_UnitAxisVectors[3];
void d3_TransformDirection(char* node, float* input, float* output);

#if defined(REBREW_GOLD)
/* Gold 44217a..4421a0 uses the resolver's result as a pathname pointer. */
char* d3_ResolveTexturePath(char* name);
#endif

#if defined(REBREW_GOLD)
char* vfs_BuildDirPath(void* directory, void* root, char* path);
extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
extern volatile float d3_FogVertexDistSquared;
extern int* d3_PolyListWritePtr;
extern int d3_FrameSubmittedVertexCount;
extern int d3_FrameSubmittedFaceCount;
extern int d3_FrameVisibleVertexCount;
#endif
extern VECTOR3 d3_SceneLightingVec;

#if !defined(REBREW_GOLD)
void vfs_BuildDirPath(int, int, char*);
void d3_InitFloorGrid(Grid*);
/* SIZE 0x4 */
int d3_ResolveTexturePath(char* name);
#endif

#if !defined(REBREW_GOLD)
int d3_LoadFloorTexture(D3_FLOOR_TL*, char* name, int slot);
#endif

#if !defined(REBREW_GOLD)
int d3_FindTextureVariant(int, int);
#endif

unsigned char d3_TestBoxAgainstFrustum(float* box, float* pmin, float* pmax);

#if defined(REBREW_GOLD)
float* d3_BuildFloorChunkBounds(char* floor, char* chunk, int gridX, int gridY);
extern unsigned char d3_HardwareRendering;
void d3_UpdateAnimatedFloorMaterials(unsigned int animation_time, unsigned int material_count, char* material);
char* d3_EnsureTextureSurface(char* texture);
void* d3_LockSurface(void* surface, unsigned int flags);
void d3_PrepareFloorWaterBatch(D3_FLOOR_GOLD* floor, D3_FLOOR_CHUNK* chunk);
#endif

#if !defined(REBREW_GOLD)
float* __stdcall D3DXMatrixTranslation(float*, float, float, float);
/* forward decl removed: _ftol */

float* __stdcall D3DXVec3Project(float*, float*, D3_PICK_VIEWPORT*, float*, float*, float*);
#endif

#if !defined(REBREW_GOLD)
char d3_SelectFloorChunkLod(char* floor, char* cell, int unused, int n);
#endif

#if defined(REBREW_GOLD)
void d3_UpdateFloorLighting(D3_FLOOR_GOLD* self);
#endif

unsigned char d3_GetFloorHeight(
	int* floor,
	float* worldPos,
	unsigned char coarse,
	unsigned int* gridX,
	unsigned int* gridZ,
	float* heightOut
);

#if !defined(REBREW_GOLD)
float d3_CalcFloorFogDistance(float* floor, float* camPos, float* camRot);
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005fb970 */
/* ADDRESS: GOLDDE 0x005fb970 */
void* d3_BlitWeightedFloorRowsProc = (void*) d3_BlitWeightedFloorRows16NoMMX;
const char d3_FloorMipmapPrefixes[3][11] = {"", "_high_1", "_high_2"};
D3_FLOOR_BOX_VERTEX d3_FloorBoxVertices[8] = {0};
#endif

#if !defined(REBREW_GOLD)
/* Eight projected corners, 0x50 bytes each, 0x6b8080..0x6b8300. */
float d3_FloorCellProjectedCorners[8][20] = {0};
#endif
int d3_CurrentFloor = 0;

unsigned char d3_FloorMipmapEnabled = 0;
unsigned char d3_FloorRenderModeFlags = 0;
float d3_FloorLightScale = 0;
unsigned int d3_FloorCacheCapacity = 0;
int d3_FloorTileTexResolution = 0;
int d3_FloorCacheSlots = 0;
#if defined(REBREW_GOLD)
unsigned char d3_FloorTileShift = 0;
unsigned char d3_FloorTextureMipLevel = 0;

unsigned int d3_FloorBlueTable[256];
unsigned int d3_FloorGreenTable[256];
unsigned int d3_FloorRedTable[256];
float d3_FloorLight[4];
unsigned int d3_FloorTileColumnCount;
int d3_FloorOutputPitch;
float d3_FloorHighlight[4];
/* Texture coordinates of the two triangles of a water tile. */
D3_FLOOR_FACE_UV d3_FloorWaterLowerUv;
D3_FLOOR_FACE_UV d3_FloorWaterUpperUv;
float d3_FloorAxisY[4];
unsigned char d3_FloorBlendWeights16[1024];
float d3_FloorAxisZ[4];
int d3_FloorSourcePitch;
float d3_FloorAmbient[4];
float d3_FloorOrigin[4];
unsigned char d3_FloorBlendWeights32[4096];
unsigned char d3_FloorBlendWeights64[16384];
int d3_FloorTexelBytes;
float d3_FloorAxisX[4];
D3_FLOOR_FACE_UV d3_FloorTileUvs[64][4];
int d3_FloorWeightPitch;
#endif

#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLDDETL)
float d3_FloorCellAxisYX[3];
#endif
D3_FLOOR_GLOBALS d3_floor_Globals;
#endif

#if defined(REBREW_GOLD)
/* Writes a size by size tile of 16 bit pixels; equal source rows are copied without weights.
 * Advances the four source rows. */
/* ADDRESS: GOLD 0x0043eab0 */
/* ADDRESS: GOLDDE 0x0043eab0 */
void d3_BlitWeightedFloorRows16NoMMX(char* output, unsigned char* weights, unsigned char** sources, unsigned int size)
{
	unsigned char* a;
	unsigned char* b;
	unsigned char* c;
	unsigned char* d;
	unsigned char* w;
	unsigned short* out;
	FLOOR_WEIGHTS weight;
	unsigned int x;
	unsigned int y;
	int red;
	int green;
	int blue;

	if (sources[0] == sources[1] && sources[1] == sources[2] && sources[2] == sources[3]) {
		for (y = 0; y < size; y++) {
			a = sources[0];
			out = (unsigned short*) output;
			for (x = 0; x < size; x++) {
				*out++ = (unsigned short) d3_FloorRedTable[a[2]] + (unsigned short) d3_FloorGreenTable[a[1]] +
						 (unsigned short) d3_FloorBlueTable[a[0]];
				a += d3_FloorTexelBytes;
			}
			output += d3_FloorOutputPitch;
			sources[0] += d3_FloorSourcePitch;
		}
		return;
	}
	for (y = 0; y < size; y++) {
		out = (unsigned short*) output;
		w = weights;
		a = sources[0];
		b = sources[1];
		c = sources[2];
		d = sources[3];
		for (x = 0; x < size; x++) {
			weight = *(FLOOR_WEIGHTS*) w;
			w += d3_FloorTexelBytes;
			red = a[2] * weight.row[0] + b[2] * weight.row[1] + c[2] * weight.row[2] + d[2] * weight.row[3];
			green = a[1] * weight.row[0] + b[1] * weight.row[1] + c[1] * weight.row[2] + d[1] * weight.row[3];
			blue = a[0] * weight.row[0] + b[0] * weight.row[1] + c[0] * weight.row[2] + d[0] * weight.row[3];
			*out++ = (unsigned short) d3_FloorRedTable[(unsigned char) (red >> 8)] +
					 (unsigned short) d3_FloorGreenTable[(unsigned char) (green >> 8)] +
					 (unsigned short) d3_FloorBlueTable[(unsigned char) (blue >> 8)];
			a += d3_FloorTexelBytes;
			b += d3_FloorTexelBytes;
			c += d3_FloorTexelBytes;
			d += d3_FloorTexelBytes;
		}
		output += d3_FloorOutputPitch;
		weights += d3_FloorWeightPitch;
		sources[0] += d3_FloorSourcePitch;
		sources[1] += d3_FloorSourcePitch;
		sources[2] += d3_FloorSourcePitch;
		sources[3] += d3_FloorSourcePitch;
	}
}

/* ADDRESS: GOLD 0x0043ed70 */
/* ADDRESS: GOLDDE 0x0043ed70 */
void d3_BlitWeightedFloorRows16(char* output, unsigned char* weights, unsigned char** sources, unsigned int rows)
{
#ifdef NOASM
	unsigned int columns, row, offset, pixel, red, green, blue, result;
	unsigned int pa, pb, pc, pd, w0, w1, w2, w3;
	unsigned char *source, *w, *a, *b, *c, *d;
	unsigned short* out;
	if (sources[0] == sources[1] && sources[2] == sources[0] && sources[3] == sources[0]) {
		source = sources[0];
		do {
			a = source;
			out = (unsigned short*) output;
			columns = d3_FloorTileColumnCount;
			do {
				blue = *(unsigned int*) a;
				blue &= 255;
				result = ((unsigned int*) d3_FloorBlueTable)[blue];
				pixel = *(unsigned int*) a;
				pixel >>= 8;
				green = pixel;
				green &= 255;
				result += ((unsigned int*) d3_FloorGreenTable)[green];
				pixel >>= 8;
				a += d3_FloorTexelBytes;
				result += ((unsigned int*) d3_FloorRedTable)[pixel];
				*out++ = (unsigned short) result;
			} while (--columns);
			source += d3_FloorSourcePitch;
			output += d3_FloorOutputPitch;
		} while (--rows);
		return;
	}
	row = 0;
	do {
		offset = row;
		w = weights;
		out = (unsigned short*) output;
		columns = d3_FloorTileColumnCount;
		do {
			a = sources[0] + offset;
			b = sources[1] + offset;
			w2 = w[2];
			w1 = w[1];
			w0 = w[0];
			d = sources[3] + offset;
			pa = *(unsigned int*) a;
			c = sources[2] + offset;
			pb = *(unsigned int*) b;
			w3 = w[3];
			pc = *(unsigned int*) c;
			pd = *(unsigned int*) d;
			offset += d3_FloorTexelBytes;
			w += d3_FloorTexelBytes;
			blue = (pa & 255) * w0;
			blue += (pb & 255) * w1;
			blue += (pc & 255) * w2;
			blue += (pd & 255) * w3;
			blue >>= 8;
			green = ((pa >> 8) & 255) * w0;
			green += ((pb >> 8) & 255) * w1;
			green += ((pc >> 8) & 255) * w2;
			green += ((pd >> 8) & 255) * w3;
			green >>= 8;
			red = ((int) pa >> 16) * w0;
			red += ((int) pb >> 16) * w1;
			red += ((int) pc >> 16) * w2;
			red += ((int) pd >> 16) * w3;
			red >>= 8;
			result = ((unsigned int*) d3_FloorBlueTable)[blue];
			result += ((unsigned int*) d3_FloorGreenTable)[green];
			result += ((unsigned int*) d3_FloorRedTable)[red];
			*out++ = (unsigned short) result;
		} while (--columns);
		weights += d3_FloorWeightPitch;
		row += d3_FloorSourcePitch;
		output += d3_FloorOutputPitch;
	} while (--rows);
#else
	/* Inputs: the four arguments. Clobbers eax, ebx, ecx, edx, esi, edi and
	 * mm0 to mm7; saves ebp, which holds the weight pointer. */
	__asm {
		mov eax, output
		mov edx, weights
		mov ebx, sources
		mov ecx, rows
		push ebp
		push esi
		push edi
		mov edi, eax         ; edi = output row
		mov ebp, edx         ; ebp = corner weights
		mov esi, ebx         ; esi = four source pointers
		mov edx, [esi]
		cmp [esi+4], edx
		jne Blend
		cmp [esi+8], edx
		jne Blend
		cmp [esi+12], edx
		jne Blend
		mov esi, edx         ; one source: copy without weights
		mov edx, ecx         ; edx = rows left
		xor ebx, ebx
	CopyRow:
		push edi
		push esi
		mov ebp, dword ptr d3_FloorTileColumnCount ; ebp = columns left
		align 16
	CopyPixel:
		mov eax, [esi]
		mov ebx, eax
		and ebx, 0ffh        ; blue
		mov ecx, d3_FloorBlueTable[ebx*4]
		shr eax, 8
		mov ebx, eax
		and ebx, 0ffh        ; green
		add ecx, d3_FloorGreenTable[ebx*4]
		shr eax, 8           ; red
		add esi, d3_FloorTexelBytes
		add ecx, d3_FloorRedTable[eax*4]
		mov [edi], cx
		add edi, 2
		dec ebp
		jnz CopyPixel
		pop esi
		add esi, d3_FloorSourcePitch
		pop edi
		add edi, d3_FloorOutputPitch
		dec edx
		jnz CopyRow
		pop edi
		pop esi
		pop ebp
		jmp Done
	Blend:
		xor edx, edx         ; edx = offset into every source
		pcmpeqb mm7, mm7
		psrlw mm7, 8         ; mm7 = 00ff in each word
	BlendRow:
		push ecx
		push edi
		push edx
		push ebp
		mov ecx, dword ptr d3_FloorTileColumnCount ; ecx = columns left
		align 16
	BlendPixel:
		mov eax, [esi]
		movd mm0, [eax+edx]
		mov eax, [esi+4]
		movd mm1, [eax+edx]
		mov eax, [esi+8]
		movd mm2, [eax+edx]
		mov eax, [esi+12]
		movd mm3, [eax+edx]
		punpcklwd mm0, mm1
		punpcklwd mm2, mm3
		movq mm1, mm0
		movq mm3, mm2
		punpckldq mm0, mm2   ; mm0 = blue and green of the four texels
		punpckhdq mm1, mm3   ; mm1 = red of the four texels
		movq mm2, mm0
		pand mm2, mm7        ; mm2 = blue
		psrlw mm0, 8         ; mm0 = green
		punpcklbw mm6, [ebp]
		add edx, d3_FloorTexelBytes
		add ebp, d3_FloorTexelBytes
		psrlw mm6, 8         ; mm6 = four weights
		pmaddwd mm2, mm6
		movq mm3, mm2
		psrlq mm2, 32
		paddd mm3, mm2
		psrld mm3, 8
		movd ebx, mm3
		mov eax, d3_FloorBlueTable[ebx*4]
		pmaddwd mm0, mm6
		movq mm4, mm0
		psrlq mm0, 32
		paddd mm4, mm0
		psrld mm4, 8
		movd ebx, mm4
		add eax, d3_FloorGreenTable[ebx*4]
		pmaddwd mm1, mm6
		movq mm5, mm1
		psrlq mm1, 32
		paddd mm5, mm1
		psrld mm5, 8
		movd ebx, mm5
		add eax, d3_FloorRedTable[ebx*4]
		mov [edi], ax
		add edi, 2
		dec ecx
		jnz BlendPixel
		pop ebp
		add ebp, d3_FloorWeightPitch
		pop edx
		add edx, d3_FloorSourcePitch
		pop edi
		add edi, d3_FloorOutputPitch
		pop ecx
		dec ecx
		jnz BlendRow
		pop edi
		pop esi
		pop ebp
	Done:
	}
#endif
}

/* ADDRESS: GOLD 0x0043eef0 */
/* ADDRESS: GOLDDE 0x0043eef0 */
void d3_BlitFloorTileCells(char* buffer, char* desc)
{
	int* corners[4];
	int* src;
	unsigned int y, x, ratio, s;
	int* lut;
	unsigned int off;
	unsigned char* m;
	corners[0] = (int*) d3_FloorBlendWeights16;
	corners[1] = (int*) d3_FloorBlendWeights32;
	corners[2] = (int*) d3_FloorBlendWeights64;
	ratio = *(unsigned int*) (desc + 12) / *(unsigned int*) (desc + 16);
	d3_FloorTileColumnCount = ratio;
	/* NOLINTNEXTLINE(misc-redundant-expression): the redundant test reproduces the native code */
	if (ratio >= 16 && ratio > 64) {
		s = 64;
	}
	else if (ratio < 16) {
		s = 16;
	}
	else {
		s = ratio;
	}
	src = corners[s >> 5];
	lut = (int*) (*(char**) desc + (2 - (s >> 5)) * 32);
	off = *(unsigned int*) (desc + 16) * s * 4 / *(unsigned int*) (desc + 12);
	y = 0;
	(*(unsigned int*) &d3_FloorTexelBytes) = off;
	(*(unsigned int*) &d3_FloorWeightPitch) = off * s;
	(*(unsigned int*) &d3_FloorSourcePitch) = off << 6;
	(*(unsigned int*) &d3_FloorOutputPitch) = *(unsigned int*) (desc + 12) * 2;
	for (; y < *(unsigned int*) (desc + 16); y++) {
		m = (unsigned char*) desc + 21 + y * 5;
		for (x = 0; x < *(unsigned int*) (desc + 16); x++) {
			off = (((((*(int*) (desc + 8) + y) * s) & 63) << 6) + (((*(int*) (desc + 4) + x) * s) & 63)) << 2;
			corners[0] = (int*) (lut[m[x - 1]] + off);
			corners[1] = (int*) (lut[m[x]] + off);
			corners[2] = (int*) (lut[m[x + 4]] + off);
			corners[3] = (int*) (lut[m[x + 5]] + off);
			off = d3_FloorTileColumnCount;
			(*(BLIT_FN*) &d3_BlitWeightedFloorRowsProc)(
				(short*) buffer + (*(unsigned int*) (desc + 12) * y + x) * off,
				src,
				corners,
				off
			);
		}
	}
	if (dd_CpuHasMmx) {
		_mm_empty();
	}
}

/* Inferred from the four fixed-point floor blend channels. */
/* ADDRESS: GOLD 0x0043f080 */
/* ADDRESS: GOLDDE 0x0043f080 */
void d3_BuildFloorBlendWeights(unsigned char* output, unsigned int size)
{
	int step;
	unsigned int row;
	unsigned int column;
	int value[4];
	int delta[4];

	step = (int) (256 / size);
	for (row = 0; row < size; row++) {
		value[3] = 0;
		value[2] = (row * step) << 8;
		value[1] = 0;
		value[0] = 65535 - value[2];
		delta[1] = (value[0] >> 8) * step;
		delta[0] = -delta[1];
		delta[3] = (value[2] >> 8) * step;
		delta[2] = -delta[3];
		for (column = 0; column < size; column++) {
			output[(row * size + column) * 4 + 0] = (value[0] >> 8);
			output[(row * size + column) * 4 + 1] = (value[1] >> 8);
			output[(row * size + column) * 4 + 2] = (value[2] >> 8);
			output[(row * size + column) * 4 + 3] = (value[3] >> 8);
			value[0] += delta[0];
			value[1] += delta[1];
			value[2] += delta[2];
			value[3] += delta[3];
		}
	}
}

/* Inferred from the floor-cache allocation and weight-table setup. */
/* ADDRESS: GOLD 0x0043f180 */
/* ADDRESS: GOLDDE 0x0043f180 */
void d3_InitFloorTileCache(unsigned int count)
{
	unsigned int i;
	unsigned char flag;

	d3_FloorCacheCapacity = count;
	d3_FloorCacheSlots = (int) m_alloc(count * sizeof(FLOOR_TILE_SLOT), "d3_fl:TextureCache");
	for (i = 0; i < d3_FloorCacheCapacity; i++) {
		((FLOOR_TILE_SLOT*) d3_FloorCacheSlots)[i].texture = 0;
		((FLOOR_TILE_SLOT*) d3_FloorCacheSlots)[i].f40 = 0;
		((FLOOR_TILE_SLOT*) d3_FloorCacheSlots)[i].last_used_tick = 0;
		((FLOOR_TILE_SLOT*) d3_FloorCacheSlots)[i].extent = 0;
		{
			char* dst = ((FLOOR_TILE_SLOT*) d3_FloorCacheSlots)[i].patches;
			int n = sizeof(((FLOOR_TILE_SLOT*) d3_FloorCacheSlots)[i].patches);
#ifdef NOASM
			{
				char* fill_dst_ = dst;
				int fill_len_ = n;

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
				mov ebx, n           ; ebx = byte count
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
#endif
		}
	}
	d3_BuildFloorBlendWeights(d3_FloorBlendWeights64, 64);
	d3_BuildFloorBlendWeights(d3_FloorBlendWeights32, 32);
	d3_BuildFloorBlendWeights(d3_FloorBlendWeights16, 16);
	flag = dd_CpuHasMmx;
	d3_BlitWeightedFloorRowsProc = (void*) d3_BlitWeightedFloorRows16;
	if (flag == 0) {
		d3_BlitWeightedFloorRowsProc = (void*) d3_BlitWeightedFloorRows16NoMMX;
	}
}

/* ADDRESS: GOLD 0x0043f270 */
/* ADDRESS: GOLDDE 0x0043f270 */
void d3_ShutdownFloorTileCache(void)
{
	unsigned int slot_index;
	unsigned int count;
	D3_FLOOR_CACHE_SLOT* table;
	char* record;

	count = d3_FloorCacheCapacity;
	table = (D3_FLOOR_CACHE_SLOT*) d3_FloorCacheSlots;
	slot_index = 0;
	if (slot_index < count) {
		do {
			record = table[slot_index].record;
			if (record != 0) {
				if (record[0] == 0x2a) {
					while (*(int*) (record + 0x40) > 0) {
						d3_ReleaseTexture((SCENE_RESOURCE*) record);
						table = (D3_FLOOR_CACHE_SLOT*) d3_FloorCacheSlots;
						record = table[slot_index].record;
					}
				}
				table[slot_index].record = 0;
				table = (D3_FLOOR_CACHE_SLOT*) d3_FloorCacheSlots;
				table[slot_index].flag = 0;
				table = (D3_FLOOR_CACHE_SLOT*) d3_FloorCacheSlots;
			}
			slot_index++;
			count = d3_FloorCacheCapacity;
		} while (slot_index < count);
	}
	d3_FloorCacheCapacity = 0;
	m_FreeTracked(table);
	d3_FloorCacheSlots = 0;
	*(int*) &d3_BlitWeightedFloorRowsProc = ((int) d3_BlitWeightedFloorRows16NoMMX);
}

/* Rotate a point of the tile plane; its height stays. */
__inline static D3_ATLAS_POINT d3_RotateAtlasPoint(float* m, D3_ATLAS_POINT* p)
{
	D3_ATLAS_POINT out;

	out.x = m[0] * p->x + m[4] * p->y + m[8] * p->z;
	out.y = m[1] * p->x + m[5] * p->y + m[9] * p->z;
	out.z = p->z;
	return out;
}

/* Fill the texture coordinates of 64 tile variants with four triangles each: variant 0 covers
 * the tile up to the inset, the others shift, scale and rotate every triangle at random. */
/* ADDRESS: GOLD 0x0043f300 */
/* ADDRESS: GOLDDE 0x0043f300 */
void d3_BuildFloorTileAtlasCoordinates(float* output)
{
	D3_ATLAS_POINT rotated;
	D3_ATLAS_POINT right, corner, bottom;
	D3_ATLAS_POINT unit_right, unit_corner, unit_bottom;
	D3_ATLAS_POINT angles;
	float matrix[16];
	float x, y, scale, inset;
	D3_RADIANS turn;
	int record;
	D3_FLOOR_FACE_UV* tile;
	D3_FLOOR_FACE_UV* face;

	inset = 1.0f / (float) *(unsigned int*) &d3_FloorTileTexResolution;
	right.x = 1.0f - inset - inset;
	right.y = 0.0f;
	right.z = 0.0f;
	bottom.x = 0.0f;
	bottom.y = 1.0f - inset - inset;
	bottom.z = 0.0f;
	corner.x = right.x + bottom.x;
	corner.y = right.y + bottom.y;
	corner.z = right.z + bottom.z;

	tile = (D3_FLOOR_FACE_UV*) output;
	face = tile + 0;
	face->u1 = inset;
	face->v1 = inset;
	face->u0 = bottom.x + inset;
	face->v0 = bottom.y + inset;
	face->u2 = right.x + inset;
	face->v2 = right.y + inset;
	face = tile + 1;
	face->u0 = right.x + inset;
	face->v0 = right.y + inset;
	face->u1 = corner.x + inset;
	face->v1 = corner.y + inset;
	face->u2 = bottom.x + inset;
	face->v2 = bottom.y + inset;
	face = tile + 2;
	face->u0 = inset;
	face->v0 = inset;
	face->u1 = corner.x + inset;
	face->v1 = corner.y + inset;
	face->u2 = bottom.x + inset;
	face->v2 = bottom.y + inset;
	face = tile + 3;
	face->u0 = inset;
	face->v0 = inset;
	face->u1 = right.x + inset;
	face->v1 = right.y + inset;
	face->u2 = corner.x + inset;
	face->v2 = corner.y + inset;

	unit_right.x = 1.0f;
	unit_right.y = 0.0f;
	unit_right.z = 0.0f;
	unit_corner.x = 1.0f;
	unit_corner.y = 1.0f;
	unit_corner.z = 0.0f;
	unit_bottom.x = 0.0f;
	unit_bottom.y = 1.0f;
	unit_bottom.z = 0.0f;
	for (record = 0; record < 63; record++) {
		tile = ((D3_FLOOR_FACE_UV(*)[4]) output)[record + 1];

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (1.0f / RAND_MAX) * ((float) rand() * 6.2831855f);
		angles.x = 0.0f;
		angles.y = 0.0f;
		angles.z = turn;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 0;
		face->u1 = x;
		face->v1 = y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_bottom);
		face->u0 = rotated.x * scale + x;
		face->v0 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_right);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (1.0f / RAND_MAX) * ((float) rand() * 6.2831855f);
		angles.x = 0.0f;
		angles.y = 0.0f;
		angles.z = turn;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 1;
		rotated = d3_RotateAtlasPoint(matrix, &unit_right);
		face->u0 = rotated.x * scale + x;
		face->v0 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_corner);
		face->u1 = rotated.x * scale + x;
		face->v1 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_bottom);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (1.0f / RAND_MAX) * ((float) rand() * 6.2831855f);
		angles.x = 0.0f;
		angles.y = 0.0f;
		angles.z = turn;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 2;
		face->u0 = x;
		face->v0 = y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_corner);
		face->u1 = rotated.x * scale + x;
		face->v1 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_bottom);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (1.0f / RAND_MAX) * ((float) rand() * 6.2831855f);
		angles.x = 0.0f;
		angles.y = 0.0f;
		angles.z = turn;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 3;
		face->u0 = x;
		face->v0 = y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_right);
		face->u1 = rotated.x * scale + x;
		face->v1 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_corner);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;
	}
}

/* ADDRESS: GOLD 0x0043f8a0 */
/* ADDRESS: GOLDDE 0x0043f8a0 */
void d3_SetFloorTextureResolution(unsigned int n)
{
	unsigned int v, shift;
	unsigned char level;
	if (n > 256 || n < 4) {
		return;
	}
	v = n > 64 ? 64 : n;
	shift = 0;
	while (!(v & 1)) {
		v >>= 1;
		++shift;
	}
	d3_FloorTextureMipLevel = 2;
	*(unsigned int*) &d3_FloorTileTexResolution = 1 << shift;
	d3_FloorTileShift = 6 - shift;
	level = (n >> 7);
	if (level <= 2) {
		d3_FloorTextureMipLevel = level;
	}
	d3_BuildFloorTileAtlasCoordinates((float*) d3_FloorTileUvs);
	d3_ResetFloorTileCache();
}

/* ADDRESS: GOLD 0x0043f910 */
/* ADDRESS: GOLDDE 0x0043f910 */
void d3_RefreshFloorTexturesIfPresent(int a)
{
	if (a) {
		d3_ReloadFloorTextureMipmaps((char*) (unsigned int) a);
	}
}

/* ADDRESS: GOLD 0x0043f930 */
/* ADDRESS: GOLDDE 0x0043f930 */
void d3_SetFloorTextureMode(unsigned char c)
{
	int p;
	int s;

	if (c == d3_FloorMipmapEnabled) {
		return;
	}
	d3_ResetFloorTileCache();
	p = d3_CurrentFloor;
	d3_FloorMipmapEnabled = c;
	if (p != 0) {
		d3_RefreshFloorTexturesIfPresent(p);
	}
	for (s = ((int) ((char (*)[992])(&d3_SceneCtxData.d3_Universes)) + 0xac);
		 s < ((int) ((char (*)[64][992])(&d3_SceneCtxData.d3_Universes)) + 0xf8ac);
		 s += 0x3e0) {
		p = *(int*) s;
		if (p != 0 && p != d3_CurrentFloor) {
			d3_RefreshFloorTexturesIfPresent(p);
		}
	}
}

/* ADDRESS: GOLD 0x0043f990 */
/* ADDRESS: GOLDDE 0x0043f990 */
void d3_ResetFloorTileCache(void)
{
	unsigned int slot_index;
	unsigned int offset;
	char* resource;
	char* base;
	char* fillDst;
	int fillCount;

	for (slot_index = 0; slot_index < d3_FloorCacheCapacity; slot_index++) {
		offset = slot_index * 0x44;
		base = (char*) d3_FloorCacheSlots;
		resource = *(char**) (base + offset);
		if (resource != 0) {
			if (*resource == '*') {
				while (*(int*) (resource + 0x40) > 0) {
					d3_ReleaseTexture((SCENE_RESOURCE*) resource);
					base = (char*) d3_FloorCacheSlots;
					resource = *(char**) (base + offset);
				}
			}
			*(int*) (base + offset) = 0;
			base = (char*) d3_FloorCacheSlots;
		}
		*(base + offset + 0x40) = 0;
		*(int*) ((char*) d3_FloorCacheSlots + offset + 4) = 0;
		*(int*) ((char*) d3_FloorCacheSlots + offset + 8) = 0;
		*(int*) ((char*) d3_FloorCacheSlots + offset + 0xc) = 0;
		fillCount = 0x19;
		fillDst = (char*) d3_FloorCacheSlots + offset + 0x24;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fillDst);
			int fill_len_ = (int) (fillCount);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, fillDst        ; edi = destination
			mov ebx, fillCount      ; ebx = byte count
			xor eax, eax            ; fill value 0
			lea ecx, [edi+edi*2]    ; ecx = 3 * destination
			and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx            ; bytes left after the head
			jle short ClearFillTail ; too short for the aligned path: do it all bytewise
			rep stosb               ; fill one byte at a time
			mov ecx, ebx            ; ecx = bytes after the head
			and ebx, 3              ; ebx = tail bytes
			shr ecx, 2              ; ecx = whole dwords
			rep stosd               ; fill four bytes at a time
		ClearFillTail:
			add ecx, ebx            ; ecx = remaining bytes
			rep stosb               ; fill one byte at a time
		}
#endif
	}
	if ((void*) d3_CurrentFloor != 0) {
		d3_InvalidateFloorChunks((void*) d3_CurrentFloor);
	}
	for (offset = 0; offset < 0xf800; offset += 0x3e0) {
		resource = *(char**) (((int) ((char (*)[992])(&d3_SceneCtxData.d3_Universes)) + 0xac) + offset);
		if (resource != 0 && resource != (char*) d3_CurrentFloor) {
			d3_InvalidateFloorChunks(resource);
		}
	}
}

/* ADDRESS: GOLD 0x0043faa0 */
/* ADDRESS: GOLDDE 0x0043faa0 */
void* d3_AcquireFloorTextureCacheSlot(void)
{
	char* slot;
	char* oldest;
	unsigned int count;
	unsigned int now;
	unsigned int stamp;
	unsigned int slot_index;

	slot = (char*) d3_FloorCacheSlots;
	count = d3_FloorCacheCapacity;
	now = (unsigned int) d3_CurrentTick;
	oldest = 0;
	stamp = now;
	for (slot_index = 0; slot_index < count; slot_index++, slot += 0x44) {
		if (*(char**) slot == 0) {
			*(unsigned int*) (slot + 4) = now;
			return slot;
		}
		if (*(unsigned int*) (slot + 4) < stamp) {
			stamp = *(unsigned int*) (slot + 4);
			oldest = slot;
		}
	}
	if (oldest) {
		char* resource;
		resource = *(char**) oldest;
		*(unsigned int*) (oldest + 4) = now;
		if (resource) {
			*(int*) (resource + 0x58) = 0;
		}
	}
	return oldest;
}

/* Inferred from wrapped patch hashing and the 68-byte cache-entry scan. */
/* ADDRESS: GOLD 0x0043fb00 */
/* ADDRESS: GOLDDE 0x0043fb00 */
char* d3_FindFloorTileCacheEntry(
	unsigned char* grid,
	unsigned int dimension,
	unsigned int x,
	unsigned int y,
	unsigned int extent,
	unsigned int* checksum
)
{
	unsigned char patch[25];
	unsigned int patchSize;
	unsigned char* patchPtr;
	unsigned int row, column, mask, side, key, slot_index;
	FLOOR_TILE_SLOT* slot;
	mask = dimension - 1;
	side = extent + 1;
	patchSize = 25;
	patchPtr = patch;
	{
		char* dst;
		dst = (char*) ((void*) patchPtr);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) patchSize;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, patchSize   ; ebx = byte count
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
#endif
	}
	for (row = 0; row < side; ++row) {
		for (column = 0; column < side; ++column) {
			patch[row * 5 + column] = grid[((y + row) & mask) * dimension + ((x + column) & mask)];
		}
	}
	key = vfs_CalcCrc32(patch, 25) + *(unsigned int*) &d3_CurrentContextIndex;
	if (checksum) {
		*checksum = key;
	}
	slot = (FLOOR_TILE_SLOT*) d3_FloorCacheSlots;
	for (slot_index = 0; slot_index < d3_FloorCacheCapacity; ++slot_index, ++slot) {
		if (slot->texture != 0 && slot->extent == extent && slot->checksum == key) {
			((FLOOR_TILE_SLOT*) d3_FloorCacheSlots)[slot_index].last_used_tick = (unsigned int) d3_CurrentTick;
			return (char*) &((FLOOR_TILE_SLOT*) d3_FloorCacheSlots)[slot_index];
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0043fc10 */
/* ADDRESS: GOLDDE 0x0043fc10 */
int d3_AcquireFloorTileTexture(
	unsigned char* grid,
	unsigned int dim,
	unsigned int x,
	unsigned int y,
	unsigned int extent,
	int arg6
)
{
	unsigned int checksum;
	char* p;
	int* slot;

	p = d3_FindFloorTileCacheEntry(grid, dim, x, y, extent, &checksum);
	if (p != 0) {
		return *(int*) p;
	}
	slot = (int*) d3_AcquireFloorTextureCacheSlot();
	if (slot != 0) {
		char names[5][7] = {"*", "*fltx1", "*fltx2", "*", "*fltx4"};
		unsigned int j;
		unsigned int i;
		unsigned int mask;
		unsigned int size;
		unsigned int lim;
		char* s;
		char* d;
		char c;
		ColorKey key;

		slot[2] = extent;
		mask = dim - 1;
		for (j = 0; j <= extent; j++) {
			for (i = 0; i <= extent; i++) {
				((unsigned char (*)[5])(slot + 9))[j][i] = grid[((x + i) & mask) + ((j + y) & mask) * dim];
			}
		}
		slot[3] = checksum;
		slot[8] = extent;
		slot[5] = x;
		slot[6] = y;
		slot[4] = arg6;
		if (slot[0] == 0) {
			size = (0x40 >> d3_FloorTileShift) * extent;
			lim = ((unsigned int) d3_FloorTileTexResolution) << d3_FloorTextureMipLevel;
			if (size >= lim) {
				size = lim;
			}
			slot[7] = size;
			*(int*) &key = 0;
			key.c[0] = 0xff;
			slot[0] = (int) d3_CreateHardwareTexture(names[extent], size, key, 0, 0, (*(char*) &d3_FloorMipmapEnabled));
			((int*) slot[0])[0x16] = 0;
		}
		else {
			s = names[extent];
			d = (char*) slot[0];
			do {
				c = *s++;
				*d++ = c;
			} while (c != 0);
		}
		((int**) slot[0])[0x13] = slot;
		*(char*) (slot + 0x10) = 0;
		return slot[0];
	}
	return 0;
}

/* ADDRESS: GOLD 0x0043fe00 */
/* ADDRESS: GOLDDE 0x0043fe00 */
void d3_InitFloorTileRenderer(int count, unsigned int resolution, unsigned char mode, unsigned char option)
{
	dd_BuildPixelChannelTables(
		d3d_UsedTexFormat.alpha_format.red_mask,
		d3d_UsedTexFormat.alpha_format.green_mask,
		d3d_UsedTexFormat.alpha_format.blue_mask,
		((unsigned int*) &d3_FloorBlueTable)
	);
	d3_InitFloorTileCache(count);
	d3_SetFloorTextureResolution(resolution);
	d3_FloorMipmapEnabled = mode;
	d3_FloorRenderModeFlags = option;
	d3_FloorWaterLowerUv.u0 = 0.0f;
	d3_FloorWaterLowerUv.v0 = 0.0f;
	d3_FloorWaterLowerUv.u1 = 1.0f;
	d3_FloorWaterLowerUv.v1 = 1.0f;
	d3_FloorWaterLowerUv.u2 = 0.0f;
	d3_FloorWaterLowerUv.v2 = 1.0f;
	d3_FloorWaterUpperUv.u0 = 0.0f;
	d3_FloorWaterUpperUv.v0 = 0.0f;
	d3_FloorWaterUpperUv.u1 = 1.0f;
	d3_FloorWaterUpperUv.v1 = 0.0f;
	d3_FloorWaterUpperUv.u2 = 1.0f;
	d3_FloorWaterUpperUv.v2 = 1.0f;
	d3_BuildFloorTileAtlasCoordinates((float*) d3_FloorTileUvs);
}

/* ADDRESS: GOLDDE 0x0043fed0 */
void d3_ShutdownFloorTiles(void)
{
	d3_ShutdownFloorTileCache();
	d3_FloorTileTexResolution = 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x004346a0 */
void d3_ReleaseTerrainSurfaces(char* o)
{
	Cell(*cells)[8];
	int a;
	int b;
	int c;

	cells = (Cell(*)[8])(o + 0xa4);
	for (a = 0; a < 8; a++) {
		for (b = 0; b < 8; b++) {
			if (cells[a][b].on != 0 && cells[a][b].main != 0) {
				d8_vesa_Storage.d3_LastReleaseRefCount = cells[a][b].main->v->Release(cells[a][b].main);
				cells[a][b].main = 0;
			}
			for (c = 0; c < 8; c++) {
				if (cells[a][b].sub[c].a != 0) {
					d8_vesa_Storage.d3_LastReleaseRefCount = cells[a][b].sub[c].a->v->Release(cells[a][b].sub[c].a);
					cells[a][b].sub[c].a = 0;
				}
				if (cells[a][b].sub[c].b != 0) {
					d8_vesa_Storage.d3_LastReleaseRefCount = cells[a][b].sub[c].b->v->Release(cells[a][b].sub[c].b);
					cells[a][b].sub[c].b = 0;
				}
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x0043b990 */
/* ADDRESS: GOLDDETL 0x00434740 */
void d3_RebuildFloorMeshes(char* terrainObject)
{
	char* rec;
	char* start;
	char* q;
	char* srf2;
	void* buf;
	int i;
	int j;
	int k;
	int n;
	int m;

	start = terrainObject + 0x244;
	i = 8;
	do {
		rec = start;
		j = 8;
		do {
			if (*(unsigned char*) (rec + 0x18) != 0 && *(int*) rec == 0) {
				(*(void(__stdcall**)(void*, int, int, int, int, void*))(*(char**) d3_Direct3DDevice8 + 0x5c))(
					d3_Direct3DDevice8,
					*(int*) (rec + 8) * 6 * 4,
					0x208,
					0x142,
					0,
					rec
				);
			}
			q = rec - 0x190;
			k = 8;
			do {
				n = *(int*) q;
				if (n != 0) {
					d8_vesa_Storage.d3_LastReleaseRefCount = (*(int(__stdcall**)(int))(*(int*) n + 8))(n);
					*(int*) q = 0;
				}
				n = *(int*) (q + 0x18);
				if ((unsigned int) n > 0) {
					m = *(int*) (q + 0xc);
					if ((unsigned int) m > 0) {
						D3DXCreateMeshFVF(n, m, 0x6c0, 0x142, d3_Direct3DDevice8, (D3_MESH_INTERFACE**) q);

						(*(void(__stdcall**)(void*, int, void**))(*(int*) *(int*) q + 0x40))(*(void**) q, 0, &buf);
						{
							int copy_count;
							void* copy_src;

							copy_count = *(int*) (q + 0x18) * 6;
							copy_src = *(void**) (q - 8);
#ifdef NOASM
							{
								char* copy_dst_ = (char*) (buf);
								const char* copy_src_ = (const char*) (copy_src);
								int copy_len_ = (int) (copy_count);

								while (copy_len_-- > 0) {
									*copy_dst_++ = *copy_src_++;
								}
							}
#else
							/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte
							 * destination boundary, then dwords, then the tail. Clobbers ebx, ecx,
							 * esi and edi; the compiler saves the ebx, esi and edi it sees used.
							 * Asm because the original likely used an inline asm copy macro, and no
							 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
							__asm {
								mov edi, buf            ; edi = destination
								mov esi, copy_src       ; esi = source
								mov ebx, copy_count     ; ebx = byte count
								lea ecx, [edi+edi*2]    ; ecx = 3 * destination
								and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
								sub ebx, ecx            ; bytes left after the head
								jle short L_copy_0x18_6 ; too short for the aligned path: do it all bytewise
								rep movsb               ; copy one byte at a time
								mov ecx, ebx            ; ecx = bytes after the head
								and ebx, 3              ; ebx = tail bytes
								shr ecx, 2              ; ecx = whole dwords
								rep movsd               ; copy four bytes at a time
							L_copy_0x18_6:
								add ecx, ebx            ; ecx = remaining bytes
								rep movsb               ; copy one byte at a time
							}
#endif
						}
						(*(void(__stdcall**)(void*))(*(int*) *(int*) q + 0x44))(*(void**) q);
					}
				}
				srf2 = q + 4;
				if (*(int*) srf2 != 0) {
					d8_vesa_Storage.d3_LastReleaseRefCount =
						(*(int(__stdcall**)(int))(*(int*) *(int*) srf2 + 8))(*(int*) srf2);
					*(int*) srf2 = 0;
				}
				n = *(int*) (q + 0x1c);
				if ((unsigned int) n > 0) {
					m = *(int*) (q + 0x10);
					if ((unsigned int) m > 0) {
						D3DXCreateMeshFVF(n, m, 0x6c0, 0x142, d3_Direct3DDevice8, (D3_MESH_INTERFACE**) srf2);

						(*(void(__stdcall**)(void*, int, void**))(*(int*) *(int*) srf2 + 0x40))(
							*(void**) srf2,
							0,
							&buf
						);
						{
							int copy_count;
							void* copy_src;

							copy_count = *(int*) (q + 0x1c) * 6;
							copy_src = *(void**) (q - 4);
#ifdef NOASM
							{
								char* copy_dst_ = (char*) (buf);
								const char* copy_src_ = (const char*) (copy_src);
								int copy_len_ = (int) (copy_count);

								while (copy_len_-- > 0) {
									*copy_dst_++ = *copy_src_++;
								}
							}
#else
							/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte
							 * destination boundary, then dwords, then the tail. Clobbers ebx, ecx,
							 * esi and edi; the compiler saves the ebx, esi and edi it sees used.
							 * Asm because the original likely used an inline asm copy macro, and no
							 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
							__asm {
								mov edi, buf            ; edi = destination
								mov esi, copy_src       ; esi = source
								mov ebx, copy_count     ; ebx = byte count
								lea ecx, [edi+edi*2]    ; ecx = 3 * destination
								and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
								sub ebx, ecx            ; bytes left after the head
								jle short L_copy_0x1c_6 ; too short for the aligned path: do it all bytewise
								rep movsb               ; copy one byte at a time
								mov ecx, ebx            ; ecx = bytes after the head
								and ebx, 3              ; ebx = tail bytes
								shr ecx, 2              ; ecx = whole dwords
								rep movsd               ; copy four bytes at a time
							L_copy_0x1c_6:
								add ecx, ebx            ; ecx = remaining bytes
								rep movsb               ; copy one byte at a time
							}
#endif
						}
						(*(void(__stdcall**)(void*))(*(int*) *(int*) srf2 + 0x44))(*(void**) srf2);
						if (*(int*) (q - 0x14) != 0) {
							void* buf2;

							(*(void(__stdcall**)(void*, int, void**))(*(int*) *(int*) srf2 + 0x58))(
								*(void**) srf2,
								0x2000,
								&buf2
							);
							{
								int copy_count;
								void* copy_src;

								copy_count = *(int*) (q + 0x1c) * 4;
								copy_src = *(void**) (q - 0x14);
#ifdef NOASM
								{
									char* copy_dst_ = (char*) (buf2);
									const char* copy_src_ = (const char*) (copy_src);
									int copy_len_ = (int) (copy_count);

									while (copy_len_-- > 0) {
										*copy_dst_++ = *copy_src_++;
									}
								}
#else
								/* Block copy: copies ebx bytes from esi to edi, bytewise up to a
								 * 4-byte destination boundary, then dwords, then the tail. Clobbers
								 * ebx, ecx, esi and edi; the compiler saves the ebx, esi and edi it
								 * sees used. Asm because the original likely used an inline asm
								 * copy macro, and no MSVC 6 memcpy spelling emits this sequence
								 * (docs/handwritten-asm.md). */
								__asm {
									mov edi, buf2           ; edi = destination
									mov esi, copy_src       ; esi = source
									mov ebx, copy_count     ; ebx = byte count
									lea ecx, [edi+edi*2]    ; ecx = 3 * destination
									and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
									sub ebx, ecx            ; bytes left after the head
									jle short L_copy_0x1c_4 ; too short for the aligned path: do it all bytewise
									rep movsb               ; copy one byte at a time
									mov ecx, ebx            ; ecx = bytes after the head
									and ebx, 3              ; ebx = tail bytes
									shr ecx, 2              ; ecx = whole dwords
									rep movsd               ; copy four bytes at a time
								L_copy_0x1c_4:
									add ecx, ebx            ; ecx = remaining bytes
									rep movsb               ; copy one byte at a time
								}
#endif
							}
							(*(void(__stdcall**)(void*))(*(int*) *(int*) srf2 + 0x5c))(*(void**) srf2);
						}
					}
				}
				q += 0x34;
			} while (--k);
			rec += 0x1f4;
		} while (--j);
		start = rec;
	} while (--i);
	d3_UpdateFloorLighting(terrainObject);
}

#endif

#if !defined(REBREW_GOLD)
void d3_ReloadFloorTextures(int floor)
{
	if (floor == 0) {
		return;
	}
	d3_ReloadFloorTextureSlots((D3_FLOOR_TL*) floor);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0043bbf0 */
/* ADDRESS: GOLDDETL 0x00434980 */
void d3_SetFloorMipmapping(unsigned char v)
{
	d3_FloorMipmapEnabled = v;
}

/* ADDRESS: GOLDTL 0x0043bc00 */
/* ADDRESS: GOLDDETL 0x00434990 */
void d3_SetFloorRenderFlags(char a, char b)
{
	*(char*) &d3_FloorMipmapEnabled = a;
	*(char*) ((int) &d3_FloorMipmapEnabled + 1) = b;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0043bc20 */
void d3_ShutdownNoop(void)
{
}

#endif

#if defined(REBREW_GOLD)
/* The b + (a + s) grouping keeps s on the FPU stack across both compares. */
/* ADDRESS: GOLD 0x0043fee0 */
/* ADDRESS: GOLDDE 0x0043fee0 */
char d3_SelectFloorChunkLod(char* a, char* b, int unused, int n)
{
	float t;
	float s;
	char r;
	char prev;

	if (((State*) &((D3_FLOOR_GOLD*) a)->renderFlags)->st != 0) {
		return ((State*) &((D3_FLOOR_GOLD*) a)->renderFlags)->st;
	}
	if (*(int*) (a + 0x24) == 0) {
		return 0;
	}
	t = *(float*) (b + 0x4c) / *(float*) (a + 0xa0);
	s = (40.0f - n) * 0.4f;
	if (t > *(float*) (b + 0x48) + (((D3_FLOOR_GOLD*) a)->coarseLodDistance + s)) {
		r = 4;
	}
	else if (t > *(float*) (b + 0x48) + (((D3_FLOOR_GOLD*) a)->mediumLodDistance + s)) {
		r = 2;
	}
	else {
		r = 1;
	}
	prev = ((D3_FLOOR_CHUNK_GOLD*) b)->previousLodStep;
	if (prev != 0 && prev != -1 && r != prev) {
		((D3_FLOOR_CHUNK_GOLD*) b)->pendingLodStep = r;
		if (++((D3_FLOOR_CHUNK_GOLD*) b)->lodChangeFrames <= 8) {
			return prev;
		}
	}
	((D3_FLOOR_CHUNK_GOLD*) b)->lodChangeFrames = 0;
	return r;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0043bc30 */
char d3_SelectFloorChunkLod(char* floor, char* cell, int unused, int n)
{
	float t;
	float s;
	char r;
	char prev;

	if (((State*) &((D3_FLOOR_TL*) floor)->renderFlags)->st != 0) {
		return ((State*) &((D3_FLOOR_TL*) floor)->renderFlags)->st;
	}
	if (*(int*) (floor + 0x24) == 0) {
		return 0;
	}
	t = *(float*) (cell + 0x1dc) / ((D3_FLOOR_TL*) floor)->cellXAxisX.f32;
	s = (40.0f - n) * 0.4f;
	if (t > ((D3_FLOOR_TL*) floor)->coarseLodDistance + *(float*) (cell + 0x1d8) + s) {
		r = 4;
	}
	else if (t > ((D3_FLOOR_TL*) floor)->mediumLodDistance + *(float*) (cell + 0x1d8) + s) {
		r = 2;
	}
	else {
		r = 1;
	}
	prev = cell[0x1ef];
	if (prev != 0 && prev != -1 && r != prev) {
		cell[0x1f0] = r;
		if (++*(int*) (cell + 0x1e8) <= 8) {
			return prev;
		}
	}
	*(int*) (cell + 0x1e8) = 0;
	return r;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043ff90 */
/* ADDRESS: GOLDDE 0x0043ff90 */
void d3_DestroyFloor(char* scene)
{
	D3_FLOOR_GOLD* floor;
	D3_FLOOR_CHUNK* chunk;
	int i;
	int j;

	floor = (D3_FLOOR_GOLD*) scene;
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 3; j++) {
			if (((void*(*) [8])(floor)->pad_30)[j][i] != 0) {
				m_FreeTracked(((void*(*) [8])(floor)->pad_30)[j][i]);
				((void*(*) [8])(floor)->pad_30)[j][i] = 0;
			}
		}
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			chunk = &floor->chunks[i][j];
			m_FreeTracked(chunk->vertices);
			chunk->vertices = 0;
			m_FreeTracked(chunk->faces);
			chunk->faces = 0;
			m_FreeTracked(chunk->splits);
			chunk->splits = 0;
			m_FreeTracked(chunk->uvs);
			chunk->uvs = 0;
			if (chunk->has_water) {
				m_FreeTracked(chunk->water_rows);
				chunk->water_rows = 0;
				m_FreeTracked(chunk->water_vertices);
				chunk->water_vertices = 0;
				m_FreeTracked(chunk->water_faces);
				chunk->water_faces = 0;
			}
		}
	}
	if (floor->heightMap.up != 0) {
		m_FreeTracked(floor->heightMap.up);
		floor->heightMap.up = 0;
	}
	if (floor->textureMap != 0) {
		m_FreeTracked(floor->textureMap);
		floor->textureMap = 0;
	}
	if (floor->waterHeightMap.vp != 0) {
		m_FreeTracked(floor->waterHeightMap.vp);
		floor->waterHeightMap.vp = 0;
	}
	if (floor->lightMask.vp != 0) {
		m_FreeTracked(floor->lightMask.vp);
		floor->lightMask.vp = 0;
	}
	if (floor->lightOffsets.vp != 0) {
		m_FreeTracked(floor->lightOffsets.vp);
		floor->lightOffsets.vp = 0;
	}
	if (floor->waterRegions.vp != 0) {
		for (i = 0; i < floor->waterRegionCount; i++) {
			d3_ReleaseTexture((SCENE_RESOURCE*) ((D3_FLOOR_MATERIAL*) floor->waterRegions.vp)[i].base_texture);
		}
		m_FreeTracked(floor->waterRegions.vp);
		floor->waterRegions.vp = 0;
	}
	for (i = 0; i < 3; i++) {
		if (((void**) &floor->fullResolutionSubdivision)[i] != 0) {
			m_FreeTracked(((void**) &floor->fullResolutionSubdivision)[i]);
			((void**) &floor->fullResolutionSubdivision)[i] = 0;
		}
	}
	d3_ResetFloorTileCache();
	m_FreeTracked(floor);
}

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0xc */
/* ADDRESS: GOLDTL 0x0043bcf0 */
/* ADDRESS: GOLDDETL 0x004349b0 */
void d3_ReleaseRenderDeviceContext(D3_FLOOR_TL* a)
{
	char* e;
	char* q;
	char* s;
	int* p;
	int i;
	int j;
	int k;

	for (i = 0; i < 8; i++) {
		if (*(int*) (((int) a) + 0x30 + i * 4) != 0) {
			d3_ReleaseTexture(*(int*) (((int) a) + 0x30 + i * 4));
		}
	}
	q = (char*) a + 0x258;
	for (i = 0; i < 8; i++) {
		e = q;
		for (j = 0; j < 8; j++) {
			if (e[4] != 0) {
				m_FreeTracked((void*) *(int*) e);
				*(int*) e = 0;
				m_FreeTracked((void*) *(int*) (e - 4));
				*(int*) (e - 4) = 0;
				p = (int*) *(int*) (e - 0x18);
				if (p != 0) {
					d8_vesa_Storage.d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) (e - 0x18) = 0;
				}
				p = (int*) *(int*) (e - 0x14);
				if (p != 0) {
					d8_vesa_Storage.d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) (e - 0x14) = 0;
				}
			}
			s = e - 0x1a0;
			for (k = 0; k < 8; k++) {
				p = (int*) *(int*) (s - 4);
				if (p != 0) {
					d8_vesa_Storage.d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) (s - 4) = 0;
				}
				p = (int*) *(int*) s;
				if (p != 0) {
					d8_vesa_Storage.d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) s = 0;
				}
				if (*(int*) (s - 0x14) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0x14));
					*(int*) (s - 0x14) = 0;
				}
				if (*(int*) (s - 0x10) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0x10));
					*(int*) (s - 0x10) = 0;
				}
				if (*(int*) (s - 0xc) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0xc));
					*(int*) (s - 0xc) = 0;
				}
				if (*(int*) (s - 8) != 0) {
					m_FreeTracked((void*) *(int*) (s - 8));
					*(int*) (s - 8) = 0;
				}
				if (*(int*) (s - 0x18) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0x18));
					*(int*) (s - 0x18) = 0;
				}
				s += 0x34;
			}
			e += 0x1f4;
		}
		q = e;
	}
	if (a->heightMap.s32 != 0) {
		m_FreeTracked((void*) a->heightMap.s32);
		a->heightMap.s32 = 0;
	}
	if (a->textureMap.s32 != 0) {
		m_FreeTracked((void*) a->textureMap.s32);
		a->textureMap.s32 = 0;
	}
	if (a->waterHeightMap.s32 != 0) {
		m_FreeTracked((void*) a->waterHeightMap.s32);
		a->waterHeightMap.s32 = 0;
	}
	if (a->lightMask != 0) {
		m_FreeTracked((void*) a->lightMask);
		a->lightMask = 0;
	}
	if (a->textureCoords != 0) {
		m_FreeTracked(a->textureCoords);
		a->textureCoords = 0;
	}
	if (a->waterRegions != 0) {
		for (i = 0; i < a->waterRegionCount; i++) {
			d3_ReleaseTexture(*(int*) (a->waterRegions + i * 0x158));
		}
		m_FreeTracked((void*) a->waterRegions);
		a->waterRegions = 0;
	}
	for (i = 0; i < 3; i++) {
		if (*(int*) (((int) a) + 0x24 + i * 4) != 0) {
			m_FreeTracked((void*) *(int*) (((int) a) + 0x24 + i * 4));
			*(int*) (((int) a) + 0x24 + i * 4) = 0;
		}
	}
	m_FreeTracked((void*) a);
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00440140 */
/* ADDRESS: GOLDDE 0x00440140 */
void d3_InvalidateFloorChunks(char* obj)
{
	int row;
	int col;
	char* cursor;

	((D3_FLOOR_GOLD*) obj)->renderFlags.c = ((D3_FLOOR_GOLD*) obj)->renderFlags.c | 1;
	cursor = obj + 0x13f;
	for (row = 8; row != 0; row--) {
		for (col = 8; col != 0; col--) {
			*cursor = 0xff;
			cursor += 0x64;
		}
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0043bf20 */
/* ADDRESS: GOLDDETL 0x00434be0 */
void d3_InvalidateFloorChunks(char* floor)
{
	int i;
	int j;
	char* p;

	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
	p = floor + 0x28f;
	for (j = 0; j < 8; j++) {
		for (i = 0; i < 8; i++) {
			*p = 0xff;
			p += 0x1f4;
		}
	}
}

#endif
/* Native expects valid coordinates and distinct low-byte region values. */
/* ADDRESS: GOLDDETL 0x00434c20 */
/* ADDRESS: GOLDDE 0x00440170 */
void d3_FillWaterRegion(
	unsigned char* regionen,
	int breite,
	int x,
	int y,
	unsigned char alte_region,
	unsigned char neue_region
)
{
	regionen[y * breite + x] = neue_region;
	if (x + 1 < breite && regionen[y * breite + x + 1] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x + 1, y, alte_region, neue_region);
	}
	if (x - 1 >= 0 && regionen[y * breite + x - 1] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x - 1, y, alte_region, neue_region);
	}
	if (y + 1 < breite && regionen[(y + 1) * breite + x] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x, y + 1, alte_region, neue_region);
	}
	if (y - 1 >= 0 && regionen[(y - 1) * breite + x] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x, y - 1, alte_region, neue_region);
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00440280 */
/* ADDRESS: GOLDDE 0x00440280 */
int d3_FindMappedVertex(char* p, int position, int kind, unsigned char value)
{
	int result;
	int* entry;
	result = 0;
	if (p && (entry = *(int**) (p + 0x34)) != 0) {
		for (; entry[1] >= 0; entry += 5) {
			if (kind == entry[1] && position >= entry[2] && position <= entry[3]) {
				if (*(unsigned char*) (entry + 4) == 255) {
					*(unsigned char*) (entry + 4) = value;
				}
				result = (entry[0] - entry[2] + position) * 0x50 + *(int*) (p + 0x1c);
				break;
			}
		}
	}
	return result;
}

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x14 */
/* ADDRESS: GOLDTL 0x0043c070 */
/* ADDRESS: GOLDDETL 0x00434d30 */
int d3_MapWaterRangeIndex(char* floor_cell, int x, int id, unsigned char tag)
{
	D3_WATER_RANGE_RECORD* range;
	int range_id;
	int mapped_vertex_index;

	mapped_vertex_index = -1;
	if (floor_cell != 0) {
		range = *(D3_WATER_RANGE_RECORD**) (floor_cell + 0x1b8);
		if (range != 0) {
			range_id = range->rangeId;
			while (range_id >= 0) {
				if (id == range_id && x >= range->rangeStart && x <= range->rangeEnd) {
					if (range->rangeTag == 0xff) {
						range->rangeTag = tag;
					}
					mapped_vertex_index = range->mappedRangeBase - range->rangeStart + x;
					break;
				}
				range_id = range[1].rangeId;
				range++;
			}
		}
	}
	return mapped_vertex_index;
}

#endif
/* ADDRESS: GOLDTL 0x0043c0d0 */
/* ADDRESS: GOLDDETL 0x00434d90 */
/* ADDRESS: GOLD 0x004402f0 */
/* ADDRESS: GOLDDE 0x004402f0 */
void d3_InterpolateByteSpan(unsigned char* buf, int x0, int x1, unsigned char c0, unsigned char c1)
{
	float schritt;
	float wert;
	int i;

	schritt = (float) (c1 - c0) / (x1 - x0);
	wert = c0;
	for (i = x0; i <= x1; i++) {
		buf[i] = (wert + 0.5f);
		wert += schritt;
	}
}

#if defined(REBREW_GOLD)
__inline static void copy0(void* dst, void* src, int count);
__inline static void fill_bytes(void* dst, int value, int count);
__inline static void fill0(void* dst, int count);

#pragma optimize("y", off)
/* Attested name; Gold's tiles own raw geometry rather than TL's COM buffers. */
/* ADDRESS: GOLD 0x00440360 */
/* ADDRESS: GOLDDE 0x00440360 */
void PrepareFloorWater(D3_FLOOR_GOLD* floor)
{
	char name[64];
	char text[256];
	D3_FLOOR_MATERIAL* materials;
	D3_FLOOR_CHUNK* chunk;
	D3_FLOOR_WATER_ROW* strip;
	D3_FLOOR_VERTEX* vertices;
	D3_FLOOR_FACE* face;
	SCENE_RESOURCE* texture;
	WATER_TEXTURE_STYLE style;
	unsigned char* water_mask;
	unsigned char* regions;
	unsigned char found;
	unsigned char open;
	unsigned char inside;
	unsigned char value;
	unsigned char start_value;
	unsigned char end_value;
	int old_count;
	int first;
	int row;
	int col;
	int x;
	int y;
	int i;
	int index;
	int start;
	int cell_col;
	int cell_row;
	unsigned char corners;
	int last_x;
	int last_y;
	int vertex_count;
	int face_count;
	int size;
	int offset;

	old_count = floor->waterRegionCount;
	floor->waterRegionCount = 0;
	if (floor->waterTextureSlot.u8 == 0xff) {
		for (i = 0; i < 8; i++) {
			strcpy(name, floor->textureNames + i * 0x40);
			strupr(name);
			if (strstr(name, "WASSER")) {
				floor->waterTextureSlot.u8 = i;
				break;
			}
		}
	}
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			floor->chunks[y][x].has_water = 0;
		}
	}
	if (floor->waterTextureSlot.u8 < 0xff) {
		found = 0;
		water_mask = m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(water_mask)");
		for (y = 0; y < floor->heightGridSide.s32 - 4; y++) {
			for (x = 0; x < floor->heightGridSide.s32 - 4; x++) {
				index = y * floor->heightGridSide.u32 + x;
				if (floor->textureMap[index] == floor->waterTextureSlot.u8) {
					found = 1;
					cell_row = y / floor->floorCellSpan.s32;
					cell_col = x / floor->floorCellSpan.s32;
					floor->chunks[cell_row][cell_col].has_water = 1;
					if (y % floor->floorCellSpan.s32 == 0 && y > 0) {
						floor->chunks[cell_row - 1][cell_col].has_water = 1;
					}
					if (x % floor->floorCellSpan.s32 == 0 && x > 0) {
						floor->chunks[cell_row][cell_col - 1].has_water = 1;
					}
					if (x % floor->floorCellSpan.s32 == 0 && x > 0 && y % floor->floorCellSpan.s32 == 0 && y > 0) {
						floor->chunks[cell_row - 1][cell_col - 1].has_water = 1;
					}
					water_mask[index] = 0xff;
					water_mask[((x - 1) & floor->gridWrapMask) + y * floor->heightGridSide.u32] = 0xff;
					water_mask[((x + 1) & floor->gridWrapMask) + y * floor->heightGridSide.u32] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x - 1) & floor->gridWrapMask)] = 0xff;
					(water_mask + ((y - 1) & floor->gridWrapMask) * floor->heightGridSide.u32)[x] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x + 1) & floor->gridWrapMask)] = 0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x - 1) & floor->gridWrapMask)] = 0xff;
					(water_mask + ((y + 1) & floor->gridWrapMask) * floor->heightGridSide.u32)[x] = 0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x + 1) & floor->gridWrapMask)] = 0xff;
				}
			}
		}
		if (found) {
			if (floor->waterHeightMap.up) {
				for (index = 0; index < floor->heightGridSide.s32 * floor->heightGridSide.s32; index++) {
					floor->waterHeightMap.up[index] &= water_mask[index];
					if (water_mask[index] == 0xff && floor->waterHeightMap.up[index] == 0) {
						floor->waterHeightMap.up[index] = 0xff;
					}
				}
			}
			else {
				floor->waterHeightMap.vp =
					m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(height)");
				copy0(floor->waterHeightMap.vp, water_mask, floor->heightGridSide.s32 * floor->heightGridSide.s32);
			}
			for (row = 0; row < floor->heightGridSide.s32; row++) {
				open = 0;
				for (col = 0; col < floor->heightGridSide.s32; col++) {
					index = row * floor->heightGridSide.u32 + col;
					if (floor->waterHeightMap.up[index] == 0xff && !open) {
						open = 1;
						start = col;
						if (col > 0 && floor->waterHeightMap.up[index - 1] > 0) {
							start_value =
								((1) > (floor->waterHeightMap.up[index - 1]) ? (1)
																			 : (floor->waterHeightMap.up[index - 1]));
						}
						else {
							start_value =
								((1) > (floor->heightMap.up[index] - 2) ? (1) : (floor->heightMap.up[index] - 2));
						}
					}
					else if (floor->waterHeightMap.up[index] != 0xff && open) {
						open = 0;
						if (floor->waterHeightMap.up[index] > 0) {
							end_value =
								((1) > (floor->waterHeightMap.up[index]) ? (1) : (floor->waterHeightMap.up[index]));
						}
						else {
							end_value =
								((1) > (floor->heightMap.up[index - 1] - 2) ? (1)
																			: (floor->heightMap.up[index - 1] - 2));
						}
						d3_InterpolateByteSpan(
							floor->waterHeightMap.up + row * floor->heightGridSide.u32,
							start,
							col - 1,
							start_value,
							end_value
						);
					}
				}
				if (open) {
					end_value =
						((1) > (floor->heightMap.up[(row + 1) * floor->heightGridSide.u32 - 1] - 2)
							 ? (1)
							 : (floor->heightMap.up[(row + 1) * floor->heightGridSide.u32 - 1] - 2));
					d3_InterpolateByteSpan(
						floor->waterHeightMap.up + row * floor->heightGridSide.u32,
						start,
						floor->heightGridSide.u32 - 1,
						start_value,
						end_value
					);
				}
			}
			for (row = 0; row < floor->heightGridSide.s32; row++) {
				for (col = 0; col < floor->heightGridSide.s32; col++) {
					corners = floor->textureMap[row * floor->heightGridSide.u32 + col] == floor->waterTextureSlot.u8;
					corners = (corners << 1) |
							  (floor->textureMap[((row + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 + col] ==
							   floor->waterTextureSlot.u8);
					corners = (corners << 1) |
							  (floor->textureMap[row * floor->heightGridSide.u32 + ((col + 1) & floor->gridWrapMask)] ==
							   floor->waterTextureSlot.u8);
					corners = (corners << 1) | (floor->textureMap
													[((row + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
													 ((col + 1) & floor->gridWrapMask)] == floor->waterTextureSlot.u8);
					switch (corners) {
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						floor->fullResolutionSubdivision.up[row * floor->heightGridSide.u32 + col] &= 0x7f;
						break;
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						floor->fullResolutionSubdivision.up[row * floor->heightGridSide.u32 + col] |= 0x80;
						break;
					}
				}
			}
			regions = m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(CalcRegions)");
			fill_bytes(regions, 0xff, floor->heightGridSide.s32 * floor->heightGridSide.s32);
			for (y = 0; y < floor->heightGridSide.s32 - 1; y++) {
				for (x = 0; x < floor->heightGridSide.s32 - 1; x++) {
					if (regions[y * floor->heightGridSide.u32 + x] == 0xff &&
						floor->waterHeightMap.up[y * floor->heightGridSide.u32 + x] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide.u32 + x] > 0 &&
						floor->waterHeightMap.up[y * floor->heightGridSide.u32 + x + 1] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide.u32 + x + 1] > 0) {
						regions[y * floor->heightGridSide.u32 + x] = 0xfe;
					}
				}
			}
			for (y = 0; y < floor->heightGridSide.s32 - 1; y++) {
				for (col = 0; col < floor->heightGridSide.s32 - 1; col++) {
					if (regions[y * floor->heightGridSide.u32 + col] == 0xfe) {
						d3_FillWaterRegion(regions, floor->heightGridSide.s32, col, y, 0xfe, floor->waterRegionCount++);
					}
				}
			}
			if (floor->waterRegionCount != old_count) {
				materials = m_alloc(floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL), "d3_fl:Water(Regions)");
				if (old_count > floor->waterRegionCount) {
					copy0(materials, floor->waterRegions.vp, floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL));
				}
				else {
					first = 0;
					if (old_count > 0) {
						copy0(materials, floor->waterRegions.vp, old_count * sizeof(D3_FLOOR_MATERIAL));
						first = old_count;
					}
					texture = (SCENE_RESOURCE*) d3_FindTextureByName("EF_WASS_06A_2T_W_AN0");
					if (!texture) {
						style.value = 0;
						style.alpha = 0xac;
						texture = d3_LoadOrReuseTexture("EF_WASS_06A_2T_W_AN0", style.value, 0, 0);
						if (texture) {
							d3_LoadTextureSurface(texture, 0);
						}
					}
					for (row = first; row < floor->waterRegionCount; row++) {
						materials[row].active_texture = (int) texture;
						materials[row].base_texture = (char*) texture;
						if (texture) {
							*(int*) &materials[row].brightness_base = *(int*) &texture->alpha;
							if (first < floor->waterRegionCount - 1) {
								d3_AddRefTexture(texture, 1);
							}
						}
						else {
							*(int*) &materials[row].brightness_base = 0;
						}
						materials[row].brightness_scale = 63.0f;
						materials[row].wave_phase_rate[0] = 0.023f;
						materials[row].wave_phase_rate[1] = 0.02f;
						materials[row].wave_phase_rate[2] = 0.027f;
						materials[row].wave_phase_rate[3] = 0.03f;
						materials[row].wave_amplitude[0] = 1.0f;
						materials[row].wave_amplitude[1] = 1.0f;
						materials[row].wave_amplitude[2] = 1.0f;
						materials[row].wave_amplitude[3] = 31.0f;
						materials[row].u_scroll_rate = 0.0f;
						materials[row].v_scroll_rate = 0.0f;
						materials[row].last_update_time = gm_GameTicks;
						materials[row].v_scroll = 0.0f;
						materials[row].u_scroll = 0.0f;
						materials[row].wave_phase[0] = 0.0f;
						materials[row].wave_phase[1] = 0.0f;
						materials[row].wave_phase[2] = 0.0f;
						materials[row].wave_phase[3] = 0.0f;
					}
				}
				if (floor->waterRegions.vp) {
					m_FreeTracked(floor->waterRegions.vp);
					floor->waterRegions.vp = 0;
				}
				floor->waterRegions.vp = materials;
			}
			for (row = 0; row < 8; row++) {
				for (col = 0; col < 8; col++) {
					if (floor->chunks[row][col].has_water) {
						chunk = &floor->chunks[row][col];
						if (!chunk->water_rows) {
							chunk->water_rows = m_alloc(
								floor->floorCellSpan.s32 * floor->floorCellSpan.s32 / 2 * sizeof(D3_FLOOR_WATER_ROW),
								"d3_fl:Water(strips)"
							);
						}
						strip = chunk->water_rows;
						vertex_count = 0;
						face_count = 0;
						last_y = row == 7 ? floor->heightGridSide.u32 - 4 : (row + 1) * floor->floorCellSpan.u32;
						for (y = row * floor->floorCellSpan.u32; y <= last_y; y++) {
							inside = 0;
							last_x = col == 7 ? floor->heightGridSide.u32 - 4 : (col + 1) * floor->floorCellSpan.u32;
							for (x = col * floor->floorCellSpan.u32; x <= last_x; x++) {
								index =
									(y & floor->gridWrapMask) * floor->heightGridSide.u32 + (x & floor->gridWrapMask);
								if (!inside) {
									if (floor->waterHeightMap.up[index] > 0 &&
										((y < (row + 1) * floor->floorCellSpan.s32 &&
										  x < (col + 1) * floor->floorCellSpan.s32 && regions[index] < 0xff) ||
										 (y > row * floor->floorCellSpan.s32 &&
										  regions[index - floor->heightGridSide.u32] < 0xff) ||
										 (x > col * floor->floorCellSpan.s32 && regions[index - 1] < 0xff))) {
										inside = 1;
										strip->row = y;
										strip->first = x;
										strip->f00 = vertex_count;
										strip->material = 0xff;
									}
								}
								else if (floor->waterHeightMap.up[index] == 0) {
									inside = 0;
									strip->last = x - 1;
									if (strip->first < strip->last) {
										vertex_count += strip->last - strip->first + 1;
										strip++;
									}
								}
								if (y < (row + 1) * floor->floorCellSpan.s32 &&
									x < (col + 1) * floor->floorCellSpan.s32 && regions[index] < 0xff) {
									face_count += 2;
								}
							}
							if (inside) {
								strip->last = (col + 1) * floor->floorCellSpan.u32;
								if (strip->first < strip->last) {
									vertex_count += strip->last - strip->first + 1;
									strip++;
								}
							}
						}
						strip->row = -1;
						if (chunk->water_vertices && chunk->water_vertex_count != vertex_count) {
							m_FreeTracked(chunk->water_vertices);
							chunk->water_vertices = 0;
						}
						chunk->water_vertex_count = vertex_count;
						if (!chunk->water_vertices) {
							chunk->water_vertices =
								m_alloc(vertex_count * sizeof(D3_FLOOR_VERTEX), "d3_fl:Water(points)");
						}
						else {
							fill0(chunk->water_vertices, vertex_count * sizeof(D3_FLOOR_VERTEX));
						}
						vertices = chunk->water_vertices;
						for (i = 0; i < chunk->water_vertex_count; i++) {
							vertices[i].f48 = 0;
							vertices[i].flags = 0;
							vertices[i].diffuse.color = vertices[i].specular = 0x7fffffff;
						}
						if (chunk->water_faces && chunk->water_face_count != face_count) {
							m_FreeTracked(chunk->water_faces);
							chunk->water_faces = 0;
						}
						chunk->water_face_count = face_count;
						if (!chunk->water_faces) {
							chunk->water_faces = m_alloc(face_count * sizeof(D3_FLOOR_FACE), "d3_fl:Water(polys)");
						}
						else {
							fill0(chunk->water_faces, face_count * sizeof(D3_FLOOR_FACE));
						}
						face = chunk->water_faces;
						for (y = row * floor->floorCellSpan.u32; y < (row + 1) * floor->floorCellSpan.s32; y++) {
							for (x = col * floor->floorCellSpan.u32; x < (col + 1) * floor->floorCellSpan.s32; x++) {
								index =
									(y & floor->gridWrapMask) * floor->heightGridSide.u32 + (x & floor->gridWrapMask);
								if (regions[index] < 0xff) {
									WATER_FACE(face, x, y, x + 1, y + 1, x, y + 1, &d3_FloorWaterLowerUv);
									face++;
									WATER_FACE(face, x, y, x + 1, y, x + 1, y + 1, &d3_FloorWaterUpperUv);
									face++;
								}
							}
						}
						size = floor->floorCellSpan.s32 * floor->floorCellSpan.s32 / 2;
						strip = chunk->water_rows;
						i = 0;
						while (strip->row != -1) {
							if (strip->material == 0xff) {
								sprintf(
									text,
									"PrepareFloorWater: removed region @ %i:[%i - %i] idx %i (hsize = %i)",
									strip->row,
									strip->first,
									strip->last,
									strip->f00,
									floor->heightGridSide.s32
								);
								memmove(strip, strip + 1, (size - (i + 1)) * sizeof(D3_FLOOR_WATER_ROW));
								size--;
							}
							else {
								strip++;
								i++;
							}
						}
					}
				}
			}
			m_FreeTracked(regions);
		}
		else {
			floor->waterTextureSlot.u8 = 0xff;
		}
		m_FreeTracked(water_mask);
	}
	for (row = 0; row < 8; row++) {
		for (col = 0; col < 8; col++) {
			if (!floor->chunks[row][col].has_water) {
				if (floor->chunks[row][col].water_rows) {
					m_FreeTracked(floor->chunks[row][col].water_rows);
					floor->chunks[row][col].water_rows = 0;
				}
				if (floor->chunks[row][col].water_vertices) {
					m_FreeTracked(floor->chunks[row][col].water_vertices);
					floor->chunks[row][col].water_vertices = 0;
				}
				if (floor->chunks[row][col].water_faces) {
					m_FreeTracked(floor->chunks[row][col].water_faces);
					floor->chunks[row][col].water_faces = 0;
				}
			}
		}
	}
	if (floor->waterTextureSlot.u8 == 0xff) {
		if (floor->waterRegions.vp) {
			for (i = 0; i < floor->waterRegionCount; i++) {
				d3_ReleaseTexture((SCENE_RESOURCE*) ((D3_FLOOR_MATERIAL*) floor->waterRegions.vp)[i].base_texture);
			}
			m_FreeTracked(floor->waterRegions.vp);
			floor->waterRegions.vp = 0;
		}
		floor->waterRegionCount = 0;
		if (floor->waterHeightMap.vp) {
			m_FreeTracked(floor->waterHeightMap.vp);
			floor->waterHeightMap.vp = 0;
		}
	}
	floor->renderFlags.u8 |= 1;
}
#pragma optimize("", on)

#endif

/* ADDRESS: GOLD 0x00441270 */
/* ADDRESS: GOLDTL 0x0043c140 */
/* ADDRESS: GOLDDETL 0x00434e00 */
/* ADDRESS: GOLDDE 0x00441270 */
char d3_IsFloorBlockUniform(int* img, int x, int y, int n)
{
	unsigned char c = 0xff;
	int i;
	int j;
	int off;

	for (j = y; j <= y + n; j++) {
		for (i = x; i <= x + n; i++) {
			off = (img[3] & j) * img[0] + (img[3] & i);
			if (c == 0xff) {
				c = ((unsigned char*) img[5])[off];
			}
			else if (c != ((unsigned char*) img[5])[off]) {
				return 0;
			}
		}
	}
	return 1;
}

#if !defined(REBREW_GOLD)
void d3_MarkFloorUniformBlocks(int* floor)
{
	unsigned char div[3];
	int k;
	int d;
	int m;
	int i;
	int j;

	div[0] = 1;
	div[1] = 2;
	div[2] = 4;
	for (k = 0; k < 3; k++) {
		d = div[k];
		m = floor[0] / d;
		for (j = 0; j < m; j++) {
			for (i = 0; i < m; i++) {
				if (d3_IsFloorBlockUniform(floor, i * d, j * d, d)) {
					((unsigned char*) floor[9 + k])[j * m + i] |= 0x40;
				}
				else {
					((unsigned char*) floor[9 + k])[j * m + i] &= 0xbf;
				}
			}
		}
	}
	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
}

#endif
/* ADDRESS: GOLDTL 0x0043c2c0 */
/* ADDRESS: GOLDDETL 0x00434e90 */
/* ADDRESS: GOLD 0x00441300 */
/* ADDRESS: GOLDDE 0x00441300 */
void d3_BuildFloorGeometry(int* floor)
{
	unsigned char steps[3];
	int mask, size;
	int x, y, i;
	int k; /* detail level, then row of a tile */
	int tile_x, tile_y;
	unsigned char lowest, highest;

	steps[0] = 1;
	steps[1] = 2;
	steps[2] = 4;
	mask = ((D3_FLOOR_HEAD*) (floor))->mask;
	size = ((D3_FLOOR_HEAD*) (floor))->size;
	for (y = 0; y < size; y++) {
		for (x = 0; x < size; x++) {
			int next_row = ((y + 1) & mask) * size;

			((D3_FLOOR_HEAD*) (floor))->divide[0][y * size + x] =
				((abs(((D3_FLOOR_HEAD*) (floor))->heights[y * size + x] -
					  ((D3_FLOOR_HEAD*) (floor))->heights[next_row + ((x + 1) & mask)]) <=
				  abs(((D3_FLOOR_HEAD*) (floor))->heights[y * size + ((x + 1) & mask)] -
					  ((D3_FLOOR_HEAD*) (floor))->heights[next_row + x])) *
					 2 |
				 d3_IsFloorBlockUniform(floor, x, y, 1)) *
				0x40;
		}
	}
	for (k = 1; k < 3; k++) {
		int step = steps[k];

		size = ((D3_FLOOR_HEAD*) (floor))->size / step;
		for (y = 0; y < size; y++) {
			for (x = 0; x < size; x++) {
				((D3_FLOOR_HEAD*) (floor))->divide[k][y * size + x] =
					((abs(((D3_FLOOR_HEAD*) (floor))->heights[(((D3_FLOOR_HEAD*) (floor))->size * y + x) * step] -
						  ((D3_FLOOR_HEAD*) (floor))
							  ->heights
								  [((y * step + step) & mask) * ((D3_FLOOR_HEAD*) (floor))->size +
								   ((x * step + step) & mask)]) <=
					  abs(((D3_FLOOR_HEAD*) (floor))
							  ->heights[((D3_FLOOR_HEAD*) (floor))->size * step * y + ((x * step + step) & mask)] -
						  ((D3_FLOOR_HEAD*) (floor))
							  ->heights[((y * step + step) & mask) * ((D3_FLOOR_HEAD*) (floor))->size + x * step])) *
						 2 |
					 d3_IsFloorBlockUniform(floor, x * step, y * step, step)) *
					0x40;
			}
		}
	}
	PrepareFloorWater((void*) floor);
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			highest = 0;
			tile_x = x * ((D3_FLOOR_HEAD*) (floor))->span;
			lowest = 0xff;
			tile_y = y * ((D3_FLOOR_HEAD*) (floor))->span;
			for (k = 0; k <= ((D3_FLOOR_HEAD*) (floor))->span; k++) {
				for (i = 0; i <= ((D3_FLOOR_HEAD*) (floor))->span; i++) {
					int at = ((tile_x + i) & mask) + ((tile_y + k) & mask) * ((D3_FLOOR_HEAD*) (floor))->size;

					highest = max(highest, ((D3_FLOOR_HEAD*) (floor))->heights[at]);
					lowest = min(lowest, ((D3_FLOOR_HEAD*) (floor))->heights[at]);
					if (((D3_FLOOR_HEAD*) (floor))->water) {
						int water_at = ((tile_x + i) & mask) + ((tile_y + k) & mask) * ((D3_FLOOR_HEAD*) (floor))->size;

						if (((D3_FLOOR_HEAD*) (floor))->water[water_at] > 0) {
							highest = max(highest, ((D3_FLOOR_HEAD*) (floor))->water[water_at]);
							lowest = min(lowest, ((D3_FLOOR_HEAD*) (floor))->water[water_at]);
						}
					}
				}
			}
			((D3_TILE_BOUNDS(*)[8])((char*) (floor) + TILE_BOUNDS_AT))[y][x].highest = highest;
			((D3_TILE_BOUNDS(*)[8])((char*) (floor) + TILE_BOUNDS_AT))[y][x].lowest = lowest;
			((D3_TILE_BOUNDS(*)[8])((char*) (floor) + TILE_BOUNDS_AT))[y][x].previous_step = 0xff;
		}
	}
#if !defined(REBREW_GOLD)
	((D3_FLOOR_TL*) floor)->textureJitter = 0.05f;
	((D3_FLOOR_TL*) floor)->textureStep = 0.25f;
	d3_BuildTerrainTileMeshes((D3_FLOOR_TL*) floor);
	d3_RebuildFloorMeshes((char*) floor);
	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
#else
	/* Native 44163e..441648 returns after marking the Gold floor dirty. */
	((D3_FLOOR_GOLD*) floor)->renderFlags.u8 |= 1;
#endif
}

/* Copies size bytes from src to dst. */
__inline static void copy0(void* dst, void* src, int count)
{
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (dst);
		const char* copy_src_ = (const char*) (src);
		int copy_len_ = (int) (count);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: bytewise up to a 4-byte destination boundary, then dwords,
	 * then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves those it
	 * sees used. Asm because the original likely used an inline asm copy macro,
	 * and no MSVC 6 memcpy spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov esi, src         ; esi = source
		mov ebx, count       ; ebx = byte count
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
#endif
}

/* Sets size bytes at dst to value. */
__inline static void fill_bytes(void* dst, int value, int count)
{
	int fill;

	fill = value;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (dst);
		int fill_len_ = (int) (count);

		while (fill_len_-- > 0) {
			*fill_dst_++ = (char) fill;
		}
	}
#else
	/* Block fill, split like the copy above. Clobbers eax, ebx, ecx and edi.
	 * Asm for the same reason (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov eax, fill        ; eax = fill value
		mov ebx, count       ; ebx = byte count
		mov ah, al           ; replicate the fill byte into ah
		shl eax, 0x10        ; move the two fill bytes to the high word
		mov ecx, eax         ; copy them
		shr ecx, 0x10        ; back down to the low word
		add eax, ecx         ; eax = fill byte in all four bytes
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L3         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L3:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
#endif
}

#if !defined(REBREW_GOLD)
/* Sets size bytes at dst to 0. */
__inline static void fill0_d3_BuildTerrainTileMeshes(void* dst, int count)
{
	int n;

	n = count;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (dst);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill, split like the copy above. Clobbers eax, ebx, ecx and edi.
	 * Asm for the same reason (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L2         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L2:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
#endif
}

#pragma optimize("y", off)
/* Builds the vertex and index lists of each texture for the 8 by 8 cells. A square with one texture goes to the
 * unique list of that texture, a square with several to the blend list of each. The texture set that draws the fewest
 * blended squares twice is searched first. */
/* ADDRESS: GOLDTL 0x0043c640 */
/* ADDRESS: GOLDDETL 0x00435210 */
void d3_BuildTerrainTileMeshes(D3_FLOOR_TL* floor)
{
	unsigned char* squares;
	unsigned char* overdraw;
	unsigned char* best_overdraw;
	int* vertex_map;
	D3_FLOOR_MESH* mesh;
	int* attributes;
	int x, y, i, texture;
	int mask, best_mask, best_score, score, bits;
	int unique_squares, blend_squares;
	int top_left, top_right, bottom_left, bottom_right;
	float u, v, u_jitter, v_jitter;

	for (y = 0; y < floor->heightGridSide - 1; y++) {
		for (x = 0; x < floor->heightGridSide - 1; x++) {
			if (floor->textureMap.up[y * floor->heightGridSide + x] !=
				floor->textureMap.up[(y + 1) * floor->heightGridSide + x + 1]) {
				floor->subdivision[y * floor->heightGridSide + x] |= 0x80;
			}
			else if (
				floor->textureMap.up[y * floor->heightGridSide + x + 1] !=
				floor->textureMap.up[(y + 1) * floor->heightGridSide + x]
			) {
				floor->subdivision[y * floor->heightGridSide + x] &= 0x7f;
			}
		}
	}
	squares = m_alloc(floor->floorCellSpan * floor->floorCellSpan, "d3fl:MaterialSubMap");
	overdraw = m_alloc(floor->floorCellSpan * floor->floorCellSpan, "d3fl:OverDrawSubMap");
	best_overdraw = m_alloc(floor->floorCellSpan * floor->floorCellSpan, "d3fl:BestOverDrawSubMap");
	vertex_map = m_alloc((floor->floorCellSpan + 1) * (floor->floorCellSpan + 1) * sizeof(int), "d3fl:VertexSubMap");
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			best_mask = -1;
			best_score = 0x40000000;
			for (mask = 1; mask < 0x100 && best_score > 0; mask++) {
				int row, col;

				for (bits = mask, i = 0; bits > 0; bits >>= 1, i++) {
					if ((bits & 1) == 1 && floor->textureHandles[i] == 0) {
						break;
					}
				}
				if (bits == 0) {
					fill0_d3_BuildTerrainTileMeshes(overdraw, floor->floorCellSpan * floor->floorCellSpan);
					for (row = y * floor->floorCellSpan;
						 row < ((floor->heightGridSide - 1) < ((y + 1) * floor->floorCellSpan)
									? (floor->heightGridSide - 1)
									: ((y + 1) * floor->floorCellSpan));
						 row++) {
						for (col = x * floor->floorCellSpan;
							 col < ((floor->heightGridSide - 1) < ((x + 1) * floor->floorCellSpan)
										? (floor->heightGridSide - 1)
										: ((x + 1) * floor->floorCellSpan));
							 col++) {
							for (bits = mask, i = 0; i < 8; bits >>= 1, i++) {
								if ((floor->textureMap.up[row * floor->heightGridSide + col] == i ||
									 floor->textureMap.up[row * floor->heightGridSide + col + 1] == i ||
									 floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == i ||
									 floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == i) &&
									!(floor->textureMap.up[row * floor->heightGridSide + col] == i &&
									  floor->textureMap.up[row * floor->heightGridSide + col + 1] == i &&
									  floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == i &&
									  floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == i)) {
									overdraw
										[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
										 x * floor->floorCellSpan] |= 0x10;
									if ((bits & 1) == 1) {
										overdraw
											[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
											 x * floor->floorCellSpan]++;
									}
								}
							}
						}
					}
					score = 0;
					for (row = 0; row < floor->floorCellSpan && score < 0x40000000; row++) {
						for (col = 0; col < floor->floorCellSpan; col++) {
							if ((overdraw[row * floor->floorCellSpan + col] & 0x10) == 0x10) {
								if ((overdraw[row * floor->floorCellSpan + col] & 0xf) == 0) {
									score = 0x40000000;
									break;
								}
								score += (overdraw[row * floor->floorCellSpan + col] & 0xf) - 1;
							}
						}
					}
					if (score < best_score) {
						best_score = score;
						best_mask = mask;
						copy0(best_overdraw, overdraw, floor->floorCellSpan * floor->floorCellSpan);
					}
				}
			}
			for (i = 0; i < 8; i++) {
				floor->cells[y][x].meshes[i].state = 2;
			}
			if (best_score < 0x40000000) {
				for (bits = best_mask, i = 0; bits > 0; bits >>= 1, i++) {
					floor->cells[y][x].meshes[i].state = (bits & 1) == 1 ? 1 : 2;
				}
			}
			for (texture = 0; texture < 8; texture++) {
				int row, col;

				mesh = &floor->cells[y][x].meshes[texture];
				blend_squares = 0;
				unique_squares = 0;
				mesh->blendVertexCount = 0;
				mesh->uniqueVertexCount = 0;
				mesh->blendFaceCount = 0;
				mesh->uniqueFaceCount = 0;
				if (mesh->uniqueVertices != 0) {
					m_FreeTracked(mesh->uniqueVertices);
					mesh->uniqueVertices = 0;
				}
				if (mesh->blendVertices != 0) {
					m_FreeTracked(mesh->blendVertices);
					mesh->blendVertices = 0;
				}
				if (mesh->blendVertices != 0) {
					m_FreeTracked(mesh->blendVertices);
					mesh->blendVertices = 0;
				}
				if (mesh->uniqueIndices != 0) {
					m_FreeTracked(mesh->uniqueIndices);
					mesh->uniqueIndices = 0;
				}
				if (mesh->blendIndices != 0) {
					m_FreeTracked(mesh->blendIndices);
					mesh->blendIndices = 0;
				}
				if (mesh->blendAttributes != 0) {
					m_FreeTracked(mesh->blendAttributes);
					mesh->blendAttributes = 0;
				}
				fill0_d3_BuildTerrainTileMeshes(squares, floor->floorCellSpan * floor->floorCellSpan);
				for (row = y * floor->floorCellSpan;
					 row < ((floor->heightGridSide - 1) < ((y + 1) * floor->floorCellSpan)
								? (floor->heightGridSide - 1)
								: ((y + 1) * floor->floorCellSpan));
					 row++) {
					for (col = x * floor->floorCellSpan;
						 col < ((floor->heightGridSide - 1) < ((x + 1) * floor->floorCellSpan)
									? (floor->heightGridSide - 1)
									: ((x + 1) * floor->floorCellSpan));
						 col++) {
						if (floor->textureMap.up[row * floor->heightGridSide + col] == texture &&
							floor->textureMap.up[row * floor->heightGridSide + col + 1] == texture &&
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == texture &&
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == texture) {
							squares
								[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
								 x * floor->floorCellSpan] = 1;
							unique_squares++;
						}
						else if (
							floor->textureMap.up[row * floor->heightGridSide + col] == texture ||
							floor->textureMap.up[row * floor->heightGridSide + col + 1] == texture ||
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == texture ||
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == texture
						) {
							squares
								[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
								 x * floor->floorCellSpan] = 2;
							blend_squares++;
						}
					}
				}
				if (unique_squares > 0) {
					int vertices, count, rows, cols;
					unsigned short* indices;

					vertices = unique_squares * 4;
					fill_bytes(vertex_map, -1, (floor->floorCellSpan + 1) * (floor->floorCellSpan + 1) * sizeof(int));
					for (row = 0; row < floor->floorCellSpan; row++) {
						for (col = 0; col < floor->floorCellSpan; col++) {
							if (squares[row * floor->floorCellSpan + col] == 1) {
								if (col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[row * floor->floorCellSpan + col + 1] == 1 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 1) {
									vertices -= 3;
								}
								else if (
									col < floor->floorCellSpan - 1 && squares[row * floor->floorCellSpan + col + 1] == 1
								) { /* native keeps both branches; NOLINT(bugprone-branch-clone) */
									vertices -= 2;
								}
								else if (
									row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 1
								) {
									vertices -= 2;
								}
								else if (
									col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col + 1] == 1
								) {
									vertices -= 1;
								}
							}
						}
					}
					mesh->uniqueVertexCount = vertices;
					mesh->uniqueVertices = m_alloc(vertices * sizeof(int), "d3fl:UniqueVertexIndices");
					mesh->uniqueFaceCount = unique_squares * 2;
					mesh->uniqueIndices =
						m_alloc(mesh->uniqueFaceCount * 3 * sizeof(unsigned short), "d3fl:UniqueIndices");
					indices = mesh->uniqueIndices;
					if (x == 7) {
						cols = floor->floorCellSpan - 4;
					}
					else {
						cols = floor->floorCellSpan;
					}
					if (y == 7) {
						rows = floor->floorCellSpan - 4;
					}
					else {
						rows = floor->floorCellSpan;
					}
					count = 0;
					mesh->uniqueFaceCount = 0;
					for (row = 0; row < rows; row++) {
						for (col = 0; col < cols; col++) {
							if (squares[row * floor->floorCellSpan + col] == 1) {
								top_left = row * (floor->floorCellSpan + 1) + col;
								top_right = row * (floor->floorCellSpan + 1) + col + 1;
								bottom_left = (row + 1) * (floor->floorCellSpan + 1) + col;
								bottom_right = (row + 1) * (floor->floorCellSpan + 1) + col + 1;

								if (vertex_map[top_left] == -1) {
									mesh->uniqueVertices[count] = POINT(row, col) + 0xff000000;
									vertex_map[top_left] = count;
									count++;
									SET_TEXTURE_COORDS(row, col, col == 0, row == 0);
								}
								if (vertex_map[top_right] == -1) {
									mesh->uniqueVertices[count] = POINT(row, col + 1) + 0xff000000;
									vertex_map[top_right] = count;
									count++;
									SET_TEXTURE_COORDS(row, col + 1, col == floor->floorCellSpan - 1, row == 0);
								}
								if (vertex_map[bottom_left] == -1) {
									mesh->uniqueVertices[count] = POINT(row + 1, col) + 0xff000000;
									vertex_map[bottom_left] = count;
									count++;
									SET_TEXTURE_COORDS(row + 1, col, col == 0, row == floor->floorCellSpan - 1);
								}
								if (vertex_map[bottom_right] == -1) {
									mesh->uniqueVertices[count] = POINT(row + 1, col + 1) + 0xff000000;
									vertex_map[bottom_right] = count;
									count++;
									SET_TEXTURE_COORDS(
										row + 1,
										col + 1,
										col == floor->floorCellSpan - 1,
										row == floor->floorCellSpan - 1
									);
								}
								if (floor->subdivision[POINT(row, col)] & 0x80) {
									indices[0] = vertex_map[top_left];
									indices[1] = vertex_map[top_right];
									indices[2] = vertex_map[bottom_left];
									indices[3] = vertex_map[bottom_left];
									indices[4] = vertex_map[top_right];
									indices[5] = vertex_map[bottom_right];
									indices += 6;
								}
								else {
									indices[0] = vertex_map[bottom_left];
									indices[1] = vertex_map[top_left];
									indices[2] = vertex_map[bottom_right];
									indices[3] = vertex_map[bottom_right];
									indices[4] = vertex_map[top_left];
									indices[5] = vertex_map[top_right];
									indices += 6;
								}
								mesh->uniqueFaceCount += 2;
							}
						}
					}
					mesh->uniqueVertexCount = count;
				}
				if (blend_squares > 0) {
					int vertices, count, rows, cols;
					unsigned short* indices;

					vertices = blend_squares * 4;
					mesh->blended = 0;
					fill_bytes(vertex_map, -1, (floor->floorCellSpan + 1) * (floor->floorCellSpan + 1) * sizeof(int));
					for (row = 0; row < floor->floorCellSpan; row++) {
						for (col = 0; col < floor->floorCellSpan; col++) {
							if (squares[row * floor->floorCellSpan + col] == 2) {
								if (col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[row * floor->floorCellSpan + col + 1] == 2 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 2) {
									vertices -= 3;
								}
								else if (
									col < floor->floorCellSpan - 1 && squares[row * floor->floorCellSpan + col + 1] == 2
								) { /* native keeps both branches; NOLINT(bugprone-branch-clone) */
									vertices -= 2;
								}
								else if (
									row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 2
								) {
									vertices -= 2;
								}
								else if (
									col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col + 1] == 2
								) {
									vertices -= 1;
								}
							}
						}
					}
					mesh->blendVertexCount = vertices;
					mesh->blendVertices = m_alloc(vertices * sizeof(int), "d3fl:BlendVertexIndices");
					mesh->blendFaceCount = blend_squares * 2;
					mesh->blendIndices =
						m_alloc(mesh->blendFaceCount * 3 * sizeof(unsigned short), "d3fl:BlendIndices");
					indices = mesh->blendIndices;
					mesh->blendAttributes = m_alloc(mesh->blendFaceCount * sizeof(int), "d3fl:BlendAttributes");
					attributes = mesh->blendAttributes;
					cols = x == 7 ? floor->floorCellSpan - 4 : floor->floorCellSpan;
					rows = y == 7 ? floor->floorCellSpan - 4 : floor->floorCellSpan;
					count = 0;
					mesh->blendFaceCount = 0;
					for (row = 0; row < rows; row++) {
						for (col = 0; col < cols; col++) {
							if (squares[row * floor->floorCellSpan + col] == 2) {
								top_left = row * (floor->floorCellSpan + 1) + col;
								top_right = row * (floor->floorCellSpan + 1) + col + 1;
								bottom_left = (row + 1) * (floor->floorCellSpan + 1) + col;
								bottom_right = (row + 1) * (floor->floorCellSpan + 1) + col + 1;

								if (vertex_map[top_left] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row, col)] == texture ? 0xff000000 : 0) +
										POINT(row, col);
									vertex_map[top_left] = count;
									count++;
									SET_TEXTURE_COORDS2(row, col, col == 0, row == 0);
								}
								if (vertex_map[top_right] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row, col + 1)] == texture ? 0xff000000 : 0) +
										POINT(row, col + 1);
									vertex_map[top_right] = count;
									count++;
									SET_TEXTURE_COORDS2(row, col + 1, col == floor->floorCellSpan - 1, row == 0);
								}
								if (vertex_map[bottom_left] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row + 1, col)] == texture ? 0xff000000 : 0) +
										POINT(row + 1, col);
									vertex_map[bottom_left] = count;
									count++;
									SET_TEXTURE_COORDS2(row + 1, col, col == 0, row == floor->floorCellSpan - 1);
								}
								if (vertex_map[bottom_right] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row + 1, col + 1)] == texture ? 0xff000000 : 0) +
										POINT(row + 1, col + 1);
									vertex_map[bottom_right] = count;
									count++;
									SET_TEXTURE_COORDS2(
										row + 1,
										col + 1,
										col == floor->floorCellSpan - 1,
										row == floor->floorCellSpan - 1
									);
								}
								if (mesh->state == 1 && (best_overdraw[row * floor->floorCellSpan + col] & 0xf) > 1) {
									best_overdraw[row * floor->floorCellSpan + col]--;
									attributes[1] = attributes[0] = 1;
									mesh->blended = 1;
								}
								attributes += 2;
								if (floor->subdivision[POINT(row, col)] & 0x80) {
									indices[0] = vertex_map[top_left];
									indices[1] = vertex_map[top_right];
									indices[2] = vertex_map[bottom_left];
									indices[3] = vertex_map[bottom_left];
									indices[4] = vertex_map[top_right];
									indices[5] = vertex_map[bottom_right];
									indices += 6;
								}
								else {
									indices[0] = vertex_map[bottom_left];
									indices[1] = vertex_map[top_left];
									indices[2] = vertex_map[bottom_right];
									indices[3] = vertex_map[bottom_right];
									indices[4] = vertex_map[top_left];
									indices[5] = vertex_map[top_right];
									indices += 6;
								}
								mesh->blendFaceCount += 2;
							}
						}
					}
					if (mesh->blended == 0) {
						m_FreeTracked(mesh->blendAttributes);
						mesh->blendAttributes = 0;
					}
					mesh->blendVertexCount = count;
				}
			}
		}
	}
	m_FreeTracked(vertex_map);
	m_FreeTracked(overdraw);
	m_FreeTracked(best_overdraw);
	m_FreeTracked(squares);
}
#pragma optimize("", on)

#endif
/* Sets size bytes at dst to 0. */
__inline static void fill0(void* dst, int count)
{
	void* d;
	int n;

	n = count;
	d = dst;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill, split like the copy above. Clobbers eax, ebx, ecx and edi.
	 * Asm for the same reason (docs/handwritten-asm.md). */
	__asm {
		mov edi, d         ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L2         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L2:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
#endif
}

#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0043db70 */
/* ADDRESS: GOLDDETL 0x00436740 */
void PrepareFloorWater(D3_FLOOR_TL* floor)
{
	char name[64];
	char text[256];
	unsigned char used[256];
	D3_FLOOR_MATERIAL* materials;
	D3_FLOOR_CELL* cell;
	D3_FLOOR_WATER_ROW* strip;
	WATER_DRAW_RECORD* records;
	WATER_TEXTURE* texture;
	WATER_TEXTURE_STYLE style;
	unsigned char* water_mask;
	unsigned char* regions;
	unsigned char found;
	unsigned char open;
	unsigned char inside;
	unsigned char value;
	unsigned char start_value;
	unsigned char end_value;
	int old_count;
	int first;
	int row;
	int col;
	int x;
	int y;
	int i;
	int pos;
	int index;
	int start;
	int cell_col;
	int cell_row;
	unsigned char corners;
	int last_x;
	int last_y;
	int vertex_count;
	int face_count;
	int size;
	int draw_count;
	int region;
	unsigned int tag;
	int index_count;
	int first_index;
	int minimum;
	int maximum;
	int a;
	int b;
	int c;

	old_count = floor->waterRegionCount;
	floor->waterRegionCount = 0;
	if (floor->waterTextureSlot == 0xff) {
		for (i = 0; i < 8; i++) {
			strcpy(name, floor->textureNames + i * 0x40);
			strupr(name);
			if (strstr(name, "WASSER")) {
				floor->waterTextureSlot = i;
				break;
			}
		}
	}
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			floor->cells[y][x].waterCellEnabled = 0;
		}
	}
	if (floor->waterTextureSlot < 0xff) {
		found = 0;
		water_mask = m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Water(water_mask)");
		for (y = 0; y < floor->heightGridSide - 4; y++) {
			for (x = 0; x < floor->heightGridSide - 4; x++) {
				pos = y * floor->heightGridSide + x;
				if (floor->textureMap.up[pos] == floor->waterTextureSlot) {
					found = 1;
					i = y / floor->floorCellSpan;
					cell_col = x / floor->floorCellSpan;
					cell = &floor->cells[i][cell_col];
					cell->waterCellEnabled = 1;
					if (y % floor->floorCellSpan == 0 && y > 0) {
						floor->cells[i - 1][cell_col].waterCellEnabled = 1;
					}
					if (x % floor->floorCellSpan == 0 && x > 0) {
						floor->cells[i][cell_col - 1].waterCellEnabled = 1;
					}
					if (x % floor->floorCellSpan == 0 && x > 0 && y % floor->floorCellSpan == 0 && y > 0) {
						floor->cells[i - 1][cell_col - 1].waterCellEnabled = 1;
					}
					water_mask[pos] = 0xff;
					index = y * floor->heightGridSide + ((x - 1) & floor->gridWrapMask);
					water_mask[index] = 0xff;
					water_mask[((x + 1) & floor->gridWrapMask) + y * floor->heightGridSide] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide + ((x - 1) & floor->gridWrapMask)] =
							0xff;
					(water_mask + ((y - 1) & floor->gridWrapMask) * floor->heightGridSide)[x] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide + ((x + 1) & floor->gridWrapMask)] =
							0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide + ((x - 1) & floor->gridWrapMask)] =
							0xff;
					(water_mask + ((y + 1) & floor->gridWrapMask) * floor->heightGridSide)[x] = 0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide + ((x + 1) & floor->gridWrapMask)] =
							0xff;
				}
			}
		}
		if (found) {
			if (floor->waterHeightMap.up) {
				for (index = 0; index < floor->heightGridSide * floor->heightGridSide; index++) {
					floor->waterHeightMap.up[index] &= water_mask[index];
					if (water_mask[index] == 0xff && floor->waterHeightMap.up[index] == 0) {
						floor->waterHeightMap.up[index] = 0xff;
					}
				}
			}
			else {
				floor->waterHeightMap.vp =
					m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Water(height)");
				copy0(floor->waterHeightMap.vp, water_mask, floor->heightGridSide * floor->heightGridSide);
			}
			for (row = 0; row < floor->heightGridSide; row++) {
				open = 0;
				for (col = 0; col < floor->heightGridSide; col++) {
					index = row * floor->heightGridSide + col;
					if (floor->waterHeightMap.up[index] == 0xff && !open) {
						open = 1;
						start = col;
						if (col > 0 && floor->waterHeightMap.up[index - 1] > 0) {
							start_value =
								((1) > (floor->waterHeightMap.up[index - 1]) ? (1)
																			 : (floor->waterHeightMap.up[index - 1]));
						}
						else {
							start_value =
								((1) > (floor->heightMap.up[index] - 2) ? (1) : (floor->heightMap.up[index] - 2));
						}
					}
					else if (floor->waterHeightMap.up[index] != 0xff && open) {
						open = 0;
						if (floor->waterHeightMap.up[index] > 0) {
							end_value =
								((1) > (floor->waterHeightMap.up[index]) ? (1) : (floor->waterHeightMap.up[index]));
						}
						else {
							end_value =
								((1) > (floor->heightMap.up[index - 1] - 2) ? (1)
																			: (floor->heightMap.up[index - 1] - 2));
						}
						d3_InterpolateByteSpan(
							floor->waterHeightMap.up + row * floor->heightGridSide,
							start,
							col - 1,
							start_value,
							end_value
						);
					}
				}
				if (open) {
					end_value =
						((1) > (floor->heightMap.up[(row + 1) * floor->heightGridSide - 1] - 2)
							 ? (1)
							 : (floor->heightMap.up[(row + 1) * floor->heightGridSide - 1] - 2));
					d3_InterpolateByteSpan(
						floor->waterHeightMap.up + row * floor->heightGridSide,
						start,
						floor->heightGridSide - 1,
						start_value,
						end_value
					);
				}
			}
			for (row = 0; row < floor->heightGridSide; row++) {
				for (col = 0; col < floor->heightGridSide; col++) {
					corners = floor->textureMap.up[row * floor->heightGridSide + col] == floor->waterTextureSlot;
					corners = (corners << 1) |
							  (floor->textureMap.up[((row + 1) & floor->gridWrapMask) * floor->heightGridSide + col] ==
							   floor->waterTextureSlot);
					corners = (corners << 1) |
							  (floor->textureMap.up[row * floor->heightGridSide + ((col + 1) & floor->gridWrapMask)] ==
							   floor->waterTextureSlot);
					corners = (corners << 1) | (floor->textureMap
													.up[((row + 1) & floor->gridWrapMask) * floor->heightGridSide +
														((col + 1) & floor->gridWrapMask)] == floor->waterTextureSlot);
					switch (corners) {
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						floor->subdivision[row * floor->heightGridSide + col] &= 0x7f;
						break;
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						floor->subdivision[row * floor->heightGridSide + col] |= 0x80;
						break;
					}
				}
			}
			regions = m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Water(CalcRegions)");
			fill_bytes(regions, 0xff, floor->heightGridSide * floor->heightGridSide);
			for (y = 0; y < floor->heightGridSide - 1; y++) {
				for (x = 0; x < floor->heightGridSide - 1; x++) {
					if (regions[y * floor->heightGridSide + x] == 0xff &&
						floor->waterHeightMap.up[y * floor->heightGridSide + x] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide + x] > 0 &&
						floor->waterHeightMap.up[y * floor->heightGridSide + x + 1] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide + x + 1] > 0) {
						pos = y * floor->heightGridSide + x;
						regions[pos] = 0xfe;
					}
				}
			}
			for (y = 0; y < floor->heightGridSide - 1; y++) {
				for (x = 0; x < floor->heightGridSide - 1; x++) {
					if (regions[y * floor->heightGridSide + x] == 0xfe) {
						d3_FillWaterRegion(regions, floor->heightGridSide, x, y, 0xfe, floor->waterRegionCount++);
					}
				}
			}
			if (floor->waterRegionCount != old_count) {
				materials = m_alloc(floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL), "d3_fl:Water(Regions)");
				if (old_count > floor->waterRegionCount) {
					copy0(materials, (void*) floor->waterRegions, floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL));
				}
				else {
					first = 0;
					if (old_count > 0) {
						copy0(materials, (void*) floor->waterRegions, old_count * sizeof(D3_FLOOR_MATERIAL));
						first = old_count;
					}
					texture = (WATER_TEXTURE*) d3_FindTextureByName("EF_WASS_06A_2T_W_AN0");
					if (!texture) {
						style.value = 0;
						style.alpha = 0xac;
						texture = (WATER_TEXTURE*) d3_LoadOrReuseTexture("EF_WASS_06A_2T_W_AN0", style.value, 0, 0);
						if (texture) {
							d3_LoadTextureSurface(texture);
						}
					}
					for (row = first; row < floor->waterRegionCount; row++) {
						materials[row].active_texture = (int) texture;
						materials[row].base_texture = (char*) texture;
						if (texture) {
							*(int*) &materials[row].brightness_base = *(int*) &texture->style;
							if (first < floor->waterRegionCount - 1) {
								d3_AddRefTexture(texture, 1);
							}
						}
						else {
							*(int*) &materials[row].brightness_base = 0;
						}
						materials[row].brightness_scale = 63.0f;
						materials[row].wave_phase_rate[0] = 0.023f;
						materials[row].wave_phase_rate[1] = 0.02f;
						materials[row].wave_phase_rate[2] = 0.027f;
						materials[row].wave_phase_rate[3] = 0.03f;
						materials[row].wave_amplitude[0] = 1.0f;
						materials[row].wave_amplitude[1] = 1.0f;
						materials[row].wave_amplitude[2] = 1.0f;
						materials[row].wave_amplitude[3] = 31.0f;
						materials[row].u_scroll_rate = 0.0f;
						materials[row].v_scroll_rate = 0.0f;
						materials[row].last_update_time = gm_GameTicks;
						materials[row].v_scroll = 0.0f;
						materials[row].u_scroll = 0.0f;
						materials[row].wave_phase[0] = 0.0f;
						materials[row].wave_phase[1] = 0.0f;
						materials[row].wave_phase[2] = 0.0f;
						materials[row].wave_phase[3] = 0.0f;
					}
				}
				if (floor->waterRegions) {
					m_FreeTracked((void*) floor->waterRegions);
					floor->waterRegions = 0;
				}
				floor->waterRegions = (int) materials;
			}
			for (row = 0; row < 8; row++) {
				for (col = 0; col < 8; col++) {
					if (floor->cells[row][col].waterCellEnabled) {
						unsigned short* indices;

						cell = &floor->cells[row][col];
						if (!cell->waterSpanMap) {
							cell->waterSpanMap = m_alloc(
								floor->floorCellSpan * floor->floorCellSpan / 2 * sizeof(D3_FLOOR_WATER_ROW),
								"d3_fl:Water(strips)"
							);
						}
						strip = cell->waterSpanMap;
						vertex_count = 0;
						face_count = 0;
						last_y = row == 7 ? floor->heightGridSide - 4 : (row + 1) * floor->floorCellSpan;
						for (y = row * floor->floorCellSpan; y <= last_y; y++) {
							inside = 0;
							last_x = col == 7 ? floor->heightGridSide - 4 : (col + 1) * floor->floorCellSpan;
							for (x = col * floor->floorCellSpan; x <= last_x; x++) {
								index = (y & floor->gridWrapMask) * floor->heightGridSide + (x & floor->gridWrapMask);
								if (!inside) {
									if (floor->waterHeightMap.up[index] > 0 &&
										((y < (row + 1) * floor->floorCellSpan &&
										  x < (col + 1) * floor->floorCellSpan && regions[index] < 0xff) ||
										 (y > row * floor->floorCellSpan &&
										  regions[index - floor->heightGridSide] < 0xff) ||
										 (x > col * floor->floorCellSpan && regions[index - 1] < 0xff))) {
										inside = 1;
										strip->row = y;
										strip->first = x;
										strip->f00 = vertex_count;
										strip->material = 0xff;
									}
								}
								else if (floor->waterHeightMap.up[index] == 0) {
									inside = 0;
									strip->last = x - 1;
									if (strip->first < strip->last) {
										vertex_count += strip->last - strip->first + 1;
										strip++;
									}
								}
								if (y < (row + 1) * floor->floorCellSpan && x < (col + 1) * floor->floorCellSpan &&
									regions[index] < 0xff) {
									face_count += 2;
								}
							}
							if (inside) {
								strip->last = (col + 1) * floor->floorCellSpan;
								if (strip->first < strip->last) {
									vertex_count += strip->last - strip->first + 1;
									strip++;
								}
							}
						}
						strip->row = -1;
						if (cell->vertexBuffer && cell->waterVertexCount != vertex_count) {
							d8_vesa_Storage.d3_LastReleaseRefCount =
								cell->vertexBuffer->vtbl->Release(cell->vertexBuffer);
							cell->vertexBuffer = 0;
						}
						cell->waterVertexCount = vertex_count;
						if (cell->indexBuffer && cell->waterFaceCount != face_count) {
							d8_vesa_Storage.d3_LastReleaseRefCount =
								cell->indexBuffer->vtbl->Release(cell->indexBuffer);
							cell->indexBuffer = 0;
						}
						cell->waterFaceCount = face_count;
						if (!cell->indexBuffer) {
							((WATER_DEVICE_VIEW*) (*(int*) &d3_Direct3DDevice8))
								->vtbl->CreateIndexBuffer(
									((WATER_DEVICE_VIEW*) (*(int*) &d3_Direct3DDevice8)),
									face_count * 3 * sizeof(short),
									8,
									0x65,
									1,
									&cell->indexBuffer
								);
						}
						fill0(used, sizeof(used));
						draw_count = 0;
						for (y = row * floor->floorCellSpan; y < (row + 1) * floor->floorCellSpan; y++) {
							for (x = col * floor->floorCellSpan; x < (col + 1) * floor->floorCellSpan; x++) {
								index = (y & floor->gridWrapMask) * floor->heightGridSide + (x & floor->gridWrapMask);
								tag = regions[index];
								if (!used[tag]) {
									used[tag] = 1;
									if (tag < 0xff) {
										draw_count++;
									}
								}
							}
						}
						if (cell->waterDrawRecords && cell->waterDrawRecordCount != draw_count) {
							m_FreeTracked(cell->waterDrawRecords);
							cell->waterDrawRecords = 0;
						}
						cell->waterDrawRecordCount = draw_count;
						if (!cell->waterDrawRecords) {
							cell->waterDrawRecords =
								m_alloc(draw_count * sizeof(WATER_DRAW_RECORD), "d3fl:TileRegions");
						}
						index_count = 0;
						cell->indexBuffer->vtbl->Lock(cell->indexBuffer, 0, 0, &indices, 0);
						i = 0;
						for (region = 0; region < 0xff; region++) {
							if (used[region]) {
								first_index = index_count;
								minimum = 0x40000000;
								maximum = 0;
								for (y = row * floor->floorCellSpan; y < (row + 1) * floor->floorCellSpan; y++) {
									for (x = col * floor->floorCellSpan; x < (col + 1) * floor->floorCellSpan; x++) {
										index = (y & floor->gridWrapMask) * floor->heightGridSide +
												(x & floor->gridWrapMask);
										if (regions[index] == region) {
											a = d3_MapWaterRangeIndex((char*) cell, x, y, regions[index]);
											b = d3_MapWaterRangeIndex((char*) cell, x + 1, y + 1, regions[index]);
											c = d3_MapWaterRangeIndex((char*) cell, x, y + 1, regions[index]);
											minimum =
												((a) < (((b) < (((c) < (minimum) ? (c) : (minimum)))
															 ? (b)
															 : (((c) < (minimum) ? (c) : (minimum)))))
													 ? (a)
													 : (((b) < (((c) < (minimum) ? (c) : (minimum)))
															 ? (b)
															 : (((c) < (minimum) ? (c) : (minimum))))));
											maximum =
												((a) > (((b) > (((c) > (maximum) ? (c) : (maximum)))
															 ? (b)
															 : (((c) > (maximum) ? (c) : (maximum)))))
													 ? (a)
													 : (((b) > (((c) > (maximum) ? (c) : (maximum)))
															 ? (b)
															 : (((c) > (maximum) ? (c) : (maximum))))));
											indices[0] = a;
											indices[1] = b;
											indices[2] = c;
											a = d3_MapWaterRangeIndex((char*) cell, x, y, regions[index]);
											b = d3_MapWaterRangeIndex((char*) cell, x + 1, y, regions[index]);
											c = d3_MapWaterRangeIndex((char*) cell, x + 1, y + 1, regions[index]);
											minimum =
												((a) < (((b) < (((c) < (minimum) ? (c) : (minimum)))
															 ? (b)
															 : (((c) < (minimum) ? (c) : (minimum)))))
													 ? (a)
													 : (((b) < (((c) < (minimum) ? (c) : (minimum)))
															 ? (b)
															 : (((c) < (minimum) ? (c) : (minimum))))));
											maximum =
												((a) > (((b) > (((c) > (maximum) ? (c) : (maximum)))
															 ? (b)
															 : (((c) > (maximum) ? (c) : (maximum)))))
													 ? (a)
													 : (((b) > (((c) > (maximum) ? (c) : (maximum)))
															 ? (b)
															 : (((c) > (maximum) ? (c) : (maximum))))));
											indices[3] = a;
											indices[4] = b;
											indices[5] = c;
											indices += 6;
											index_count += 6;
										}
									}
								}
								cell->waterDrawRecords[i].first_index = first_index;
								cell->waterDrawRecords[i].face_count = (index_count - first_index) / 3;
								cell->waterDrawRecords[i].first_vertex = minimum;
								cell->waterDrawRecords[i].vertex_count = maximum - minimum + 1;
								cell->waterDrawRecords[i].material = (D3_FLOOR_MATERIAL*) floor->waterRegions + region;
								i++;
							}
						}
						cell->indexBuffer->vtbl->Unlock(cell->indexBuffer);
						size = floor->floorCellSpan * floor->floorCellSpan / 2;
						strip = cell->waterSpanMap;
						i = 0;
						while (strip->row != -1) {
							if (strip->material == 0xff) {
								sprintf(
									text,
									"PrepareFloorWater: removed region @ %i:[%i - %i] idx %i (hsize = %i)",
									strip->row,
									strip->first,
									strip->last,
									strip->f00,
									floor->heightGridSide
								);
								memmove(strip, strip + 1, (size - (i + 1)) * sizeof(D3_FLOOR_WATER_ROW));
								size--;
							}
							else {
								strip++;
								i++;
							}
						}
					}
				}
			}
			m_FreeTracked(regions);
		}
		else {
			floor->waterTextureSlot = 0xff;
		}
		m_FreeTracked(water_mask);
	}
	for (row = 0; row < 8; row++) {
		for (col = 0; col < 8; col++) {
			cell = &floor->cells[row][col];
			if (!cell->waterCellEnabled) {
				if (cell->waterSpanMap) {
					m_FreeTracked(cell->waterSpanMap);
					cell->waterSpanMap = 0;
				}
				if (cell->waterDrawRecords) {
					m_FreeTracked(cell->waterDrawRecords);
					cell->waterDrawRecords = 0;
				}
				if (cell->indexBuffer) {
					d8_vesa_Storage.d3_LastReleaseRefCount = cell->indexBuffer->vtbl->Release(cell->indexBuffer);
					cell->indexBuffer = 0;
				}
				if (cell->vertexBuffer) {
					d8_vesa_Storage.d3_LastReleaseRefCount = cell->vertexBuffer->vtbl->Release(cell->vertexBuffer);
					cell->vertexBuffer = 0;
				}
			}
		}
	}
	if (floor->waterTextureSlot == 0xff) {
		if (floor->waterRegions) {
			for (i = 0; i < floor->waterRegionCount; i++) {
				d3_ReleaseTexture((int) ((D3_FLOOR_MATERIAL*) floor->waterRegions)[i].base_texture);
			}
			m_FreeTracked((void*) floor->waterRegions);
			floor->waterRegions = 0;
		}
		floor->waterRegionCount = 0;
		if (floor->waterHeightMap.vp) {
			m_FreeTracked(floor->waterHeightMap.vp);
			floor->waterHeightMap.vp = 0;
		}
	}
	floor->renderFlags |= 1;
}
#pragma optimize("", on)

#endif
/* ADDRESS: GOLDTL 0x0043ed30 */
/* ADDRESS: GOLDDETL 0x00437900 */
/* ADDRESS: GOLD 0x00441660 */
/* ADDRESS: GOLDDE 0x00441660 */
char d3_CollectFloorLightCallback(char* node, LightIter* it)
{
	float pt[4];
	float val;
	float light_radius;
	float t;
	float scale;
	int centerX;
	int centerY;
	int r;
	int r2;
	int w;
	int offset;
	int y1;
	int x0;
	int x1;
	int x;
	int y;
	Scene* sc;

	if (*(int*) (node + 0x218) == 7) {
		/* Gold native 441676 tests byte +0x211, bit 0x10. */
		if ((*(unsigned char*) (node + D3_FLOOR_LIGHT_FLAG_OFFSET) & D3_FLOOR_LIGHT_FLAG_MASK) != 0 && it->item == 0) {
			it->item = node;
		}
		return 1;
	}
	if (!(*(float*) (node + 0x94) > 0.0)) {
		return 1;
	}
	if (!(*(float*) (node + 0x90) > 0.0)) {
		return 1;
	}
	sc = (Scene*) it->obj;
	light_radius = *(float*) (node + 0x90);
	d3_TransformPoint(node, (float*) (node + 0x4c), pt);
	if (!(unsigned char)
			d3_GetFloorHeight(&sc->width, pt, 0, (unsigned int*) &centerX, (unsigned int*) &centerY, &val)) {
		return 1;
	}
	t = light_radius * light_radius - (pt[1] - val) * (pt[1] - val);
	if (!(t > 0.0)) {
		return 1;
	}
	scale = sqrt(t) / (d3_FloorLightScale + sc->f60);
	w = sc->width;
	offset = w * centerY + centerX;
	if (scale > 1.0) {
		r = scale;
		r2 = (scale * scale + 0.5f);
		y1 = (w - 1 < centerY + r) ? w - 1 : centerY + r;
		y = (centerY - r < 0) ? 0 : centerY - r;
		if (y <= y1) {
			do {
				x1 = (sc->width - 1 < centerX + r) ? sc->width - 1 : centerX + r;
				x0 = (centerX - r < 0) ? 0 : centerX - r;
				for (x = x0; x <= x1; x++) {
					if ((x - centerX) * (x - centerX) + (y - centerY) * (y - centerY) < r2) {
						sc->data[y * sc->width + x] |= 0x80;
					}
				}
				y++;
			} while (y <= y1);
			return 1;
		}
	}
	else {
		sc->data[offset] |= 0x80;
	}
	return 1;
}

/* Sets size bytes at dst to 0. */
__inline static void fill0_d3_UpdateFloorLighting(void* dst, int count)
{
#ifdef NOASM
	{
		char* fill_dst_ = dst;
		int fill_len_ = count;

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: bytewise up to a 4-byte boundary, then dwords, then the tail.
	 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
	 * used. Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov ebx, count       ; ebx = byte count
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
#endif
}

/* Stores a float as an integer, rounded by the current FPU mode (to nearest). The same three instructions as
 * d3_FloatToInt, with the arguments in the other order: native takes the address of the result before it computes a
 * value that needs a call. Clobbers edx. */
__inline static void round_to_int(float value, int* out)
{
#ifdef NOASM
	double base = floor(value);
	double fraction = value - base;

	*out = (int) base;
	if (fraction > 0.5 || (fraction == 0.5 && (*out & 1))) {
		++*out;
	}
#else
	__asm {
		fld value               ; st0 = value
		mov edx, out            ; edx = destination
		fistp dword ptr [edx]   ; store rounded, pop
	}
#endif
}

#if defined(REBREW_GOLD)

/* Rebuilds the light mask from the slopes of the height map, then the triangle direction of every cell at three
 * levels of detail. */
/* ADDRESS: GOLD 0x00441860 */
/* ADDRESS: GOLDDE 0x00441860 */
void d3_UpdateFloorLighting(D3_FLOOR_GOLD* self)
{
	D3C_87_LIGHT_SEARCH search;
	/* The rounded light value, later the level of detail. Inferred: native keeps both in one stack slot. */
	unsigned int value;
	/* Side of the height grid, then of each level. Inferred: native keeps both in one stack slot. */
	int size;

	if ((self->renderFlags.c & 2) != 0 || self->lightMask.vp == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) self);
	size = self->heightGridSide.s32;
	fill0_d3_UpdateFloorLighting(self->lightMask.vp, size * size);
	search.floor = self;
	search.light = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0xe, d3_CollectFloorLightCallback, &search);
	if (search.light != 0) {
		unsigned char *heights, *mask;
		float normal[4];
		float direction[4];
		float strength, slope_x_scale, slope_y_scale, up, dx, dy, scale, dot;
		int x, y, wrap;

		strength = *(float*) (search.light + 0x94) * 0.5f;
		self->lightRed = *(float*) (search.light + 0x5c) * 0.003921569f;
		self->lightGreen = *(float*) (search.light + 0x60) * 0.003921569f;
		self->lightBlue = *(float*) (search.light + 0x64) * 0.003921569f;
		d3_TransformDirection(search.light, d3_UnitAxisVectors, direction);
		wrap = size - 1;
		heights = self->heightMap.up;
		slope_x_scale = self->negativeCellStep;
		slope_x_scale *= self->heightUnitScale.f32;
		slope_x_scale += slope_x_scale;
		mask = self->lightMask.up;
		up = self->negativeCellStep;
		up *= self->horizontalCellSize.f32;
		up *= -4.0f;
		slope_y_scale = self->heightUnitScale.f32;
		slope_y_scale *= self->horizontalCellSize.f32;
		slope_y_scale += slope_y_scale;
		for (y = 0; y < size; y++) {
			for (x = 0; x < size; x++) {
				dx = (heights[y * size + ((x + 1) & wrap)] - heights[y * size + ((x - 1) & wrap)]) * slope_x_scale;
				dy = (heights[((y + 1) & wrap) * size + x] - heights[((y - 1) & wrap) * size + x]) * slope_y_scale;
				scale = 1.0f / (float) sqrt(dx * dx + dy * dy + up * up);
				normal[0] = dx * scale;
				normal[1] = up * scale;
				normal[2] = dy * scale;
				dot = direction[0] * normal[0] + direction[1] * normal[1] + direction[2] * normal[2];
				if (dot < 0.0f) {
					round_to_int(strength * d3_FloorLightFalloffTable[(int) (dot * -1023.0)], (int*) &value);
					mask[y * size + x] |= value > 0x7f ? 0x7f : value;
				}
			}
		}
	}
	else {
		self->lightRed = 255.0f;
		self->lightGreen = 255.0f;
		self->lightBlue = 255.0f;
	}
	{
		int steps[3];
		int x, y, step;
		unsigned char *output, *cell;

		value = 0;
		steps[0] = 1;
		steps[1] = 2;
		steps[2] = 4;
		for (; value < 3; value++) {
			step = steps[value];
			size = self->heightGridSide.s32 / step;
			output = ((unsigned char**) &self->fullResolutionSubdivision)[value];
			for (y = 0; y < size - 1; y++) {
				for (x = 0, cell = output + y * size; x < size - 1; x++, cell++) {
					int corner = (self->heightGridSide.s32 * y + x) * step;
					unsigned char c0 = self->lightMask.up[corner] >> 7;
					unsigned char c1 = self->lightMask.up[corner + step] >> 7;
					unsigned char c2 = self->lightMask.up[corner + self->heightGridSide.s32 * step] >> 7;
					unsigned char c3 = self->lightMask.up[corner + (self->heightGridSide.s32 + 1) * step] >> 7;

					/* The diagonal cuts off a corner that differs from the other three. */
					/* NOLINTBEGIN(bugprone-branch-clone): native keeps these branches apart. */
					if ((!c0 && c1 && c2 && c3) || (c0 && !c1 && !c2 && !c3)) {
						*cell |= 0x80;
					}
					else if ((c0 && !c1 && c2 && c3) || (!c0 && c1 && !c2 && !c3)) {
						*cell &= 0x7f;
					}
					else if ((c0 && c1 && !c2 && c3) || (!c0 && !c1 && c2 && !c3)) {
						*cell &= 0x7f;
					}
					else if ((c0 && c1 && c2 && !c3) || (!c0 && !c1 && !c2 && c3)) {
						*cell |= 0x80;
					}
					else if (c0 && !c1 && !c2 && c3) {
						*cell &= 0x7f;
					}
					else if (!c0 && c1 && c2 && !c3) {
						*cell |= 0x80;
					}
					/* NOLINTEND(bugprone-branch-clone) */
				}
			}
		}
	}
}

/* ADDRESS: GOLD 0x00441c50 */
/* ADDRESS: GOLDDE 0x00441c50 */
void d3_InitFloorChunkGeometry(D3_FLOOR_CHUNK_GOLD* chunk, unsigned int width, unsigned char lod)
{
	unsigned int side, count, byte_offset;
	char* point;
	char* polygon;
	int point_default;

	point_default = 0xffffff;
	side = width >> lod;
	count = (unsigned int) chunk->pointBuffer;
	chunk->currentLodStep = 255;
	chunk->lodChangeFrames = 0;
	chunk->pendingLodStep = 0;
	chunk->f_20 = 0;
	chunk->f_10 = 0;
	if (count != 0) {
		goto L_47;
	}
	count = side + 2;
	count = count * count;
	count = count * 5;
	count = count << 4;
	chunk->pointBuffer = m_alloc(count, "d3_fl:TilePoints");
L_47:
	if (chunk->polygonBuffer != 0) {
		goto L_69;
	}
	count = side + 1;
	count = count * count;
	count = count * 5;
	count = count << 4;
	chunk->polygonBuffer = m_alloc(count, "d3_fl:TilePolys");
L_69:
	if (chunk->splitUpdateBuffer != 0) {
		goto L_86;
	}
	count = side * 3 + 6;
	count = count << 4;
	chunk->splitUpdateBuffer = m_alloc(count, "d3_fl:TileSplitUpdate");
L_86:
	if (chunk->bpBuffer != 0) {
		goto L_b7;
	}
	chunk->f_44 = side * 8 + 16;
	count = side + 1;
	count = count * count;
	count = count * 2;
	count = chunk->f_44 + count;
	count = count * 3;
	count = count << 3;
	chunk->bpBuffer = m_alloc(count, "d3_fl:TileBPBuffer");
L_b7:
	if (chunk->f_34 != 0) {
		goto L_cb;
	}
	chunk->f_60 = 0;
	chunk->f_1c = 0;
	chunk->f_2c = 0;
	chunk->f_24 = 0;
	chunk->f_14 = 0;
L_cb:
	count = (side + 2) * (side + 2);
	if (count <= 0) {
		goto L_100;
	}
	byte_offset = 0;
	while (1) {
		point = chunk->pointBuffer;
		byte_offset = byte_offset + 0x50;
		count = count - 1;
		*(int*) (byte_offset + point - 8) = 0;
		point = chunk->pointBuffer;
		*(char*) (byte_offset + point - 4) = 0;
		point = chunk->pointBuffer;
		*(int*) (byte_offset + point - 0xc) = point_default;
		point = chunk->pointBuffer;
		*(int*) (byte_offset + point - 0x10) = point_default;
		if (count != 0) {
			goto L_dd;
		}
		break;
	L_dd:;
	}
L_100:
	count = (side + 1) * (side + 1);
	count = count + count;
	if (count == 0) {
		goto L_156;
	}
	byte_offset = 0;
	while (1) {
		polygon = chunk->polygonBuffer;
		*(float*) (polygon + byte_offset + 0x18) = 16.0f;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset + 0x20) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset + 0x1c) = 0;
		polygon = chunk->polygonBuffer;
		*(char*) (polygon + byte_offset + 0x24) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (byte_offset + polygon) = 0;
		polygon = chunk->polygonBuffer;
		byte_offset += 0x28;
		count--;
		*(int*) (polygon + byte_offset - 0x24) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset - 0x20) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset - 0x18) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset - 0x14) = 0;
		if (count != 0) {
			goto L_111;
		}
		break;
	L_111:;
	}
L_156:;
}

/* Inferred: release masks and the raw geometry owned by the 64 Gold chunks. */
/* ADDRESS: GOLD 0x00441db0 */
/* ADDRESS: GOLDDE 0x00441db0 */
void d3_ReleaseFloorGeometryBuffers(char* floor)
{
	char* chunk;
	void** mip;
	int i, j;
	if (*(void**) (floor + 0x1c) != 0) {
		m_FreeTracked(*(void**) (floor + 0x1c));
		*(void**) (floor + 0x1c) = 0;
	}
	mip = (void**) (floor + 0x24);
	for (i = 0; i < 3; ++i, ++mip) {
		if (*mip != 0) {
			m_FreeTracked(*mip);
			*mip = 0;
		}
	}
	chunk = floor + 0x13e;
	for (i = 0; i < 8; ++i) {
		for (j = 0; j < 8; ++j, chunk += 0x64) {
			chunk[1] = 0;
			chunk[0] = 0;
			*(int*) (chunk - 0x3e) = 0;
			*(int*) (chunk - 0x4e) = 0;
			if (*(void**) (chunk - 0x46) != 0) {
				m_FreeTracked(*(void**) (chunk - 0x46));
				*(void**) (chunk - 0x46) = 0;
			}
			if (*(void**) (chunk - 0x36) != 0) {
				m_FreeTracked(*(void**) (chunk - 0x36));
				*(void**) (chunk - 0x36) = 0;
			}
			if (*(void**) (chunk - 0x2e) != 0) {
				m_FreeTracked(*(void**) (chunk - 0x2e));
				*(void**) (chunk - 0x2e) = 0;
			}
			if (*(void**) (chunk - 0x22) != 0) {
				m_FreeTracked(*(void**) (chunk - 0x22));
				*(void**) (chunk - 0x22) = 0;
			}
			if (chunk[2] != 0) {
				m_FreeTracked(*(void**) (chunk - 0x2a));
				*(void**) (chunk - 0x2a) = 0;
				m_FreeTracked(*(void**) (chunk - 0x42));
				*(void**) (chunk - 0x42) = 0;
				m_FreeTracked(*(void**) (chunk - 0x32));
				*(void**) (chunk - 0x32) = 0;
			}
		}
	}
}

/* Inferred: lazily allocate Gold's masks and initialize all 64 floor chunks. */
/* ADDRESS: GOLD 0x00441ea0 */
/* ADDRESS: GOLDDE 0x00441ea0 */
void d3_InitFloorGeometryBuffers(D3_FLOOR_GOLD* floor)
{
	int i, j, side;
	D3_FLOOR_CHUNK_GOLD* chunk;
	void** mip;
	if (floor->lightMask.vp == 0) {
		side = floor->heightGridSide.s32;
		floor->lightMask.vp = m_alloc((unsigned int) side * side + 1, "d3fl:Inflate(f->light)");
	}
	i = 0;
	mip = (void**) (((char*) floor) + 0x24);
	for (; i < 3; ++i, ++mip) {
		if (*mip == 0) {
			side = floor->heightGridSide.s32 >> i;
			*mip = m_alloc((unsigned int) side * side + 1, "d3fl:Inflate(f->divide)");
		}
	}
	chunk = (D3_FLOOR_CHUNK_GOLD*) (((char*) floor) + 0xe0);
	for (i = 0; i < 8; ++i) {
		for (j = 0; j < 8; ++j) {
			d3_InitFloorChunkGeometry(&chunk[i * 8 + j], floor->floorCellSpan.u32, (floor->chunkRenderModeFlags & 15));
		}
	}
	d3_BuildFloorGeometry((int*) floor);
	floor->renderFlags.c |= 1;
}

/* Inferred: allocate Gold's initial floor masks and clear/init its raw chunks. */
/* ADDRESS: GOLD 0x00441f50 */
/* ADDRESS: GOLDDE 0x00441f50 */
void d3_InitializeFloorGrid(D3_FLOOR_GOLD* floor)
{
	unsigned int n;
	D3_FLOOR_CHUNK* chunk;
	int i;
	int j;

	floor->waterTextureSlot.c = 255;
	n = floor->heightGridSide.u32;
	floor->fullResolutionSubdivision.vp = m_alloc(n * n, "d3_fl:Divide0");
	n = floor->heightGridSide.u32;
	floor->halfResolutionSubdivision = m_alloc((n * n) >> 2, "d3_fl:Divide1");
	n = floor->heightGridSide.u32;
	floor->quarterResolutionSubdivision = m_alloc((n * n) >> 4, "d3_fl:Divide2");
	n = floor->heightGridSide.u32;
	floor->lightMask.vp = m_alloc(n * n, "d3_fl:Light");
	if (floor->lightOffsets.vp == 0) {
		n = floor->heightGridSide.u32;
		floor->lightOffsets.vp = m_alloc(n * n * 4, "d3_fl:LightOffset");
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			chunk = &floor->chunks[i][j];
			{
				char* dst;
				int count;

				count = sizeof(*chunk);
				dst = (char*) chunk;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) dst;
					int fill_len_ = (int) count;

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary,
				 * then dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the
				 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				__asm {
					mov edi, dst         ; edi = destination
					mov ebx, count       ; ebx = byte count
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
#endif
			}
			d3_InitFloorChunkGeometry(
				(D3_FLOOR_CHUNK_GOLD*) chunk,
				floor->floorCellSpan.u32,
				floor->chunkRenderModeFlags & 15
			);
		}
	}
	d3_BuildFloorGeometry((int*) floor);
	d3_UpdateFloorLighting(floor);
	floor->renderFlags.c |= 1;
}

/* Inferred: load base/_high_1/_high_2 source bitmaps for a Gold floor slot. */
/* ADDRESS: GOLD 0x00442080 */
/* ADDRESS: GOLDDE 0x00442080 */
int d3_LoadFloorTextureMipmaps(char* floor, char* name, int slot)
{
	char path[256];
	char *slot_name, *resolved;
	int idx;
	int i;
	if (slot < 0) {
		for (idx = 0; ((D3_FLOOR_GOLD*) floor)->textureNames[idx * 64] != 0; ++idx) {
		}
	}
	else {
		idx = slot;
	}
	if (idx >= 8) {
		return -1;
	}
	slot_name = ((D3_FLOOR_GOLD*) floor)->textureNames + idx * 64;
	strcpy(slot_name, "");
	for (i = 0; i < 3; ++i) {
		*(char**) (floor + 0x30 + idx * 4 + i * 32) = 0;
	}
	if (d3_ResolveTexturePath(name) != 0) {
		strncpy(slot_name, name, 64);
		for (i = 0; i < 3; ++i) {
			strcpy(path, name);
			strcat(path, (char*) (((int) d3_FloorMipmapPrefixes) + i * 11));
			resolved = d3_ResolveTexturePath(path);
			if (resolved != 0) {
				*(char**) (floor + 0x30 + idx * 4 + i * 32) = m_alloc(0x4000, "d3_fl:fltx_SourceData");
				vfs_LoadBmpBuffer(resolved, *(char**) (floor + 0x30 + idx * 4 + i * 32), 0, 0x11);
			}
			else {
				strcat(path, " not found (FloorTexture)!");
			}
		}
		return idx;
	}
	sprintf(path, "Floor-Texture \"%s\" not found!", name);
	return -1;
}

/* ADDRESS: GOLD 0x00442210 */
/* ADDRESS: GOLDDE 0x00442210 */
int d3_ReloadFloorTextureSlot(char* p, int a, int b)
{
	void** slot;
	int count, result;
	((D3_FLOOR_GOLD*) p)->textureNames[b * 64] = ""[0];
	slot = (void**) (p + 0x30 + b * 4);
	count = 3;
	do {
		if (*slot) {
			m_FreeTracked(*slot);
			*slot = 0;
		}
		slot += 8;
	} while (--count);
	result = d3_LoadFloorTextureMipmaps(p, (char*) a, b);
	if (result >= 0) {
		d3_ResetFloorTileCache();
		d3_InvalidateFloorChunks(p);
	}
	return result;
}

/* Inferred: reload existing Gold floor bitmap planes without allocating storage. */
/* ADDRESS: GOLD 0x00442280 */
/* ADDRESS: GOLDDE 0x00442280 */
void d3_ReloadFloorTextureMipmaps(char* floor)
{
	char path[256];
	char *resolved, *pixels;
	int slot, level;
	if (floor == 0) {
		return;
	}
	d3_InvalidateFloorChunks(floor);
	for (slot = 0; slot < 8; ++slot) {
		for (level = 0; level < 3; ++level) {
			strcpy(path, ((D3_FLOOR_GOLD*) floor)->textureNames + slot * 64);
			strcat(path, (char*) (((int) d3_FloorMipmapPrefixes) + level * 11));
			resolved = d3_ResolveTexturePath(path);
			if (resolved != 0) {
				pixels = *(char**) (floor + 0x30 + slot * 4 + level * 32);
				if (pixels != 0) {
					vfs_LoadBmpBuffer(resolved, pixels, 0, 0x11);
				}
			}
		}
	}
}

__inline static void CopyBytes(char* dst, char* src, int n)
{
#ifdef NOASM
	while (n-- > 0) {
		*dst++ = *src++;
	}
#else
	/* Block copy: copy n bytes from src to dst: bytewise up to a 4-byte
	 * destination boundary, then dwords, then the tail. Inputs: edi
	 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
	 * edi. Asm because the original likely used an inline asm copy macro, and
	 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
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
#endif
}

/* Inferred: construct a Gold floor patch from supplied maps or bitmap paths. */
/* ADDRESS: GOLD 0x00442390 */
/* ADDRESS: GOLDDE 0x00442390 */
int* d3_LoadFloorPatchFromSpec(D3_FLOOR_SPEC* floorSpec)
{
	int width;
	int height;
	int i;
	int value;
	int minValue;
	int maxValue;
	float size;
	D3_FLOOR_GOLD* floor;
	char (*textureNames)[64];
	char path[256];
	char msg[256];
	char prefix[256];

	floor = (D3_FLOOR_GOLD*) m_alloc(sizeof(D3_FLOOR_GOLD), "d3_fl:Floor");
	strcpy((char*) floor->pad_19e4, (char*) floorSpec->height_map_basename);
	strcpy(&floor->f_1a24, (char*) floorSpec->texture_map_basename);
	floor->chunkRenderModeFlags =
		(floor->chunkRenderModeFlags ^ d3_FloorRenderModeFlags) & 0xf ^ floor->chunkRenderModeFlags;

	if (floorSpec->height_map_data && floorSpec->grid_size > 0) {
		floor->heightGridSide.s32 = floorSpec->grid_size;
		floor->heightMap.up =
			(unsigned char*) m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Height");
		CopyBytes(
			(char*) floor->heightMap.up,
			(char*) floorSpec->height_map_data,
			floor->heightGridSide.s32 * floor->heightGridSide.s32
		);
	}
	else {
		vfs_BuildDirPath(((void*) d3_ObjectBasePathDir), vfs_RootDir, path);
		strcat(path, "boden/");
		i = 0;
		do {
			prefix[i] = path[i];
		} while (path[i++]);
		strcat(path, (char*) floorSpec->height_map_basename);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height) {
			floor->heightGridSide.s32 = width;
			floor->heightMap.up = (unsigned char*) m_alloc(width * width, "d3_fl:Height");
			vfs_LoadBmpBuffer(path, (char*) floor->heightMap.up, 0, 5);
		}
		else {
			sprintf(msg, "Could not open HeightMap-File %s or HeightMap has wrong size!!!", path);
		}
	}
	*(int*) floor->pad_8 =
		(floor->heightGridSide.s32 * floor->heightGridSide.s32 - 1) | (floor->heightGridSide.s32 - 1);
	floor->gridWrapMask = floor->heightGridSide.s32 - 1;

	if (floorSpec->water_record_count.s32 > 0 && floorSpec->water_records) {
		if (floorSpec->water_height_map_data && floorSpec->grid_size > 0) {
			floor->waterHeightMap.up =
				(unsigned char*) m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(height)");
			CopyBytes(
				(char*) floor->waterHeightMap.up,
				(char*) floorSpec->water_height_map_data,
				floor->heightGridSide.s32 * floor->heightGridSide.s32
			);
		}
		else {
			i = 0;
			do {
				path[i] = prefix[i];
			} while (prefix[i++]);
			strcat(path, (char*) floorSpec->height_map_basename);
			strcat(path, "_w.bmp");
			if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == floor->heightGridSide.s32) {
				floor->waterHeightMap.up = (unsigned char*)
					m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(height)");
				vfs_LoadBmpBuffer(path, (char*) floor->waterHeightMap.up, 0, 5);
			}
			else {
				sprintf(msg, "Could not open WaterMap-File %s or WaterMap has wrong size!!!", path);
			}
		}
		floor->waterRegionCount = floorSpec->water_record_count.u8;
		floor->waterRegions.p =
			(char*) m_alloc(floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL), "d3_fl:Water(regions)");
		CopyBytes(
			floor->waterRegions.p,
			(char*) floorSpec->water_records,
			floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL)
		);
	}

	if (floorSpec->texture_map_data && floorSpec->grid_size > 0) {
		floor->textureMap =
			(unsigned char*) m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Texture");
		CopyBytes(
			(char*) floor->textureMap,
			(char*) floorSpec->texture_map_data,
			floor->heightGridSide.s32 * floor->heightGridSide.s32
		);
	}
	else {
		i = 0;
		do {
			path[i] = prefix[i];
		} while (prefix[i++]);
		strcat(path, (char*) floorSpec->texture_map_basename);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == floor->heightGridSide.s32) {
			floor->textureMap =
				(unsigned char*) m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Texture");
			vfs_LoadBmpBuffer(path, (char*) floor->textureMap, 0, 5);
		}
		else {
			sprintf(msg, "Could not open Texture-Information-File %s or Texture-Information has wrong size!!!", path);
		}
	}

	if (floorSpec->light_offset_data && floorSpec->grid_size > 0) {
		floor->lightOffsets.vp =
			m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32 * 4, "d3_fl:LightOffset");
		CopyBytes(
			(char*) floor->lightOffsets.vp,
			(char*) floorSpec->light_offset_data,
			floor->heightGridSide.s32 * floor->heightGridSide.s32 * 4
		);
	}

	if (!floor->textureMap || !floor->heightMap.up) {
		d3_DestroyFloor((char*) floor);
		return 0;
	}

	floor->origin[0] = (float) -floor->heightGridSide.s32 * floorSpec->horizontal_cell_size * 0.5f;
	floor->origin[1] = floorSpec->height_unit_scale * -64.0f;
	floor->origin[2] = (float) floor->heightGridSide.s32 * floorSpec->horizontal_cell_size * 0.5f;
	size = floorSpec->horizontal_cell_size;
	((float (*)[4]) & (floor)->horizontalCellSize)[0][0] = size;
	((float (*)[4]) & (floor)->horizontalCellSize)[0][1] = 0.0f;
	((float (*)[4]) & (floor)->horizontalCellSize)[0][2] = 0.0f;
	((float (*)[4]) & (floor)->horizontalCellSize)[1][0] = 0.0f;
	((float (*)[4]) & (floor)->horizontalCellSize)[1][1] = 0.0f;
	size = -floorSpec->horizontal_cell_size;
	((float (*)[4]) & (floor)->horizontalCellSize)[1][2] = size;
	((float (*)[4]) & (floor)->horizontalCellSize)[2][0] = 0.0f;
	size = floorSpec->height_unit_scale;
	((float (*)[4]) & (floor)->horizontalCellSize)[2][1] = size;
	((float (*)[4]) & (floor)->horizontalCellSize)[2][2] = 0.0f;
	floor->floorCellSpan.s32 = floor->heightGridSide.s32 / 8;
	floor->mediumLodDistance = 20.0f;
	floor->coarseLodDistance = 40.0f;
	floor->renderFlags.u8 &= 0xe1;

	/* eight texture names follow the spec record */
	textureNames = (char (*)[64])(floorSpec + 1);
	for (i = 0; i < 8; i++) {
		floor->textureNames[i * 64] = ""[0];
		if (textureNames[i] && *textureNames[i]) {
			d3_LoadFloorTextureMipmaps((char*) floor, textureNames[i], -1);
		}
	}

	/* the texture indices start at 0 */
	minValue = 255;
	maxValue = 0;
	for (i = 0; i < floor->heightGridSide.s32 * floor->heightGridSide.s32; i++) {
		value = floor->textureMap[i];
		maxValue = maxValue > value ? maxValue : value;
		minValue = minValue < value ? minValue : value;
	}
	for (i = 0; i < floor->heightGridSide.s32 * floor->heightGridSide.s32; i++) {
		floor->textureMap[i] -= minValue;
	}
	d3_InitializeFloorGrid(floor);
	return (int*) floor;
}

/* Inferred Gold layout: eight projected floor-chunk box corners. */
/* ADDRESS: GOLD 0x00442ac0 */
/* ADDRESS: GOLDDE 0x00442ac0 */
float* d3_BuildFloorChunkBounds(char* floor, char* chunk, int gridX, int gridY)
{
	int n;
	float fx0, fx1, fy0, fy1, z;
	float edge[4];
	float base[4];
	n = *(int*) (floor + 4);
	fx0 = (float) (n * gridX);
	fx1 = (float) ((gridX + 1) * n);
	fy0 = (float) (gridY * n);
	fy1 = (float) ((gridY + 1) * n);
	z = (float) *(unsigned char*) (chunk + 0x5c);
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[0].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[0].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[0].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[1].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[1].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[1].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[2].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[2].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[2].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[3].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[3].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[3].z = (d3_FloorAxisZ[2] * z) + base[2];
	z = (float) *(unsigned char*) (floor + 0x13d + (gridX + gridY * 8) * 100);
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[4].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[4].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[4].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[5].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[5].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[5].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[6].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[6].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[6].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[7].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[7].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[7].z = (d3_FloorAxisZ[2] * z) + base[2];
	return &d3_FloorBoxVertices[0].x;
}

#endif

#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
/* Rebuilds the light mask from the slopes of the height map, then the positions, colours and texture coordinates of
 * all floor meshes. */
/* ADDRESS: GOLDTL 0x0043ef20 */
/* ADDRESS: GOLDDETL 0x00437af0 */
void d3_UpdateFloorLighting(char* floor_data)
{
	D3_FLOOR_TL* floor = (D3_FLOOR_TL*) floor_data;
	D3C_87_LIGHT_SEARCH search;
	int cell_y, cell_x, texture;
	int value;

	if ((floor->renderFlags & 2) || floor->lightMask == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) floor);
	{
		int size = floor->heightGridSide;

		fill0_d3_UpdateFloorLighting((void*) floor->lightMask, floor->heightGridSide * floor->heightGridSide);
		search.floor = floor;
		search.light = 0;
		d3_VisitSceneObjects(
			(char*) d3_ActiveScene,
			0,
			0xe,
			(char (*)(char*, void*)) d3_CollectFloorLightCallback,
			&search
		);
		if (search.light != 0) {
			unsigned char *heights, *mask;
			float normal[4];
			float direction[4];
			float strength, slope_x_scale, slope_y_scale, up, dx, dy, scale, dot;
			int x, y, wrap;

			strength = *(float*) (search.light + 0x94) * 0.5f;
			floor->lightRed = *(float*) (search.light + 0x5c) * 0.003921569f;
			floor->lightGreen = *(float*) (search.light + 0x60) * 0.003921569f;
			floor->lightBlue = *(float*) (search.light + 0x64) * 0.003921569f;
			d3_TransformDirection(search.light, d3_UnitAxisVectors, direction);
			wrap = size - 1;
			heights = floor->heightMap.up;
			slope_x_scale = floor->cellYAxisZ.f32 * floor->cellZAxisY.f32;
			slope_x_scale += slope_x_scale;
			mask = (unsigned char*) floor->lightMask;
			up = floor->cellYAxisZ.f32 * floor->cellXAxisX.f32 * -4.0f;
			slope_y_scale = floor->cellZAxisY.f32 * floor->cellXAxisX.f32 * 2.0f;
			for (y = 0; y < size; y++) {
				for (x = 0; x < size; x++) {
					dx = (heights[y * size + ((x + 1) & wrap)] - heights[y * size + ((x - 1) & wrap)]) * slope_x_scale;
					dy = (heights[((y + 1) & wrap) * size + x] - heights[((y - 1) & wrap) * size + x]) * slope_y_scale;
					scale = 1.0f / (float) sqrt(dx * dx + dy * dy + up * up);
					normal[0] = dx * scale;
					normal[1] = up * scale;
					normal[2] = dy * scale;
					dot = direction[0] * normal[0] + direction[1] * normal[1] + direction[2] * normal[2];
					if (dot < 0.0f) {
						round_to_int(strength * d3_FloorLightFalloffTable[(int) (dot * -1023.0)], &value);
						mask[y * size + x] |= (unsigned int) value > 0x7f ? 0x7f : value;
					}
				}
			}
		}
		else {
			floor->lightRed = 255.0f;
			floor->lightGreen = 255.0f;
			floor->lightBlue = 255.0f;
		}
	}
	for (cell_y = 0; cell_y < 8; cell_y++) {
		for (cell_x = 0; cell_x < 8; cell_x++) {
			for (texture = 0; texture < 8; texture++) {
				D3_FLOOR_MESH* mesh = &floor->cells[cell_y][cell_x].meshes[texture];
				FLOOR_VERTEX* vertex;
				unsigned int i, point;
				int red, green, blue;
				unsigned char light;
				float shade;

				if ((unsigned int) mesh->uniqueVertexCount > 0) {
					(*(FLOOR_MESH_VTABLE**) mesh->uniqueMesh)->LockVertexBuffer(mesh->uniqueMesh, 0x2000, &vertex);
					for (i = 0; i < (unsigned int) mesh->uniqueVertexCount; i++) {
						point = mesh->uniqueVertices[i] & 0xffffff;
						vertex->x = (point % (unsigned int) floor->heightGridSide) * floor->cellXAxisX.f32;
						vertex->y = floor->heightMap.up[point] * floor->cellZAxisY.f32;
						vertex->z = (point / (unsigned int) floor->heightGridSide) * floor->cellYAxisZ.f32;
						light = ((unsigned char*) floor->lightMask)[point];
						shade = (light & 0x7f) * 2.0f;
						if (light & 0x80) {
							round_to_int(
								d3_SceneLightingVec.x + (shade * floor->lightRed + d3_SceneAmbientColor.x),
								&red
							);
							if ((unsigned int) red > 0xff) {
								red = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.y + (shade * floor->lightGreen + d3_SceneAmbientColor.y),
								&green
							);
							if ((unsigned int) green > 0xff) {
								green = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.z + (shade * floor->lightBlue + d3_SceneAmbientColor.z),
								&blue
							);
							if ((unsigned int) blue > 0xff) {
								blue = 0xff;
							}
						}
						else {
							round_to_int(shade * floor->lightRed + d3_SceneAmbientColor.x, &red);
							red = ((unsigned int) red > 0xff ? 0xff : red) & 0xff;
							round_to_int(shade * floor->lightGreen + d3_SceneAmbientColor.y, &green);
							green = ((unsigned int) green > 0xff ? 0xff : green) & 0xff;
							round_to_int(shade * floor->lightBlue + d3_SceneAmbientColor.z, &blue);
							blue = ((unsigned int) blue > 0xff ? 0xff : blue) & 0xff;
						}
						vertex->color = (mesh->uniqueVertices[i] & 0xff000000) + (((red << 8) + green) << 8) + blue;
						vertex->texture.u = floor->textureCoords[point].u;
						vertex->texture.v = floor->textureCoords[point].v;
						vertex++;
					}
					(*(FLOOR_MESH_VTABLE**) mesh->uniqueMesh)->UnlockVertexBuffer(mesh->uniqueMesh);
				}
				if ((unsigned int) mesh->blendVertexCount > 0) {
					(*(FLOOR_MESH_VTABLE**) mesh->blendMesh)->LockVertexBuffer(mesh->blendMesh, 0x2000, &vertex);
					for (i = 0; i < (unsigned int) mesh->blendVertexCount; i++) {
						point = mesh->blendVertices[i] & 0xffffff;
						vertex->x = (point % (unsigned int) floor->heightGridSide) * floor->cellXAxisX.f32;
						vertex->y = floor->heightMap.up[point] * floor->cellZAxisY.f32;
						vertex->z = (point / (unsigned int) floor->heightGridSide) * floor->cellYAxisZ.f32;
						light = ((unsigned char*) floor->lightMask)[point];
						shade = (light & 0x7f) * 2.0f;
						if (light & 0x80) {
							round_to_int(
								d3_SceneLightingVec.x + (shade * floor->lightRed + d3_SceneAmbientColor.x),
								&red
							);
							if ((unsigned int) red > 0xff) {
								red = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.y + (shade * floor->lightGreen + d3_SceneAmbientColor.y),
								&green
							);
							if ((unsigned int) green > 0xff) {
								green = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.z + (shade * floor->lightBlue + d3_SceneAmbientColor.z),
								&blue
							);
							if ((unsigned int) blue > 0xff) {
								blue = 0xff;
							}
						}
						else {
							round_to_int(shade * floor->lightRed + d3_SceneAmbientColor.x, &red);
							red = ((unsigned int) red > 0xff ? 0xff : red) & 0xff;
							round_to_int(shade * floor->lightGreen + d3_SceneAmbientColor.y, &green);
							green = ((unsigned int) green > 0xff ? 0xff : green) & 0xff;
							round_to_int(shade * floor->lightBlue + d3_SceneAmbientColor.z, &blue);
							blue = ((unsigned int) blue > 0xff ? 0xff : blue) & 0xff;
						}
						vertex->color = (mesh->blendVertices[i] & 0xff000000) + (((red << 8) + green) << 8) + blue;
						vertex->texture.u = floor->textureCoords[point].u;
						vertex->texture.v = floor->textureCoords[point].v;
						vertex++;
					}
					(*(FLOOR_MESH_VTABLE**) mesh->blendMesh)->UnlockVertexBuffer(mesh->blendMesh);
				}
			}
		}
	}
}
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x0043f640 */
/* ADDRESS: GOLDDETL 0x00438210 */
void d3_InitializeGridCell(char* a)
{
	a[0x1ee] = 0xff;
	*(int*) (a + 0x1e8) = 0;
	a[0x1f0] = 0;
	*(int*) (a + 0x1d4) = 0;
	*(int*) (a + 0x1d0) = 0;
	if (*(int*) (a + 0x1b8) == 0) {
		a[0x1bc] = 0;
		*(int*) (a + 0x1b0) = 0;
		*(int*) (a + 0x1ac) = 0;
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0043f690 */
void d3_UniverseCleanupNoop(int floor)
{
	(void) floor;
}

/* ADDRESS: GOLDTL 0x0043f6a0 */
void d3_UniverseFloorInitNoop(int floor)
{
	(void) floor;
}

#endif

#if !defined(REBREW_GOLD)
__inline static void fill0_d3_InitFloorGrid(char* dst, int size)
{
	char* d;
	int n;

	d = dst;
	n = size;
	/*
	 * TODO: replace this inline-asm fill with proper C once a spelling is
	 * found; no msvc6 C memset form emits the prelude
	 * (archived docs/codegen-walls.md section 6b).
	 */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	__asm {
		mov edi, d           ; edi = destination
		mov ebx, n           ; ebx = byte count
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
#endif
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0043f6b0 */
/* ADDRESS: GOLDDETL 0x00438260 */
void d3_InitFloorGrid(Grid* g)
{
	int i;
	int j;

	g->x8034 = 0xff;
	g->div0 = m_alloc(g->n * g->n, "d3_fl:Divide0");
	g->div1 = m_alloc(g->n * g->n >> 2, "d3_fl:Divide1");
	g->div2 = m_alloc(g->n * g->n >> 4, "d3_fl:Divide2");
	g->light = m_alloc(g->n * g->n, "d3_fl:Light");
	if (g->uvs == 0) {
		g->uvs = m_alloc(g->n * g->n * 8, "d3fl:TexUVs");
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			fill0_d3_InitFloorGrid(g->cells[i][j], 0x1f4);
			((void (*)(char*, int, unsigned char)) d3_InitializeGridCell)(g->cells[i][j], g->x4, g->x8037 & 0xf);
		}
	}
	d3_BuildFloorGeometry((int*) g);
	g->x8036 |= 1;
}
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x0043f7e0 */
/* ADDRESS: GOLDDETL 0x00438390 */
int d3_LoadFloorTexture(D3_FLOOR_TL* floorView, char* textureName, int textureSlot)
{
	D3_FLOOR_TINT tint;
	char lookupBuffer[0x100];
	char texturePath[0x100];

	if (textureSlot < 0) {
		for (textureSlot = 0; floorView->textureNames[textureSlot * 0x40] != 0; textureSlot++) {
		}
	}
	if (textureSlot < 8) {
		strcpy(floorView->textureNames + textureSlot * 0x40, "");
		if (floorView->textureHandles[textureSlot] != 0) {
			d3_ReleaseTexture(floorView->textureHandles[textureSlot]);
			floorView->textureHandles[textureSlot] = 0;
		}
		strcpy(texturePath, textureName);
		strcat(texturePath, "_high");
		if (d3_ResolveTexturePath(texturePath) != 0) {
			strncpy(floorView->textureNames + textureSlot * 0x40, textureName, 0x40);
			strcpy(lookupBuffer, textureName);
			strcat(lookupBuffer, "_high");
			if (d3_ResolveTexturePath(lookupBuffer) != 0) {
				*(int*) &tint = 0;
				tint.level = 0xff;
				floorView->textureHandles[textureSlot] =
					((int (*)(char*, D3_FLOOR_TINT, int, int)) d3_LoadOrReuseTexture)(lookupBuffer, tint, 0, 0);
				if (floorView->textureHandles[textureSlot] != 0) {
					d3_LoadTextureSurface((void*) floorView->textureHandles[textureSlot]);
					return textureSlot;
				}
			}
			else {
				strcat(lookupBuffer, " not found (FloorTexture)!");
			}
			return textureSlot;
		}
		sprintf(lookupBuffer, "Floor-Texture \"%s\" not found!", textureName);
	}
	return -1;
}

/* ADDRESS: GOLDDETL 0x00438540 */
int d3_ReloadFloorTextureSlot(char* floor, int name, int idx)
{
	int r;

	((D3_FLOOR_TL*) floor)->textureNames[idx * 64] = ""[0];
	r = d3_LoadFloorTexture((D3_FLOOR_TL*) floor, (char*) name, idx);
	if (r >= 0) {
		d3_InvalidateFloorChunks(floor);
	}
	return r;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0043f9d0 */
void d3_ReloadFloorTextureSlots(void* o_ptr)
{
	D3_FLOOR_TL* o;
	int i;

	o = (D3_FLOOR_TL*) o_ptr;
	if (o == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) o);
	for (i = 0; i < 8; i++) {
		d3_LoadFloorTexture(o, o->textureNames + i * 0x40, i);
	}
}

#endif

#if !defined(REBREW_GOLD)
/* Load one terrain patch: derive the two file names under boden/, read the
 * height and texture maps, clone or load the water maps and build the patch
 * object the renderer indexes. */
__inline static void copy_43fa10(void* dst, const void* src, int size)
{
	void* d;
	const void* s;
	int n;
	n = size;
	s = src;
	d = dst;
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
	/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary,
	 * then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi
	 * and edi it sees used. Asm because the original likely used an inline asm copy macro, and no
	 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
	__asm {
		mov edi, d           ; edi = destination
		mov esi, s           ; esi = source
		mov ebx, n           ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L_copy     ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	L_copy:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
#endif
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0043fa10 */
/* ADDRESS: GOLDDETL 0x00438580 */
int* d3_LoadFloorPatch(void* floorSpecArg)
{
	typedef struct {
		int x;
		int y;
	} FloorMask;
	char path[256];
	char prefix[256];
	char msg[256];
	int width;
	int height;
	int n;
	int i;
	int minv;
	int maxv;
	int value;
	int* floor_patch;
	char* raw;
	void* dst;
	char* name;
	char* slot;
	FloorMask* mask;

	floor_patch = (int*) m_alloc(0x8038, "d3_fl:Floor");
	raw = (char*) floor_patch;
	strcpy(raw + 0x7da4, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_basename);
	strcpy(raw + 0x7de4, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_basename);
	((struct {
		unsigned char lo : 4;
		unsigned char hi : 4;
	}*) (raw + 0x8037))
		->lo = (&d3_FloorMipmapEnabled)[1];
	if (((D3_FLOOR_SPEC*) floorSpecArg)->height_map_data && ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size > 0) {
		n = ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size;
		*floor_patch = n;
		dst = m_alloc(n * n, "d3_fl:Height");
		floor_patch[4] = (int) dst;
		copy_43fa10(dst, ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_data, *floor_patch * *floor_patch);
	}
	else {
		vfs_BuildDirPath((int) d3_ObjectBasePathDir, (int) vfs_RootDir, path);
		strcat(path, "boden/");
		{
			n = 0;
			do {
				prefix[n] = path[n];
			} while (path[n++]);
		}
		strcat(path, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_basename);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height) {
			*floor_patch = width;
			dst = m_alloc(width * width, "d3_fl:Height");
			floor_patch[4] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, "Could not open HeightMap-File %s or HeightMap has wrong size!!!", path);
		}
	}
	mask = (FloorMask*) (raw + 8);
	mask->x = (*floor_patch * *floor_patch - 1) | (*floor_patch - 1);
	mask->y = mask[-1].x - 1;
	if (((D3_FLOOR_SPEC*) floorSpecArg)->water_record_count.s32 > 0 && ((D3_FLOOR_SPEC*) floorSpecArg)->water_records) {
		if (((D3_FLOOR_SPEC*) floorSpecArg)->water_height_map_data && ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size > 0) {
			dst = m_alloc(*floor_patch * *floor_patch, "d3_fl:Water(height)");
			floor_patch[6] = (int) dst;
			copy_43fa10(dst, ((D3_FLOOR_SPEC*) floorSpecArg)->water_height_map_data, *floor_patch * *floor_patch);
		}
		else {
			{
				n = 0;
				do {
					path[n] = prefix[n];
				} while (prefix[n++]);
			}
			strcat(path, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_basename);
			strcat(path, "_w.bmp");
			if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == *floor_patch) {
				dst = m_alloc(*floor_patch * *floor_patch, "d3_fl:Water(height)");
				floor_patch[6] = (int) dst;
				vfs_LoadBmpBuffer(path, dst, 0, 5);
			}
			else {
				sprintf(msg, "Could not open WaterMap-File %s or WaterMap has wrong size!!!", path);
			}
		}
		*(unsigned char*) (raw + 0x8035) = ((D3_FLOOR_SPEC*) floorSpecArg)->water_record_count.u8;
		dst = m_alloc((unsigned int) *(unsigned char*) (raw + 0x8035) * 0x158, (char*) "d3_fl:Water(regions)");
		floor_patch[0x1f68] = (int) dst;
		copy_43fa10(
			dst,
			((D3_FLOOR_SPEC*) floorSpecArg)->water_records,
			(unsigned int) *(unsigned char*) (raw + 0x8035) * 0x158
		);
	}
	if (((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_data && ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size > 0) {
		dst = m_alloc(*floor_patch * *floor_patch, "d3_fl:Texture");
		floor_patch[5] = (int) dst;
		copy_43fa10(dst, ((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_data, *floor_patch * *floor_patch);
	}
	else {
		{
			n = 0;
			do {
				path[n] = prefix[n];
			} while (prefix[n++]);
		}
		strcat(path, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_basename);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == *floor_patch) {
			dst = m_alloc(*floor_patch * *floor_patch, "d3_fl:Texture");
			floor_patch[5] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, "Could not open Texture-Information-File %s or Texture-Information has wrong size!!!", path);
		}
	}
	if (floor_patch[5] == 0 || floor_patch[4] == 0) {
		d3_ReleaseRenderDeviceContext((D3_FLOOR_TL*) floor_patch);
		return 0;
	}
	i = 0;
	((float (*)[4])((float*) floor_patch + 0x14 + i))[0][0] =
		(float) (-*floor_patch) * ((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size * 0.5f;
	((float (*)[4])((float*) floor_patch + 0x14 + i))[0][1] =
		((D3_FLOOR_SPEC*) floorSpecArg)->height_unit_scale * -64.0f;
	((float (*)[4])((float*) floor_patch + 0x14 + i))[0][2] =
		(float) *floor_patch * ((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size * 0.5f;
	{
		float cell = ((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size;
		((float (*)[4])((float*) floor_patch + 0x14 + i))[1][0] = cell;
	}
	((float (*)[4])((float*) floor_patch + 0x14 + i))[1][1] = 0.0f;
	((float (*)[4])((float*) floor_patch + 0x14 + i))[1][2] = 0.0f;
	((float (*)[4])((float*) floor_patch + 0x14 + i))[2][0] = 0.0f;
	((float (*)[4])((float*) floor_patch + 0x14 + i))[2][1] = 0.0f;
	((float (*)[4])((float*) floor_patch + 0x14 + i))[2][2] = -((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size;
	((float (*)[4])((float*) floor_patch + 0x14 + i))[3][0] = 0.0f;
	{
		float scale = ((D3_FLOOR_SPEC*) floorSpecArg)->height_unit_scale;
		((float (*)[4])((float*) floor_patch + 0x14 + i))[3][1] = scale;
	}
	((float (*)[4])((float*) floor_patch + 0x14 + i))[3][2] = 0.0f;
	floor_patch[i + 1] = floor_patch[i] / 8;
	*(float*) ((char*) (floor_patch + i) + 0x8024) = 20.0f;
	*(float*) ((char*) (floor_patch + i) + 0x8028) = 40.0f;
	((D3_FLOOR_TL*) (floor_patch + i))->renderFlags &= 0xe1;
	name = (char*) ((D3_FLOOR_SPEC*) floorSpecArg) + 0xa4;
	for (i = 0; i < 8; i++, name += 0x40) {
		slot = ((D3_FLOOR_TL*) raw)->textureNames + i * 0x40;
		*slot = ""[0];
		if (name && *name) {
			d3_LoadFloorTexture((D3_FLOOR_TL*) floor_patch, name, -1);
		}
	}
	minv = 0xff;
	maxv = 0;
	for (i = 0; i < *floor_patch * *floor_patch; i++) {
		value = ((unsigned char*) floor_patch[5])[i];
		if (maxv <= value) {
			maxv = value;
		}
		if (minv >= value) {
			minv = value;
		}
	}
	for (n = 0; n < *floor_patch * *floor_patch; n++) {
		((unsigned char*) n)[floor_patch[5]] = ((unsigned char*) n)[floor_patch[5]] - (char) minv;
	}
	d3_InitFloorGrid((Grid*) floor_patch);
	return floor_patch;
}
#pragma optimize("", on)

#endif

#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x004400b0 */
int* d3_CreateFloor(
	int gridSize,
	char* primaryName,
	char* secondaryName,
	char** textureNames,
	float cellSize,
	float heightScale
)
{
	D3_FLOOR_TL* floor;
	char* p;
	int i;
	int n;
	int v;
	float originX;
	float originY;
	float originZ;
	float axisZ;

	floor = m_alloc(0x8038, "d3_fl:Floor");
	floor->heightGridSide = gridSize;
	*(int*) floor->pad_8 = (gridSize * gridSize - 1) | (gridSize - 1);
	floor->gridWrapMask = gridSize - 1;
	floor->heightMap.vp = m_alloc(gridSize * gridSize, "d3_fl:Height");
	n = floor->heightGridSide * floor->heightGridSide;
	v = 0x20;
	p = (char*) floor->heightMap.vp;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = (char) (v);
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	__asm {
		mov edi, p           ; edi = destination
		mov eax, v           ; eax = fill value
		mov ebx, n           ; ebx = byte count
		mov ah, al           ; replicate the fill byte into ah
		shl eax, 16
		mov ecx, eax         ; copy them
		shr ecx, 16
		add eax, ecx         ; eax = fill byte in all four bytes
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
#endif
	floor->textureMap.vp = m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Texture");
	originX = (float) (-floor->heightGridSide) * cellSize * 0.5f;
	originY = heightScale * -64.0f;
	originZ = (float) floor->heightGridSide * cellSize * 0.5f;
	floor->floorOriginX.f32 = originX;
	floor->floorOriginY.f32 = originY;
	floor->floorOriginZ.f32 = originZ;
	axisZ = -cellSize;
	floor->cellXAxisX.f32 = cellSize;
	floor->cellXAxisY = 0;
	floor->cellXAxisZ = 0;
	floor->cellYAxisX = 0;
	floor->cellYAxisY = 0;
	floor->cellYAxisZ.f32 = axisZ;
	floor->cellZAxisX = 0;
	floor->cellZAxisY.f32 = heightScale;
	floor->cellZAxisZ = 0;
	floor->floorCellSpan = floor->heightGridSide / 8;
	floor->mediumLodDistance = 20.0f;
	floor->coarseLodDistance = 40.0f;
	floor->renderFlags &= 0xe1;
	for (i = 0; i < 8; i++) {
		floor->textureNames[i * 0x40] = ""[0];
		if (textureNames[i] != 0 && textureNames[i][0] != 0) {
			d3_LoadFloorTexture((D3_FLOOR_TL*) floor, textureNames[i], -1);
		}
	}
	strncpy(&floor->f_7da4, primaryName, 0x40);
	strncpy(&floor->f_7de4, secondaryName, 0x40);
	d3_InitFloorGrid((Grid*) floor);
	return (int*) floor;
}
#pragma optimize("", on)

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00440260 */
/* ADDRESS: GOLDDETL 0x00438c20 */
unsigned int d3_ProjectFloorCellBounds(D3_FLOOR_TL* floor, int cell, int gridX, int gridY)
{
	PROJECTED_VECTOR q;
	PROJECTED_VECTOR t;
	float x0;
	float x1;
	float y0;
	float y1;
	float z;

	x0 = (floor->floorCellSpan * gridX);
	x1 = ((gridX + 1) * floor->floorCellSpan);
	y0 = (floor->floorCellSpan * gridY);
	y1 = ((gridY + 1) * floor->floorCellSpan);
	z = *(unsigned char*) (cell + 0x1ec);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[0], x0, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[1], x1, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[2], x1, y1);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[3], x0, y1);
	z = *(unsigned char*) (((int) floor) + 0x28d + (gridX + gridY * 8) * 500);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[4], x0, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[5], x1, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[6], x1, y1);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[7], x0, y1);
	return (unsigned int) d3_FloorCellProjectedCorners;
}

#endif
/* ADDRESS: GOLD 0x00442ed0 */
/* ADDRESS: GOLDTL 0x00440670 */
/* ADDRESS: GOLDDETL 0x00439030 */
/* ADDRESS: GOLDDE 0x00442ed0 */
void d3_UpdateAnimatedFloorMaterials(unsigned int animation_time, unsigned int material_count, char* material)
{
	char* base_texture;
	float elapsed_ticks_float;
	float wave_sample[4];
	int elapsed_ticks;
	int wave_index;
	unsigned int remaining_materials;
	float wave_position;
	float* wave_output;
	if (material_count <= 0) {
		return;
	}
	remaining_materials = material_count;
	do {
		base_texture = ((D3_FLOOR_MATERIAL*) material)->base_texture;
		if (base_texture != 0) {
			if (FLOOR_FRAME_COUNT(base_texture) > 0 && (FLOOR_RATE_FLAGS(base_texture) & 0xf) > 0) {
				((D3_FLOOR_MATERIAL*) material)->active_texture = d3_FindTextureVariant(
					FLOOR_TEXTURE_INDEX((int) (base_texture - ((char*) d3_TextureBank))),
					(animation_time / d3_TextureFramePeriods[(FLOOR_RATE_FLAGS(base_texture) & 0xf) - 1]) %
						FLOOR_FRAME_COUNT(base_texture)
				);
			}
		}
		elapsed_ticks = animation_time - ((D3_FLOOR_MATERIAL*) material)->last_update_time;
		if (elapsed_ticks > 0) {
			elapsed_ticks_float = elapsed_ticks;
			((D3_FLOOR_MATERIAL*) material)->u_scroll = fmod(
				elapsed_ticks_float * ((D3_FLOOR_MATERIAL*) material)->u_scroll_rate +
					((D3_FLOOR_MATERIAL*) material)->u_scroll,
				1.0
			);
			((D3_FLOOR_MATERIAL*) material)->v_scroll = fmod(
				elapsed_ticks_float * ((D3_FLOOR_MATERIAL*) material)->v_scroll_rate +
					((D3_FLOOR_MATERIAL*) material)->v_scroll,
				1.0
			);
			for (wave_index = 0; wave_index < 4; wave_index++) {
				((D3_FLOOR_MATERIAL*) material)->wave_phase[wave_index] = fmod(
					elapsed_ticks_float * ((D3_FLOOR_MATERIAL*) material)->wave_phase_rate[wave_index] +
						((D3_FLOOR_MATERIAL*) material)->wave_phase[wave_index],
					6.2831854820251465
				);
			}
			for (wave_index = 0; wave_index < 0x10; wave_index++) {
				wave_position = wave_index;
				wave_output = ((D3_FLOOR_MATERIAL*) material)->wave_output[(wave_index & 3) + (wave_index >> 2) * 4];
				wave_sample[0] = sin(
					(cos(2.7 * wave_position) * 6.2831854820251465 + ((D3_FLOOR_MATERIAL*) material)->wave_phase[0]) +
					wave_position
				);
				wave_sample[1] =
					cos((sin(3.1415927410125732 - 2.4 * wave_position) * 6.2831854820251465 +
						 ((D3_FLOOR_MATERIAL*) material)->wave_phase[1]) +
						wave_position);
				wave_sample[2] =
					sin(wave_position - cos(2.5 * wave_position) * 6.2831854820251465 +
						((D3_FLOOR_MATERIAL*) material)->wave_phase[2] + 2.2);
				wave_sample[3] =
					cos(wave_position - sin(2.6 * wave_position + 3.1415927410125732) * 6.2831854820251465 +
						((D3_FLOOR_MATERIAL*) material)->wave_phase[3] + 4.0);
				wave_output[0] = wave_sample[0] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[0];
				wave_output[1] = wave_sample[1] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[1];
				wave_output[2] = wave_sample[2] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[2];
				wave_output[3] = wave_sample[3] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[3];
			}
			((D3_FLOOR_MATERIAL*) material)->last_update_time = animation_time;
		}
		material += sizeof(D3_FLOOR_MATERIAL);
	} while (--remaining_materials);
}

#if defined(REBREW_GOLD)
/* Inferred: transform, light and queue the Gold floor chunk's water mesh. */
/* ADDRESS: GOLD 0x004430c0 */
/* ADDRESS: GOLDDE 0x004430c0 */
void d3_PrepareFloorWaterBatch(D3_FLOOR_GOLD* floor, D3_FLOOR_CHUNK* chunk)
{
	float offset[4];
	float position[4];
	float scale;
	float brightness;
	float level;
	float intensity;
	float inverse;
	double fog;
	double along;
	int side;
	int mask;
	int count;
	int face_count;
	int row_cell;
	int cell;
	int row;
	int x;
	int y;
	int first;
	int i;
	int limit;
	int channel;
	unsigned char* heights;
	unsigned char* lights;
	unsigned char light;
	unsigned char alpha;
	char* texture;
	D3_FLOOR_WATER_ROW* water;
	D3_FLOOR_MATERIAL* material;
	D3_FLOOR_VERTEX* vertex;
	D3_FLOOR_FACE* face;
	D3_CLIP_PLANE_SET* clip_planes;

	if (floor == 0 || chunk == 0 || chunk->step == 0 || chunk->has_water == 0) {
		return;
	}
	offset[0] = d3_FloorAxisZ[0];
	offset[1] = d3_FloorAxisZ[1];
	offset[2] = d3_FloorAxisZ[2];
	d3_NormalizeVector(offset);
	side = floor->heightGridSide.s32;
	mask = floor->gridWrapMask;
	heights = floor->waterHeightMap.up;
	lights = floor->lightMask.up;
	count = chunk->water_vertex_count;
	face_count = chunk->water_face_count;
	vertex = chunk->water_vertices;
	brightness = 0.5f - (float) fabs(
							offset[0] * d3_UnitAxisVectors[0] + offset[1] * d3_UnitAxisVectors[1] +
							offset[2] * d3_UnitAxisVectors[2]
						);
	for (water = chunk->water_rows; water->row >= 0; water++) {
		y = water->row;
		row_cell = (y & mask) * side;
		along = y;
		position[0] = (float) (along * d3_FloorAxisY[0]) + d3_FloorOrigin[0];
		position[1] = (float) (along * d3_FloorAxisY[1]) + d3_FloorOrigin[1];
		position[2] = (float) (along * d3_FloorAxisY[2]) + d3_FloorOrigin[2];
		scale = (float) water->first;
		position[0] += scale * d3_FloorAxisX[0];
		position[1] += scale * d3_FloorAxisX[1];
		position[2] += scale * d3_FloorAxisX[2];
		material = (D3_FLOOR_MATERIAL*) floor->waterRegions.p + water->material;
		level = brightness * material->brightness_scale + material->brightness_base;
		row = y & 3;
		for (x = water->first; x <= water->last; x++, vertex++) {
			cell = (x & mask) + row_cell;
			scale = (float) heights[cell];
			offset[0] = scale * d3_FloorAxisZ[0];
			offset[1] = scale * d3_FloorAxisZ[1];
			offset[2] = scale * d3_FloorAxisZ[2];
			offset[0] = offset[0] + material->wave_output[row * 4 + (x & 3)][0];
			offset[1] = offset[1] + material->wave_output[row * 4 + (x & 3)][1];
			offset[2] = offset[2] + material->wave_output[row * 4 + (x & 3)][2];
			vertex->x = position[0] + offset[0];
			vertex->y = position[1] + offset[1];
			vertex->z = position[2] + offset[2];
			alpha = (unsigned char) ((255.0f) < (((0.0f) > (level + material->wave_output[row * 4 + (x & 3)][3])
													  ? (0.0f)
													  : (level + material->wave_output[row * 4 + (x & 3)][3])))
										 ? (255.0f)
										 : (((0.0f) > (level + material->wave_output[row * 4 + (x & 3)][3])
												 ? (0.0f)
												 : (level + material->wave_output[row * 4 + (x & 3)][3]))));
			if (material->water_render_flags & 1) {
				vertex->diffuse.color = (alpha << 16) | (alpha << 8) | alpha;
			}
			else {
				light = lights[cell];
				intensity = (float) (unsigned char) (light & 0x7f) * 2.0f;
				if (light & 0x80) {
					LIGHT_CHANNEL(
						vertex->diffuse.c.red,
						intensity * d3_FloorLight[0] + d3_FloorHighlight[0] + d3_FloorAmbient[0]
					);
					LIGHT_CHANNEL(
						vertex->diffuse.c.green,
						intensity * d3_FloorLight[1] + d3_FloorHighlight[1] + d3_FloorAmbient[1]
					);
					LIGHT_CHANNEL(
						vertex->diffuse.c.blue,
						intensity * d3_FloorLight[2] + d3_FloorHighlight[2] + d3_FloorAmbient[2]
					);
				}
				else {
					LIGHT_CHANNEL(vertex->diffuse.c.red, intensity * d3_FloorLight[0] + d3_FloorAmbient[0]);
					LIGHT_CHANNEL(vertex->diffuse.c.green, intensity * d3_FloorLight[1] + d3_FloorAmbient[1]);
					LIGHT_CHANNEL(vertex->diffuse.c.blue, intensity * d3_FloorLight[2] + d3_FloorAmbient[2]);
				}
				vertex->diffuse.c.alpha = alpha;
				vertex->specular = vertex->diffuse.color;
			}
			position[0] = position[0] + d3_FloorAxisX[0];
			position[1] = position[1] + d3_FloorAxisX[1];
			position[2] = position[2] + d3_FloorAxisX[2];
		}
	}
	d3_ClassifyMeshClipFlags(
		chunk->clip_mask,
		(char*) chunk->water_vertices,
		count,
		(char*) chunk->water_faces,
		face_count
	);
	clip_planes = (D3_CLIP_PLANE_SET*) &d3_FrustumPlaneSets[chunk->clip_mask & 0x3f];
	if (d3_FogEnabled) {
		vertex = chunk->water_vertices;
		for (i = 0; i < count; i++, vertex++) {
			if (vertex->flags & 0x80) {
				inverse = 1.0f / vertex->z;
				vertex->screen_x =
					inverse * (vertex->x * d3_FrameDepthBuffers.d3_ProjectionDist) + d3_SceneCtxData.d3_ViewportCenterX;
				vertex->screen_y = inverse * (vertex->y * d3_ScanHeadStorage.d3_ProjectionScaleY) + d3_ViewportCenterY;
				vertex->inverse_z = inverse;
				fog = vertex->z;
				scale = vertex->y;
				intensity = vertex->x;
				d3_FogVertexDistSquared = intensity * intensity + scale * scale + fog * fog;
				if (d3_FogVertexDistSquared > d3_FrameDepthBuffers.d3_FogStartSquared) {
					fog = (sqrt(d3_FogVertexDistSquared) - D3_FOG_START) * d3_ScanHeadStorage.d3_FogInvRange;
					if (255.0 < fog) {
						fog = 255.0;
					}
					fog = 255.0 - fog;
				}
				else {
					fog = 255.0;
				}
				vertex->fog = (unsigned char) fog;
			}
		}
	}
	else {
		vertex = chunk->water_vertices;
		for (i = 0; i < count; i++, vertex++) {
			if (vertex->flags & 0x80) {
				inverse = 1.0f / vertex->z;
				vertex->screen_x =
					inverse * (vertex->x * d3_FrameDepthBuffers.d3_ProjectionDist) + d3_SceneCtxData.d3_ViewportCenterX;
				vertex->screen_y = inverse * (vertex->y * d3_ScanHeadStorage.d3_ProjectionScaleY) + d3_ViewportCenterY;
				vertex->inverse_z = inverse;
			}
		}
	}
	d3_FrameSubmittedFaceCount += face_count;
	d3_FrameSubmittedVertexCount += count;
	d3_FrameVisibleVertexCount += count;
	limit =
		((face_count) < (*(int*) (d3_SceneCtxData.d3_InitConfig + 0x18) - d3_PolyListCount)
			 ? (face_count)
			 : (*(int*) (d3_SceneCtxData.d3_InitConfig + 0x18) - d3_PolyListCount));
	face = chunk->water_faces;
	for (i = 0; i < limit; i++, face++) {
		if (face->flags & 0x80) {
			material = (D3_FLOOR_MATERIAL*) floor->waterRegions.p + face->material;
			texture = (char*) material->active_texture;
			d3_PolyListWritePtr[1] = (int) face;
			if (texture != 0) {
				d3_PolyListWritePtr[0] = ((SCENE_RESOURCE*) texture - d3_TextureBank) + 1;
				*(unsigned int*) (texture + 0x54) = d3_CurrentTick;
			}
			else {
				d3_PolyListWritePtr[0] = 0;
			}
			face->texture = texture;
			face->clip_planes = clip_planes;
			face->u_scroll = material->u_scroll;
			face->v_scroll = material->v_scroll;
			d3_PolyListWritePtr += 2;
			d3_PolyListCount++;
		}
	}
}

/* ADDRESS: GOLD 0x004437f0 */
/* ADDRESS: GOLDDE 0x004437f0 */
unsigned char d3_UpdateFloorChunkLods(char* floor)
{
	char* cell;
	float* box;
	unsigned int y;
	unsigned int x;
	int count;
	unsigned char changed;
	float sum;
	float center[4];
	int k;
	int minLod;

	sum = 0.0f;
	count = 0;
	changed = 0;
	for (y = 0, cell = floor + 0x130; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			box = d3_BuildFloorChunkBounds(floor, cell - 0x50, x, y);
			cell[0x12] = d3_TestBoxAgainstFrustum(box, (float*) cell, (float*) (cell + 4));
			if (cell[0x12] & 0x40) {
				cell[0x0e] = 0;
			}
			else {
				*(float*) cell += 16.0f;
				cell[0x0e] = 1;
				*(float*) (cell + 4) += 16.0f;
				center[0] = box[0];
				center[1] = box[1];
				center[2] = box[2];
				for (k = 1; k < 8; k++) {
					center[0] += box[k * 20 + 0];
					center[1] += box[k * 20 + 1];
					center[2] += box[k * 20 + 2];
				}
				center[0] *= 0.125f;
				count++;
				center[1] *= 0.125f;
				center[2] *= 0.125f;
				*(float*) (cell - 0x50) = center[0];
				*(float*) (cell - 0x4c) = center[1];
				*(float*) (cell - 0x48) = center[2];
				*(float*) (cell - 4) =
					(float) sqrt(center[2] * center[2] + center[1] * center[1] + center[0] * center[0]);
				sum += *(float*) (cell - 4);
			}
			cell += 0x64;
		}
	}
	cell = floor + 0x13e;
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8;) {
			if ((unsigned char) cell[0] > 0) {
				cell[0] = ((unsigned char (*)(char*, char*, float, int))
							   d3_SelectFloorChunkLod)(floor, cell - 0x5e, sum, count);
				if ((unsigned char) cell[0] > 0) {
					if (x > 0) {
						if ((cell[0] == 4 && cell[-0x64] == 1) || (cell[0] == 1 && cell[-0x64] == 4)) {
							cell[0] = 2;
						}
					}
					if (y > 0) {
						if ((cell[0] == 4 && cell[-0x320] == 1) || (cell[0] == 1 && cell[-0x320] == 4)) {
							cell[0] = 2;
						}
					}
					minLod = 1 << (((D3_FLOOR_GOLD*) floor)->chunkRenderModeFlags & 0xf);
					if (minLod <= (unsigned char) cell[0]) {
						minLod = (unsigned char) cell[0];
					}
					cell[0] = (char) minLod;
				}
			}
			if (cell[0] != cell[1]) {
				changed = 1;
			}
			x++;
			cell += 0x64;
		}
	}
	return changed;
}

__inline static void copy0_d3_RenderFloor(void* dst, void* src, unsigned int len)
{
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (dst);
		const char* copy_src_ = (const char*) (src);
		int copy_len_ = (int) (len);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary,
	 * then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi
	 * and edi it sees used. Asm because the original likely used an inline asm copy macro, and no
	 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov esi, src         ; esi = source
		mov ebx, len         ; ebx = byte count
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
#endif
}

/* ADDRESS: GOLD 0x004439e0 */
/* ADDRESS: GOLDDE 0x004439e0 */
void d3_RenderFloor(FLOOR* floor, unsigned char animate)
{
	unsigned int span;
	unsigned int side;
	unsigned int mask;
	unsigned char* heights;
	unsigned char* lights;
	unsigned char* textures;
	unsigned char changed;
	unsigned int row;
	unsigned int col;
	unsigned int step;
	unsigned int half;
	unsigned int variant;
	unsigned int nx;
	unsigned int ny;
	unsigned int x0;
	unsigned int y0;
	unsigned int x;
	unsigned int y;
	unsigned int i;
	unsigned int j;
	unsigned int cell;
	unsigned int row_cell;
	unsigned int count;
	unsigned int face_count;
	unsigned int edge1_cell;
	unsigned int edge2_cell;
	unsigned int edge3_cell;
	unsigned int edge4_cell;
	unsigned char light;
	unsigned char tile;
	unsigned char* subdivision;
	unsigned int offset;
	int channel;
	float intensity;
	float height;
	float scale;
	float edge_scale;
	float u;
	float v;
	float dx;
	float dy;
	float dz;
	float a[4];
	float b[4];
	float base[4];
	float position[4];
	float step_x[4];
	float step_y[4];
	double fog;
	double x_scale;
	char* texture;
	char* tile_cells;
	void* buffer;
	D3_FLOOR_CHUNK* chunk;
	D3_FLOOR_VERTEX* vertex;
	D3_FLOOR_VERTEX* upper;
	D3_FLOOR_VERTEX* lower;
	D3_FLOOR_FACE* face;
	D3_FLOOR_FACE* split_face;
	D3_FLOOR_FACE* new_face;
	D3_FLOOR_FACE_UV* uv;
	D3_FLOOR_SPLIT* split;
	D3_CLIP_PLANE_SET* clip_planes;

	if (d3_HardwareRendering == 0 || d3_ActiveCamera == 0) {
		return;
	}
	span = floor->span;
	side = floor->side;
	lights = floor->lights;
	heights = floor->heights;
	textures = floor->textures;
	mask = floor->mask;
	if (floor->unlit) {
		d3_FloorAmbient[0] = 0.0f;
		d3_FloorAmbient[1] = 0.0f;
		d3_FloorAmbient[2] = 0.0f;
		d3_FloorHighlight[0] = 0.0f;
		d3_FloorHighlight[1] = 0.0f;
		d3_FloorHighlight[2] = 0.0f;
		d3_FloorLight[0] = 1.0f;
		d3_FloorLight[1] = 1.0f;
		d3_FloorLight[2] = 1.0f;
	}
	else {
		d3_FloorAmbient[0] = d3_SceneAmbientColor.x;
		d3_FloorAmbient[1] = d3_SceneAmbientColor.y;
		d3_FloorAmbient[2] = d3_SceneAmbientColor.z;
		d3_FloorHighlight[0] = d3_SceneLightingVec.x;
		d3_FloorHighlight[1] = d3_SceneLightingVec.y;
		d3_FloorHighlight[2] = d3_SceneLightingVec.z;
		d3_FloorLight[0] = floor->light[0];
		d3_FloorLight[1] = floor->light[1];
		d3_FloorLight[2] = floor->light[2];
	}
	dx = floor->position[0] - *(float*) (d3_ActiveCamera + 0x4c);
	dy = floor->position[1] - *(float*) (d3_ActiveCamera + 0x50);
	dz = floor->position[2] - *(float*) (d3_ActiveCamera + 0x54);
	(d3_FloorOrigin)[0] = (dx) * *(float*) (d3_ActiveCamera + 0x18c) + (dy) * *(float*) (d3_ActiveCamera + 0x19c) +
						  (dz) * *(float*) (d3_ActiveCamera + 0x1ac);
	(d3_FloorOrigin)[1] = (dx) * *(float*) (d3_ActiveCamera + 0x190) + (dy) * *(float*) (d3_ActiveCamera + 0x1a0) +
						  (dz) * *(float*) (d3_ActiveCamera + 0x1b0);
	(d3_FloorOrigin)[2] = (dx) * *(float*) (d3_ActiveCamera + 0x194) + (dy) * *(float*) (d3_ActiveCamera + 0x1a4) +
						  (dz) * *(float*) (d3_ActiveCamera + 0x1b4);
	(d3_FloorAxisX)[0] = (floor->axis_x)[0] * ((float*) (d3_ActiveCamera + 0x18c))[0] +
						 (floor->axis_x)[1] * ((float*) (d3_ActiveCamera + 0x18c))[4] +
						 (floor->axis_x)[2] * ((float*) (d3_ActiveCamera + 0x18c))[8];
	(d3_FloorAxisX)[1] = (floor->axis_x)[0] * ((float*) (d3_ActiveCamera + 0x18c))[1] +
						 (floor->axis_x)[1] * ((float*) (d3_ActiveCamera + 0x18c))[5] +
						 (floor->axis_x)[2] * ((float*) (d3_ActiveCamera + 0x18c))[9];
	(d3_FloorAxisX)[2] = (floor->axis_x)[0] * ((float*) (d3_ActiveCamera + 0x18c))[2] +
						 (floor->axis_x)[1] * ((float*) (d3_ActiveCamera + 0x18c))[6] +
						 (floor->axis_x)[2] * ((float*) (d3_ActiveCamera + 0x18c))[10];
	(d3_FloorAxisY)[0] = (floor->axis_y)[0] * ((float*) (d3_ActiveCamera + 0x18c))[0] +
						 (floor->axis_y)[1] * ((float*) (d3_ActiveCamera + 0x18c))[4] +
						 (floor->axis_y)[2] * ((float*) (d3_ActiveCamera + 0x18c))[8];
	(d3_FloorAxisY)[1] = (floor->axis_y)[0] * ((float*) (d3_ActiveCamera + 0x18c))[1] +
						 (floor->axis_y)[1] * ((float*) (d3_ActiveCamera + 0x18c))[5] +
						 (floor->axis_y)[2] * ((float*) (d3_ActiveCamera + 0x18c))[9];
	(d3_FloorAxisY)[2] = (floor->axis_y)[0] * ((float*) (d3_ActiveCamera + 0x18c))[2] +
						 (floor->axis_y)[1] * ((float*) (d3_ActiveCamera + 0x18c))[6] +
						 (floor->axis_y)[2] * ((float*) (d3_ActiveCamera + 0x18c))[10];
	(d3_FloorAxisZ)[0] = (floor->axis_z)[0] * ((float*) (d3_ActiveCamera + 0x18c))[0] +
						 (floor->axis_z)[1] * ((float*) (d3_ActiveCamera + 0x18c))[4] +
						 (floor->axis_z)[2] * ((float*) (d3_ActiveCamera + 0x18c))[8];
	(d3_FloorAxisZ)[1] = (floor->axis_z)[0] * ((float*) (d3_ActiveCamera + 0x18c))[1] +
						 (floor->axis_z)[1] * ((float*) (d3_ActiveCamera + 0x18c))[5] +
						 (floor->axis_z)[2] * ((float*) (d3_ActiveCamera + 0x18c))[9];
	(d3_FloorAxisZ)[2] = (floor->axis_z)[0] * ((float*) (d3_ActiveCamera + 0x18c))[2] +
						 (floor->axis_z)[1] * ((float*) (d3_ActiveCamera + 0x18c))[6] +
						 (floor->axis_z)[2] * ((float*) (d3_ActiveCamera + 0x18c))[10];
	if (floor->geometry_changed) {
		changed = d3_UpdateFloorChunkLods((char*) floor);
		for (row = 0; row < 8; row++) {
			y0 = row * span;
			for (col = 0; col < 8; col++) {
				chunk = &floor->chunks[row][col];
				x0 = col * span;
				step = chunk->step;
				if (step == 0) {
					chunk->face_count = 0;
					chunk->vertex_count = 0;
					continue;
				}
				half = step >> 1;
				/* Native multiplies [1] by a separate float copy; the spelling of that copy is inferred. */
				x_scale = x0;
				a[0] = x_scale * d3_FloorAxisX[0];
				a[1] = (float) x_scale * d3_FloorAxisX[1];
				a[2] = x_scale * d3_FloorAxisX[2];
				scale = (float) y0;
				VEC_SCALE(b, scale, d3_FloorAxisY);
				a[0] = a[0] + b[0];
				a[1] = a[1] + b[1];
				a[2] = a[2] + b[2];
				base[0] = d3_FloorOrigin[0] + a[0];
				base[1] = d3_FloorOrigin[1] + a[1];
				base[2] = d3_FloorOrigin[2] + a[2];
				count = span / step + 1;
				nx = col == 7 ? count - 4 / step : count;
				ny = row == 7 ? count - 4 / step : count;
				if (chunk->previous_step != chunk->step || changed) {
					chunk->vertex_count = ny * nx;
				}
				scale = (float) step;
				VEC_SCALE(step_x, scale, d3_FloorAxisX);
				VEC_SCALE(step_y, scale, d3_FloorAxisY);
				vertex = chunk->vertices;
				row_cell = (y0 * side + x0) & mask;
				for (y = 0; y < ny; y++) {
					{
						position[0] = base[0];
						position[1] = base[1];
						position[2] = base[2];
						cell = row_cell;
						for (x = 0; x < nx; x++) {
							{
								height = (float) heights[cell];
								VEC_SCALE(a, height, d3_FloorAxisZ);
								vertex->x = position[0] + a[0];
								vertex->y = position[1] + a[1];
								vertex->z = position[2] + a[2];
								LIGHT_VERTEX(vertex, lights[cell]);
								VEC_ADD(position, position, step_x);
								cell = (cell + step) & mask;
								vertex++;
							}
						}
						VEC_ADD(base, base, step_y);
						row_cell = (row_cell + step * side) & mask;
					}
				}
				if (step > 0 && changed) {
					chunk->face_count = 0;
					vertex = chunk->vertices;
					face = chunk->faces;
					cell = (y0 / step * floor->side / step + x0 / step) & floor->mask;
					subdivision = floor->subdivision[half];
					for (i = 0; i < ny - 1; i++) {
						for (j = 0; j < nx - 1; j++) {
							tile = subdivision[cell + j];
							if (tile & 0x40) {
								variant = d3_FloorNoise[(i + y0) & 0xff][(j + x0) & 0xff] & 0x3f;
							}
							else {
								variant = 0;
							}
							texture = (char*) d3_AcquireFloorTileTexture(
								textures,
								side,
								x0 + j * step,
								y0 + i * step,
								step,
								(int) ((char*) floor + 0x30)
							);
							upper = &vertex[i * nx + j];
							lower = &vertex[(i + 1) * nx + j];
							if (tile & 0x80) {
								face[0].diagonal = 0;
								face[0].texture = face[1].texture = texture;
								offset = variant * sizeof(d3_FloorTileUvs[0]);
								face[0].vertices[0] = lower;
								face[0].vertices[1] = upper;
								face[0].vertices[2] = upper + 1;
								face[1].vertices[0] = upper + 1;
								face[1].vertices[1] = lower + 1;
								face[1].vertices[2] = lower;
								face[0].uv = (D3_FLOOR_FACE_UV*) ((char*) d3_FloorTileUvs + offset + 0);
								face[1].uv = (D3_FLOOR_FACE_UV*) ((char*) d3_FloorTileUvs + offset + 24);
								face += 2;
								chunk->face_count += 2;
							}
							else {
								face[0].diagonal = 1;
								face[0].texture = face[1].texture = texture;
								offset = variant * sizeof(d3_FloorTileUvs[0]);
								face[0].vertices[0] = upper;
								face[0].vertices[1] = lower + 1;
								face[0].vertices[2] = lower;
								face[1].vertices[0] = upper;
								face[1].vertices[1] = upper + 1;
								face[1].vertices[2] = lower + 1;
								face[0].uv = (D3_FLOOR_FACE_UV*) ((char*) d3_FloorTileUvs + offset + 48);
								face[1].uv = (D3_FLOOR_FACE_UV*) ((char*) d3_FloorTileUvs + offset + 72);
								face += 2;
								chunk->face_count += 2;
							}
						}
						cell += floor->side / step;
					}
				}
			}
		}
		for (row = 0; row < 8; row++) {
			for (col = 0; col < 8; col++) {
				if (floor->chunks[row][col].step != 0 && changed) {
					step = floor->chunks[row][col].step;
					half = step >> 1;
					count = span / step + 1;
					nx = col == 7 ? count - 4 / step : count;
					ny = row == 7 ? count - 4 / step : count;
					x0 = col * span;
					y0 = row * span;
					floor->chunks[row][col].uv_count = 0;
					floor->chunks[row][col].split_count = 0;
					split = floor->chunks[row][col].splits;
					if (col < 7 && floor->chunks[row][col + 1].step > 0 && floor->chunks[row][col + 1].step < step) {
						VEC_SCALE(a, (float) (x0 + span), d3_FloorAxisX);
						VEC_ADD(a, a, d3_FloorOrigin);
						VEC_SCALE(b, (float) (y0 + half), d3_FloorAxisY);
						VEC_ADD(a, a, b);
						scale = (float) step;
						VEC_SCALE(step_y, scale, d3_FloorAxisY);
						edge1_cell = ((y0 + half) * side + x0 + span) & mask;
						vertex = floor->chunks[row][col].vertices + floor->chunks[row][col].vertex_count;
						new_face = floor->chunks[row][col].faces + floor->chunks[row][col].face_count;
						uv = floor->chunks[row][col].uvs;
						face = floor->chunks[row][col].faces + (nx - 2) * 2;
						for (i = 0; i < ny - 1; i++, face += (nx - 1) * 2) {
							if (face->vertices[0] != 0) {
								split_face = face + 1;
								height = (float) heights[edge1_cell];
								VEC_SCALE(b, height, d3_FloorAxisZ);
								vertex->x = b[0] + a[0];
								vertex->y = b[1] + a[1];
								vertex->z = b[2] + a[2];
								split->vertex = vertex;
								split->x = x0 + span;
								split->y = y0 + half + i * step;
								LIGHT_VERTEX(vertex, lights[edge1_cell]);
								copy0_d3_RenderFloor(uv, split_face->uv, sizeof(D3_FLOOR_FACE_UV));
								if (face->diagonal) {
									u = (uv->u1 + uv->u2) * 0.5f;
									v = (uv->v1 + uv->v2) * 0.5f;
									uv->u2 = u;
									uv->v2 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									split_face->vertices[2] = vertex;
									split_face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								else {
									u = (uv->u1 + uv->u0) * 0.5f;
									v = (uv->v1 + uv->v0) * 0.5f;
									uv->u0 = u;
									uv->v0 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									split_face->vertices[0] = vertex;
									split_face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								new_face->f18 = 16.0f;
								floor->chunks[row][col].uv_count++;
								uv++;
								new_face++;
								floor->chunks[row][col].face_count++;
								vertex++;
								floor->chunks[row][col].vertex_count++;
								split++;
								floor->chunks[row][col].split_count++;
							}
							VEC_ADD(a, a, step_y);
							edge1_cell += step * side;
						}
					}
					if (col > 0 && floor->chunks[row][col - 1].step > 0 && floor->chunks[row][col - 1].step < step) {
						/* As above, [1] uses its own float copy. */
						x_scale = x0;
						a[0] = x_scale * d3_FloorAxisX[0];
						a[1] = (float) x_scale * d3_FloorAxisX[1];
						a[2] = x_scale * d3_FloorAxisX[2];
						VEC_ADD(a, a, d3_FloorOrigin);
						VEC_SCALE(b, (float) (y0 + half), d3_FloorAxisY);
						VEC_ADD(a, a, b);
						scale = (float) step;
						VEC_SCALE(step_y, scale, d3_FloorAxisY);
						edge2_cell = ((y0 + half) * side + x0) & mask;
						vertex = floor->chunks[row][col].vertices + floor->chunks[row][col].vertex_count;
						new_face = floor->chunks[row][col].faces + floor->chunks[row][col].face_count;
						uv = floor->chunks[row][col].uvs + floor->chunks[row][col].uv_count;
						face = floor->chunks[row][col].faces;
						for (i = 0; i < ny - 1; i++, face += (nx - 1) * 2) {
							if (face->vertices[0] != 0) {
								split_face = face;
								height = (float) heights[edge2_cell];
								VEC_SCALE(b, height, d3_FloorAxisZ);
								vertex->x = b[0] + a[0];
								vertex->y = b[1] + a[1];
								vertex->z = b[2] + a[2];
								split->vertex = vertex;
								split->x = x0;
								split->y = y0 + half + i * step;
								LIGHT_VERTEX(vertex, lights[edge2_cell]);
								*uv = *face->uv;
								if (face->diagonal) {
									u = (uv->u2 + uv->u0) * 0.5f;
									v = (uv->v2 + uv->v0) * 0.5f;
									uv->u0 = u;
									uv->v0 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									face->vertices[0] = vertex;
									face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u2 = u;
									uv->v2 = v;
									new_face->vertices[2] = vertex;
								}
								else {
									u = (uv->u1 + uv->u0) * 0.5f;
									v = (uv->v1 + uv->v0) * 0.5f;
									uv->u0 = u;
									uv->v0 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									face->vertices[0] = vertex;
									face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								new_face->f18 = 16.0f;
								floor->chunks[row][col].uv_count++;
								uv++;
								new_face++;
								floor->chunks[row][col].face_count++;
								vertex++;
								floor->chunks[row][col].vertex_count++;
								split++;
								floor->chunks[row][col].split_count++;
							}
							VEC_ADD(a, a, step_y);
							edge2_cell += step * side;
						}
					}
					if (row > 0 && floor->chunks[row - 1][col].step > 0 && floor->chunks[row - 1][col].step < step) {
						VEC_SCALE(a, (float) (x0 + (step >> 1)), d3_FloorAxisX);
						VEC_ADD(a, a, d3_FloorOrigin);
						scale = (float) y0;
						VEC_SCALE(b, scale, d3_FloorAxisY);
						VEC_ADD(a, a, b);
						edge_scale = (float) step;
						VEC_SCALE(step_x, edge_scale, d3_FloorAxisX);
						edge3_cell = (y0 * side + x0 + half) & mask;
						vertex = floor->chunks[row][col].vertices + floor->chunks[row][col].vertex_count;
						new_face = floor->chunks[row][col].faces + floor->chunks[row][col].face_count;
						uv = floor->chunks[row][col].uvs + floor->chunks[row][col].uv_count;
						face = floor->chunks[row][col].faces;
						for (i = 0; i < nx - 1; i++, face += 2) {
							if (face->vertices[0] != 0) {
								height = (float) heights[edge3_cell];
								VEC_SCALE(b, height, d3_FloorAxisZ);
								vertex->x = b[0] + a[0];
								vertex->y = b[1] + a[1];
								vertex->z = b[2] + a[2];
								split->vertex = vertex;
								split->x = x0 + half + i * step;
								split->y = y0;
								LIGHT_VERTEX(vertex, lights[edge3_cell]);
								if (face->diagonal) {
									split_face = face + 1;
									copy0_d3_RenderFloor(uv, split_face->uv, sizeof(D3_FLOOR_FACE_UV));
									u = (uv->u1 + uv->u0) * 0.5f;
									v = (uv->v1 + uv->v0) * 0.5f;
									uv->u0 = u;
									uv->v0 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									split_face->vertices[0] = vertex;
									split_face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								else {
									split_face = face;
									copy0_d3_RenderFloor(uv, face->uv, sizeof(D3_FLOOR_FACE_UV));
									u = (uv->u1 + uv->u2) * 0.5f;
									v = (uv->v1 + uv->v2) * 0.5f;
									uv->u2 = u;
									uv->v2 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									face->uv = uv;
									face->vertices[2] = vertex;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								new_face->f18 = 16.0f;
								floor->chunks[row][col].uv_count++;
								uv++;
								new_face++;
								floor->chunks[row][col].face_count++;
								vertex++;
								floor->chunks[row][col].vertex_count++;
								split++;
								floor->chunks[row][col].split_count++;
							}
							VEC_ADD(a, a, step_x);
							edge3_cell += step;
						}
					}
					if (row < 7 && floor->chunks[row + 1][col].step > 0 && floor->chunks[row + 1][col].step < step) {
						VEC_SCALE(a, (float) (x0 + (step >> 1)), d3_FloorAxisX);
						VEC_ADD(a, a, d3_FloorOrigin);
						VEC_SCALE(b, (float) (y0 + span), d3_FloorAxisY);
						VEC_ADD(a, a, b);
						edge_scale = (float) step;
						VEC_SCALE(step_x, edge_scale, d3_FloorAxisX);
						edge4_cell = ((y0 + span) * side + x0 + half) & mask;
						vertex = floor->chunks[row][col].vertices + floor->chunks[row][col].vertex_count;
						new_face = floor->chunks[row][col].faces + floor->chunks[row][col].face_count;
						uv = floor->chunks[row][col].uvs + floor->chunks[row][col].uv_count;
						face = floor->chunks[row][col].faces + (ny - 2) * (nx - 1) * 2;
						for (i = 0; i < nx - 1; i++, face += 2) {
							if (face->vertices[0] != 0) {
								height = (float) heights[edge4_cell];
								VEC_SCALE(b, height, d3_FloorAxisZ);
								vertex->x = b[0] + a[0];
								vertex->y = b[1] + a[1];
								vertex->z = b[2] + a[2];
								split->vertex = vertex;
								split->x = x0 + half + i * step;
								split->y = y0 + span;
								LIGHT_VERTEX(vertex, lights[edge4_cell]);
								split_face = face->diagonal ? face : face + 1;
								copy0_d3_RenderFloor(uv, split_face->uv, sizeof(D3_FLOOR_FACE_UV));
								u = (uv->u1 + uv->u2) * 0.5f;
								v = (uv->v1 + uv->v2) * 0.5f;
								uv->u2 = u;
								uv->v2 = v;
								copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
								split_face->vertices[2] = vertex;
								split_face->uv = uv;
								floor->chunks[row][col].uv_count++;
								uv++;
								copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
								new_face->uv = uv;
								uv->u1 = u;
								uv->v1 = v;
								new_face->vertices[1] = vertex;
								new_face->f18 = 16.0f;
								floor->chunks[row][col].uv_count++;
								uv++;
								new_face++;
								floor->chunks[row][col].face_count++;
								vertex++;
								floor->chunks[row][col].vertex_count++;
								split++;
								floor->chunks[row][col].split_count++;
							}
							VEC_ADD(a, a, step_x);
							edge4_cell += step;
						}
					}
				}
				else if (floor->chunks[row][col].step > 0 && floor->chunks[row][col].split_count > 0 && !changed) {
					split = floor->chunks[row][col].splits;
					for (i = 0; i < floor->chunks[row][col].split_count; i++) {
						height = (float) heights[split->y * side + split->x];
						(a)[0] = ((float) split->x) * (d3_FloorAxisX)[0] + (d3_FloorOrigin)[0];
						(a)[1] = ((float) split->x) * (d3_FloorAxisX)[1] + (d3_FloorOrigin)[1];
						(a)[2] = ((float) split->x) * (d3_FloorAxisX)[2] + (d3_FloorOrigin)[2];
						(b)[0] = ((float) split->y) * (d3_FloorAxisY)[0] + (a)[0];
						(b)[1] = ((float) split->y) * (d3_FloorAxisY)[1] + (a)[1];
						(b)[2] = ((float) split->y) * (d3_FloorAxisY)[2] + (a)[2];
						split->vertex->x = height * d3_FloorAxisZ[0] + b[0];
						split->vertex->y = height * d3_FloorAxisZ[1] + b[1];
						split->vertex->z = height * d3_FloorAxisZ[2] + b[2];
						split++;
					}
				}
				floor->chunks[row][col].previous_step = floor->chunks[row][col].step;
			}
		}
		for (row = 0; row < 8; row++) {
			for (col = 0; col < 8; col++) {
				if (floor->chunks[row][col].step == 0) {
					continue;
				}
				count = floor->chunks[row][col].vertex_count;
				face_count = floor->chunks[row][col].face_count;
				d3_ClassifyMeshClipFlags(
					floor->chunks[row][col].clip_mask,
					(char*) floor->chunks[row][col].vertices,
					count,
					(char*) floor->chunks[row][col].faces,
					face_count
				);
				if (d3_FogEnabled) {
					vertex = floor->chunks[row][col].vertices;
					for (i = 0; i < count; i++, vertex++) {
						if (vertex->flags & 0x80) {
							height = 1.0f / vertex->z;
							vertex->screen_x = height * vertex->x * d3_FrameDepthBuffers.d3_ProjectionDist +
											   d3_SceneCtxData.d3_ViewportCenterX;
							u = height * vertex->y;
							u *= d3_ScanHeadStorage.d3_ProjectionScaleY;
							u += d3_ViewportCenterY;
							vertex->screen_y = u;
							vertex->inverse_z = height;
							d3_FogVertexDistSquared =
								vertex->x * vertex->x + vertex->y * vertex->y + vertex->z * vertex->z;
							if (d3_FogVertexDistSquared > d3_FrameDepthBuffers.d3_FogStartSquared) {
								fog =
									(sqrt(d3_FogVertexDistSquared) - D3_FOG_START) * d3_ScanHeadStorage.d3_FogInvRange;
								if (255.0 < fog) {
									fog = 255.0;
								}
								fog = 255.0 - fog;
							}
							else {
								fog = 255.0;
							}
							vertex->fog = (unsigned char) fog;
						}
					}
				}
				else {
					vertex = floor->chunks[row][col].vertices;
					for (i = 0; i < count; i++, vertex++) {
						if (vertex->flags & 0x80) {
							height = 1.0f / vertex->z;
							vertex->screen_x = height * vertex->x * d3_FrameDepthBuffers.d3_ProjectionDist +
											   d3_SceneCtxData.d3_ViewportCenterX;
							vertex->screen_y =
								height * vertex->y * d3_ScanHeadStorage.d3_ProjectionScaleY + d3_ViewportCenterY;
							vertex->inverse_z = height;
						}
					}
				}
				face = floor->chunks[row][col].faces;
				for (i = 0; i < face_count; i++, face++) {
					if (face->flags & 0x80) {
						vertex = face->vertices[0];
						upper = face->vertices[1];
						lower = face->vertices[2];
						if ((vertex->flags | upper->flags | lower->flags) & 0x10) {
							face->flags |= 0x40;
						}
						else if (
							(vertex->screen_x - upper->screen_x) * (vertex->screen_y - lower->screen_y) <
							(vertex->screen_x - lower->screen_x) * (vertex->screen_y - upper->screen_y)
						) {
							face->flags &= 0x7f;
						}
						else {
							face->flags &= 0xbf;
						}
					}
				}
			}
		}
		floor->geometry_changed = 0;
	}
	if (animate) {
		d3_UpdateAnimatedFloorMaterials(
			(*(unsigned int*) &gm_GameTicks),
			floor->water_region_count,
			floor->water_regions
		);
	}
	for (row = 0; row < 8; row++) {
		for (col = 0; col < 8; col++) {
			chunk = &floor->chunks[row][col];
			if (chunk->step == 0) {
				continue;
			}
			d3_FrameDepthBuffers.d3_FrameMinDepth =
				((chunk->min_depth) > (d3_FrameDepthBuffers.d3_FrameMinDepth) ? (d3_FrameDepthBuffers.d3_FrameMinDepth)
																			  : (chunk->min_depth));
			d3_FrameDepthBuffers.d3_FrameMaxDepth =
				((chunk->max_depth) < (d3_FrameDepthBuffers.d3_FrameMaxDepth) ? (d3_FrameDepthBuffers.d3_FrameMaxDepth)
																			  : (chunk->max_depth));
			clip_planes = (D3_CLIP_PLANE_SET*) &d3_FrustumPlaneSets[chunk->clip_mask & 0x3f];
			face_count = chunk->face_count;
			count = chunk->vertex_count;
			d3_FrameSubmittedFaceCount += face_count;
			d3_FrameSubmittedVertexCount += count;
			d3_FrameVisibleVertexCount += count;
			count = *(int*) (d3_SceneCtxData.d3_InitConfig + 0x18) - d3_PolyListCount;
			if (face_count < count) {
				count = face_count;
			}
			face = chunk->faces;
			for (i = 0; i < count; i++, face++) {
				if (face->flags & 0x80) {
					texture = face->texture;
					if (texture != 0 && texture[0] == '*') {
						tile_cells = *(char**) (texture + 0x4c);
						if (tile_cells[0x40] == 0) {
							*(int*) (texture + 0x58) = 0;
							if (*(void**) (texture + 0x60) == 0) {
								d3_EnsureTextureSurface(texture);
							}
							buffer = d3_LockSurface(*(void**) (texture + 0x60), 0x20);
							if (buffer != 0) {
								d3_BlitFloorTileCells(buffer, tile_cells + 0x10);
								d3_UnlockSurface(*(void**) (texture + 0x60));
								if (d3_FloorMipmapEnabled) {
									d3_BuildTextureMipMaps(*(void**) (texture + 0x60), 0);
								}
								tile_cells[0x40] = 1;
							}
						}
					}
					d3_PolyListWritePtr[1] = (int) face;
					if (texture != 0) {
						d3_PolyListWritePtr[0] = ((SCENE_RESOURCE*) texture - d3_TextureBank) + 1;
						*(unsigned int*) (texture + 0x54) = d3_CurrentTick;
					}
					else {
						d3_PolyListWritePtr[0] = 0;
					}
					face->clip_planes = clip_planes;
					d3_PolyListWritePtr += 2;
					d3_PolyListCount++;
				}
			}
			d3_PrepareFloorWaterBatch((D3_FLOOR_GOLD*) floor, chunk);
		}
	}
}

/* ADDRESS: GOLD 0x00446180 */
/* ADDRESS: GOLDDE 0x00446180 */
int d3_BuildFloorTileTextures(D3_FLOOR_GOLD* floor)
{
	int created;
	unsigned int size;
	unsigned int grid_side;
	unsigned char* texture_map;
	unsigned int row;
	unsigned int column;
	D3_FLOOR_CHUNK* chunk;
	unsigned int step;
	unsigned int nx;
	unsigned int ny;
	unsigned int x;
	unsigned int y;
	unsigned int base_x;
	unsigned int base_y;
	char* resource;
	char* description;
	void* buffer;

	created = 0;
	if (d3_HardwareRendering == 0 || *(int*) &d3_ActiveCamera == 0) {
		return 0;
	}
	size = floor->floorCellSpan.u32;
	grid_side = floor->heightGridSide.u32;
	texture_map = floor->textureMap;
	d3_UpdateFloorChunkLods((char*) floor);
	for (row = 0; row < 8; row++) {
		for (column = 0; column < 8; column++) {
			base_x = column * size;
			base_y = row * size;
			chunk = &floor->chunks[row][column];
			if (chunk->step == 0) {
				if (floor->renderFlags.u8 & 0x1c) {
					step = (floor->renderFlags.u8 >> 2) & 7;
				}
				else {
					step = 1;
				}
			}
			else {
				step = chunk->step;
			}
			if (step != 0) {
				ny = size / step + 1;
				/* Assigning nx in both arms keeps column in esi. */
				nx = column == 7 ? ny - 4 / step : ny;
				if (row == 7) {
					ny -= 4 / step;
				}
				for (y = 0; y < ny - 1; y++) {
					for (x = 0; x < nx - 1; x++) {
						resource = (char*) d3_AcquireFloorTileTexture(
							texture_map,
							grid_side,
							base_x + x * step,
							base_y + y * step,
							step,
							(int) floor->pad_30
						);
						if (resource != 0 && *resource == 0x2a) {
							description = *(char**) (resource + 0x4c);
							if (description[0x40] == 0) {
								*(int*) (resource + 0x58) = 0;
								if (*(void**) (resource + 0x60) == 0) {
									d3_EnsureTextureSurface(resource);
								}
								buffer = d3_LockSurface(*(void**) (resource + 0x60), 0x20);
								if (buffer != 0) {
									d3_BlitFloorTileCells(buffer, description + 0x10);
									d3_UnlockSurface(*(void**) (resource + 0x60));
									if (d3_FloorMipmapEnabled != 0) {
										d3_BuildTextureMipMaps(*(void**) (resource + 0x60), 0);
									}
									description[0x40] = 1;
									created++;
								}
							}
							if ((*(unsigned char*) (resource + 0x68) & 0x80) == 0) {
								d3_PrecacheTexture(*(void**) (resource + 0x64));
								*(unsigned char*) (resource + 0x68) |= 0x80;
							}
						}
					}
				}
			}
		}
	}
	return created;
}

#endif

#if defined(REBREW_GOLD)
/* /OPT:REF-discarded literal-placement evidence: in GOLD/GOLDDE orig,
 * __real@40c00000 (6.0f, 0x5ebb1c) is emitted by d3_floor.c.obj between
 * 16.0f (0x5ebb18) and 1e10d (0x5ebb20), with 0 xrefs in d3_floor.c.
 * No surviving copy exists in any of the 6 binaries. */
float d3_FloorScaleDiscarded(float a)
{
	return a * 6.0f;
}
#endif

#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x00440870 */
/* ADDRESS: GOLDDETL 0x00439230 */
void d3_RenderFloorCellWater(char* floor, void* cellArg)
{
	D3_FLOOR_CELL* cell = (D3_FLOOR_CELL*) cellArg;
	char* o;
	char* water_spans;
	char* height_map;
	char* patch_record;
	char* material;
	char* texture_record;
	int* span_end_field;
	int* span_row_field;
	int draw_index;
	int span_column;
	int a;
	int row;
	int rowbase;
	int height_map_stride;
	int height_map_mask;
	int bd;
	int idx;
	unsigned char lighting_sample;
	int patch_row_index;
	int last_column;
	int red;
	int green;
	int blue;
	unsigned int col;
	float cell_normal[4];
	float vertex_position[4];
	float h2;
	float height_sample;
	float f;
	float d;
	float shade;

	if (floor == 0 || cell == 0 || cell->visible == 0 || cell->waterCellEnabled == 0 || cell->indexBuffer == 0 ||
		cell->vertexBuffer == 0) {
		return;
	}
	cell_normal[0] = FLOOR_AXIS_Z[0];
	cell_normal[1] = FLOOR_AXIS_Z[1];
	cell_normal[2] = FLOOR_AXIS_Z[2];
	d3_NormalizeVector(cell_normal);
	height_map_stride = *(int*) floor;
	height_map_mask = *(int*) (floor + 0xc);
	height_map = *(char**) (floor + 0x18);
	d = 0.5f - (float) fabs(
				   d3_UnitAxisVectors[2] * cell_normal[2] + d3_UnitAxisVectors[1] * cell_normal[1] +
				   d3_UnitAxisVectors[0] * cell_normal[0]
			   );
	((IDev*) cell->vertexBuffer)->v->Lock((IDev*) cell->vertexBuffer, 0, 0, (void**) &o, 0x2000);
	water_spans = (char*) cell->waterSpanMap;
	span_row_field = (int*) (water_spans + 4);
	if (*span_row_field >= 0) {
		span_end_field = (int*) (water_spans + 12);
		do {
			a = span_end_field[-2];
			row = *((unsigned char*) span_end_field + 4);
			vertex_position[0] = a * *(float*) (floor + 0x70);
			vertex_position[1] = a * *(float*) (floor + 0x74);
			vertex_position[2] = a * *(float*) (floor + 0x78);
			shade = (float) span_end_field[-1];
			vertex_position[0] = vertex_position[0] + shade * *(float*) (floor + 0x60);
			vertex_position[1] = vertex_position[1] + shade * *(float*) (floor + 0x64);
			vertex_position[2] = vertex_position[2] + shade * *(float*) (floor + 0x68);
			rowbase = (a & height_map_mask) * height_map_stride;
			patch_record = (char*) ((D3_FLOOR_TL*) floor)->waterRegions + row * sizeof(D3_FLOOR_MATERIAL);
			bd = ((D3_FLOOR_MATERIAL*) patch_record)->brightness_base;
			h2 = d * ((D3_FLOOR_MATERIAL*) patch_record)->brightness_scale + (float) bd;
			patch_row_index = a & 3;
			if ((((D3_FLOOR_MATERIAL*) patch_record)->water_render_flags & 1) != 0) {
				for (span_column = span_end_field[-1]; span_column <= *span_end_field; span_column++) {
					idx = (span_column & height_map_mask) + rowbase;
					height_sample = *((unsigned char*) height_map + idx);
					*(float*) o =
						vertex_position[0] +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][0];
					*(float*) (o + 4) =
						height_sample * *(float*) (floor + 0x84) +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][1] +
						vertex_position[1];
					*(float*) (o + 8) =
						vertex_position[2] +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][2];
					col = (int) ((255.0f) <
										 (((0.0f) > (h2 + ((D3_FLOOR_MATERIAL*) patch_record)
															  ->wave_output[(span_column & 3) + patch_row_index * 4][3])
											   ? (0.0f)
											   : (h2 + ((D3_FLOOR_MATERIAL*) patch_record)
														   ->wave_output[(span_column & 3) + patch_row_index * 4][3])))
									 ? (255.0f)
									 : (((0.0f) > (h2 + ((D3_FLOOR_MATERIAL*) patch_record)
															->wave_output[(span_column & 3) + patch_row_index * 4][3])
											 ? (0.0f)
											 : (h2 + ((D3_FLOOR_MATERIAL*) patch_record)
														 ->wave_output[(span_column & 3) + patch_row_index * 4][3]))));
					*(unsigned int*) (o + 0xc) = ((col | 0xffffff00) << 8 | (col & 0xff)) << 8 | (col & 0xff);
					*(float*) (o + 0x10) = (float) span_column + ((D3_FLOOR_MATERIAL*) patch_record)->u_scroll;
					*(float*) (o + 0x14) = (float) span_end_field[-2] + ((D3_FLOOR_MATERIAL*) patch_record)->v_scroll;
					vertex_position[0] = vertex_position[0] + *(float*) (floor + 0x60);
					o += 0x18;
				}
			}
			else {
				for (span_column = span_end_field[-1]; span_column <= *span_end_field; span_column++) {
					idx = (span_column & height_map_mask) + rowbase;
					height_sample = *((unsigned char*) height_map + idx);
					*(float*) o =
						vertex_position[0] +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][0];
					*(float*) (o + 4) =
						height_sample * *(float*) (floor + 0x84) +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][1] +
						vertex_position[1];
					*(float*) (o + 8) =
						vertex_position[2] +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][2];
					col = (int) ((255.0f) <
										 (((0.0f) > (h2 + ((D3_FLOOR_MATERIAL*) patch_record)
															  ->wave_output[(span_column & 3) + patch_row_index * 4][3])
											   ? (0.0f)
											   : (h2 + ((D3_FLOOR_MATERIAL*) patch_record)
														   ->wave_output[(span_column & 3) + patch_row_index * 4][3])))
									 ? (255.0f)
									 : (((0.0f) > (h2 + ((D3_FLOOR_MATERIAL*) patch_record)
															->wave_output[(span_column & 3) + patch_row_index * 4][3])
											 ? (0.0f)
											 : (h2 + ((D3_FLOOR_MATERIAL*) patch_record)
														 ->wave_output[(span_column & 3) + patch_row_index * 4][3]))));
					lighting_sample = *((unsigned char*) ((D3_FLOOR_TL*) floor)->lightMask + idx);
					shade = (float) (unsigned char) (lighting_sample & 0x7f) * 2.0f;
					if ((lighting_sample & 0x80) != 0) {
						d3_FloatToInt(
							&red,
							d3_SceneLightingVec.x + (shade * *(float*) (floor + 0x90) + d3_SceneAmbientColor.x)
						);
						if ((unsigned int) red > 0xff) {
							red = 0xff;
						}
						d3_FloatToInt(
							&green,
							d3_SceneLightingVec.y + (shade * *(float*) (floor + 0x94) + d3_SceneAmbientColor.y)
						);
						if ((unsigned int) green > 0xff) {
							green = 0xff;
						}
						d3_FloatToInt(
							&blue,
							d3_SceneLightingVec.z + (shade * *(float*) (floor + 0x98) + d3_SceneAmbientColor.z)
						);
						if ((unsigned int) blue > 0xff) {
							blue = 0xff;
						}
					}
					else {
						d3_FloatToInt(&red, shade * *(float*) (floor + 0x90) + d3_SceneAmbientColor.x);
						red = ((unsigned int) red > 0xff ? 0xff : red) & 0xff;
						d3_FloatToInt(&green, shade * *(float*) (floor + 0x94) + d3_SceneAmbientColor.y);
						green = ((unsigned int) green > 0xff ? 0xff : green) & 0xff;
						d3_FloatToInt(&blue, shade * *(float*) (floor + 0x98) + d3_SceneAmbientColor.z);
						blue = ((unsigned int) blue > 0xff ? 0xff : blue) & 0xff;
					}
					*(unsigned int*) (o + 0xc) = ((col << 8 | (red & 0xff)) << 8 | (green & 0xff)) << 8 | (blue & 0xff);
					*(float*) (o + 0x10) = (float) span_column + ((D3_FLOOR_MATERIAL*) patch_record)->u_scroll;
					*(float*) (o + 0x14) = (float) *span_row_field + ((D3_FLOOR_MATERIAL*) patch_record)->v_scroll;
					vertex_position[0] = vertex_position[0] + *(float*) (floor + 0x60);
					o += 0x18;
				}
			}
			span_end_field = (int*) ((char*) span_end_field + 20);
			span_row_field = (int*) ((char*) span_end_field - 8);
		} while (*span_row_field >= 0);
	}
	((IDev*) cell->vertexBuffer)->v->Unlock((IDev*) cell->vertexBuffer);
	d3_FrameDepthBuffers.d3_FrameFaceCount += cell->waterFaceCount;
	d3_ModelListTables.d3_RenderedFaceCount += cell->waterFaceCount;
	D3_FRAME_VERTEX_COUNT += cell->waterVertexCount;
	d3_SceneCtxData.d3_RenderedVertexCount += cell->waterVertexCount;
	((IDev*) d3_Direct3DDevice8)->v->SetVertexShader(d3_Direct3DDevice8, 0x142);
	((IDev*) d3_Direct3DDevice8)->v->SetStreamSource(d3_Direct3DDevice8, 0, cell->vertexBuffer, 0x18);
	((IDev*) d3_Direct3DDevice8)->v->SetIndices(d3_Direct3DDevice8, cell->indexBuffer, 0);
	for (draw_index = 0; draw_index < cell->waterDrawRecordCount; draw_index++) {
		material = *(char**) ((char*) cell->waterDrawRecords + draw_index * 0x14 + 0x10);
		texture_record = (char*) ((D3_FLOOR_MATERIAL*) material)->active_texture;
		d3_SetRenderMaterialState(
			((D3_FLOOR_MATERIAL*) material)->brightness_base,
			((D3_FLOOR_MATERIAL*) material)->water_render_flags & 1,
			0,
			(((D3_FLOOR_MATERIAL*) material)->water_render_flags >> 1) & 1,
			0
		);
		((IDev*) d3_Direct3DDevice8)->v->SetRenderState(d3_Direct3DDevice8, 0x2f, 0);
		((IDev*) d3_Direct3DDevice8)->v->SetTexture(d3_Direct3DDevice8, 0, *(int*) (texture_record + 0x50));
		((IDev*) d3_Direct3DDevice8)
			->v->DrawIndexedPrimitive(
				d3_Direct3DDevice8,
				4,
				*(int*) ((char*) cell->waterDrawRecords + draw_index * 0x14),
				*(int*) ((char*) cell->waterDrawRecords + draw_index * 0x14 + 4),
				*(int*) ((char*) cell->waterDrawRecords + draw_index * 0x14 + 8),
				*(int*) ((char*) cell->waterDrawRecords + draw_index * 0x14 + 0xc)
			);
	}
}

/* ADDRESS: GOLDDETL 0x00439930 */
void d3_RenderWaterFloorCells(char* floor, char update_animated_materials)
{
	float floor_transform[16];
	Cell_d3_RenderWaterFloorCells(*cells)[8];
	int cell_row;
	int cell_column;

	D3DXMatrixTranslation(
		floor_transform,
		*(float*) (floor + 0x50) - *(float*) ((d3_ActiveCamera) + 0x4c),
		*(float*) (floor + 0x54) - *(float*) ((d3_ActiveCamera) + 0x50),
		*(float*) (floor + 0x58) - *(float*) ((d3_ActiveCamera) + 0x54)
	);
	D3DXMatrixMultiply(floor_transform, floor_transform, (float*) ((d3_ActiveCamera) + 0x18c));
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 0x100, floor_transform);
	if (update_animated_materials != 0) {
		d3_UpdateAnimatedFloorMaterials(
			gm_GameTicks,
			((D3_FLOOR_TL*) floor)->waterRegionCount,
			(char*) ((D3_FLOOR_TL*) floor)->waterRegions
		);
	}
	cells = (Cell_d3_RenderWaterFloorCells(*)[8])(floor + 0xa0);
	for (cell_row = 0; cell_row < 8; cell_row++) {
		for (cell_column = 0; cell_column < 8; cell_column++) {
			if (cells[cell_row][cell_column].water_surface_enabled != 0) {
				d3_RenderFloorCellWater(floor, &cells[cell_row][cell_column]);
			}
		}
	}
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x2f, 0x10);
}

/* ADDRESS: GOLDTL 0x00441050 */
/* Recomputes the two cached shadow boxes of an entity from the eight
 * surrounding placements and sums the visibility/occupancy callbacks of the
 * 8x8 cell grid. Returns the number of lit cells. */
/* ADDRESS: GOLDDETL 0x00439a10 */
int d3_UpdateFloorVisibility(D3_FLOOR_TL* floor)
{
	typedef struct {
		unsigned char lo : 6;
		unsigned char b6 : 1;
		unsigned char b7 : 1;
	} ClipResult;
	typedef struct {
		void* pad_0[4];
		D3_MESH_QUERY_FN getNumFaces;    /* +0x10 */
		D3_MESH_QUERY_FN getNumVertices; /* +0x14 */
	} D3C_87_MeshVtbl;
	typedef struct {
		D3C_87_MeshVtbl* v;
	} Mesh;
	typedef struct {
		Mesh* a;
		Mesh* b;
		unsigned char pad_8[0x2c];
	} CellPart;
	typedef struct {
		unsigned char pad_0[0x14];
		CellPart parts[8]; /* +0x014 */
		unsigned char pad_1b4[0xc];
		float center[3]; /* +0x1c0 */
		unsigned char pad_1cc[0x10];
		float distance; /* +0x1dc */
		float minDepth; /* +0x1e0 */
		float maxDepth; /* +0x1e4 */
		unsigned char pad_1e8[0x6];
		unsigned char visible; /* +0x1ee */
		unsigned char pad_1ef[0x2];
		ClipResult clip; /* +0x1f1 */
		unsigned char pad_1f2[0x2];
	} VisCell;
	typedef struct {
		unsigned char pad_0[0xa0];
		VisCell cells[8][8]; /* +0x0a0 */
	} FloorCells;
	float* m;
	float* p;
	VisCell* cell;
	int count;
	float center[4];
	unsigned int i;
	unsigned int j;
	int k;

	m = (float*) d3_ActiveCamera;
	center[0] = floor->floorOriginX.f32 - m[0x13];
	center[1] = floor->floorOriginY.f32 - m[0x14];
	center[2] = floor->floorOriginZ.f32 - m[0x15];
	count = 0;
	FLOOR_ORIGIN_X = center[1] * m[0x67] + center[2] * m[0x6b] + center[0] * m[0x63];
	(*(float*) ((char*) &FLOOR_ORIGIN_X + 0x4)) = center[0] * m[0x64] + center[1] * m[0x68] + center[2] * m[0x6c];
	(*(float*) ((char*) &FLOOR_ORIGIN_X + 0x8)) = center[1] * m[0x69] + center[2] * m[0x6d] + center[0] * m[0x65];
	FLOOR_AXIS_XX = floor->cellXAxisY * m[0x67] + floor->cellXAxisZ * m[0x6b] + m[0x63] * floor->cellXAxisX.f32;
	(*(float*) ((char*) &FLOOR_AXIS_XX + 0x4)) =
		m[0x64] * floor->cellXAxisX.f32 + m[0x68] * floor->cellXAxisY + m[0x6c] * floor->cellXAxisZ;
	(*(float*) ((char*) &FLOOR_AXIS_XX + 0x8)) =
		floor->cellXAxisY * m[0x69] + floor->cellXAxisZ * m[0x6d] + m[0x65] * floor->cellXAxisX.f32;
	FLOOR_AXIS_YX[0] = floor->cellYAxisY * m[0x67] + floor->cellYAxisZ.f32 * m[0x6b] + m[0x63] * floor->cellYAxisX;
	FLOOR_AXIS_YX[1] = m[0x64] * floor->cellYAxisX + m[0x68] * floor->cellYAxisY + m[0x6c] * floor->cellYAxisZ.f32;
	FLOOR_AXIS_YX[2] = floor->cellYAxisY * m[0x69] + floor->cellYAxisZ.f32 * m[0x6d] + m[0x65] * floor->cellYAxisX;
	FLOOR_AXIS_Z[0] = floor->cellZAxisY.f32 * m[0x67] + floor->cellZAxisZ * m[0x6b] + m[0x63] * floor->cellZAxisX;
	FLOOR_AXIS_Z[1] = m[0x64] * floor->cellZAxisX + m[0x68] * floor->cellZAxisY.f32 + m[0x6c] * floor->cellZAxisZ;
	FLOOR_AXIS_Z[2] = floor->cellZAxisY.f32 * m[0x69] + floor->cellZAxisZ * m[0x6d] + m[0x65] * floor->cellZAxisX;
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			cell = &((FloorCells*) floor)->cells[i][j];
			p = ((float* (*)(D3_FLOOR_TL*, VisCell*, int, int) ) d3_ProjectFloorCellBounds)(floor, cell, j, i);
			cell->clip = ((ClipResult (*)(float*, float*, float*))
							  d3_TestBoxAgainstFrustum)(p, &cell->minDepth, &cell->maxDepth);
			if (cell->clip.b6) {
				cell->visible = 0;
			}
			else {
				cell->visible = 1;
				center[0] = p[0];
				center[1] = p[1];
				center[2] = p[2];
				for (k = 1; k < 8; k++) {
					center[0] += p[k * 20];
					center[1] += p[k * 20 + 1];
					center[2] += p[k * 20 + 2];
				}
				center[0] *= 0.125f;
				count++;
				center[1] *= 0.125f;
				center[2] *= 0.125f;
				cell->center[0] = center[0];
				cell->center[1] = center[1];
				cell->center[2] = center[2];
				center[3] = sqrt(center[2] * center[2] + center[1] * center[1] + center[0] * center[0]);
				cell->distance = center[3];
			}
			for (k = 0; k < 8; k++) {
				if (cell->parts[k].b != 0) {
					if (cell->visible > 0) {
						d3_SceneCtxData.d3_RenderedVertexCount += cell->parts[k].b->v->getNumVertices(cell->parts[k].b);
						d3_ModelListTables.d3_RenderedFaceCount += cell->parts[k].b->v->getNumFaces(cell->parts[k].b);
					}
					d3_FrameDepthBuffers.d3_FrameFaceCount += cell->parts[k].b->v->getNumFaces(cell->parts[k].b);
					D3_FRAME_VERTEX_COUNT += cell->parts[k].b->v->getNumVertices(cell->parts[k].b);
				}
				if (cell->parts[k].a != 0) {
					if (cell->visible > 0) {
						d3_SceneCtxData.d3_RenderedVertexCount += cell->parts[k].a->v->getNumVertices(cell->parts[k].a);
						d3_ModelListTables.d3_RenderedFaceCount += cell->parts[k].a->v->getNumFaces(cell->parts[k].a);
					}
					d3_FrameDepthBuffers.d3_FrameFaceCount += cell->parts[k].a->v->getNumFaces(cell->parts[k].a);
					D3_FRAME_VERTEX_COUNT += cell->parts[k].a->v->getNumVertices(cell->parts[k].a);
				}
			}
		}
	}
	return count;
}

/* ADDRESS: GOLDDETL 0x00439dc0 */
/* ADDRESS: GOLDTL 0x00441400 */
void d3_RenderFloorTerrain(Terrain* terrain)
{
	float matrix[16];
	Texture* texture;
	unsigned offset;
	Cell_d3_RenderFloorTerrain* cell;
	int rows;
	int cols;
	Mesh* mesh;

	if (d3_ActiveCamera == 0) {
		return;
	}

	D3DXMatrixTranslation(
		matrix,
		terrain->pos[0] - ((Camera*) d3_ActiveCamera)->pos[0],
		terrain->pos[1] - ((Camera*) d3_ActiveCamera)->pos[1],
		terrain->pos[2] - ((Camera*) d3_ActiveCamera)->pos[2]
	);
	D3DXMatrixMultiply(matrix, matrix, ((Camera*) d3_ActiveCamera)->matrix);
	((Device*) d3_Direct3DDevice8)->v->SetTransform(((Device*) d3_Direct3DDevice8), 0x100, matrix);
	d3_SetRenderMaterialState(0xff, 0, 0, 0, 0);

	for (offset = 0; offset < 8; ++offset) {
		texture = terrain->textures[offset];
		if (texture != 0) {
			((Device*) d3_Direct3DDevice8)->v->SetTexture(((Device*) d3_Direct3DDevice8), 0, texture->handle);
			for (rows = 0; rows < 8; ++rows) {
				for (cols = 0; cols < 8; ++cols) {
					cell = &terrain->cells[rows][cols];
					if (cell->on > 0 && cell->occ[offset].a != 0) {
						mesh = cell->occ[offset].a;
						mesh->v->draw(mesh, 0);
					}
				}
			}
		}
	}

	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x1b, 1);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x8d, 1);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x13, 5);

	for (offset = 0; offset < 8; ++offset) {
		texture = terrain->textures[offset];
		if (texture != 0) {
			((Device*) d3_Direct3DDevice8)->v->SetTexture(((Device*) d3_Direct3DDevice8), 0, texture->handle);
			for (rows = 0; rows < 8; ++rows) {
				for (cols = 0; cols < 8; ++cols) {
					cell = &terrain->cells[rows][cols];
					if (cell->on > 0 && cell->occ[offset].b != 0 && cell->occ[offset].state == 1) {
						mesh = cell->occ[offset].b;
						mesh->v->draw(mesh, 0);
					}
				}
			}
		}
	}

	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0xe, 0);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x14, 2);

	{
		unsigned offset_third;
		Texture* texture_third;
		Mesh* mesh_third;
		int rows_third;
		int cols_third;
		Cell_d3_RenderFloorTerrain* cell_third;

		for (offset_third = 0; offset_third < 8; ++offset_third) {
			texture_third = terrain->textures[offset_third];
			if (texture_third != 0) {
				((Device*) d3_Direct3DDevice8)->v->SetTexture(((Device*) d3_Direct3DDevice8), 0, texture_third->handle);
				for (rows_third = 0; rows_third < 8; ++rows_third) {
					for (cols_third = 0; cols_third < 8; ++cols_third) {
						cell_third = &terrain->cells[rows_third][cols_third];
						if (cell_third->on > 0 && cell_third->occ[offset_third].b != 0) {
							if (cell_third->occ[offset_third].state != 1) {
								mesh_third = cell_third->occ[offset_third].b;
								mesh_third->v->draw(mesh_third, 0);
							}
							if (cell_third->occ[offset_third].flag > 0) {
								mesh_third = cell_third->occ[offset_third].b;
								mesh_third->v->draw(mesh_third, 1);
							}
						}
					}
				}
			}
		}
	}

	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x1b, 0);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x13, 2);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x14, 1);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x8d, 0);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0xe, 1);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004416e0 */
void d3_SetFloorScale(char* floor, float scale)
{
	if (floor != 0) {
		((D3_FLOOR_TL*) floor)->cellYAxisZ.f32 = -scale;
		((D3_FLOOR_TL*) floor)->cellXAxisX.f32 = scale;
		d3_BuildFloorGeometry((int*) floor);
	}
}

/* ADDRESS: GOLDTL 0x00441700 */
void d3_SetFloorHeightScale(void* p, int v)
{
	if (p) {
		*(int*) ((char*) p + 0x84) = v;
		d3_BuildFloorGeometry(p);
	}
}

#endif

#if defined(REBREW_GOLD)
#define FLOOR_ORIGIN_X_OFF 0x90
#define FLOOR_ORIGIN_Y_OFF 0x94
#define FLOOR_ORIGIN_Z_OFF 0x98
#define FLOOR_AXIS_X_OFF 0xa0
#define FLOOR_AXIS_Z_OFF 0xb8
#define FLOOR_AXIS_Y_OFF 0xc4
#define FLOOR_COARSE_STRIDE 100
#define FLOOR_COARSE_OFF 0x13e
#else
#define FLOOR_ORIGIN_X_OFF 0x50
#define FLOOR_ORIGIN_Y_OFF 0x54
#define FLOOR_ORIGIN_Z_OFF 0x58
#define FLOOR_AXIS_X_OFF 0x60
#define FLOOR_AXIS_Z_OFF 0x78
#define FLOOR_AXIS_Y_OFF 0x84
#define FLOOR_COARSE_STRIDE 500
#define FLOOR_COARSE_OFF 0x28e
#endif

/* ADDRESS: GOLD 0x004463b0 */
/* ADDRESS: GOLDDE 0x004463b0 */
/* ADDRESS: GOLDTL 0x00441720 */
/* ADDRESS: GOLDDETL 0x0043a0a0 */
unsigned char d3_GetFloorHeight(
	int* floor,
	float* worldPos,
	unsigned char coarse,
	unsigned int* gridX,
	unsigned int* gridZ,
	float* heightOut
)
{
	int ix;
	int iz;
	float pp[4];
	float base;
	float hx;
	float hz;
	unsigned char* data;
	int b;
	unsigned int s;
	int gz;
	int gx;
	float diffX;
	float diffZ;

	if (floor == 0) {
		return 0;
	}
	pp[0] = worldPos[0] - *(float*) ((char*) floor + FLOOR_ORIGIN_X_OFF);
	pp[2] = worldPos[2] - *(float*) ((char*) floor + FLOOR_ORIGIN_Z_OFF);
	if (*(float*) ((char*) floor + FLOOR_AXIS_X_OFF) != 0.0f) {
		pp[0] = pp[0] / *(float*) ((char*) floor + FLOOR_AXIS_X_OFF);
	}
	if (*(float*) ((char*) floor + FLOOR_AXIS_Z_OFF) != 0.0f) {
		pp[2] = pp[2] / *(float*) ((char*) floor + FLOOR_AXIS_Z_OFF);
	}
	ix = (int) (pp[0] + 0.5f);
	*gridX = ix;
	iz = (int) (pp[2] + 0.5f);
	*gridZ = iz;
	if ((int) *gridX < 0 || (int) *gridX >= floor[0] || (int) *gridZ < 0 || (int) *gridZ >= floor[0]) {
		return 0;
	}
	if (heightOut == 0) {
		goto success;
	}
	data = (unsigned char*) floor[9];
	s = 1;
	if (coarse != 0) {
		b = *(unsigned char*) ((char*) floor + ((iz / floor[1]) * 8 + ix / floor[1]) * FLOOR_COARSE_STRIDE +
							   FLOOR_COARSE_OFF);
		if (b == 2 || b == 4) {
			s = b;
			data = (unsigned char*) floor[(b >> 1) + 9];
		}
	}
	gx = ix & ~(s - 1);
	gz = iz & ~(s - 1);
	hx = (pp[0] - (float) gx) / (float) s;
	hz = (pp[2] - (float) gz) / (float) s;
	if (data != 0 && (*(data + ((gz / s) * floor[0]) / s + gx / s) & 0x80) != 0) {
		if (hz + hx > 1.0f) {
			base = (float) ((unsigned char*) floor[4])[((gx + s) & floor[3]) + ((gz + s) & floor[3]) * floor[0]];
			diffX = (float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + gx] - base;
			diffZ = (float) ((unsigned char*) floor[4])[gz * floor[0] + ((gx + s) & floor[3])] - base;
			hx = 1.0f - hx;
			hz = 1.0f - hz;
		}
		else {
			base = (float) ((unsigned char*) floor[4])[gz * floor[0] + gx];
			diffX = (float) ((unsigned char*) floor[4])[gz * floor[0] + ((gx + s) & floor[3])] - base;
			diffZ = (float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + gx] - base;
		}
	}
	else {
		if (1.0f - hz + hx > 1.0f) {
			base = (float) ((unsigned char*) floor[4])[((gx + s) & floor[3]) + gz * floor[0]];
			diffX = (float) ((unsigned char*) floor[4])[gz * floor[0] + gx] - base;
			diffZ =
				(float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + ((gx + s) & floor[3])] - base;
			hx = 1.0f - hx;
		}
		else {
			base = (float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + gx];
			diffX =
				(float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + ((gx + s) & floor[3])] - base;
			diffZ = (float) ((unsigned char*) floor[4])[gz * floor[0] + gx] - base;
			hz = 1.0f - hz;
		}
	}
	*heightOut = (diffX * hx + diffZ * hz + base) * *(float*) ((char*) floor + FLOOR_AXIS_Y_OFF) +
				 *(float*) ((char*) floor + FLOOR_ORIGIN_Y_OFF);
	goto success;
success:
	return 1;
}
#undef FLOOR_ORIGIN_X_OFF
#undef FLOOR_ORIGIN_Y_OFF
#undef FLOOR_ORIGIN_Z_OFF
#undef FLOOR_AXIS_X_OFF
#undef FLOOR_AXIS_Z_OFF
#undef FLOOR_AXIS_Y_OFF
#undef FLOOR_COARSE_STRIDE
#undef FLOOR_COARSE_OFF

#if defined(REBREW_GOLD)
/* Inferred: pick from already projected visible floor-grid vertices. */
/* ADDRESS: GOLD 0x00446750 */
/* ADDRESS: GOLDDE 0x00446750 */
int d3_PickProjectedFloorPoint(char* floor, int mouseX, int mouseY, float radius, float* out)
{
	float radiusSquared;
	float best;
	int packed;
	int b;
	int a;
	int lod;
	int dim;
	int width;
	int height;
	int count;
	int i;
	char* vertex;
	float dx;
	float dy;
	float distanceSquared;
	float score;
	if (!floor) {
		return -1;
	}
	radiusSquared = radius * radius;
	best = 1.0f;
	packed = -1;
	for (b = 0; b < 8; b++) {
		for (a = 0; a < 8; a++) {
			lod = *(unsigned char*) (floor + (a + b * 8) * 100 + 0x13e);
			if (lod > 0) {
				dim = *(int*) (floor + 4) / lod + 1;
				width = (a == 7) ? (dim - 4 / lod) : dim;
				height = (b == 7) ? (dim - 4 / lod) : dim;
				count = height * width;
				vertex = *(char**) (floor + (a + b * 8) * 100 + 0xf8);
				for (i = 0; i < count; i++, vertex += 0x50) {
					if (*(unsigned char*) (vertex + 0x4c) & 0x80) {
						dx = (float) mouseX - *(float*) (vertex + 0x10);
						dy = (float) mouseY - *(float*) (vertex + 0x14);
						distanceSquared = dy * dy + dx * dx;
						if (distanceSquared < radiusSquared) {
							score = (float) sqrt(distanceSquared) / radius *
									(*(float*) (vertex + 8) / d3_FrameDepthBuffers.d3_FrameMaxDepth);
							if (score < best && (*(int*) (floor + 4) * b + (i / width) * lod) < *(int*) floor &&
								(*(int*) (floor + 4) * a + (i % width) * lod) < *(int*) floor) {
								best = score;
								packed = ((*(int*) (floor + 4) * b + (i / width) * lod) << 16) |
										 (*(int*) (floor + 4) * a + (i % width) * lod);
								out[0] = *(float*) vertex;
								out[1] = *(float*) (vertex + 4);
								out[2] = *(float*) (vertex + 8);
							}
						}
					}
				}
			}
		}
	}
	return packed;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00441ab0 */
/* ADDRESS: GOLDDETL 0x0043a430 */
int d3_PickFloorPoint(D3_FLOOR_TL* floor, int mx, int my, float radius, float* out)
{
	float world[16];
	float view[16];
	float r2;
	int packed;
	float cur[4];
	float best;
	float pos[4];
	int a;
	int b;
	int row;
	int col;
	float dx;
	float dy;
	float z;
	float p[3];
	unsigned char* height;

	if (floor == 0) {
		return -1;
	}
	D3DXMatrixTranslation(
		world,
		floor->floorOriginX.f32 - *(float*) (((char*) d3_ActiveCamera) + 0x4c),
		floor->floorOriginY.f32 - *(float*) (((char*) d3_ActiveCamera) + 0x50),
		floor->floorOriginZ.f32 - *(float*) (((char*) d3_ActiveCamera) + 0x54)
	);
	D3DXMatrixMultiply(world, world, (float*) (((char*) d3_ActiveCamera) + 0x18c));
	r2 = radius * radius;
	view[14] = 0.0f;
	view[13] = 0.0f;
	view[12] = 0.0f;
	view[11] = 0.0f;
	view[9] = 0.0f;
	view[8] = 0.0f;
	view[7] = 0.0f;
	view[6] = 0.0f;
	view[4] = 0.0f;
	view[3] = 0.0f;
	view[2] = 0.0f;
	view[1] = 0.0f;
	view[15] = 1.0f;
	view[10] = 1.0f;
	view[5] = 1.0f;
	view[0] = 1.0f;
	best = 1.0f;
	packed = -1;

	for (b = 0; b < 8; b++) {
		for (a = 0; a < 8; a++) {
			if (((D3_FLOOR_PICK_CELL*) (((char*) floor) + 0xa0))[b * 8 + a].active > 0) {
				pos[0] = (float) (floor->floorCellSpan * b) * floor->cellYAxisX;
				pos[1] = (float) (floor->floorCellSpan * b) * floor->cellYAxisY;
				pos[2] = (float) (floor->floorCellSpan * b) * floor->cellYAxisZ.f32;
				pos[0] += (float) (floor->floorCellSpan * a) * floor->cellXAxisX.f32;
				pos[1] += (float) (floor->floorCellSpan * a) * floor->cellXAxisY;
				pos[2] += (float) (floor->floorCellSpan * a) * floor->cellXAxisZ;
				for (row = 0; row < floor->floorCellSpan; row++) {
					height = floor->heightMap.up + (floor->floorCellSpan * b + row) * floor->heightGridSide +
							 floor->floorCellSpan * a;
					cur[0] = pos[0];
					cur[1] = pos[1];
					cur[2] = pos[2];
					for (col = 0; col < floor->floorCellSpan; height++, col++) {
						float v[3] = {cur[0], (float) *height * floor->cellZAxisY.f32 + cur[1], cur[2]};

						D3DXVec3Project(
							p,
							v,
							(D3_PICK_VIEWPORT*) d3_D3DViewport,
							d3_d3d_Globals.d3_ProjectionMatrix,
							view,
							world
						);
						if (p[0] >= (float) ((D3_PICK_VIEWPORT*) d3_D3DViewport)->x &&
							p[0] <= (float) (((D3_PICK_VIEWPORT*) d3_D3DViewport)->x +
											 ((D3_PICK_VIEWPORT*) d3_D3DViewport)->width) &&
							p[1] >= (float) ((D3_PICK_VIEWPORT*) d3_D3DViewport)->y &&
							p[1] <= (float) (((D3_PICK_VIEWPORT*) d3_D3DViewport)->y +
											 ((D3_PICK_VIEWPORT*) d3_D3DViewport)->height) &&
							p[2] >= 0.0f && p[2] < 1.0f) {
							dy = (float) my - p[1];
							dx = (float) mx - p[0];
							if (dx * dx + dy * dy < r2) {
								z = (float) sqrt(dx * dx + dy * dy) / radius *
									(p[2] / d3_FrameDepthBuffers.d3_FrameMaxDepth);
								if (z < best && (floor->floorCellSpan * b + row) < floor->heightGridSide &&
									(floor->floorCellSpan * a + col) < floor->heightGridSide) {
									best = z;
									packed =
										((floor->floorCellSpan * b + row) << 16) | (floor->floorCellSpan * a + col);
									out[0] = p[0];
									out[1] = p[1];
									out[2] = p[2];
								}
							}
						}
						cur[0] += floor->cellXAxisX.f32;
						cur[1] += floor->cellXAxisY;
						cur[2] += floor->cellXAxisZ;
					}
					pos[0] += floor->cellYAxisX;
					pos[1] += floor->cellYAxisY;
					pos[2] += floor->cellYAxisZ.f32;
				}
			}
		}
	}
	return packed;
}

#endif

#if defined(REBREW_GOLD)
#define WATER_RUN_OFF 0x114
#else
#define WATER_RUN_OFF 0x258
#endif
/* ADDRESS: GOLD 0x00446910 */
/* ADDRESS: GOLDDE 0x00446910 */
/* ADDRESS: GOLDTL 0x00441f10 */
/* ADDRESS: GOLDDETL 0x0043a890 */
int d3_GetFloorWaterType(int* floor, int x, int y)
{
	D3_WATER_TYPE_RUN* water_run;

	if (x > 0 && y > 0 && x < floor[0] && y < floor[0]) {
		water_run =
			*(D3_WATER_TYPE_RUN**) ((char*) floor + WATER_RUN_OFF + ((y / floor[1]) * 8 + x / floor[1]) * TILE_SIZE);
		if (water_run != 0) {
			for (; water_run != 0 && water_run->y >= 0; water_run++) {
				if (y == water_run->y && x >= water_run->first_x && x <= water_run->last_x) {
					return water_run->water_type;
				}
			}
		}
	}
	return -1;
}
#undef WATER_RUN_OFF

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00441f90 */
void d3_ResampleHeightMapRegion(
	unsigned char* pixels,
	int image_size,
	int first_column,
	int first_row,
	int region_size,
	int sample_spacing
)
{
	int column_limit;
	int row_limit;
	int wrap_mask;
	int start_column;
	int start_row;
	int column;
	int row;
	float parameter_step;

	if (sample_spacing == 1) {
		return;
	}
	column_limit =
		((image_size) < (((first_column + region_size) < (0) ? (0) : (first_column + region_size)))
			 ? (image_size)
			 : (((first_column + region_size) < (0) ? (0) : (first_column + region_size))));
	row_limit =
		((image_size) < (((first_row + region_size) < (0) ? (0) : (first_row + region_size)))
			 ? (image_size)
			 : (((first_row + region_size) < (0) ? (0) : (first_row + region_size))));
	parameter_step = 1.0f / (float) sample_spacing;
	wrap_mask = image_size - 1;
	start_column = first_column;
	while (start_column + sample_spacing <= 0) {
		start_column += sample_spacing;
	}
	start_row = first_row;
	while (start_row + sample_spacing <= 0) {
		start_row += sample_spacing;
	}
	for (column = start_column; column < column_limit; column += sample_spacing) {
		if (column >= 0) {
			for (row = start_row; row < row_limit; row += sample_spacing) {
				float parameter;
				float start_height;
				float end_height;
				float start_tangent;
				float end_tangent;
				int offset;
				int wrapped_row;
				int next_wrapped_row;

				wrapped_row = row & wrap_mask;
				next_wrapped_row = (row + sample_spacing) & wrap_mask;
				start_height = pixels[wrapped_row * image_size + column];
				end_height = pixels[next_wrapped_row * image_size + column];
				start_tangent = pixels[((wrapped_row + sample_spacing) & wrap_mask) * image_size + column] -
								pixels[((wrapped_row - sample_spacing) & wrap_mask) * image_size + column];
				end_tangent = pixels[((next_wrapped_row + sample_spacing) & wrap_mask) * image_size + column] -
							  pixels[((next_wrapped_row - sample_spacing) & wrap_mask) * image_size + column];
				for (offset = 1, parameter = parameter_step; offset < sample_spacing;
					 offset++, parameter += parameter_step) {
					if (row + offset >= image_size) {
						break;
					}
					if (row + offset >= 0) {
						pixels[(row + offset) * image_size + column] =
							(unsigned char) ((255.0f) < (((d3_EvalHermiteSpline(
															  start_height,
															  end_height,
															  start_tangent,
															  end_tangent,
															  parameter
														  )) < (0.0f)
															  ? (0.0f)
															  : (d3_EvalHermiteSpline(
																	start_height,
																	end_height,
																	start_tangent,
																	end_tangent,
																	parameter
																))))
												 ? (255.0f)
												 : (((d3_EvalHermiteSpline(
														 start_height,
														 end_height,
														 start_tangent,
														 end_tangent,
														 parameter
													 )) < (0.0f)
														 ? (0.0f)
														 : (d3_EvalHermiteSpline(
															   start_height,
															   end_height,
															   start_tangent,
															   end_tangent,
															   parameter
														   )))));
					}
				}
			}
		}
	}
	for (row = ((start_row) < (0) ? (0) : (start_row)); row < row_limit; row++) {
		for (column = start_column; column < column_limit; column += sample_spacing) {
			float parameter;
			float start_height;
			float end_height;
			float start_tangent;
			float end_tangent;
			int offset;
			int row_offset;
			int wrapped_column;
			int next_wrapped_column;

			row_offset = row * image_size;
			wrapped_column = column & wrap_mask;
			next_wrapped_column = (column + sample_spacing) & wrap_mask;
			start_height = pixels[row_offset + wrapped_column];
			end_height = pixels[row_offset + next_wrapped_column];
			start_tangent = pixels[row_offset + ((wrapped_column + sample_spacing) & wrap_mask)] -
							pixels[row_offset + ((wrapped_column - sample_spacing) & wrap_mask)];
			end_tangent = pixels[row_offset + ((next_wrapped_column + sample_spacing) & wrap_mask)] -
						  pixels[row_offset + ((next_wrapped_column - sample_spacing) & wrap_mask)];
			for (offset = 1, parameter = parameter_step; offset < sample_spacing;
				 offset++, parameter += parameter_step) {
				if (column + offset >= image_size) {
					break;
				}
				if (column + offset >= 0) {
					pixels[row_offset + column + offset] = (unsigned char) ((255.0f) < (((d3_EvalHermiteSpline(
																							 start_height,
																							 end_height,
																							 start_tangent,
																							 end_tangent,
																							 parameter
																						 )) < (0.0f)
																							 ? (0.0f)
																							 : (d3_EvalHermiteSpline(
																								   start_height,
																								   end_height,
																								   start_tangent,
																								   end_tangent,
																								   parameter
																							   ))))
																				? (255.0f)
																				: (((d3_EvalHermiteSpline(
																						start_height,
																						end_height,
																						start_tangent,
																						end_tangent,
																						parameter
																					)) < (0.0f)
																						? (0.0f)
																						: (d3_EvalHermiteSpline(
																							  start_height,
																							  end_height,
																							  start_tangent,
																							  end_tangent,
																							  parameter
																						  )))));
				}
			}
		}
	}
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00446990 */
/* ADDRESS: GOLDDE 0x00446990 */
float d3_CalcFloorFogDistance(float* floor, float* camPos, float* camRot)
{
	float* tp;
	float t[4];
	float u[4];
	float c0;
	float c1;
	float c2;
	float plane_basis_x;
	float plane_basis_y;
	float plane_basis_z;
	float k;
	float d;
	float cross_t;
	float mn;
	float best;
	float plane[4][4];
	int i;
	int j;

	u[0] = floor[36] - camPos[0];
	u[1] = floor[37] - camPos[1];
	u[2] = floor[38] - camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];

	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = -1.0f;
	plane[0][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[0][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[0][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[0][3] = plane[0][2] * t[2] + plane[0][1] * t[1] + plane[0][0] * t[0];

	u[0] = 1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[1][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[1][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[1][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[1][3] = plane[1][2] * t[2] + plane[1][1] * t[1] + plane[1][0] * t[0];

	k = (*(int*) floor - 4);
	u[0] = k * floor[40] + floor[36];
	u[1] = k * floor[41] + floor[37];
	u[2] = k * floor[42] + floor[38];
	u[0] += k * floor[44];
	u[1] += k * floor[45];
	u[2] += k * floor[46];
	u[0] -= camPos[0];
	u[1] -= camPos[1];
	u[2] -= camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];

	u[0] = -1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[2][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[2][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[2][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[2][3] = plane[2][2] * t[2] + plane[2][1] * t[1] + plane[2][0] * t[0];

	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = 1.0f;
	plane[3][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[3][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[3][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[3][3] = plane[3][2] * t[2] + plane[3][1] * t[1] + plane[3][0] * t[0];

	mn =
		((plane[0][3]) < (((plane[1][3]) < (((plane[2][3]) < (plane[3][3]) ? (plane[2][3]) : (plane[3][3])))
							   ? (plane[1][3])
							   : (((plane[2][3]) < (plane[3][3]) ? (plane[2][3]) : (plane[3][3])))))
			 ? (plane[0][3])
			 : (((plane[1][3]) < (((plane[2][3]) < (plane[3][3]) ? (plane[2][3]) : (plane[3][3])))
					 ? (plane[1][3])
					 : (((plane[2][3]) < (plane[3][3]) ? (plane[2][3]) : (plane[3][3]))))));
	best = 1e10;
	tp = (float*) d3_ScanHeadStorage.d3_FrustumCornerRays;
	for (j = 0; j < 5; j++) {
		for (i = 0; i < 4; i++) {
			d = plane[i][0];
			d = d * tp[0] + plane[i][2] * tp[2] + tp[1] * plane[i][1];
			if (d < -1e-7f || d > 1e-7f) {
				cross_t = plane[i][3] / d;
				if (cross_t > 0.0f) {
					if (cross_t > mn) {
						if (cross_t < best) {
							best = cross_t;
						}
					}
				}
			}
		}
		tp += 4;
	}
	if (best == 1e10) {
		return fabs(mn);
	}
	return best;
}

#endif

#if !defined(REBREW_GOLD)
/* The native body multiplies by the pool literal 1.0f at 0x6628a0 as a memory
 * operand, so it is read through its address; a source-level 1.0f multiply is
 * folded away by this compiler. The 0.0f, 1e-7f and 1e10 constants are plain
 * literals. */
/* ADDRESS: GOLDTL 0x004424c0 */
/* ADDRESS: GOLDDETL 0x0043a910 */
float d3_CalcFloorFogDistance(float* floor, float* camPos, float* camRot)
{
	float* tp;
	float t[4];
	float u[4];
	float c0;
	float c1;
	float c2;
	float plane_basis_x;
	float plane_basis_y;
	float plane_basis_z;
	float k;
	float d;
	float cross_t;
	float mn;
	float best;
	float plane[4][4];
	int i;
	int j;

	u[0] = floor[20] - camPos[0];
	u[1] = floor[21] - camPos[1];
	u[2] = floor[22] - camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = -1.0f;
	plane[0][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[0][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[0][2] = u[0] * camRot[2] + u[2] * camRot[10] + u[1] * camRot[6];
	plane[0][3] = plane[0][2] * t[2] + plane[0][1] * t[1] + plane[0][0] * t[0];
	u[0] = 1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[1][0] = u[2] * camRot[8] + u[1] * camRot[4] + u[0] * camRot[0];
	plane[1][1] = u[2] * camRot[9] + u[1] * camRot[5] + u[0] * camRot[1];
	plane[1][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[1][3] = plane[1][2] * t[2] + plane[1][1] * t[1] + plane[1][0] * t[0];
	k = (*(int*) floor - 4);
	u[0] = k * floor[24] + floor[20];
	u[1] = k * floor[25] + floor[21];
	u[2] = k * floor[26] + floor[22];
	u[0] += k * floor[28];
	u[1] += k * floor[29];
	u[2] += k * floor[30];
	u[0] -= camPos[0];
	u[1] -= camPos[1];
	u[2] -= camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	u[0] = -1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[2][0] = u[2] * camRot[8] + u[1] * camRot[4] + u[0] * camRot[0];
	plane[2][1] = u[2] * camRot[9] + u[1] * camRot[5] + u[0] * camRot[1];
	plane[2][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[2][3] = plane[2][2] * t[2] + plane[2][1] * t[1] + plane[2][0] * t[0];
	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = 1.0f;
	plane[3][0] = u[0] * camRot[0] + u[1] * camRot[4] + u[2] * camRot[8];
	plane[3][1] = u[0] * camRot[1] + u[1] * camRot[5] + u[2] * camRot[9];
	plane[3][2] = u[0] * camRot[2] + u[1] * camRot[6] + u[2] * camRot[10];
	plane[3][3] = plane[3][2] * t[2] + plane[3][1] * t[1] + plane[3][0] * t[0];
	mn =
		((plane[0][3]) < (((plane[1][3]) < (((plane[2][3]) < (plane[3][3]) ? (plane[2][3]) : (plane[3][3])))
							   ? (plane[1][3])
							   : (((plane[2][3]) < (plane[3][3]) ? (plane[2][3]) : (plane[3][3])))))
			 ? (plane[0][3])
			 : (((plane[1][3]) < (((plane[2][3]) < (plane[3][3]) ? (plane[2][3]) : (plane[3][3])))
					 ? (plane[1][3])
					 : (((plane[2][3]) < (plane[3][3]) ? (plane[2][3]) : (plane[3][3]))))));
	best = 1e10;
	tp = d3_ScanHeadStorage.d3_FrustumCornerRays;
	for (j = 0; j < 5; j++) {
		for (i = 0; i < 4; i++) {
			d = plane[i][0];
			d = d * tp[0] + plane[i][1] * tp[1] + plane[i][2] * tp[2];
			if (d < -1e-7f || d > 1e-7f) {
				cross_t = plane[i][3] / d;
				if (cross_t > 0.0f) {
					if (cross_t > mn) {
						if (cross_t < best) {
							best = cross_t;
						}
					}
				}
			}
		}
		tp += 4;
	}
	if (best == 1e10) {
		return fabs(mn);
	}
	return best;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00446dc0 */
/* ADDRESS: GOLDDE 0x00446dc0 */
void d3_SetFloorRenderMode(int obj, unsigned char tag, unsigned char flag)
{
	unsigned char cur;

	cur = *(unsigned char*) &((D3_FLOOR_GOLD*) obj)->chunkRenderModeFlags;
	if ((cur & 0xf) != tag) {
		d3_ReleaseFloorGeometryBuffers((char*) obj);
		cur = *(unsigned char*) &((D3_FLOOR_GOLD*) obj)->chunkRenderModeFlags;
		*(unsigned char*) &((D3_FLOOR_GOLD*) obj)->chunkRenderModeFlags = ((cur & ~0xf) | (tag & 0xf));
		d3_InitFloorGeometryBuffers((D3_FLOOR_GOLD*) obj);
		if (flag) {
			d3_UpdateFloorLighting((D3_FLOOR_GOLD*) obj);
		}
	}
}

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x1 */
/* ADDRESS: GOLDTL 0x004428d0 */
/* ADDRESS: GOLDDETL 0x0043ad20 */
void d3_SetFloorDetailLevel(char* floor, unsigned char level, char update)
{
	if (((Nibbles*) (floor + 0x8037))->lo != level) {
		((Nibbles*) (floor + 0x8037))->lo = level;
		if (update) {
			d3_UpdateFloorLighting(floor);
		}
	}
}

#endif
