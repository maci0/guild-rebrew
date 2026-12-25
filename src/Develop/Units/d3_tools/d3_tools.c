/* clang-format off */
#define dbl_4_0 dbl_4_0_in_header
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/DieGildeAddOn/game/sonnenstrahlen.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_camera.h"
#include <string.h>
#include "Develop/Units/d3/d3_object_anim.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/client_scene_loader.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_gold_scene_visit.h"
#endif
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/d3/d3_particle_emitter.h"
#include "Develop/Units/d3/d3_texture_formats.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
#undef dbl_4_0
/* clang-format on */

#if defined(REBREW_GOLD)
#define D3_ANIMATION_ADDRESS(tl, de, gold) gold
#endif

#if defined(REBREW_GOLDDETL)
#define D3_ANIMATION_ADDRESS(tl, de, gold) de
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define D3_ANIMATION_ADDRESS(tl, de, gold) tl
#endif

#if defined(REBREW_GOLD)
#define D3_ANIMATION_SLOT_OFFSET 0x178
#endif

#if !defined(REBREW_GOLD)
#define D3_ANIMATION_SLOT_OFFSET 0x484
#endif
#define SCENE_CTX_START ((int) &d3_Universes + 0x3d5)

#if defined(REBREW_GOLD)
#define SCENE_CTX_END ((int) &d3_Universes + 0xfbd5)
#define SCENE_CTX_STRIDE 0x3e0
#endif

#if !defined(REBREW_GOLD)
#define SCENE_CTX_END ((int) &d3_Universes + 0xfad5)
#define SCENE_CTX_STRIDE 0x3dc
#endif

#if defined(REBREW_GOLD)
/* Size of a universe record. */
#define UNIVERSE_SIZE 992
#endif

#if !defined(REBREW_GOLD)
/* Size of a universe record. */
#define UNIVERSE_SIZE 988
#endif

#if defined(REBREW_GOLD)
#define OBJ_SND_OFF 0x208
#endif

#if !defined(REBREW_GOLD)
#define OBJ_SND_OFF 0x20c
#endif

#if defined(REBREW_GOLD)
/* Model of a draw part and its function that returns the eight box corners. */
#define PART_MODEL_OFF 0x10
#define MODEL_GET_CORNERS_OFF 0x1f4
#endif

#if !defined(REBREW_GOLD)
/* Model of a draw part and its function that returns the eight box corners. */
#define PART_MODEL_OFF 0x318
#define MODEL_GET_CORNERS_OFF 0x1f0
#endif

#if defined(REBREW_GOLD)
#define D3_EMPTY_HEIGHT (&flt_0_0)
#endif

#if !defined(REBREW_GOLD)
/* German twin GOLDDETL 0x4122c0 reads 0x615958 and 0x6157c8 where the English twin reads 0x662a38 and 0x6628a8 (D18) */
#define D3_EMPTY_HEIGHT ((int) &flt_0_0)
#endif

#if defined(REBREW_GOLD)
#define D3_ALIGN_PARENT 0x1f8
#define D3_ALIGN_PREVIOUS 0x1f4
#define D3_ALIGN_NEXT 0x1f0
#define D3_ALIGN_FLAGS 0x210
#endif

#if !defined(REBREW_GOLD)
#define D3_ALIGN_PARENT 0x1fc
#define D3_ALIGN_PREVIOUS 0x1f8
#define D3_ALIGN_NEXT 0x1f4
#define D3_ALIGN_FLAGS 0x214
#endif

#if defined(REBREW_GOLD)
/* Native Gold uses flags210 and sibling1f0; TL uses214 and1f4. */
#define SUBTREE_COLOR_FLAGS 0x210
#define SUBTREE_COLOR_LINK 0x1f0
#endif

#if !defined(REBREW_GOLD)
#define SUBTREE_COLOR_FLAGS 0x214
#define SUBTREE_COLOR_LINK 0x1f4
#endif

#if defined(REBREW_GOLD)
/* The waypoint object's flag that marks a camera marker. */
#define WAYPOINT_MARKER(o) (*(unsigned char*) ((o) + 0x211) & 0x01)
#endif

#if !defined(REBREW_GOLD)
/* The waypoint object's flag that marks a camera marker. */
#define WAYPOINT_MARKER(o) (*(unsigned char*) ((o) + 0x214) & 0x40)
#endif
/* 0 to 1. */
#define RAND_UNIT_FLOAT() ((float) rand() * 3.0518509447574615e-05f)

#if defined(REBREW_GOLD)
#define D3D_DEVICE_VTBL (*(DeviceVtbl**) d3d_Device)
#endif

#if !defined(REBREW_GOLD)
#define D3D_DEVICE ((Device*) d3_Direct3DDevice8)
#define RAIN_BUFFER ((VBuf*) d3_RainVertexBuffer)
#define SNOW_BUFFER ((VBuf*) d3_SnowVertexBuffer)
#endif

#if defined(REBREW_GOLD)
/* Native Gold camera, viewport and unit-float loads. */
#define d3_ViewportLeft (*(int*) d3_ViewportRect)
#define d3_ViewportTop (*(int*) ((char*) d3_ViewportRect + 0x4))
#define d3_ViewportRight (*(int*) ((char*) d3_ViewportRect + 0x8))
#define d3_ViewportBottom (*(int*) ((char*) d3_ViewportRect + 0xc))
#define flt_1_0 flt_1
/* Native Gold emitter count/color precede the add-on fields by eight bytes. */
#define D3_PARTICLE_COUNT_OFFSET 0xd0
#define D3_PARTICLE_COLOR_OFFSET 0xc8
#endif

#if !defined(REBREW_GOLD)
/* Native Gold emitter count/color precede the add-on fields by eight bytes. */
#define D3_PARTICLE_COUNT_OFFSET 0xd8
#define D3_PARTICLE_COLOR_OFFSET 0xd0
#endif

#if defined(REBREW_GOLD)
#define D3_OBJECT_SUBSYSTEM_OFFSET 0x10
#endif

#if !defined(REBREW_GOLD)
#define D3_OBJECT_SUBSYSTEM_OFFSET 0x318
#endif

#if defined(REBREW_GOLD)
#define ROCK_SUB_COUNT(e) ((e)[0x70])
#endif

#if !defined(REBREW_GOLD)
#define ROCK_SUB_COUNT(e) ((e)[0x5c])
#endif

#if defined(REBREW_GOLD)
/* Offset of the scene of an object. */
#define OBJECT_SCENE 0x208
#endif

#if !defined(REBREW_GOLD)
/* Offset of the scene of an object. */
#define OBJECT_SCENE 0x20c
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	unsigned char unbekannt_000;
	unsigned char bits_1;
	unsigned char unbekannt_002[6];
	unsigned char bit_8_0 : 1;
	unsigned char bit_8_1 : 1;
	unsigned char unbekannt_8_rest : 6;
	unsigned char unbekannt_009[3];
} flags_00412900;

typedef struct {
	int unbekannt_000;
	float position[3];
	char unbekannt_010[4];
	float drehung[3];
	char unbekannt_020[0x58 - 0x20];
} frame_00412900;

#endif
typedef struct D3_ANIM_KEYFRAME {
	unsigned int parameter;
	float position[3];
	char unknown_010[4];
	float rotation[3];
	char unknown_020[0x58 - 0x20];
} D3_ANIM_KEYFRAME;

typedef struct D3_ANIM_OPTS_BITS {
	unsigned char mode;
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char pad2[2];
	unsigned int flags4;
	unsigned char blend : 1;
	unsigned char queue : 1;
	unsigned char pad8[3];
} D3_ANIM_OPTS_BITS;

typedef struct {
	float x;
	float y;
	float z;
} Vec3;

/* Inferred views, also evidenced by Gold0x52f740. */
typedef struct GOLD_REFRESH_PAGE {
	char unknown00[0x68];
	char* name;
	char unknown6c[0x10];
} GOLD_REFRESH_PAGE;

typedef struct GOLD_REFRESH_PAGES {
	char unknown00[0xf4];
	char sounds[0x1c];
	GOLD_REFRESH_PAGE pages[3];
} GOLD_REFRESH_PAGES;

/* SIZE 0x50 */
typedef struct {
	float x;
	float y;
	float z;
	char pad[0x44];
} BBOX_CORNER;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} SPHERE_RESULT;

typedef BBOX_CORNER* (*GET_CORNERS_FN)(char* obj, char* m, char* p);

/* SIZE 0x14 */
typedef struct {
	int w;
	int pad[3];
	unsigned char* data;
} Map;

/* Terrain height probe: converts three map points to cell coordinates, sorts them by row, then
 * walks every scanline between them through d3_ScanMapRowMinMax while keeping the lowest and
 * highest terrain height. Each early guard returns 1; on success the two float outputs carry the
 * height range scaled back through the tile map. */
typedef struct GOLDTL_TileMap {
	int stride; /* 0x00, cells per row */
	char pad_04[0x0c];
	unsigned char* cells; /* 0x10 */
#if defined(REBREW_GOLD)
	char unknown_14[0x7c];
#else
	char pad_14[0x3c];
#endif
	float base_x; /* 0x50 */
	float base_y; /* 0x54 */
	float base_z; /* 0x58 */
	char pad_5c[0x04];
	float cell_x; /* 0x60 */
	char pad_64[0x14];
	float cell_z; /* 0x78 */
	char pad_7c[0x08];
	float height_scale; /* 0x84 */
} GOLDTL_TileMap;

typedef struct D3_MESH_POINT {
	float x;
	float y;
	float z;
} D3_MESH_POINT;

typedef struct D3_MESH_BOUND_CORNER {
	float x;
	float y;
	float z;
	char pad[4];
} D3_MESH_BOUND_CORNER;

typedef struct D3_MESH_VERTEX {
	float x;
	float y;
	float z;
	char pad[0x44];
} D3_MESH_VERTEX;

typedef struct D3_MESH_TRANSFORM {
	char pad[8];
	float matrix[16];
} D3_MESH_TRANSFORM;

typedef struct D3_MESH_CONTEXT {
	char pad0[0x318];
	struct D3_MESH_INTERFACE* mesh_interface;
} D3_MESH_CONTEXT;

typedef struct D3_MESH_INTERFACE {
	char pad0[0x44];
	int element_count;
	char pad1[0x1f0 - 0x48];
	void* (*get_bounds_vertices)(void*, void*, float*);
	char pad2[0x27c - 0x1f4];
	D3_MESH_POINT* points;
	unsigned short* triangle_indices;
} D3_MESH_INTERFACE;

#if defined(REBREW_GOLD)
typedef D3_OBJECT D3_MESH_HIERARCHY_NODE;

#endif

#if !defined(REBREW_GOLD)
typedef struct D3_MESH_HIERARCHY_NODE {
	char pad0[0x1cc];
	D3_MESH_CONTEXT* mesh_context;
	char pad1[0x1c];
	D3_MESH_TRANSFORM* transform;
	char pad2[4];
	struct D3_MESH_HIERARCHY_NODE* next;
	char pad3[8];
	struct D3_MESH_HIERARCHY_NODE* child;
	char pad4[0x12];
	unsigned char flags;
	char pad5[1];
	int type;
} D3_MESH_HIERARCHY_NODE;

#endif
typedef struct D3_MESH_HEIGHT_BOUNDS {
	char pad0[0x10];
	float min_hit_y;
	float max_hit_y;
	char pad1[0x40];
	float min_x;
	char pad2[4];
	float min_z;
	char pad3[4];
	float max_x;
	float max_y;
	float max_z;
} D3_MESH_HEIGHT_BOUNDS;

typedef struct S143b0Box {
	char* obj;
	float lo;
	float hi;
	float level;
	float loAligned;
	float hiAligned;
	float pt[4][4];
	float min[4];
	float max[4];
} S143b0Box;

/* SIZE 0x58 */
typedef struct {
	int type;
	float pos[3];
	float f10;
	float rot[3];
	char pad20[0x38];
} Ent4cf450;

/* SIZE 0xc */
typedef struct {
	unsigned char b0;
	unsigned char r0 : 2;
	unsigned char a : 1;
	unsigned char c : 1;
	unsigned char b : 1;
	unsigned char r1 : 3;
	unsigned char pad2[6];
	unsigned char r2 : 1;
	unsigned char e : 1;
	unsigned char r3 : 6;
	unsigned char pad9[3];
} Flags4cf450;

/* The native keyframe stride is 0x58; this builder leaves the tail fields zero. */
typedef struct D3_FLIGHT_KEYFRAME {
	int duration;
	float position[3];
	float unknown_10;
	float rotation[3];
	unsigned char unknown_20[0x38];
} D3_FLIGHT_KEYFRAME;

/* Rain drop or snow flake: a point in the cube from -1 to 1 around the camera
 * and the two screen points of its line or triangle. SIZE 0x28 */
typedef struct {
	float x;
	float y;
	float z;
	float size;
	float wind;
	float fall;
	float x0;
	float y0;
	float x1;
	float y1;
} D3_WEATHER_POINT;

/* SIZE 0x60 */
typedef struct {
	int count;
	int capacity;
	int count_start;
	int count_end;
	D3_WEATHER_POINT* drops;
	float wind_x_start;
	float wind_z_start;
	float wind_x;
	float wind_z;
	float wind_x_end;
	float wind_z_end;
	unsigned int tick;
	unsigned int count_start_tick;
	unsigned int count_end_tick;
	unsigned int wind_start_tick;
	unsigned int wind_end_tick;
	float x; /* camera angles of the last frame */
	float y;
	float z;
	int pad_4c;
	float px; /* camera position of the last frame */
	float py;
	float pz;
	int pad_5c;
} D3_RAIN;

/* SIZE 0x94 */
typedef struct {
	int count;
	int capacity;
	int count_start;
	int count_end;
	int f_10;
	int f_14[9];
	D3_WEATHER_POINT* flakes;
	float wind_x_start;
	float wind_z_start;
	float wind_x;
	float wind_z;
	float wind_x_end;
	float wind_z_end;
	float limit;
	int f_58;
	unsigned int tick;
	unsigned int count_start_tick;
	unsigned int count_end_tick;
	unsigned int wind_start_tick;
	unsigned int wind_end_tick;
	float x; /* camera angles of the last frame */
	float y;
	float z;
	int pad_7c;
	float px; /* camera position of the last frame */
	float py;
	float pz;
	int pad_8c;
	int texture;
} D3_SNOW;

/* Option codes of d3_SetRainEffectOptions and d3_SetSnowEffectOptions. */
enum {
	D3_WEATHER_SET_COUNT = 0,
	D3_WEATHER_FADE_COUNT = 1,
	D3_WEATHER_FADE_WIND = 2,
	D3_WEATHER_RAISE_LIMIT = 3
};

/* The update functions use the first words as they need. SIZE 0x54 */
typedef struct {
	float velocity[3];
	float f_0c;
	float direction[3]; /* direction[0] is the exact alpha of some effects */
	float peak;
	char pad_20[0x10];
	unsigned int tick;
	float f_34;
	float position[3];
	float f_44;
	float size;
	unsigned char blue;
	unsigned char green;
	unsigned char red;
	unsigned char alpha;
	unsigned char frame;
	union {
		unsigned char all;
		struct {
			unsigned char active : 1;
		} bits;
	} flags;
	char pad_52[2];
} D3_PARTICLE;

typedef struct {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} Bytes4;

/* Texture style: byte 0 is the alpha, bits 0 and 1 of byte 2 the blending. */
typedef union {
	Bytes4 bytes;
	unsigned int value;
} D3_STYLE;

#if defined(REBREW_GOLD)
/* D3DTLVERTEX. SIZE 0x20 */
typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
	unsigned int specular;
	float u;
	float v;
} D3_TL_VERTEX;

typedef struct {
	void* m[28];
	int(__stdcall* DrawPrimitive)(void* self, int type, unsigned int fvf, D3_TL_VERTEX* vertices, int count, int flags);
	void* m29[9];
	int(__stdcall* SetTexture)(void* self, int stage, void* texture);
} DeviceVtbl;

/* DDSURFACEDESC2. SIZE 0x7c */
typedef struct {
	unsigned int size;
	unsigned int flags;
	unsigned int height;
	unsigned int width;
	int pitch;
	unsigned int depth;
	unsigned int mip_count;
	unsigned int alpha_depth;
	unsigned int reserved;
	void* pixels;
	unsigned int color_keys[8];
	D3D_PIXEL_FORMAT format;
	unsigned int caps[4];
	unsigned int texture_stage;
} SNOW_SURFACE_DESC;

#endif

#if !defined(REBREW_GOLD)
typedef struct Device Device;

typedef struct VBuf VBuf;

/* SIZE 0x14 */
typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
} RAIN_VERTEX;

/* SIZE 0x1c */
typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
	float u;
	float v;
} SNOW_VERTEX;

/* SIZE 0x150 */
typedef struct {
	void* m[61];
	long(__stdcall* SetIndices)(Device* self, unsigned int base, unsigned int index);
	void* m62[8];
	long(__stdcall* DrawPrimitive)(Device* self, int type, unsigned int start, unsigned int count);
	void* m71[5];
	long(__stdcall* SetVertexShader)(Device* self, unsigned int fvf);
	void* m77[6];
	long(__stdcall* SetStreamSource)(Device* self, unsigned int n, VBuf* vb, unsigned int stride);
} DeviceVtbl;

/* SIZE 0x4 */
struct Device {
	DeviceVtbl* vtbl;
};

/* SIZE 0x34 */
typedef struct {
	void* m[11];
	long(__stdcall* Lock)(VBuf* self, unsigned int off, unsigned int size, void** out, unsigned int flags);
	long(__stdcall* Unlock)(VBuf* self);
} VBufVtbl;

/* SIZE 0x4 */
struct VBuf {
	VBufVtbl* vtbl;
};

#endif
typedef struct {
	float x;
	float y;
	float z;
	float w;
} VEC4;

#if !defined(REBREW_GOLD)
typedef struct {
	int (*f0)(void);
	int (*f1)(void);
	int(__stdcall* release)(void*);
} D3_VBUF_VTBL;

typedef struct {
	int(*pad[0x17]);
	int(__stdcall* setup)(void*, int, int, int, int, int);
} d3_CreateRenderVertexBuffers_vtbl;

#endif
/* Light colour word passed by value; byte layout from d3_ChangeObjectTransparency. */
typedef struct SUNRAY_COLOR {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} SUNRAY_COLOR;

extern float g_14ce890[3];
void d3_SetObjectRotation(void* object, void* rotation);

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, int context);
#endif
void d3_InvalidateSubTreeFlags(char*, int);
extern char d3_Universes[];

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_SelectSceneContext(int, int);
float* __stdcall D3DXMatrixTranspose(float* out, const float* in);
#endif
void d3_FreeObjectAnimation(void*);
void d3_UpdateObjectCameraTransform(char* e, char* cam, int f);
char* d3_ComputeNodeBoundsBox(char* e, int h, char* p);
int d3_ScanMapRowMinMax(Map* map, int* lo, int* hi, int x0, int x1, int y);

#if defined(REBREW_GOLD)
extern int d3_TestTriangleBoxOverlap(float**, float*, float*);
#endif

#if !defined(REBREW_GOLD)
extern int d3_TestTriangleBoxOverlap(float*, float*, float*, float*, float*);
#endif
void d3_SetObjectEulerRotation(char*, int, int, int);

#if defined(REBREW_GOLD)
void d3_SetNodePosition(char*, int*);
extern char* g_fc2dec;
void d3_UpdateObjectLighting(void*);
#endif
void d3_TransformPoint(char*, const float*, float*);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
float* __stdcall D3DXMatrixMultiply(float*, const float*, const float*);
#endif
int* d3_CreateParticleSystem(
	int count,
	const char* texture_name,
	Bytes4 style,
	float size,
	int scene_object,
	void (*update)(void)
);

#if defined(REBREW_GOLD)
extern unsigned char g_fd7c4c[];
unsigned char d3_SetTextureColorKey(SCENE_RESOURCE* texture, unsigned char enabled);
#endif

#if !defined(REBREW_GOLD)
void d3_BeginScenePass(int, int, int);
int d3_LoadOrReuseTexture(const char* name, unsigned int style, unsigned char flags, unsigned char control);
void d3_LoadTextureSurface(int texture);
extern unsigned long d3_LastReleaseRefCount;
#endif
char* d3_CreateSceneModelObject(char*, float*, float*, char*);

#if !defined(REBREW_GOLD)
void d3_SetNodePosition(char*, float*);
#endif
void d3_ChangeObjectTransparency(char*, char*, SUNRAY_COLOR);
void d3_SelectSceneContext(int context, int mode);

#if !defined(REBREW_GOLD)
int d3_RemoveObjectAnim(char* p);
int d3_AccumulateMeshHeightRange(D3_MESH_HEIGHT_BOUNDS* bounds, D3_MESH_HIERARCHY_NODE* node);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_InflateObjectTree(void);
#endif

#if !defined(REBREW_GOLD)
void d3_DestroySnowEffect(D3_SNOW* snow);
#endif

int g_677508 = -1;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
float d3_CameraIntroOffsets[4][4] =
	{{-200.0f, 200.0f, -200.0f}, {-200.0f, 200.0f, 200.0f}, {200.0f, 200.0f, 200.0f}, {200.0f, 200.0f, -200.0f}};
#endif
int SonnenstrahlenStartZeit = 0xffffffff;
const double dbl_4_0 = 4.0;
const float flt_0_05 = 0.05f;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
static const double dbl_0_25 = 0.25;
#endif

#if !defined(REBREW_GOLD)
void* d3_RainVertexBuffer = 0;
void* d3_SnowVertexBuffer = 0;
#endif
int d3_CameraAnimating = 0;
int d3_ActiveCameraAnimation = 0;
int d3_FoundSceneObject = 0;
char* SonnenstrahlenObjekt = 0;
int SonnenstrahlenAktiv = 0;
int SonnenstrahlenPhase = 0;

#if defined(REBREW_GOLD)
/* Mip levels 1x1 to 256x256, one table per pixel format. */
SNOW_SURFACE_DESC d3_SnowMips8[9];
#endif
float d3_CameraTargetPos[3];
float g_14ce890[3];

#if defined(REBREW_GOLD)
SNOW_SURFACE_DESC d3_SnowDither[9];
SNOW_SURFACE_DESC d3_SnowMips16[9];
SNOW_SURFACE_DESC d3_SnowMips32[9];
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00412900 */
int* d3_StartCameraAnimation(char* obj, float* pos, int id)
{
	flags_00412900 flags;
	frame_00412900 frames[5];
	unsigned char* r;

	*(unsigned int*) &flags = 0;
	flags.bit_8_1 = 1;
	flags.bits_1 = 4;
	flags.bit_8_0 = 1;
	frames[0].unbekannt_000 = id;
	frames[1].unbekannt_000 = id;
	flags.unbekannt_000 = 2;
	frames[1].position[0] = d3_CameraIntroOffsets[0][0] - *(float*) (d3_ActiveCamera + 0x4c);
	frames[1].position[1] = d3_CameraIntroOffsets[0][1] - *(float*) (d3_ActiveCamera + 0x50);
	frames[1].position[2] = d3_CameraIntroOffsets[0][2] - *(float*) (d3_ActiveCamera + 0x54);
	frames[1].drehung[0] = pos[0] - *(float*) (d3_ActiveCamera + 0x84);
	frames[1].drehung[1] = pos[1] - *(float*) (d3_ActiveCamera + 0x88);
	frames[1].drehung[2] = pos[2] - *(float*) (d3_ActiveCamera + 0x8c);
	frames[2].unbekannt_000 = id;
	frames[2].position[0] = d3_CameraIntroOffsets[1][0] - *(float*) (d3_ActiveCamera + 0x4c);
	frames[2].position[1] = d3_CameraIntroOffsets[1][1] - *(float*) (d3_ActiveCamera + 0x50);
	frames[2].position[2] = d3_CameraIntroOffsets[1][2] - *(float*) (d3_ActiveCamera + 0x54);
	frames[2].drehung[0] = pos[0] - *(float*) (d3_ActiveCamera + 0x84);
	frames[2].drehung[1] = pos[1] - *(float*) (d3_ActiveCamera + 0x88);
	frames[2].drehung[2] = pos[2] - *(float*) (d3_ActiveCamera + 0x8c);
	frames[3].unbekannt_000 = id;
	frames[3].position[0] = d3_CameraIntroOffsets[2][0] - *(float*) (d3_ActiveCamera + 0x4c);
	frames[3].position[1] = d3_CameraIntroOffsets[2][1] - *(float*) (d3_ActiveCamera + 0x50);
	frames[3].position[2] = d3_CameraIntroOffsets[2][2] - *(float*) (d3_ActiveCamera + 0x54);
	frames[3].drehung[0] = pos[0] - *(float*) (d3_ActiveCamera + 0x84);
	frames[3].drehung[1] = pos[1] - *(float*) (d3_ActiveCamera + 0x88);
	frames[3].drehung[2] = pos[2] - *(float*) (d3_ActiveCamera + 0x8c);
	frames[4].unbekannt_000 = id;
	frames[4].position[0] = d3_CameraIntroOffsets[3][0] - *(float*) (d3_ActiveCamera + 0x4c);
	frames[4].position[1] = d3_CameraIntroOffsets[3][1] - *(float*) (d3_ActiveCamera + 0x50);
	frames[4].position[2] = d3_CameraIntroOffsets[3][2] - *(float*) (d3_ActiveCamera + 0x54);
	frames[4].drehung[0] = pos[0] - *(float*) (d3_ActiveCamera + 0x84);
	frames[4].drehung[1] = pos[1] - *(float*) (d3_ActiveCamera + 0x88);
	frames[4].drehung[2] = pos[2] - *(float*) (d3_ActiveCamera + 0x8c);
	r = (unsigned char*) ((int* (*)(char*, flags_00412900, int, frame_00412900*) )
							  d3_CreateObjectAnimation)(d3_ActiveCamera, flags, 5, frames);
	d3_CameraAnimating = 1;
	d3_ActiveCameraAnimation = (int) r;
	r[0x2d] |= 8;
	return (int*) r;
}

#endif
/* ADDRESS: GOLDTL 0x00412b10 */
/* ADDRESS: GOLDDETL 0x004113a0 */
/* ADDRESS: GOLD 0x00411680 */
/* ADDRESS: GOLDDE 0x00411680 */
unsigned int d3_AnimateObjectToTransform(
	char* object,
	float targetX,
	float targetY,
	float targetZ,
	float targetRotX,
	float targetRotY,
	float targetRotZ,
	unsigned int duration,
	unsigned char flags
)
{
	D3_ANIM_OPTS_BITS z;
	float rotation[3];
	char wrapped_rotation[12];
	float delta[4];
	D3_ANIM_KEYFRAME frames[2];
	int* animation_record;
	void* fill_dst;
	int fill_size;

	if (d3_CameraAnimating != 0 && (char*) d3_ActiveCamera == object) {
		return 0;
	}
	fill_dst = &z;
	fill_size = sizeof(z);
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fill_dst);
		int fill_len_ = (int) (fill_size);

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
	/* clang-format off */
	__asm {
		mov edi, fill_dst     ; edi = destination
		mov ebx, fill_size    ; ebx = byte count
		xor eax, eax          ; fill value 0
		lea ecx, [edi+edi*2]  ; ecx = 3 * destination
		and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx          ; bytes left after the head
		jle short L412b10fill ; too short for the aligned path: do it all bytewise
		rep stosb             ; fill one byte at a time
		mov ecx, ebx          ; ecx = bytes after the head
		and ebx, 3            ; ebx = tail bytes
		shr ecx, 2            ; ecx = whole dwords
		rep stosd             ; fill four bytes at a time
	L412b10fill:
		add ecx, ebx          ; ecx = remaining bytes
		rep stosb             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	z.b4 = 1;
	z.b2 = 1;
	z.queue = 1;
	z.b3 = 0;
	frames[0].rotation[0] = 0.0f;
	frames[0].rotation[1] = 0.0f;
	frames[0].rotation[2] = 0.0f;
	frames[0].position[0] = 0.0f;
	frames[0].position[1] = 0.0f;
	frames[0].position[2] = 0.0f;
	rotation[0] = targetRotX;
	rotation[1] = targetRotY;
	rotation[2] = targetRotZ;
	if ((flags & 8) != 0) {
		d3_WrapEulerAnglesPi(object + 0x84, rotation, wrapped_rotation, rotation);
		d3_SetObjectRotation(object, wrapped_rotation);
	}
	if (object == (char*) d3_ActiveCamera) {
		g_14ce890[0] = rotation[0];
		g_14ce890[1] = rotation[1];
		g_14ce890[2] = rotation[2];
		d3_CameraTargetPos[0] = targetX;
		d3_CameraTargetPos[1] = targetY;
		d3_CameraTargetPos[2] = targetZ;
	}
	delta[0] = targetX - *(float*) (object + 0x4c);
	delta[1] = targetY - *(float*) (object + 0x50);
	delta[2] = targetZ - *(float*) (object + 0x54);
	rotation[0] -= *(float*) (object + 0x84);
	rotation[1] -= *(float*) (object + 0x88);
	rotation[2] -= *(float*) (object + 0x8c);
	frames[1].rotation[0] = rotation[0];
	frames[1].rotation[1] = rotation[1];
	frames[1].rotation[2] = rotation[2];
	frames[1].position[0] = delta[0];
	frames[1].position[1] = delta[1];
	frames[1].position[2] = delta[2];
	frames[0].parameter = duration;
	animation_record = ((int* (*)(char*, D3_ANIMATION_OPTIONS, int, void*) )
							d3_CreateObjectAnimation)(object, *(D3_ANIMATION_OPTIONS*) &z, 2, frames);
	if (object != (char*) d3_ActiveCamera) {
		return 1;
	}
	d3_CameraAnimating = 1;
	*(int**) &d3_ActiveCameraAnimation = animation_record;
	*(unsigned char*) ((char*) animation_record + 0x2d) |= 8;
	return 1;
}

/* ADDRESS: GOLDDETL 0x00411580 */
/* ADDRESS: GOLDDE 0x00411860 */
void d3_AnimateObjectTransform(char* object, Vec3* target_position, Vec3* target_rotation, int duration, int flags)
{
	d3_AnimateObjectToTransform(
		object,
		target_position->x,
		target_position->y,
		target_position->z,
		target_rotation->x,
		target_rotation->y,
		target_rotation->z,
		duration,
		flags
	);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00412d30 */
int StartObjectTransformAnimation(char* objekt, float x, float y, float z, float rx, float ry, float rz, int parameter)
{
	D3_OBJ_ANIM_FRAME frames[2];
	D3_OBJ_ANIM_FLAGS flags;
	int ergebnis;

	if (d3_CameraAnimating != 0 && objekt == d3_ActiveCamera) {
		return 0;
	}
	flags.bit_1_4 = 1;
	flags.bit_1_2 = 1;
	flags.bit_8_1 = 1;
	flags.bit_1_3 = 0;
	flags.bit_1_0 = 0;
	frames[0].unbekannt_000 = parameter;
	frames[1].drehung[0] = rx;
	frames[1].drehung[1] = ry;
	frames[1].drehung[2] = rz;
	frames[1].position[0] = x;
	frames[1].position[1] = y;
	frames[1].position[2] = z;
	frames[0].drehung[0] = 0.0f;
	frames[0].drehung[1] = 0.0f;
	frames[0].drehung[2] = 0.0f;
	frames[0].position[0] = 0.0f;
	frames[0].position[1] = 0.0f;
	frames[0].position[2] = 0.0f;
	ergebnis = d3_CreateObjectAnimation(objekt, flags, 2, frames);
	if (objekt == d3_ActiveCamera) {
		d3_CameraAnimating = 1;
		d3_ActiveCameraAnimation = ergebnis;
	}
	return 1;
}

#endif
/* ADDRESS: GOLDDETL 0x004115c0 */
/* ADDRESS: GOLDDE 0x004118a0 */
void d3_AnimateCameraToNode(char* node, int duration)
{
	d3_AnimateObjectTransform(d3_ActiveCamera, node + 0x5c, node + 0x90, duration, 8);
}

/* ADDRESS: GOLDDETL 0x004115f0 */
/* ADDRESS: GOLD 0x004118d0 */
/* ADDRESS: GOLDDE 0x004118d0 */
char d3_MatchObjectNameCallback(int scene_object, int search_name)
{
	if (strcmpi(scene_object, search_name) == 0) {
		*&d3_FoundSceneObject = scene_object;
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00411620 */
/* ADDRESS: GOLDDE 0x00411900 */
int d3_FindSceneObjectByName(int search_name, int flags)
{
	d3_FoundSceneObject = 0;
	if (flags & 2) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1e0, d3_MatchObjectNameCallback, search_name);
		return d3_FoundSceneObject;
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x60, d3_MatchObjectNameCallback, search_name);
	return d3_FoundSceneObject;
}

/* Builds the animation stream name from the object name, loads the stream when absent and attaches
 * it. When no stream context is set, falls back to loading a whole object animation named
 * "<prefix><name>.oam". */
/* ADDRESS: GOLD 0x00411960 */
/* ADDRESS: GOLDTL 0x00412f10 */
/* ADDRESS: GOLDDETL 0x00411680 */
/* ADDRESS: GOLDDE 0x00411960 */
int d3_ApplyObjectAnimation(char* obj, char* name, int flags)
{
	D3_ANIMATION_OPTIONS opt;
	char* stream;
	char* anim;
	char buf[0x100];
	char path[0x200];

	if (obj == 0 || name == 0) {
		return 0;
	}
	strcpy(buf, name);
	stream = StripPathAndExt(buf);
	if (d3_FindAnimByName(stream) == 0) {
		d3_LoadAnimStream(name, stream, 0);
	}
	{
		void* dst;
		int len;

		dst = &opt;
		len = sizeof(opt);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (len);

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
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short FillDone   ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		FillDone:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	if ((flags & 2) != 0) {
		opt.layer |= 0x10;
	}
	if ((flags & 1) != 0) {
		opt.layer &= 0xef;
	}
	if ((flags & 4) != 0) {
		opt.layer |= 2;
	}
	if ((flags & 0x10) != 0) {
		opt.layer |= 8;
	}
	if ((flags & 0x20) != 0) {
		opt.layer |= 4;
	}
	opt.queue = 1;
	if (*(int*) (obj + 0x1ec) != 0) {
		if (d3_AttachAnimationToContext(*(char**) (obj + 0x1ec) + 0xf4, stream, opt) != 0) {
			return 1;
		}
	}
	sprintf(path, "%s%s.oam", (char*) d3_ObjectBasePathDir, name);
	anim = d3_LoadObjectAnim(path, obj, 1);
	if (anim == 0) {
		return 0;
	}
	if ((flags & 2) != 0) {
		*(unsigned char*) (anim + 0x2d) |= 0x10;
	}
	if ((flags & 1) != 0) {
		*(unsigned char*) (anim + 0x2d) &= 0xef;
	}
	if ((flags & 4) != 0) {
		*(unsigned char*) (anim + 0x2d) |= 2;
	}
	if ((flags & 0x10) != 0) {
		*(unsigned char*) (anim + 0x2d) |= 8;
	}
	if ((flags & 0x20) != 0) {
		*(unsigned char*) (anim + 0x2d) |= 4;
	}
	return 1;
}

#if defined(REBREW_GOLD)
#define strcmpi(a, b) strcmpi((const char*) (a), (const char*) (b))
#endif
/* ADDRESS: GOLDDETL 0x00411820 */
/* ADDRESS: GOLD 0x00411b00 */
/* ADDRESS: GOLDDE 0x00411b00 */
int d3_ClearSlotAnimation(char* sceneObject, int animationName)
{
	int i;
	char* animationList;
	int slotAnimationName;

	for (i = 0; i < 3; i++) {
		animationList = *(char**) (sceneObject + 0x1ec);
		if (animationList != 0) {
			slotAnimationName = *(int*) (animationList + i * 0x7c + D3_ANIMATION_SLOT_OFFSET);
			if (slotAnimationName != 0 && strcmpi(slotAnimationName, animationName) == 0) {
				d3_RemoveObjectAnimation(*(char**) (sceneObject + 0x1ec) + 0xf4, animationName);
				d3_InvalidateSubTreeFlags(sceneObject, 0);
			}
		}
	}
	return 1;
}
#if defined(REBREW_GOLD)
#undef strcmpi
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00411b70 */
/* ADDRESS: GOLDDE 0x00411b70 */
int d3_RemoveObjectAnim(char* model)
{
	GOLD_REFRESH_PAGES* pages;
	char* name;
	int i;
	for (i = 0; i < 3; i++) {
		pages = *(GOLD_REFRESH_PAGES**) (model + 0x1ec);
		if (pages != 0) {
			name = pages->pages[i].name;
			if (name != 0) {
				d3_RemoveObjectAnimation(pages->sounds, name);
			}
		}
	}
	return 1;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00413120 */
/* ADDRESS: GOLDDETL 0x00411890 */
int d3_RemoveObjectAnim(char* p)
{
	int i;
	char* q;

	for (i = 0; i < 3; i++) {
		q = *(char**) (p + 0x1ec);
		if (q != 0 && *(int*) (q + i * 0x7c + 0x484) != 0) {
			d3_RemoveObjectAnimation(q + 0xf4, (char*) *(int*) (q + i * 0x7c + 0x484));
		}
	}
	return 1;
}

#endif
/* ADDRESS: GOLDTL 0x00413160 */
/* ADDRESS: GOLDDETL 0x004118d0 */
/* ADDRESS: GOLDDE 0x00411bb0 */
int d3_FindFreeSceneContext(void)
{
	int i;
	int a;

	i = 0;
	for (a = SCENE_CTX_START; a < SCENE_CTX_END; a += SCENE_CTX_STRIDE, i++) {
		if (*(char*) (a - 1) == 0 && *(char*) a == 0) {
			return i;
		}
	}
	return -1;
}

/* ADDRESS: GOLD 0x00411be0 */
/* ADDRESS: GOLDDETL 0x00411900 */
/* ADDRESS: GOLDDE 0x00411be0 */
int d3_GetContextIndex(char* p)
{
	int r;

	r = (unsigned int) (p - d3_Universes) / UNIVERSE_SIZE;
	if (r < 0 || r > 0x3f) {
		r = -1;
	}
	return r;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_DisposeAllSceneContexts(void)
{
	int i;

	for (i = 0; i < 0x40; i++) {
		d3_SelectSceneContext(i, 0);
		d3_ClearSceneState();
	}
}

/* Camera position plus a step of -amount along the view axis. */
/* ADDRESS: GOLDTL 0x004131e0 */
void d3_CalcCameraViewOffset(float* out, float amount)
{
	float eye[4];
	float dir[4];
	float step[4];
	float m[16];
	char* base;

	base = d3_ActiveCamera;
	eye[0] = *(float*) (base + 0x4c);
	eye[1] = *(float*) (base + 0x50);
	eye[2] = *(float*) (base + 0x54);
	D3DXMatrixTranspose(m, (float*) (base + 0x18c));
	amount = -amount;
	dir[0] = 0.0f;
	dir[1] = 0.0f;
	dir[2] = 1.0f;
	dir[0] *= amount;
	dir[1] *= amount;
	dir[2] *= amount;
	step[0] = m[0] * dir[0] + m[4] * dir[1] + m[8] * dir[2];
	step[1] = m[1] * dir[0] + m[5] * dir[1] + m[9] * dir[2];
	step[2] = m[2] * dir[0] + m[6] * dir[1] + m[10] * dir[2];
	out[0] = step[0] + eye[0];
	out[1] = step[1] + eye[1];
	out[2] = step[2] + eye[2];
}

/* ADDRESS: GOLDTL 0x004132a0 */
void d3_ScreenRayToHeight(float x, float y, float y0, float y1, float* out)
{
	float v[4];
	float m[16];
	float dx;
	float dy;
	float t;

#if defined(REBREW_GOLD)
	d3_TransposeMatrix4x4((int*) ((d3_ActiveCamera) + 0x18c), (int*) m);
#else
	D3DXMatrixTranspose(m, (float*) ((d3_ActiveCamera) + 0x18c));
#endif
	v[0] = x - d3_ViewportCenterX;
	v[1] = -(y - d3_ViewportCenterY);
	v[2] = d3_ProjectionDist;
	d3_NormalizeVector(v);
	dx = m[8] * v[2] + m[4] * v[1] + m[0] * v[0];
	dy = m[9] * v[2] + m[5] * v[1] + m[1] * v[0];
	v[2] = m[10] * v[2] + m[6] * v[1] + m[2] * v[0];
	t = (y1 - y0) / dy;
	out[0] = t * dx;
	out[1] = t * dy;
	out[2] = t * v[2];
}

#endif
/* ADDRESS: GOLD 0x00411c10 */
/* ADDRESS: GOLDDETL 0x00411930 */
/* ADDRESS: GOLDDE 0x00411c10 */
void d3_UpdateCameraAnimAndSunRays(void)
{
	if ((*(char**) &d3_ActiveCameraAnimation) != 0) {
		d3_CameraAnimating = 1;
		if ((*(char**) &d3_ActiveCameraAnimation)[0x2d] & 0x20) {
			d3_FreeObjectAnimation(d3_ActiveCamera);
			d3_CameraAnimating = 0;
			(*(char**) &d3_ActiveCameraAnimation) = 0;
		}
	}
	if (SonnenstrahlenObjekt != 0 && d3_ActiveScene == *(int*) (SonnenstrahlenObjekt + OBJ_SND_OFF)) {
		d3_UpdateSunRays(SonnenstrahlenObjekt);
	}
}

#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
/* ADDRESS: GOLDDETL 0x00411990 */
/* ADDRESS: GOLDDE 0x00411c70 */
int d3_GetObjectVerticalBounds(char* e, float* lo, float* hi)
{
	float* q;
	int i;
	char* p;

	*hi = 0.0f;
	*lo = 0.0f;
	if (*(int*) (e + 0x218) == 4) {
		d3_UpdateObjectCameraTransform(e, d3_ActiveCamera, 0);
		p = d3_ComputeNodeBoundsBox(e, *(int*) (e + 0x1cc), *(char**) (e + 0x1ec) + 8);
		if (p != 0) {
			q = (float*) (p + 4);
			*lo = *q;
			*hi = *q;
			for (i = 7; i != 0; i--) {
				*lo = MIN(*q, *lo);
				*hi = MAX(*q, *hi);
				q += 20;
			}
			return 0;
		}
	}
	return 1;
}
#undef MAX
#undef MIN

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
/* ADDRESS: GOLDTL 0x00413480 */
/* ADDRESS: GOLDDETL 0x00411a30 */
/* ADDRESS: GOLD 0x00411d10 */
/* ADDRESS: GOLDDE 0x00411d10 */
int d3_ComputeObjectFootprintCorners(
	char* obj,
	float height_limit,
	float* min_x_min_z,
	float* max_x_min_z,
	float* max_x_max_z,
	float* min_x_max_z
)
{
	float height_limit_local = height_limit;
	float lo[4];
	float hi[4];
	int i;
	char* m;
	float* p;
	float* q;
	char* e = 0;
	int n;
	float t[4];
	int j;

	if (*(int*) (obj + 0x218) != 4) {
		return 1;
	}
#if defined(REBREW_GOLD)
	d3_UpdateObjectLodMesh(obj);
	m = *(char**) (obj + 0x1cc);
	n = *(int*) (m + 8);
	e = *(char**) m;
	for (i = 0; i < n; e += 0x50, i++) {
		if (*(float*) (e + 4) <= height_limit_local) {
			q = *(float**) (e + 0x48);
			lo[0] = q[0];
			lo[1] = q[1];
			lo[2] = q[2];
			hi[0] = q[0];
			hi[1] = q[1];
			hi[2] = q[2];
			break;
		}
	}
	for (; i < *(int*) (m + 8); i++, e += 0x50) {
		if (*(float*) (e + 4) <= height_limit_local) {
			q = *(float**) (e + 0x48);
			for (j = 0; j < 3; j++) {
				lo[j] = MIN(lo[j], q[j]);
				hi[j] = MAX(hi[j], q[j]);
			}
		}
	}
#else
	if ((*(unsigned char*) (obj + 0x216) & 0x20) == 0) {
		d3_UpdateObjectCameraTransform(obj, d3_ActiveCamera, 0);
	}
	m = *(char**) (*(char**) (obj + 0x1cc) + 0x318);
	n = *(int*) (m + 0x44);
	for (i = 0; i < n; i++) {
		p = *(float**) (m + 0x27c) + i * 3;
		e = *(char**) (obj + 0x1ec);
		if ((((p[1] * *(float*) (e + 0x1c)) + p[2] * *(float*) (e + 0x2c)) + p[0] * *(float*) (e + 0xc)) +
				*(float*) (e + 0x3c) <=
			height_limit_local) {
			q = *(float**) (m + 0x27c) + i * 3;
			lo[0] = q[0];
			lo[1] = q[1];
			lo[2] = q[2];
			hi[0] = q[0];
			hi[1] = q[1];
			hi[2] = q[2];
			break;
		}
	}
	for (; i < *(int*) (m + 0x44); i++) {
		p = *(float**) (m + 0x27c) + i * 3;
		e = *(char**) (obj + 0x1ec);
		if ((((p[1] * *(float*) (e + 0x1c)) + p[2] * *(float*) (e + 0x2c)) + p[0] * *(float*) (e + 0xc)) +
				*(float*) (e + 0x3c) <=
			height_limit_local) {
			for (j = 0; 3 > j; j++) {
				lo[j] = MIN(lo[j], (*(float**) (m + 0x27c))[i * 3 + j]);
				hi[j] = MAX(hi[j], (*(float**) (m + 0x27c))[i * 3 + j]);
			}
		}
	}
#endif
	t[0] = lo[0];
	t[1] = lo[1];
	t[2] = lo[2];
	d3_TransformToObjectSpace(obj, t, min_x_min_z);
	t[0] = hi[0];
	t[1] = lo[1];
	t[2] = lo[2];
	d3_TransformToObjectSpace(obj, t, max_x_min_z);
	t[0] = hi[0];
	t[1] = lo[1];
	t[2] = hi[2];
	d3_TransformToObjectSpace(obj, t, max_x_max_z);
	t[0] = lo[0];
	t[1] = lo[1];
	t[2] = hi[2];
	d3_TransformToObjectSpace(obj, t, min_x_max_z);
	return 0;
}
#undef MAX
#undef MIN

/* ADDRESS: GOLDDETL 0x00411c30 */
/* ADDRESS: GOLDDE 0x00411eb0 */
char d3_ComputeObjectBoundingSphere(char* obj, char* cam, float* center, float* radius)
{
	char r;
	char* m;
	BBOX_CORNER* p;
	BBOX_CORNER* q;
	SPHERE_RESULT c;
	float d;
	float dx;
	float dy;
	float dz;
	int i;

	r = 0;
	if (obj != 0 && (center != 0 || radius != 0) && *(int*) (*(char**) (obj + 0x1ec) + 0xf4 + PART_MODEL_OFF) != 0) {
		m = *(char**) (obj + 0x1ec) + 0xf4;
		d3_UpdateObjectCameraTransform(obj, cam, 0);
		p = (*(GET_CORNERS_FN*) (*(char**) (m + PART_MODEL_OFF) +
								 MODEL_GET_CORNERS_OFF))(obj, m, *(char**) (obj + 0x1ec) + 8);
		if (p != 0) {
			c.x = p[0].x;
			c.y = p[0].y;
			c.z = p[0].z;
			q = p + 1;
			for (i = 1; i < 8; i++) {
				c.x += q->x;
				c.y += q->y;
				c.z += q->z;
				q++;
			}
			c.x *= 0.125f;
			c.y *= 0.125f;
			c.z *= 0.125f;
			c.w = flt_0_0;
			for (i = 0; i < 8; i++) {
				dx = c.x - p[i].x;
				dy = c.y - p[i].y;
				dz = c.z - p[i].z;
				d = dz * dz + dy * dy + dx * dx;
				if (!(c.w > d)) {
					c.w = d;
				}
			}
			r = 1;
			c.w = sqrt(c.w);
			if (radius != 0) {
				*radius = c.w;
			}
			if (center != 0) {
				center[0] = c.x;
				center[1] = c.y;
				center[2] = c.z;
			}
		}
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00411d90 */
/* ADDRESS: GOLDDE 0x00412000 */
int d3_ScanMapRowMinMax(Map* map, int* lo, int* hi, int x0, int x1, int y)
{
	int tmp;
	int i;
	unsigned char* p;

	if (y < 0 || y >= map->w) {
		return 1;
	}
	if (x1 < x0) {
		tmp = x0;
		x0 = x1;
		x1 = tmp;
	}
	if (x0 >= map->w || x1 < 0) {
		return 1;
	}
	x0 = x0 < 0 ? 0 : x0;
	if (x1 >= map->w - 1) {
		x1 = map->w - 1;
	}
	p = map->data + map->w * y + x0;
	for (i = x0; i <= x1; i++) {
		*lo = *lo < *p ? *lo : *p;
		*hi = *hi > *p ? *hi : *p;
		p++;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00413870 */
/* ADDRESS: GOLDDETL 0x00411e20 */
/* ADDRESS: GOLD 0x00412090 */
/* ADDRESS: GOLDDE 0x00412090 */
int d3_ComputeTriangleHeightRange(void* obj, void* a, void* b, void* c, void* d, void* e)
{
	GOLDTL_TileMap* map;
	float sx;
	float sy;
	float left;
	float right;
	int ay;
	int cx;
	int cy;
	int y;
	int hit;
	int t;
	float slope_b;
	struct {
		float slope_a;
		float tmp;
		int ax;
		int bx;
		int pad0;
		int pad1;
		int by;
		int pad2;
	} l;
	float dx;
	float dy;

	map = (GOLDTL_TileMap*) obj;
	sx = 1.0f / map->cell_x;
	l.ax = (((float*) c)[0] - map->base_x) * sx;
	sy = 1.0f / map->cell_z;
	ay = (((float*) c)[2] - map->base_z) * sy;
	l.bx = (((float*) d)[0] - map->base_x) * sx;
	l.by = (((float*) d)[2] - map->base_z) * sy;
	cx = (((float*) e)[0] - map->base_x) * sx;
	cy = (((float*) e)[2] - map->base_z) * sy;

	if (ay > l.by) {
		t = l.ax;
		l.ax = l.bx;
		l.bx = t;
		t = ay;
		ay = l.by;
		l.by = t;
	}
	if (ay > cy) {
		t = l.ax;
		l.ax = cx;
		cx = t;
		t = ay;
		ay = cy;
		cy = t;
	}
	if (l.by > cy) {
		t = l.bx;
		l.bx = cx;
		cx = t;
		t = l.by;
		l.by = cy;
		cy = t;
	}

	if (ay >= map->stride || cy < 0) {
		return 1;
	}
	if (l.ax < 0 && l.bx < 0 && cx < 0) {
		return 1;
	}
	if (l.ax >= map->stride && l.bx >= map->stride && cx >= map->stride) {
		return 1;
	}
	*(int*) &d = 0xff;
	*(int*) &e = 0;
	if (ay == l.by) {
		if (ay == cy) {
			hit = ((l.ax < l.bx ? l.ax : l.bx) < cx ? (l.ax < l.bx ? l.ax : l.bx) : cx);
			left = (float) hit;
			hit = ((l.ax > l.bx ? l.ax : l.bx) > cx ? (l.ax > l.bx ? l.ax : l.bx) : cx);
			right = (float) hit;
			hit = d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, ay);
		}
		else {
			left = (float) l.ax;
			l.tmp = (float) l.bx;
			hit = d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, l.tmp, ay);
			dx = (float) (cx - l.ax);
			dy = (float) (cy - ay);
			l.slope_a = dx / dy;
			slope_b = ((double) (cx - l.bx) / (double) (cy - l.by));
			left += l.slope_a;
			right = slope_b + l.tmp;
			for (y = ay + 1; y <= cy; y++) {
				hit &= d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, y);
				left += l.slope_a;
				right += slope_b;
			}
		}
	}
	else {
		left = (float) l.ax;
		dx = (float) (cx - l.ax);
		dy = (float) (cy - ay);
		l.slope_a = dx / dy;
		right = (float) l.ax;
		slope_b = ((double) (l.bx - l.ax) / (double) (l.by - ay));
		hit = 1;
		for (y = ay; y <= l.by; y++) {
			hit &= d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, y);
			left += l.slope_a;
			right += slope_b;
		}
		slope_b = ((double) (cx - l.bx) / (double) (cy - l.by));
		right = (float) l.bx - slope_b;
		for (; y <= cy; y++) {
			hit &= d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, y);
			left += l.slope_a;
			right += slope_b;
		}
	}
	if (hit != 0) {
		return hit;
	}
	*(float*) a = (float) (*(int*) &d) * map->height_scale + map->base_y;
	*(float*) b = (float) (*(int*) &e) * map->height_scale + map->base_y;
	return hit;
}

/* The helper writes two floats through its first pointer pair and reads one
 * 3-float point from each of its three value slots. Two probes run over the
 * same argument slots; when a probe misses, its slot pair holds the endpoint
 * pair and the code picks those, otherwise it takes the componentwise
 * extremes of the two missing endpoints. */
/* ADDRESS: GOLDTL 0x00413c40 */
/* ADDRESS: GOLDDETL 0x004121f0 */
/* ADDRESS: GOLD 0x00412480 */
/* ADDRESS: GOLDDE 0x00412480 */
int d3_ComputeQuadHeightRange(void* obj, float* outA, float* outB, void* p4, void* p5, void* p6, void* p7)
{
	float min1;
	float max1;
	float min2;
	float max2;
	int r1;
	int r2;

	r1 = d3_ComputeTriangleHeightRange(obj, &min1, &max1, p4, p5, p6);
	r2 = d3_ComputeTriangleHeightRange(obj, &min2, &max2, p6, p7, p4);
	if (r1 != 0 && r2 != 0) {
		return 1;
	}
	if (r1 == 0) {
		if (r2 == 0) {
			*outA = min1 < min2 ? min1 : min2;
			*outB = max1 > max2 ? max1 : max2;
			return 0;
		}
		*outA = min1;
		*outB = max1;
		return 0;
	}
	*outA = min2;
	*outB = max2;
	return 0;
}

#if defined(REBREW_GOLD)
#define d3sm_3D2SuperMap(m, p, c, r, h) d3sm_3D2SuperMap((float*) (m), p, c, r, h)
#endif
#if !defined(REBREW_GOLD)
#define d3sm_3D2SuperMap ((char (*)(char*, float*, int*, int*, float*)) d3sm_3D2SuperMap)
#endif
/* ADDRESS: GOLDTL 0x00413d10 */
/* ADDRESS: GOLDDETL 0x004122c0 */
/* ADDRESS: GOLD 0x00412550 */
/* ADDRESS: GOLDDE 0x00412550 */
float d3_SampleAverageTerrainHeight(float* pos)
{
	char* world;
	char* map;
	int col;
	float height;
	int row;
	float acc;
	int width;
	int k;
	int dx;

	acc = 0.0f;
	world = (char*) d3_ActiveScene;
	if (world != 0) {
		map = *(char**) (world + 0xb0);
		if (map != 0) {
			if (d3sm_3D2SuperMap(map, pos, &col, &row, &height) != 0) {
				k = -4;
				width = *(int*) (map + 0x20);
				for (; k < 4; k++) {
					for (dx = -4; dx < 4; dx++) {
						if (row + k < width - 1 && dx + col < width - 1 && row + k > 0 && dx + col > 0) {
							acc = acc +
								  ((float) *(unsigned char*) (*(char**) (map + 0x28) + (row + k) * width + col + dx) *
									   *(float*) (map + 0x14) +
								   *(float*) (map + 4));
						}
						else {
							acc = acc + height;
						}
					}
				}
				acc = acc * 0.015625f;
			}
			return acc;
		}
	}
	return *(float*) D3_EMPTY_HEIGHT;
}
#if !defined(REBREW_GOLD)
#undef d3sm_3D2SuperMap
#endif
#if defined(REBREW_GOLD)
#undef d3sm_3D2SuperMap
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00412640 */
/* ADDRESS: GOLDDE 0x00412640 */
int d3_TestTriangleBoxOverlap(float** points, float* boxMin, float* boxMax)
{
	float* pointA = points[0];
	float* pointB = points[1];
	float triMin[4];
	float triMax[4];

	triMin[0] = __min(__min((double) pointA[0], (double) pointB[0]), points[2][0]);
	triMin[1] = __min(__min(pointA[1], pointB[1]), points[2][1]);
	triMin[2] = __min(__min(pointA[2], pointB[2]), points[2][2]);
	triMax[0] = __max(__max((double) pointA[0], (double) pointB[0]), points[2][0]);
	triMax[2] = __max(__max(pointA[2], pointB[2]), points[2][2]);
	if (!(triMax[0] < boxMin[0]) && !(triMin[0] > boxMax[0]) && !(triMin[1] > boxMax[1]) && !(triMax[2] < boxMin[2]) &&
		!(triMin[2] > boxMax[2])) {
		return 1;
	}
	return 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00413e00 */
/* ADDRESS: GOLDDETL 0x004123b0 */
int d3_TestTriangleBoxOverlap(float* pointA, float* pointB, float* pointC, float* boxMin, float* boxMax)
{
	float triMin[4];
	float triMax[4];

	triMin[0] = __min(__min(pointA[0], pointB[0]), pointC[0]);
	triMin[1] = __min(__min(pointA[1], pointB[1]), pointC[1]);
	triMin[2] = __min(__min(pointA[2], pointB[2]), pointC[2]);
	triMax[0] = __max(__max(pointA[0], pointB[0]), pointC[0]);
	triMax[2] = __max(__max(pointA[2], pointB[2]), pointC[2]);
	if (!(triMax[0] < boxMin[0]) && !(triMin[0] > boxMax[0]) && !(triMin[1] > boxMax[1]) && !(triMax[2] < boxMin[2]) &&
		!(triMin[2] > boxMax[2])) {
		return 1;
	}
	return 0;
}

#endif

#if defined(REBREW_GOLD)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#if defined(REBREW_GOLD)
#define d3_InvalidateSubTreeFlags ((void (*)(int, int)) d3_InvalidateSubTreeFlags)
#endif
/* ADDRESS: GOLD 0x00412800 */
/* ADDRESS: GOLDDE 0x00412800 */
int d3_AccumulateMeshHeightRange(D3_MESH_HEIGHT_BOUNDS* bounds, D3_MESH_HIERARCHY_NODE* node)
{
	int no_eligible_mesh;
	int i;
	D3_MESH_BOUND_CORNER mesh_max;
	D3_MESH_BOUND_CORNER mesh_min;
	D3_MESH_VERTEX* vertex;
	char* mesh;
	char* triangle;
	float** points;
	D3_MESH_HIERARCHY_NODE* child;

	no_eligible_mesh = 1;
	if (node->art == 4) {
		if (node->kontext == 0) {
			return no_eligible_mesh;
		}
		d3_UpdateObjectLodMesh(node);
		d3_InvalidateSubTreeFlags((int) node, 1);
		mesh = node->kontext;
		vertex = *(D3_MESH_VERTEX**) mesh + *(int*) (mesh + 8);
		mesh_min.x = vertex->x;
		mesh_min.y = vertex->y;
		mesh_min.z = vertex->z;
		mesh_max.x = vertex->x;
		mesh_max.y = vertex->y;
		mesh_max.z = vertex->z;
		vertex++;
		for (i = 0; i < 7; i++, vertex++) {
			mesh_min.x = MIN(mesh_min.x, vertex->x);
			mesh_min.y = MIN(mesh_min.y, vertex->y);
			mesh_min.z = MIN(mesh_min.z, vertex->z);
			mesh_max.x = MAX(mesh_max.x, vertex->x);
			mesh_max.y = MAX(mesh_max.y, vertex->y);
			mesh_max.z = MAX(mesh_max.z, vertex->z);
		}
		if (mesh_min.x < bounds->max_x && bounds->min_x < mesh_max.x && bounds->max_y > mesh_min.y &&
			bounds->max_z > mesh_min.z && bounds->min_z < mesh_max.z) {
			triangle = *(char**) (mesh + 4);
			for (i = 0; i < *(int*) ((char*) node->kontext + 0xc); triangle += 0x28, i++) {
				points = (float**) triangle;
				if (d3_TestTriangleBoxOverlap(points, &bounds->min_x, &bounds->max_x)) {
					bounds->min_hit_y = MIN(bounds->min_hit_y, points[0][1]);
					bounds->min_hit_y = MIN(bounds->min_hit_y, points[1][1]);
					bounds->min_hit_y = MIN(bounds->min_hit_y, points[2][1]);
					bounds->max_hit_y = MAX(bounds->max_hit_y, points[0][1]);
					bounds->max_hit_y = MAX(bounds->max_hit_y, points[1][1]);
					bounds->max_hit_y = MAX(bounds->max_hit_y, points[2][1]);
				}
			}
		}
		no_eligible_mesh = 0;
	}
	for (child = node->kinder; child != 0; child = child->naechstes) {
		no_eligible_mesh &= d3_AccumulateMeshHeightRange(bounds, child);
	}
	return no_eligible_mesh;
}
#if defined(REBREW_GOLD)
#undef d3_InvalidateSubTreeFlags
#endif
#undef MAX
#undef MIN

#endif

#if !defined(REBREW_GOLD)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
/* ADDRESS: GOLDTL 0x00413fb0 */
/* ADDRESS: GOLDDETL 0x00412560 */
int d3_AccumulateMeshHeightRange(D3_MESH_HEIGHT_BOUNDS* bounds, D3_MESH_HIERARCHY_NODE* node)
{
	int no_eligible_mesh;
	int i;
	D3_MESH_BOUND_CORNER mesh_max;
	D3_MESH_BOUND_CORNER mesh_min;
	float* transformed_vertices;
	D3_MESH_VERTEX* vertex;
	D3_MESH_INTERFACE* mesh_interface;
	D3_MESH_HIERARCHY_NODE* child;

	no_eligible_mesh = 1;
	if (node->type == 4) {
		if (node->mesh_context == 0) {
			return no_eligible_mesh;
		}
		if ((node->flags & 0x20) == 0) {
			((int (*)(void*, char*, char)) d3_UpdateObjectCameraTransform)(node, d3_ActiveCamera, 0);
		}
		vertex =
			node->mesh_context->mesh_interface->get_bounds_vertices(node, node->mesh_context, node->transform->matrix);
		mesh_min.x = vertex->x;
		mesh_min.y = vertex->y;
		mesh_min.z = vertex->z;
		mesh_max.x = vertex->x;
		mesh_max.y = vertex->y;
		mesh_max.z = vertex->z;
		vertex++;
		/* reverse order: same folds, native register assignment */
		for (i = 6; i >= 0; i--) {
			mesh_min.x = MIN(mesh_min.x, vertex->x);
			mesh_min.y = MIN(mesh_min.y, vertex->y);
			mesh_min.z = MIN(mesh_min.z, vertex->z);
			mesh_max.x = MAX(mesh_max.x, vertex->x);
			mesh_max.y = MAX(mesh_max.y, vertex->y);
			mesh_max.z = MAX(mesh_max.z, vertex->z);
			vertex++;
		}
		if (mesh_min.x < bounds->max_x && bounds->min_x < mesh_max.x && bounds->max_y > mesh_min.y &&
			bounds->max_z > mesh_min.z && bounds->min_z < mesh_max.z) {
			mesh_interface = node->mesh_context->mesh_interface;
			transformed_vertices = m_alloc(mesh_interface->element_count, "!d3t:Vertices");
			for (i = 0; i < mesh_interface->element_count; i++) {
				transformed_vertices[i * 3 + 0] = mesh_interface->points[i].z * node->transform->matrix[8] +
												  mesh_interface->points[i].y * node->transform->matrix[4] +
												  mesh_interface->points[i].x * node->transform->matrix[0] +
												  node->transform->matrix[12];
				transformed_vertices[i * 3 + 1] = mesh_interface->points[i].z * node->transform->matrix[9] +
												  mesh_interface->points[i].y * node->transform->matrix[5] +
												  node->transform->matrix[1] * mesh_interface->points[i].x +
												  node->transform->matrix[13];
				transformed_vertices[i * 3 + 2] = mesh_interface->points[i].z * node->transform->matrix[10] +
												  mesh_interface->points[i].y * node->transform->matrix[6] +
												  node->transform->matrix[2] * mesh_interface->points[i].x +
												  node->transform->matrix[14];
			}
			for (i = 0; i < mesh_interface->element_count; i++) {
				D3_MESH_POINT* point;
				point = (D3_MESH_POINT*) &transformed_vertices[mesh_interface->triangle_indices[i * 3 + 0] * 3];
				if (d3_TestTriangleBoxOverlap(
						(float*) point,
						&transformed_vertices[mesh_interface->triangle_indices[i * 3 + 1] * 3],
						&transformed_vertices[mesh_interface->triangle_indices[i * 3 + 2] * 3],
						&bounds->min_x,
						&bounds->max_x
					)) {
					bounds->min_hit_y = MIN(bounds->min_hit_y, point->y);
					bounds->min_hit_y =
						MIN(bounds->min_hit_y,
							transformed_vertices[mesh_interface->triangle_indices[i * 3 + 1] * 3 + 1]);
					bounds->min_hit_y =
						MIN(bounds->min_hit_y,
							transformed_vertices[mesh_interface->triangle_indices[i * 3 + 2] * 3 + 1]);
					bounds->max_hit_y =
						MAX(bounds->max_hit_y,
							transformed_vertices[mesh_interface->triangle_indices[i * 3 + 0] * 3 + 1]);
					bounds->max_hit_y =
						MAX(bounds->max_hit_y,
							transformed_vertices[mesh_interface->triangle_indices[i * 3 + 1] * 3 + 1]);
					bounds->max_hit_y =
						MAX(bounds->max_hit_y,
							transformed_vertices[mesh_interface->triangle_indices[i * 3 + 2] * 3 + 1]);
				}
			}
			m_FreeTracked(transformed_vertices);
		}
		no_eligible_mesh = 0;
	}
	for (child = node->child; child != 0; child = child->next) {
		no_eligible_mesh &= d3_AccumulateMeshHeightRange(bounds, child);
	}
	return no_eligible_mesh;
}
#undef MAX
#undef MIN

#endif
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#if defined(REBREW_GOLD)
#define d3_SetObjectRotation ((void (*)(char*, int*)) d3_SetObjectRotation)
#endif
/* ADDRESS: GOLDTL 0x004143b0 */
/* ADDRESS: GOLDDETL 0x00412960 */
/* ADDRESS: GOLD 0x00412a70 */
/* ADDRESS: GOLDDE 0x00412a70 */
int d3_AlignObjectToTerrain(char* self, int arg1, int arg2)
{
	S143b0Box box;
	char* node;
	int link;
	int ok;
	float value;
#if defined(REBREW_GOLD)
	int savedCameraPosition[4];
	int savedCameraRotation[3];
#endif

	link = *(int*) (self + D3_ALIGN_PARENT);
	if (link != 0) {
		d3_ReparentObject(self, 0);
		d3_SetObjectEulerRotation(self, 0, *(int*) (self + 0x88), 0);
	}
	else {
		link = 0;
	}
	if (*(int*) (self + 0x1cc) == 0) {
		if (link != 0) {
			d3_ReparentObject(self, link);
		}
		return 1;
	}
	box.obj = self;
#if defined(REBREW_GOLD)
	savedCameraPosition[0] = *(int*) (d3_ActiveCamera + 0x4c);
	savedCameraPosition[1] = *(int*) (d3_ActiveCamera + 0x50);
	savedCameraPosition[2] = *(int*) (d3_ActiveCamera + 0x54);
	savedCameraRotation[0] = *(int*) (d3_ActiveCamera + 0x84);
	savedCameraRotation[1] = *(int*) (d3_ActiveCamera + 0x88);
	savedCameraRotation[2] = *(int*) (d3_ActiveCamera + 0x8c);
	d3_SetNodePositionXYZ((int) d3_ActiveCamera, 0, 0, 0);
	d3_SetObjectEulerRotation(d3_ActiveCamera, 0, 0, 0);
#endif
	if (d3_GetObjectVerticalBounds(self, &box.lo, &box.hi) != 0) {
#if defined(REBREW_GOLD)
		d3_SetNodePosition(d3_ActiveCamera, savedCameraPosition);
		d3_SetObjectRotation(d3_ActiveCamera, savedCameraRotation);
#endif
		if (link != 0) {
			d3_ReparentObject(self, link);
		}
		return 1;
	}
	box.level = (box.hi - box.lo) * 0.1f + box.lo;
	if (d3_ComputeObjectFootprintCorners(self, box.level, box.pt[0], box.pt[1], box.pt[2], box.pt[3]) != 0) {
#if defined(REBREW_GOLD)
		d3_SetNodePosition(d3_ActiveCamera, savedCameraPosition);
		d3_SetObjectRotation(d3_ActiveCamera, savedCameraRotation);
#endif
		if (link != 0) {
			d3_ReparentObject(self, link);
		}
		return 1;
	}
#if defined(REBREW_GOLD)
	d3_SetNodePosition(d3_ActiveCamera, savedCameraPosition);
	d3_SetObjectRotation(d3_ActiveCamera, savedCameraRotation);
#endif
	if (d3_CurrentFloor != 0) {
		if (d3_ComputeQuadHeightRange(
				(char*) d3_CurrentFloor,
				&box.loAligned,
				&box.hiAligned,
				box.pt[0],
				box.pt[1],
				box.pt[2],
				box.pt[3]
			) != 0) {
			if (link != 0) {
				d3_ReparentObject(self, link);
			}
			return 1;
		}
		if (arg1 != 0) {
			if (arg2 != 0) {
				value = box.hiAligned;
			}
			else {
				value = box.loAligned;
			}
			*(unsigned char*) (self + D3_ALIGN_FLAGS) |= 4;
			*(float*) (self + 0x50) = value - box.lo + *(float*) (self + 0x50);
			if (link != 0) {
				d3_ReparentObject(self, link);
			}
			return 0;
		}
	}
	else {
		if (arg1 != 0) {
			if (link != 0) {
				d3_ReparentObject(self, link);
			}
			return 1;
		}
		box.loAligned = 1e35f;
		box.hiAligned = -1e35f;
	}
	box.min[0] = MIN(MIN(MIN(box.pt[0][0], box.pt[1][0]), box.pt[2][0]), box.pt[3][0]);
	box.min[1] = box.lo;
	box.min[2] = MIN(MIN(MIN(box.pt[0][2], box.pt[1][2]), box.pt[2][2]), box.pt[3][2]);
	box.max[0] = MAX(MAX(MAX(box.pt[0][0], box.pt[1][0]), box.pt[2][0]), box.pt[3][0]);
	box.max[1] = box.hi;
	box.max[2] = MAX(MAX(MAX(box.pt[0][2], box.pt[1][2]), box.pt[2][2]), box.pt[3][2]);
#if defined(REBREW_GOLD)
	savedCameraPosition[0] = *(int*) (d3_ActiveCamera + 0x4c);
	savedCameraPosition[1] = *(int*) (d3_ActiveCamera + 0x50);
	savedCameraPosition[2] = *(int*) (d3_ActiveCamera + 0x54);
	savedCameraRotation[0] = *(int*) (d3_ActiveCamera + 0x84);
	savedCameraRotation[1] = *(int*) (d3_ActiveCamera + 0x88);
	savedCameraRotation[2] = *(int*) (d3_ActiveCamera + 0x8c);
	d3_SetNodePositionXYZ((int) d3_ActiveCamera, 0, 0, 0);
	d3_SetObjectEulerRotation(d3_ActiveCamera, 0, 0, 0);
#endif
	ok = 1;
	node = self;
	while (*(char**) (node + D3_ALIGN_PREVIOUS) != 0) {
		node = *(char**) (node + D3_ALIGN_PREVIOUS);
	}
	do {
		if (node != self) {
			ok &= d3_AccumulateMeshHeightRange(&box, node);
		}
		node = *(char**) (node + D3_ALIGN_NEXT);
	} while (node != 0);
#if defined(REBREW_GOLD)
	d3_SetNodePosition(d3_ActiveCamera, savedCameraPosition);
	d3_SetObjectRotation(d3_ActiveCamera, savedCameraRotation);
#endif
	if (ok != 0 && d3_CurrentFloor == 0) {
		if (link != 0) {
			d3_ReparentObject(self, link);
		}
		return 1;
	}
	if (arg2 != 0) {
		value = box.hiAligned;
	}
	else {
		value = box.loAligned;
	}
	*(unsigned char*) (self + D3_ALIGN_FLAGS) |= 4;
	*(float*) (self + 0x50) = value - box.lo + *(float*) (self + 0x50);
	if (link != 0) {
		d3_ReparentObject(self, link);
	}
	return 0;
}
#if defined(REBREW_GOLD)
#undef d3_SetObjectRotation
#endif
#undef MAX
#undef MIN

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_InvalidateSubTreeFlags ((void (*)(int, int)) d3_InvalidateSubTreeFlags)
#endif
/* ADDRESS: GOLD 0x00413040 */
/* ADDRESS: GOLDDE 0x00413040 */
void d3_ExpandObjectWorldBounds(float* minBounds, float* maxBounds, char* entity)
{
	float* corner;
	char* child;
	char* mesh;
	int i;

	if (*(int*) (entity + 0x1cc) == 0) {
		return;
	}
	d3_UpdateObjectLodMesh(entity);
	d3_InvalidateSubTreeFlags((int) entity, 1);
	mesh = *(char**) (entity + 0x1cc);
	corner = (float*) (*(char**) mesh + *(int*) (mesh + 8) * 0x50);
	for (i = 8; i != 0; i--) {
		minBounds[0] = __min(minBounds[0], corner[0]);
		minBounds[1] = __min(minBounds[1], corner[1]);
		minBounds[2] = __min(minBounds[2], corner[2]);
		maxBounds[0] = __max(maxBounds[0], corner[0]);
		maxBounds[1] = __max(maxBounds[1], corner[1]);
		maxBounds[2] = __max(maxBounds[2], corner[2]);
		corner += 0x14;
	}
	for (child = *(char**) (entity + 0x1fc); child != 0; child = *(char**) (child + 0x1f0)) {
		d3_ExpandObjectWorldBounds(minBounds, maxBounds, child);
	}
}
#if defined(REBREW_GOLD)
#undef d3_InvalidateSubTreeFlags
#endif

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00414830 */
/* ADDRESS: GOLDDETL 0x00412de0 */
void d3_ExpandObjectWorldBounds(float* minBounds, float* maxBounds, char* entity)
{
	float* corner;
	char* child;
	int i;

	if (*(int*) (entity + 0x1cc) == 0) {
		return;
	}
	if ((*(unsigned char*) (entity + 0x216) & 0x20) == 0) {
		d3_UpdateObjectCameraTransform(entity, d3_ActiveCamera, 0);
	}
	corner = (float*) (*(int (**)(char*, int, int))(*(int*) (*(int*) (entity + 0x1cc) + 0x318) + 0x1f0))(
		entity,
		*(int*) (entity + 0x1cc),
		*(int*) (entity + 0x1ec) + 8
	);
	if (corner != 0) {
		for (i = 8; i != 0; i--) {
			minBounds[0] = __min(minBounds[0], corner[0]);
			minBounds[1] = __min(minBounds[1], corner[1]);
			minBounds[2] = __min(minBounds[2], corner[2]);
			maxBounds[0] = __max(maxBounds[0], corner[0]);
			maxBounds[1] = __max(maxBounds[1], corner[1]);
			maxBounds[2] = __max(maxBounds[2], corner[2]);
			corner += 0x14;
		}
	}
	for (child = *(char**) (entity + 0x200); child != 0; child = *(char**) (child + 0x1f4)) {
		d3_ExpandObjectWorldBounds(minBounds, maxBounds, child);
	}
}

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_InvalidateSubTreeFlags ((void (*)(int, int)) d3_InvalidateSubTreeFlags)
#endif
#if defined(REBREW_GOLD)
#define d3_SetObjectRotation ((void (*)(char*, int*)) d3_SetObjectRotation)
#endif
/* ADDRESS: GOLD 0x00413150 */
/* ADDRESS: GOLDDE 0x00413150 */
void d3_ComputeObjectWorldBounds(float* minBounds, float* maxBounds, char* obj)
{
	float* p;
	char* node;
	char* mesh;
	int i;
	int savedCameraRotation[3];
	int savedCameraPosition[4];

	if (*(int*) (obj + 0x1cc) == 0) {
		return;
	}
	savedCameraPosition[0] = *(int*) (d3_ActiveCamera + 0x4c);
	savedCameraPosition[1] = *(int*) (d3_ActiveCamera + 0x50);
	savedCameraPosition[2] = *(int*) (d3_ActiveCamera + 0x54);
	savedCameraRotation[0] = *(int*) (d3_ActiveCamera + 0x84);
	savedCameraRotation[1] = *(int*) (d3_ActiveCamera + 0x88);
	savedCameraRotation[2] = *(int*) (d3_ActiveCamera + 0x8c);
	d3_SetNodePositionXYZ((int) d3_ActiveCamera, 0, 0, 0);
	d3_SetObjectEulerRotation(d3_ActiveCamera, 0, 0, 0);
	d3_UpdateObjectLodMesh(obj);
	d3_InvalidateSubTreeFlags((int) obj, 1);
	((void (*)(char*, char*, char)) d3_UpdateObjectCameraTransform)(obj, d3_ActiveCamera, 1);
	mesh = *(char**) (obj + 0x1cc);
	p = (float*) (*(char**) mesh + *(int*) (mesh + 8) * 0x50);
	minBounds[0] = p[0];
	minBounds[1] = p[1];
	minBounds[2] = p[2];
	maxBounds[0] = p[0];
	maxBounds[1] = p[1];
	maxBounds[2] = p[2];
	p += 0x14;
	for (i = 7; i != 0; i--) {
		minBounds[0] = __min(minBounds[0], p[0]);
		minBounds[1] = __min(minBounds[1], p[1]);
		minBounds[2] = __min(minBounds[2], p[2]);
		maxBounds[0] = __max(maxBounds[0], p[0]);
		maxBounds[1] = __max(maxBounds[1], p[1]);
		maxBounds[2] = __max(maxBounds[2], p[2]);
		p += 0x14;
	}
	for (node = *(char**) (obj + 0x1fc); node != 0; node = *(char**) (node + 0x1f0)) {
		d3_ExpandObjectWorldBounds(minBounds, maxBounds, node);
	}
	d3_SetNodePosition(d3_ActiveCamera, savedCameraPosition);
	d3_SetObjectRotation(d3_ActiveCamera, savedCameraRotation);
}
#if defined(REBREW_GOLD)
#undef d3_SetObjectRotation
#endif
#if defined(REBREW_GOLD)
#undef d3_InvalidateSubTreeFlags
#endif

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00414960 */
/* ADDRESS: GOLDDETL 0x00412f10 */
void d3_ComputeObjectWorldBounds(float* minBounds, float* maxBounds, char* obj)
{
	float* p;
	char* node;
	int i;

	if (*(int*) (obj + 0x1cc) == 0) {
		return;
	}
	if ((*(unsigned char*) (obj + 0x216) & 0x20) == 0) {
		((void (*)(char*, char*, char)) d3_UpdateObjectCameraTransform)(obj, d3_ActiveCamera, 0);
	}
	p = (float*) (*(int (**)(char*, int, int))(*(int*) (*(int*) (obj + 0x1cc) + 0x318) + 0x1f0))(
		obj,
		*(int*) (obj + 0x1cc),
		*(int*) (obj + 0x1ec) + 8
	);
	if (p != 0) {
		minBounds[0] = p[0];
		minBounds[1] = p[1];
		minBounds[2] = p[2];
		maxBounds[0] = p[0];
		maxBounds[1] = p[1];
		maxBounds[2] = p[2];
		p += 0x14;
		for (i = 7; i != 0; i--) {
			minBounds[0] = __min(minBounds[0], p[0]);
			minBounds[1] = __min(minBounds[1], p[1]);
			minBounds[2] = __min(minBounds[2], p[2]);
			maxBounds[0] = __max(maxBounds[0], p[0]);
			maxBounds[1] = __max(maxBounds[1], p[1]);
			maxBounds[2] = __max(maxBounds[2], p[2]);
			p += 0x14;
		}
	}
	node = *(char**) (obj + 0x200);
	while (node != 0) {
		d3_ExpandObjectWorldBounds((char*) minBounds, (char*) maxBounds, node);
		node = *(char**) (node + 0x1f4);
	}
}

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_InvalidateSubTreeFlags ((void (*)(int, int)) d3_InvalidateSubTreeFlags)
#endif
#if defined(REBREW_GOLD)
#define d3_SetObjectRotation ((void (*)(char*, int*)) d3_SetObjectRotation)
#endif
/* ADDRESS: GOLD 0x00413310 */
/* ADDRESS: GOLDDE 0x00413310 */
void d3_CalcObjectWorldBounds(float* minBounds, float* maxBounds, char* obj)
{
	float* p;
	char* mesh;
	int i;
	int savedCameraRotation[3];
	int savedCameraPosition[4];

	if (*(int*) (obj + 0x1cc) == 0) {
		return;
	}
	savedCameraPosition[0] = *(int*) (g_fc2dec + 0x4c);
	savedCameraPosition[1] = *(int*) (g_fc2dec + 0x50);
	savedCameraPosition[2] = *(int*) (g_fc2dec + 0x54);
	savedCameraRotation[0] = *(int*) (g_fc2dec + 0x84);
	savedCameraRotation[1] = *(int*) (g_fc2dec + 0x88);
	savedCameraRotation[2] = *(int*) (g_fc2dec + 0x8c);
	d3_SetNodePositionXYZ(g_fc2dec, 0, 0, 0);
	d3_SetObjectEulerRotation(g_fc2dec, 0, 0, 0);
	d3_UpdateObjectLodMesh(obj);
	d3_InvalidateSubTreeFlags(obj, 1);
	mesh = *(char**) (obj + 0x1cc);
	p = (float*) (*(char**) mesh + *(int*) (mesh + 8) * 0x50);
	minBounds[0] = p[0];
	minBounds[1] = p[1];
	minBounds[2] = p[2];
	maxBounds[0] = p[0];
	maxBounds[1] = p[1];
	maxBounds[2] = p[2];
	p += 0x14;
	for (i = 7; i != 0; i--) {
		minBounds[0] = __min(minBounds[0], p[0]);
		minBounds[1] = __min(minBounds[1], p[1]);
		minBounds[2] = __min(minBounds[2], p[2]);
		maxBounds[0] = __max(maxBounds[0], p[0]);
		maxBounds[1] = __max(maxBounds[1], p[1]);
		maxBounds[2] = __max(maxBounds[2], p[2]);
		p += 0x14;
	}
	d3_SetNodePosition(g_fc2dec, savedCameraPosition);
	d3_SetObjectRotation(g_fc2dec, savedCameraRotation);
}
#if defined(REBREW_GOLD)
#undef d3_SetObjectRotation
#endif
#if defined(REBREW_GOLD)
#undef d3_InvalidateSubTreeFlags
#endif

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00414ab0 */
/* ADDRESS: GOLDDETL 0x00413060 */
void d3_CalcObjectWorldBounds(float* minBounds, float* maxBounds, char* obj)
{
	float* corner;
	int i;

	if (*(int*) (obj + 0x1cc) == 0) {
		return;
	}
	if ((*(unsigned char*) (obj + 0x216) & 0x20) == 0) {
		((void (*)(char*, char*, char)) d3_UpdateObjectCameraTransform)(obj, d3_ActiveCamera, 0);
	}
	corner = (float*) (*(int (**)(char*, int, int))(*(int*) (*(int*) (obj + 0x1cc) + 0x318) + 0x1f0))(
		obj,
		*(int*) (obj + 0x1cc),
		*(int*) (obj + 0x1ec) + 8
	);
	if (corner == 0) {
		return;
	}
	minBounds[0] = corner[0];
	minBounds[1] = corner[1];
	minBounds[2] = corner[2];
	maxBounds[0] = corner[0];
	maxBounds[1] = corner[1];
	maxBounds[2] = corner[2];
	corner += 0x14;
	for (i = 7; i != 0; i--) {
		minBounds[0] = __min(minBounds[0], corner[0]);
		minBounds[1] = __min(minBounds[1], corner[1]);
		minBounds[2] = __min(minBounds[2], corner[2]);
		maxBounds[0] = __max(maxBounds[0], corner[0]);
		maxBounds[1] = __max(maxBounds[1], corner[1]);
		maxBounds[2] = __max(maxBounds[2], corner[2]);
		corner += 0x14;
	}
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00413550 */
/* ADDRESS: GOLDDE 0x00413550 */
void d3_SetObjectColorRgb(char* obj, char r, char g, char b)
{
	char* mesh;
	char** faces;
	int i;
	int j;

	if (obj == 0) {
		return;
	}
	mesh = *(char**) (obj + 0x1cc);
	if (mesh == 0) {
		return;
	}
	if (r == 0 && g == 0 && b == 0) {
		obj[0x212] &= 0xfd;
		d3_UpdateObjectLighting(obj);
		obj[0x210] |= 4;
		return;
	}
	faces = *(char***) (mesh + 4);
	for (i = 0; i < *(int*) (mesh + 0xc); i++) {
		for (j = 0; j < 3; j++) {
			faces[j][0x46] = r;
			faces[j][0x45] = g;
			faces[j][0x44] = b;
		}
		faces = (char**) ((char*) faces + 0x28);
		mesh = *(char**) (obj + 0x1cc);
	}
	obj[0x212] |= 2;
	obj[0x210] |= 4;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00414be0 */
/* ADDRESS: GOLDDETL 0x00413190 */
void d3_SetObjectColorRgb(char* p, unsigned char r, unsigned char g, unsigned char b)
{
	char* q;

	if (p != 0) {
		q = *(char**) (p + 0x1cc);
		if (q != 0) {
			*(unsigned int*) (q + 0x324) =
				/* NOLINTNEXTLINE(misc-redundant-expression): the redundant mask reproduces the native code */
				((((0xff) & 0xff) << 24) | (((r) & 0xff) << 16) | (((g) & 0xff) << 8) | ((b) & 0xff));
		}
	}
}

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_UpdateObjectLighting ((char (*)(char*)) d3_UpdateObjectLighting)
#endif
/* ADDRESS: GOLD 0x004134a0 */
/* ADDRESS: GOLDDE 0x004134a0 */
void d3_SetObjectGreyTint(int object_address, int enabled)
{
	char* object;
	char* mesh;
	char* triangle;
	int i;
	int j;

	object = (char*) object_address;
	if (object == 0) {
		return;
	}
	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0) {
		return;
	}
	if (enabled != 0) {
		triangle = *(char**) (mesh + 4);
		for (i = 0; i < *(int*) (*(char**) (object + 0x1cc) + 0xc); triangle += 0x28, i++) {
			for (j = 0; j < 3; j++) {
				((char**) triangle)[j][0x46] = 0x80;
				((char**) triangle)[j][0x45] = 0x80;
				((char**) triangle)[j][0x44] = 0x80;
			}
		}
		*(unsigned char*) (object + 0x212) |= 2;
		*(unsigned char*) (object + 0x210) |= 4;
	}
	else {
		*(unsigned char*) (object + 0x212) &= ~2;
		d3_UpdateObjectLighting(object);
		*(unsigned char*) (object + 0x210) |= 4;
	}
}
#if defined(REBREW_GOLD)
#undef d3_UpdateObjectLighting
#endif

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x004131e0 */
void d3_SetObjectGreyTint(int object_address, int enabled)
{
	if (enabled != 0) {
		d3_SetObjectColorRgb((char*) object_address, 0x80, 0x80, 0x80);
	}
	else {
		d3_SetObjectColorRgb((char*) object_address, 0, 0, 0);
	}
}

#endif
/* Native Gold callback413634 calls color setter413550. */
/* ADDRESS: GOLDDETL 0x00413220 */
/* ADDRESS: GOLDDE 0x00413620 */
char d3_SetObjectColorBytes(char* object, char* rgb)
{
	d3_SetObjectColorRgb(object, rgb[0], rgb[1], rgb[2]);
	return 1;
}

#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#define d3_VisitSceneObjects(scene, node, mask, callback, context)                                                     \
	d3_VisitSceneObjects((char*) (scene), node, mask, (char (*)(char*, void*))(callback), context)
#endif
#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((void (*)(int, char*, int, void*, RGB_COLOR*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLDDETL 0x00413240 */
/* ADDRESS: GOLDDE 0x00413640 */
void d3_SetSubtreeColor(char* e, unsigned char r, unsigned char g, unsigned char b)
{
	RGB_COLOR c;
	int saved;

	c.r = r;
	c.g = g;
	c.b = b;
	if (e == 0) {
		return;
	}
	if ((*(unsigned char*) (e + SUBTREE_COLOR_FLAGS) & 1) == 0) {
		saved = *(int*) (e + SUBTREE_COLOR_LINK);
		*(int*) (e + SUBTREE_COLOR_LINK) = 0;
		d3_VisitSceneObjects(d3_ActiveScene, e, 0x1ff, d3_SetObjectColorBytes, &c);
		*(int*) (e + SUBTREE_COLOR_LINK) = saved;
		return;
	}
	d3_VisitSceneObjects(d3_ActiveScene, e, 0x1ff, d3_SetObjectColorBytes, &c);
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#define d3_VisitSceneObjects(scene, node, flags, callback, context)                                                    \
	d3_VisitSceneObjects(                                                                                              \
		(char*) (scene),                                                                                               \
		(char*) (node),                                                                                                \
		(flags),                                                                                                       \
		(char (*)(char*, void*))(callback),                                                                            \
		(void*) (context)                                                                                              \
	)
#endif

/* ADDRESS: GOLDTL 0x00414d20 */
/* ADDRESS: GOLDDETL 0x004132d0 */
/* ADDRESS: GOLD 0x004136d0 */
/* ADDRESS: GOLDDE 0x004136d0 */
int d3_StartCameraFlight(int duration, int count, ...)
{
	Ent4cf450 keyframes[64];
	char waypoint_name[0x60];
	char* waypoint_objects[16];
	Flags4cf450 animation_flags;
	int resolved_waypoint_count;
	int waypoint_index;
	int keyframe_index;
	int i;
	char* script_waypoint_name;
	char* found_object;
	char* waypoint_object;
	float* active_camera;
	va_list waypoint_args;

	for (i = 12; i < 16; i++) {
		waypoint_objects[i] = 0;
	}
	resolved_waypoint_count = 0;
	waypoint_objects[0] = 0;
	waypoint_objects[1] = 0;
	waypoint_objects[2] = 0;
	waypoint_objects[3] = 0;
	waypoint_objects[4] = 0;
	waypoint_objects[5] = 0;
	waypoint_objects[6] = 0;
	waypoint_objects[7] = 0;
	waypoint_objects[8] = 0;
	waypoint_objects[9] = 0;
	waypoint_objects[10] = 0;
	waypoint_objects[11] = 0;
	if (d3_CameraAnimating != 0) {
		return 0;
	}
	{
		int dst;
		int len;

		len = sizeof(keyframes);
		dst = (int) keyframes;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (len);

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
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, len         ; ebx = byte count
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
	{
		int len;
		int dst;

		len = sizeof(animation_flags);
		dst = (int) &animation_flags;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (len);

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
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, len         ; ebx = byte count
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
		/* clang-format on */
#endif
	}
	animation_flags.a = 1;
	animation_flags.b = 1;
	animation_flags.e = 1;
	animation_flags.c = 1;

	va_start(waypoint_args, count);
	for (waypoint_index = 0; waypoint_index < count; waypoint_index++) {
		script_waypoint_name = va_arg(waypoint_args, char*);
		strcpy(waypoint_name, script_waypoint_name);
		if (waypoint_name[0] != 0) {
			found_object = (char*) d3_FindSceneObject(0, 0x160, 0, waypoint_name);
			waypoint_objects[resolved_waypoint_count] = found_object;
			if (found_object == 0) {
				return 0;
			}
			resolved_waypoint_count++;
		}
	}
	va_end(waypoint_args);

	count = duration / resolved_waypoint_count;
	active_camera = (float*) d3_ActiveCamera;
	keyframes[0].rot[0] = 0.0f;
	keyframes[0].rot[1] = 0.0f;
	keyframes[0].rot[2] = 0.0f;
	keyframes[0].pos[0] = 0.0f;
	keyframes[0].pos[1] = 0.0f;
	keyframes[0].pos[2] = 0.0f;
	keyframe_index = 1;
	keyframes[0].type = count;
	for (waypoint_index = 0; waypoint_index < resolved_waypoint_count; waypoint_index++) {
		waypoint_object = waypoint_objects[waypoint_index];
		if (waypoint_object == 0) {
			continue;
		}
		if (WAYPOINT_MARKER(waypoint_object) != 0) {
			keyframes[keyframe_index].pos[0] = *(float*) (waypoint_object + 0x5c);
			keyframes[keyframe_index].pos[1] = *(float*) (waypoint_object + 0x60);
			keyframes[keyframe_index].pos[2] = *(float*) (waypoint_object + 0x64);
			keyframes[keyframe_index].rot[0] = *(float*) (waypoint_object + 0x90);
			keyframes[keyframe_index].rot[1] = *(float*) (waypoint_object + 0x94);
			keyframes[keyframe_index].rot[2] = *(float*) (waypoint_object + 0x98);
			keyframes[keyframe_index].pos[0] -= active_camera[0x13];
			keyframes[keyframe_index].pos[1] -= active_camera[0x14];
			keyframes[keyframe_index].pos[2] -= active_camera[0x15];
			keyframes[keyframe_index].rot[0] -= active_camera[0x21];
			keyframes[keyframe_index].rot[1] -= active_camera[0x22];
			keyframes[keyframe_index].rot[2] -= active_camera[0x23];
		}
		keyframes[keyframe_index - 1].type = count;
		keyframe_index++;
	}
	keyframes[keyframe_index].type = 0;
	d3_ActiveCameraAnimation = ((
		int (*)(char*, Flags4cf450, int, void*)
	) d3_CreateObjectAnimation)((char*) active_camera, animation_flags, resolved_waypoint_count + 1, keyframes);
	d3_CameraAnimating = 1;
	return 1;
}

/* Builds an animation that takes object through the waypoints, duration ticks in all. */
/* ADDRESS: GOLDTL 0x00414fb0 */
/* ADDRESS: GOLD 0x00413960 */
/* ADDRESS: GOLDDETL 0x00413560 */
/* ADDRESS: GOLDDE 0x00413960 */
int d3_CreateFlightAnimation(int* object, int duration, int count, void** waypoints)
{
	D3_FLIGHT_KEYFRAME frames[64];
	D3_OBJ_ANIM_FLAGS options;
	int stepTicks;
	int i;
	int used;
	int filled;
	D3_FLIGHT_KEYFRAME* frame;
	char* waypoint;
	char* obj;

	obj = (char*) object;
	{
		int n;
		char* dst;
		n = (int) (sizeof(frames));
		dst = (char*) frames;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) n;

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
		/* clang-format on */
#endif
	}
	{
		int n;
		char* dst;
		n = (int) (sizeof(options));
		dst = (char*) (&options);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) n;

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
		/* clang-format on */
#endif
	}
	options.bit_1_2 = 1;
	options.bit_1_4 = 1;
	options.bit_8_1 = 1;
	options.bit_1_3 = 1;
	stepTicks = duration / count;
	frames[0].duration = stepTicks;
	frames[0].rotation[0] = 0.0f;
	frames[0].rotation[1] = 0.0f;
	frames[0].rotation[2] = 0.0f;
	frames[0].position[0] = 0.0f;
	frames[0].position[1] = 0.0f;
	frames[0].position[2] = 0.0f;
	i = 0;
	used = 1;
	filled = 1;
	frame = &frames[1];
	for (; i < count; i++) {
		waypoint = waypoints[i];
		if (waypoint != 0) {
			d3_TransformPoint(waypoint, (float*) (waypoint + 0x4c), frame->position);
			/* A null waypoint leaves the output frame where it is. The test for a
			 * step and for room in frames is inferred: equal arms leave no compare
			 * behind, but the native registers need the step read first, then the
			 * counter. Its constants are not known. */
			/* NOLINTNEXTLINE(bugprone-branch-clone): both arms count the frame. */
			if (stepTicks > 0 && used < 64) {
				used = filled = used + 1;
			}
			else {
				used = filled = used + 1;
			}
			frame[-1].duration = stepTicks;
			frame->rotation[0] -= *(float*) (obj + 0x84);
			frame->rotation[1] -= *(float*) (obj + 0x88);
			frame->rotation[2] -= *(float*) (obj + 0x8c);
			frame->position[0] -= *(float*) (obj + 0x4c);
			frame->position[1] -= *(float*) (obj + 0x50);
			frame->position[2] -= *(float*) (obj + 0x54);
			frame++;
		}
	}
	frames[filled].duration = 0;
	return d3_CreateObjectAnimation(obj, options, count + 1, (D3_OBJ_ANIM_FRAME*) frames);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00415150 */
int d3_GetObjectTransform(char* this_, char* firstOut, char* secondOut)
{
	char* p;

	p = *(char**) (this_ + 0x1EC);
	if (p != 0 && *(int*) (p + 0x484) != 0) {
		p += 0x41C;
		d3_GetAnimFrameOffset(this_, p, *(int*) p, (int) firstOut, (float*) secondOut);
		return 1;
	}
	*(int*) firstOut = *(int*) (this_ + 0x4C);
	*(int*) (firstOut + 4) = *(int*) (this_ + 0x50);
	*(int*) (firstOut + 8) = *(int*) (this_ + 0x54);
	*(int*) secondOut = *(int*) (this_ + 0x84);
	*(int*) (secondOut + 4) = *(int*) (this_ + 0x88);
	*(int*) (secondOut + 8) = *(int*) (this_ + 0x8C);
	return 1;
}

/* Samples a model's current animation blend: interpolated position and the
 * combined rotation angles. */
/* ADDRESS: GOLDTL 0x004151d0 */
int d3_SampleAnimationBlend(char* obj, float* pos, float* rot)
{
	int* blend;
	float rot0[3];
	float rot1[3];
	float pos0[4];
	float pos1[4];
	float m1[16];
	float m0[16];
	float m[16];

	if (*(char**) (obj + 0x1ec) == 0 || *(int*) (*(char**) (obj + 0x1ec) + 0x484) == 0) {
		pos[0] = 0.0f;
		pos[1] = 0.0f;
		pos[2] = 0.0f;
		rot[0] = 0.0f;
		rot[1] = 0.0f;
		rot[2] = 0.0f;
		return 1;
	}
	blend = (int*) (*(char**) (obj + 0x1ec) + 0x41c);
	d3_ReadAnimFramePose(obj, blend, blend[0], pos0, rot0);
	d3_ReadAnimFramePose(obj, blend, blend[1], pos1, rot1);
	d3_LerpVec3(pos0, pos1, (float) blend[2] / *(int*) (*(char**) (blend[0x1a] + 0x15c) + blend[0] * 0xc0 + 4), pos);
	d3_BuildEulerRotationMatrix(rot0, m0);
	d3_BuildEulerRotationMatrix(rot1, m1);
	D3DXMatrixMultiply(m, m0, m1);
	d3_MatrixToEulerAngles(m, rot);
	return 1;
}

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_InflateObject ((int (*)(void*)) d3_InflateObject)
#endif
/* ADDRESS: GOLDDE 0x00413b00 */
void d3_InflateObjectTree(void* a)
{
	char* p;
	d3_InflateObject(a);
	p = *(char**) ((char*) a + 0x1fc);
	while (p != 0) {
		d3_InflateObjectTree(p);
		p = *(char**) (p + 0x1f0);
	}
}
#if defined(REBREW_GOLD)
#undef d3_InflateObject
#endif

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00415300 */
void d3_InflateObjectTree(void)
{
}

#endif
/* ADDRESS: GOLD 0x00413b30 */
/* ADDRESS: GOLDTL 0x00415310 */
/* ADDRESS: GOLDDETL 0x00413710 */
/* ADDRESS: GOLDDE 0x00413b30 */
int* d3_CreateRain(int count)
{
	D3_RAIN* rain;
	D3_WEATHER_POINT* drop;
	int capacity;
	int i;
	double value;

	rain = m_alloc(sizeof(D3_RAIN), "d3t:RainInfo");
	i = 0;
	if (rain == 0) {
		return 0;
	}
	rain->count = count;
	rain->capacity = count;
	rain->count_start = count;
	rain->count_end = count;
	rain->wind_x_start = 1.0f;
	rain->wind_z_start = 0.0f;
	rain->wind_x = 1.0f;
	rain->wind_z = 0.0f;
	rain->wind_x_end = 1.0f;
	rain->wind_z_end = 0.0f;
	rain->tick = gm_GameTicks;
	rain->count_start_tick = gm_GameTicks;
	rain->count_end_tick = gm_GameTicks;
	rain->wind_start_tick = gm_GameTicks;
	rain->wind_end_tick = gm_GameTicks;
	if (d3_ActiveCamera != 0) {
		rain->x = *(float*) (d3_ActiveCamera + 0x84);
		rain->y = *(float*) (d3_ActiveCamera + 0x88);
		rain->z = *(float*) (d3_ActiveCamera + 0x8c);
		rain->px = *(float*) (d3_ActiveCamera + 0x4c);
		rain->py = *(float*) (d3_ActiveCamera + 0x50);
		rain->pz = *(float*) (d3_ActiveCamera + 0x54);
	}
	capacity = count;
	if (capacity < 1) {
		capacity = 1;
	}
	if ((rain->drops = m_alloc(capacity * sizeof(D3_WEATHER_POINT), "d3t:RainDropList")) == 0) {
		m_FreeTracked(rain);
		return 0;
	}
	drop = rain->drops;
	while (i < rain->count) {
		value = rand() * 3.0518509447574615e-5f - 0.5f;
		drop->x = value + value;
		value = rand() * 3.0518509447574615e-5f - 0.5f;
		drop->y = value + value;
		value = rand() * 3.0518509447574615e-5f - 0.5f;
		drop->z = value + value;
		drop->size = rand() * 7.629627361893654e-6f + 0.25f;
		drop->wind = rand() * 1.5259255405908334e-6f + 0.25f;
		drop->fall = rand() * 1.5259255405908334e-6f + 0.25f;
		drop++;
		i++;
	}
	return (int*) rain;
}

/* ADDRESS: GOLD 0x00413d00 */
/* ADDRESS: GOLDTL 0x004154e0 */
/* ADDRESS: GOLDDETL 0x004138e0 */
/* ADDRESS: GOLDDE 0x00413d00 */
void d3_DestroyRain(D3_RAIN* rain)
{
	if (rain == 0) {
		return;
	}
	if (rain->drops != 0) {
		m_FreeTracked(rain->drops);
		rain->drops = 0;
	}
	m_FreeTracked(rain);
}

/* ADDRESS: GOLD 0x00413d30 */
/* ADDRESS: GOLDTL 0x00415510 */
/* ADDRESS: GOLDDETL 0x00413910 */
/* ADDRESS: GOLDDE 0x00413d30 */
void d3_SetRainEffectOptions(D3_RAIN* effect, int optionCount, ...)
{
	D3_WEATHER_POINT* drop;
	D3_WEATHER_POINT* resizedDrops;
	va_list args;
	int optionIndex;
	int k;

	optionIndex = 0;
	if (optionCount <= 0) {
		return;
	}
	va_start(args, optionCount);
	do {
		int optionMode;

		optionMode = va_arg(args, int);
		if (optionMode >= 0) {
			if (optionMode > 1) {
				if (optionMode == D3_WEATHER_FADE_WIND) {
					effect->wind_x_end = (float) va_arg(args, int) * 0.001f;
					effect->wind_x_start = effect->wind_x;
					effect->wind_z_start = effect->wind_z;
					effect->wind_z_end = (float) va_arg(args, int) * 0.001f;
					effect->wind_start_tick = effect->tick;
					effect->wind_end_tick = va_arg(args, int) + effect->tick;
				}
			}
			else {
				if (va_arg(args, int) >= effect->capacity) {
					k = *((int*) args - 1) + 100;
					resizedDrops = m_alloc(k * sizeof(D3_WEATHER_POINT), "d3t:RainDropList");
					if (resizedDrops == 0) {
						va_end(args);
						return;
					}
					memcpy(resizedDrops, effect->drops, effect->capacity * sizeof(D3_WEATHER_POINT));
					m_FreeTracked(effect->drops);
					effect->drops = resizedDrops;
					effect->capacity = k;
					drop = (D3_WEATHER_POINT*) ((char*) effect->drops + effect->count * sizeof(D3_WEATHER_POINT));
					if (effect->count < k) {
						k -= effect->count;
						do {
							drop->x = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->y = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->z = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->size = (float) rand() * 7.629627e-06f + 0.25f;
							drop->wind = (float) rand() * 1.5259255e-06f + 0.25f;
							drop->fall = (float) rand() * 1.5259255e-06f + 0.25f;
							drop++;
						} while (--k);
					}
				}
				if (optionMode == D3_WEATHER_SET_COUNT) {
					effect->count = *((int*) args - 1);
				}
				else {
					effect->count_start = effect->count;
					effect->count_end = *((int*) args - 1);
					effect->count_start_tick = effect->tick;
					effect->count_end_tick = va_arg(args, int) + effect->tick;
				}
			}
		}
		optionIndex++;
	} while (optionIndex < optionCount);
	va_end(args);
}

/* Advances the camera anchor, then integrates the wind drift of every rain
   drop and rebuilds the screen positions. Out-of-range drops are logged and reset. */
/* ADDRESS: GOLD 0x00413f30 */
/* ADDRESS: GOLDTL 0x00415710 */
/* ADDRESS: GOLDDETL 0x00413b10 */
/* ADDRESS: GOLDDE 0x00413f30 */
void d3_UpdateRain(D3_RAIN* rain, float dt)
{
	float* m;
	D3_WEATHER_POINT* s;
	D3_WEATHER_POINT* d;
	VEC4 in;
	VEC4 b;
	float out[16];
	VEC4 u;
	VEC4 t;
	VEC4 w;
	VEC4 transform;
	int iw;
	int ih;
	float d0;
	float d1;
	float d2;
	float wind_x;
	float wind_z;
	float hw;
	float hh;
	float half;
	float cx;
	float cy;
	float num;
	float sv;
	float f;
	float f2;
	float x;
	float* drop_x;
	int i;
	char msg0[0x80];
	char msg1[0x80];
	char msg2[0x80];

	in.x = rain->x - *(float*) (d3_ActiveCamera + 0x84);
	in.y = rain->y - *(float*) (d3_ActiveCamera + 0x88);
	in.z = rain->z - *(float*) (d3_ActiveCamera + 0x8c);
	d3_BuildEulerRotationMatrix(&in.x, out);
	b.x = out[0] * 0.0f + out[4] * 0.0f + out[8] * 2.5f;
	b.y = out[1] * 0.0f + out[5] * 0.0f + out[9] * 2.5f;
	rain->x = *(float*) (d3_ActiveCamera + 0x84);
	rain->y = *(float*) (d3_ActiveCamera + 0x88);
	rain->z = *(float*) (d3_ActiveCamera + 0x8c);
	d0 = rain->px - *(float*) (d3_ActiveCamera + 0x4c);
	d1 = rain->py - *(float*) (d3_ActiveCamera + 0x50);
	d2 = rain->pz - *(float*) (d3_ActiveCamera + 0x54);
	m = (float*) (d3_ActiveCamera + 0x18c);
	transform.x = d0 * m[0] + d1 * m[4] + d2 * m[8];
	transform.y = d0 * m[1] + d1 * m[5] + d2 * m[9];
	transform.z = d0 * m[2] + d1 * m[6] + d2 * m[10];
	transform.x *= 0.0025f;
	transform.y *= 0.0025f;
	transform.z *= 0.0025f;
	rain->px = *(float*) (d3_ActiveCamera + 0x4c);
	rain->py = *(float*) (d3_ActiveCamera + 0x50);
	rain->pz = *(float*) (d3_ActiveCamera + 0x54);
	wind_x = rain->wind_x;
	wind_z = rain->wind_z;
	m = (float*) (d3_ActiveCamera + 0x18c);
	t.x = wind_x * m[0] + wind_z * m[8] + m[4] * 0.0f;
	t.y = wind_x * m[1] + wind_z * m[9] + m[5] * 0.0f;
	t.z = wind_x * m[2] + wind_z * m[10] + m[6] * 0.0f;
	u.x = (m[0] + m[8]) * 0.0f - m[4] * 0.75f;
	u.y = (m[1] + m[9]) * 0.0f - m[5] * 0.75f;
	u.z = (m[2] + m[10]) * 0.0f - m[6] * 0.75f;
	iw = (d3_ViewportRect[2] - d3_ViewportRect[0]) >> 1;
	ih = (d3_ViewportRect[3] - d3_ViewportRect[1]) >> 1;
	hw = (float) iw;
	hh = (float) ih;
	half = (hw > hh) ? hw : hh;
	cx = (float) d3_ViewportRect[0] + hw;
	cy = (float) d3_ViewportRect[1] + hh;
	s = rain->drops;
	drop_x = &s->x;
	for (i = 0; i < rain->count; drop_x += 10, i++) {
		d = (D3_WEATHER_POINT*) drop_x;
		w.x = t.x * d->wind + u.x * d->fall;
		x = w.x * dt + *drop_x + transform.x + b.x;
		*drop_x = x;
		if (x < -1000.0 || x > 1000.0) {
			sprintf(msg1, "Drop %li: X is %f", (long) i, (double) x);
			sprintf(msg1, "    Rain->WindX: %f    Rain->WindZ: %f", (double) rain->wind_x, (double) rain->wind_z);
			*drop_x = 0;
		}
		while (*drop_x < -1.0) {
			*drop_x += 2.0;
		}
		while (*drop_x >= 1.0) {
			*drop_x -= 2.0;
		}
		w.y = t.y * d->wind + u.y * d->fall;
		d->y = (w.y * dt + transform.y + b.y) + d->y;
		if (d->y < -1000.0 || d->y > 1000.0) {
			sprintf(msg0, "Drop %li: Y is %f", (long) i, (double) d->y);
			sprintf(msg0, "    Rain->WindX: %f    Rain->WindZ: %f", (double) rain->wind_x, (double) rain->wind_z);
			d->y = 0;
		}
		while (d->y < -1.0) {
			d->y += 2.0;
		}
		while (d->y >= 1.0) {
			d->y -= 2.0;
		}
		w.z = t.z * d->wind + u.z * d->fall;
		d->z += w.z * dt + transform.z * 2.0f;
		if (d->z < -1000.0 || d->z > 1000.0) {
			sprintf(msg2, "Drop %li: Z is %f", (long) i, (double) d->z);
			sprintf(msg2, "    Rain->WindX: %f    Rain->WindZ: %f", (double) rain->wind_x, (double) rain->wind_z);
			d->z = 0;
		}
		while (d->z < -1.0) {
			d->z += 2.0;
		}
		while (d->z >= 1.0) {
			d->z -= 2.0;
		}
		num = ((float) rain->count * 0.5f + half * 0.33333334f) * 3.0f;
		f = num / (d->z * 2.0f + 3.0f);
		d->x0 = f * *drop_x + cx;
		d->y0 = cy - f * d->y;
		w.x = (w.x) * (d->size);
		w.y = (w.y) * (d->size);
		w.z = (w.z) * (d->size);
		sv = w.z + d->z;
		f2 = num / (sv * 2.0f + 3.0f);
		d->x1 = (w.x + *drop_x) * f2 + cx;
		d->y1 = cy - (w.y + d->y) * f2;
	}
}

/* ADDRESS: GOLD 0x00414590 */
/* ADDRESS: GOLDTL 0x00415d70 */
/* ADDRESS: GOLDDETL 0x00414170 */
/* ADDRESS: GOLDDE 0x00414590 */
void d3_RenderRainLines(D3_RAIN* l)
{
	int span;
	int rem;
	float dt;
#ifdef REBREW_GOLD
	D3_TL_VERTEX buf[128];
#else
	RAIN_VERTEX* buf;
#endif
	unsigned int color;
	int c1;
	int c2;
	float z;
	D3_WEATHER_POINT* s;
	int i;
	int k;
	int n;
	float fade;
#ifdef REBREW_GOLD
	float left;
	float right;
	float top;
	float bottom;
#endif

#ifdef REBREW_GOLD
	if (l == 0) {
#else
	if (l == 0 || d3_RainVertexBuffer == 0) {
#endif
		return;
	}
	if (l->count_start_tick != l->count_end_tick) {
		if ((unsigned int) gm_GameTicks >= l->count_end_tick) {
			l->count = l->count_end;
		}
		else {
			span = l->count_end_tick - l->count_start_tick;
			rem = l->count_end_tick - (unsigned int) gm_GameTicks;
			l->count = (span - rem) * l->count_end / span + l->count_start * rem / span;
		}
	}
	if (l->wind_start_tick != l->wind_end_tick) {
		if ((unsigned int) gm_GameTicks >= l->wind_end_tick) {
			l->wind_x = l->wind_x_end;
			l->wind_z = l->wind_z_end;
		}
		else {
			span = l->wind_end_tick - l->wind_start_tick;
			rem = l->wind_end_tick - (unsigned int) gm_GameTicks;
			l->wind_x = rem * l->wind_x_start / span + (span - rem) * l->wind_x_end / span;
			l->wind_z = rem * l->wind_z_start / span + (span - rem) * l->wind_z_end / span;
		}
	}
	dt = ((unsigned int) gm_GameTicks - l->tick) * 0.1f;
	l->tick = gm_GameTicks;
	if (l->count == 0) {
		return;
	}
	d3_UpdateRain(l, dt);
#ifdef REBREW_GOLD
	d3d_BeginScene(0, 0, 1);
	d3d_SetBlendAndAlphaState(1, 0, 0);
	n = l->count;
	fade = 1.0f - n * 0.0005f;
	c1 = (128.0f * fade);
	c2 = (fade * 96.0f);
	color = ((((c2 | 0xffff8000) << 8) | c1) << 8) | c1;
	k = 0;
	s = l->drops;
	for (i = 0; i < l->count; s++, i++) {
		left = (float) d3_ViewportRect[0];
		if (s->x0 >= left) {
			right = (float) d3_ViewportRect[2];
			if (s->x0 < right && s->x1 >= left && s->x1 < right) {
				top = (float) d3_ViewportRect[1];
				if (s->y0 >= top) {
					bottom = (float) d3_ViewportRect[3];
					if (s->y0 < bottom && s->y1 >= top && s->y1 < bottom) {
						z = (1.0f - s->z) * 0.025f;
						buf[k].x = s->x0;
						buf[k].y = s->y0;
						buf[k].z = z;
						buf[k].rhw = 1.0f;
						buf[k].u = 0.0f;
						buf[k].v = 0.0f;
						buf[k].color = color;
						buf[k].specular = 0;
						k++;
						buf[k].x = s->x1;
						buf[k].y = s->y1;
						buf[k].z = z;
						buf[k].rhw = 1.0f;
						buf[k].u = 0.0f;
						buf[k].v = 0.0f;
						buf[k].color = color;
						buf[k].specular = 0;
						k++;
					}
				}
			}
		}
		if (k >= 0x80) {
			d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 2, 0x1c4, buf, k, 0x1c);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0x927,
					"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_LINELIST, D3DFVF_TLVERTEX, VertBuff, n, "
					"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
				);
			}
			k = 0;
		}
	}
	if (k != 0) {
		d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 2, 0x1c4, buf, k, 0x1c);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0x92c,
				"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_LINELIST, D3DFVF_TLVERTEX, VertBuff, n, "
				"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
			);
		}
	}
	d3d_EndScene();
#else
	d3_BeginScenePass(0, 0, 0);
	d3_SetRenderMaterialState(0x80, 0, 0, 0, 0);
	D3D_DEVICE->vtbl->SetVertexShader(D3D_DEVICE, 0x44);
	D3D_DEVICE->vtbl->SetStreamSource(D3D_DEVICE, 0, RAIN_BUFFER, 0x14);
	n = l->count;
	fade = 1.0f - n * 0.0005f;
	c1 = (128.0f * fade);
	c2 = (fade * 96.0f);
	color = 0x80000000 | ((c2 & 0xff) << 16) | ((c1 & 0xff) << 8) | (c1 & 0xff);
	k = 0;
	s = l->drops;
	for (i = 0; i < l->count; s++, i++) {
		if (k == 0) {
			RAIN_BUFFER->vtbl->Lock(RAIN_BUFFER, 0, 0, (void**) &buf, 0x2000);
		}
		z = (1.0f - s->z) * 0.025f;
		buf[k].x = s->x0;
		buf[k].y = s->y0;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].color = color;
		k++;
		buf[k].x = s->x1;
		buf[k].y = s->y1;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].color = color;
		k++;
		if (k >= 0x80) {
			RAIN_BUFFER->vtbl->Unlock(RAIN_BUFFER);
			D3D_DEVICE->vtbl->DrawPrimitive(D3D_DEVICE, 2, 0, k / 2);
			k = 0;
		}
	}
	if (k != 0) {
		RAIN_BUFFER->vtbl->Unlock(RAIN_BUFFER);
		D3D_DEVICE->vtbl->DrawPrimitive(D3D_DEVICE, 2, 0, k / 2);
	}
	d3_EndScenePass();
#endif
}

/* ADDRESS: GOLD 0x004148f0 */
/* ADDRESS: GOLDTL 0x00416060 */
/* ADDRESS: GOLDDETL 0x00414460 */
/* ADDRESS: GOLDDE 0x004148f0 */
int* d3_CreateSnowEffect(int count)
{
	D3_SNOW* s;
	D3_WEATHER_POINT* f;
	int i;
	int n;
	D3_STYLE flags;
	char* fill;

	s = m_alloc(sizeof(D3_SNOW), "d3t:SnowInfo");
	i = 0;
	if (s == 0) {
		return 0;
	}
	s->count = count;
	s->capacity = count;
	s->count_start = count;
	s->count_end = count;
	s->f_10 = 5;
	s->f_14[0] = 0;
	s->f_14[1] = 0;
	s->f_14[2] = 0;
	s->f_14[3] = 0;
	s->f_14[4] = 0;
	s->f_14[5] = 0;
	s->f_14[6] = 0;
	s->f_14[7] = 0;
	s->f_14[8] = 0;
	s->limit = 0.0f;
	s->f_58 = -1;
	s->wind_x_start = 1.0f;
	s->wind_z_start = 0.0f;
	s->wind_x = 1.0f;
	s->wind_z = 0.0f;
	s->wind_x_end = 1.0f;
	s->wind_z_end = 0.0f;
	s->tick = gm_GameTicks;
	s->count_start_tick = gm_GameTicks;
	s->count_end_tick = gm_GameTicks;
	s->wind_start_tick = gm_GameTicks;
	s->wind_end_tick = gm_GameTicks;
	if (d3_ActiveCamera != 0) {
		s->x = *(float*) (d3_ActiveCamera + 0x84);
		s->y = *(float*) (d3_ActiveCamera + 0x88);
		s->z = *(float*) (d3_ActiveCamera + 0x8c);
		s->px = *(float*) (d3_ActiveCamera + 0x4c);
		s->py = *(float*) (d3_ActiveCamera + 0x50);
		s->pz = *(float*) (d3_ActiveCamera + 0x54);
	}
	if (count < 1) {
		count = 1;
	}
	s->flakes = m_alloc(count * sizeof(D3_WEATHER_POINT), "d3t:SnowFlakeList");
	if (s->flakes == 0) {
		m_FreeTracked(s);
		return 0;
	}
	f = s->flakes;
	for (; i < s->count; i++) {
		count = rand();
		f->x = ((float) count * (1.0f / 32767.0f) - 0.5f) * 2.0f;
		count = rand();
		f->y = ((float) count * (1.0f / 32767.0f) - 0.5f) * 2.0f;
		count = rand();
		f->z = ((float) count * (1.0f / 32767.0f) - 0.5f) * 2.0f;
		count = rand();
		f->size = (float) count * (0.5f / 32767.0f) + 0.75f;
		count = rand();
		f->wind = (float) count * (0.01f / 32767.0f) + 0.025f;
		count = rand();
		f->fall = (float) count * (0.01f / 32767.0f) + 0.025f;
		f++;
	}
	n = 4;
	fill = (char*) &flags;
	/* Block-fill prelude recorded C probes did not emit (archived docs/codegen-walls.md 6b). */
#ifdef NOASM
	{
		char* fill_dst_ = fill;
		int fill_len_ = n;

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
	/* clang-format off */
	__asm {
		mov edi, fill        ; edi = destination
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
	/* clang-format on */
#endif
	flags.bytes.c |= 2;
	s->texture = (int) d3_LoadOrReuseTexture("Schneeflocke", flags.value, 0, 0);
	if (s->texture != 0) {
#if defined(REBREW_GOLD)
		d3_LoadTextureSurface((SCENE_RESOURCE*) s->texture, 0);
#else
		d3_LoadTextureSurface(s->texture);
#endif
	}
	return (int*) s;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00414b50 */
/* ADDRESS: GOLDDE 0x00414b50 */
void d3_DestroySnowEffect(D3_SNOW* snow)
{
	unsigned char* p;
	unsigned char* fp;
	int i;
	int ck;

	i = 0;
	if (snow == 0) {
		return;
	}
	d3_ReleaseTexture((SCENE_RESOURCE*) snow->texture);
	if (snow->flakes != 0) {
		m_FreeTracked(snow->flakes);
		snow->flakes = 0;
	}
	p = (unsigned char*) d3_TextureBank;
	for (; i < d3_TextureBankCount; i++) {
		if (*(int*) (p + 0x40) > 0) {
			if (strnicmp("DC_", (char*) p, 3) == 0 && (p[0x68] & 2) == 0) {
				if (d3d_UsedTexFormat.fourcc == 0 && p[0x7d] > 8) {
					ck = 1;
				}
				else {
					ck = 0;
				}
				if (!d3_SetTextureColorKey((SCENE_RESOURCE*) p, ck)) {
					d3_ReloadTexture((char*) p);
				}
				*(int*) (p + 0x58) = 0;
			}
		}
		p += 0x80;
	}
	d3_ResetFloorTileCache();
	i = 0;
	fp = g_fd7c4c;
	do {
		if (i != d3_CurrentContextIndex && *(int*) (fp - 0x2c) != 0 && *(void**) fp != 0) {
			d3_ReloadFloorTextureMipmaps(*(char**) fp);
		}
		fp += 0x3e0;
		i++;
	} while ((int) fp < ((int) d3_AnimListSentinel + 0xc));
	if (d3_CurrentFloor != 0) {
		d3_ReloadFloorTextureMipmaps((char*) d3_CurrentFloor);
	}
	m_FreeTracked(snow);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004162c0 */
/* ADDRESS: GOLDDETL 0x004146c0 */
void d3_DestroySnowEffect(D3_SNOW* snow)
{
	if (snow == 0) {
		return;
	}
	d3_ReleaseTexture(snow->texture);
	if (snow->flakes != 0) {
		m_FreeTracked(snow->flakes);
		snow->flakes = 0;
	}
	m_FreeTracked(snow);
}

#endif
#define MAX(a, b) ((a) > (b) ? (a) : (b))
/* ADDRESS: GOLD 0x00414c60 */
/* ADDRESS: GOLDTL 0x00416300 */
/* ADDRESS: GOLDDETL 0x00414700 */
/* ADDRESS: GOLDDE 0x00414c60 */
void d3_SetSnowEffectOptions(D3_SNOW* effect, int optionCount, ...)
{
	D3_WEATHER_POINT* flake;
	D3_WEATHER_POINT* resizedFlakes;
	int* optionCursor;
	int optionIndex;
	int k;
	int remaining;

	optionIndex = 0;
	if (optionCount <= 0) {
		return;
	}
	optionCursor = &optionCount;
	do {
		int optionMode;

		optionMode = *++optionCursor;
		switch (optionMode) {
		case D3_WEATHER_SET_COUNT:
		case D3_WEATHER_FADE_COUNT:
			if (*++optionCursor >= effect->capacity) {
				k = *optionCursor + 100;
				resizedFlakes = m_alloc(k * sizeof(D3_WEATHER_POINT), "d3t:SnowFlakeList");
				if (resizedFlakes == 0) {
					return;
				}
				memcpy(resizedFlakes, effect->flakes, effect->capacity * sizeof(D3_WEATHER_POINT));
				m_FreeTracked(effect->flakes);
				effect->flakes = resizedFlakes;
				effect->capacity = k;
				flake = (D3_WEATHER_POINT*) ((char*) resizedFlakes + effect->count * sizeof(D3_WEATHER_POINT));
				if (effect->count < k) {
					k -= effect->count;
					remaining = k;
					do {
						flake->x = ((float) rand() * 3.051851e-5f - 0.5f) * 2.0f;
						flake->y = ((float) rand() * 3.051851e-5f - 0.5f) * 2.0f;
						flake->z = ((float) rand() * 3.051851e-5f - 0.5f) * 2.0f;
						flake->size = (float) rand() * 1.5259255e-5f + 0.75f;
						flake->wind = (float) rand() * 3.051851e-7f + 0.025f;
						flake->fall = (float) rand() * 3.051851e-7f + 0.025f;
						flake++;
					} while (--remaining);
				}
			}
			if (optionMode == D3_WEATHER_SET_COUNT) {
				effect->count = *optionCursor;
			}
			else {
				effect->count_start = effect->count;
				effect->count_end = *optionCursor;
				effect->count_start_tick = effect->tick;
				effect->count_end_tick = *++optionCursor + effect->tick;
			}
			break;
		case D3_WEATHER_FADE_WIND:
			effect->wind_x_end = (float) *++optionCursor * 0.001f;
			effect->wind_x_start = effect->wind_x;
			effect->wind_z_start = effect->wind_z;
			effect->wind_z_end = (float) *++optionCursor * 0.001f;
			effect->wind_start_tick = effect->tick;
			effect->wind_end_tick = *++optionCursor + effect->tick;
			break;
		case D3_WEATHER_RAISE_LIMIT:
			optionMode = *++optionCursor;
			effect->limit = MAX(effect->limit, (float) optionMode * 2500.0f);
			break;
		}
		optionIndex++;
	} while (optionIndex < optionCount);
}
#undef MAX

#if defined(REBREW_GOLD)
static const float flt_1 = 1.0f;

#endif
/* Rotates the camera position into the view matrix, then rebuilds the screen
 * position and the two extrusion points of every record (stride 0x28) in the
 * emitter's track list. */
/* ADDRESS: GOLD 0x00414ea0 */
/* ADDRESS: GOLDTL 0x00416540 */
/* ADDRESS: GOLDDETL 0x00414940 */
/* ADDRESS: GOLDDE 0x00414ea0 */
void d3_UpdateSnowFlakes(D3_SNOW* self, float dt)
{
	float in[4];
	float dv0;
	float dv1;
	float dv2;
	float v[4];
	float x0;
	int iw;
	int ih;
	float out[16];
	char* cam2;
	float* r;
	float move[4];
	float t[4];
	float u[4];
	float b[4];
	float hw;
	float hh;
	float half;
	float cx;
	float cy;
	float s;
	float w;
	float s7;
	int i;

	in[0] = self->x - *(float*) (d3_ActiveCamera + 0x84);
	in[1] = self->y - *(float*) (d3_ActiveCamera + 0x88);
	in[2] = self->z - *(float*) (d3_ActiveCamera + 0x8c);
	d3_BuildEulerRotationMatrix(in, out);
	v[0] = 0.0f;
	v[1] = 0.0f;
	v[2] = 1.9f;
	b[0] = v[0] * out[0] + v[1] * out[4] + v[2] * out[8];
	self->x = *(float*) (d3_ActiveCamera + 0x84);
	self->y = *(float*) (d3_ActiveCamera + 0x88);
	self->z = *(float*) (d3_ActiveCamera + 0x8c);
	b[1] = v[0] * out[1] + v[1] * out[5] + v[2] * out[9];
	dv0 = self->px - *(float*) (d3_ActiveCamera + 0x4c);
	dv1 = self->py - *(float*) (d3_ActiveCamera + 0x50);
	dv2 = self->pz - *(float*) (d3_ActiveCamera + 0x54);
	move[0] = *(float*) (d3_ActiveCamera + 0x1ac) * dv2 + *(float*) (d3_ActiveCamera + 0x19c) * dv1 +
			  *(float*) (d3_ActiveCamera + 0x18c) * dv0;
	move[1] = *(float*) (d3_ActiveCamera + 0x1b0) * dv2 + *(float*) (d3_ActiveCamera + 0x1a0) * dv1 +
			  *(float*) (d3_ActiveCamera + 0x190) * dv0;
	move[2] = *(float*) (d3_ActiveCamera + 0x1b4) * dv2 + *(float*) (d3_ActiveCamera + 0x1a4) * dv1 +
			  *(float*) (d3_ActiveCamera + 0x194) * dv0;
	s = 0.0025f;
	move[0] *= s;
	move[1] *= s;
	move[2] *= s;
	*(int*) &self->px = *(int*) (d3_ActiveCamera + 0x4c);
	*(int*) &self->py = *(int*) (d3_ActiveCamera + 0x50);
	*(int*) &self->pz = *(int*) (d3_ActiveCamera + 0x54);
	cam2 = d3_ActiveCamera;
#define d3_ActiveCamera cam2
	dv0 = self->wind_x;
	dv1 = self->wind_z;
	v[0] = dv0;
	v[1] = 0.0f;
	v[2] = dv1;
	iw = ((d3_ViewportRight - d3_ViewportLeft) >> 1);
	ih = ((d3_ViewportBottom - d3_ViewportTop) >> 1);
	t[0] = v[0] * *(float*) (d3_ActiveCamera + 0x18c) + v[1] * *(float*) (d3_ActiveCamera + 0x19c) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1ac);
	t[1] = v[0] * *(float*) (d3_ActiveCamera + 0x190) + v[1] * *(float*) (d3_ActiveCamera + 0x1a0) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b0);
	t[2] = v[0] * *(float*) (d3_ActiveCamera + 0x194) + v[1] * *(float*) (d3_ActiveCamera + 0x1a4) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b4);
	v[0] = 0.0f;
	v[1] = -1.0f;
	v[2] = 0.0f;
	u[0] = v[0] * *(float*) (d3_ActiveCamera + 0x18c) + v[1] * *(float*) (d3_ActiveCamera + 0x19c) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1ac);
	u[1] = v[0] * *(float*) (d3_ActiveCamera + 0x190) + v[1] * *(float*) (d3_ActiveCamera + 0x1a0) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b0);
	u[2] = v[0] * *(float*) (d3_ActiveCamera + 0x194) + v[1] * *(float*) (d3_ActiveCamera + 0x1a4) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b4);
#undef d3_ActiveCamera
	hw = (float) iw;
	hh = (float) ih;
	half = (hw > hh) ? hw : hh;
	cx = (float) d3_ViewportLeft + hw;
	cy = (float) d3_ViewportTop + hh;
	i = 0;
	r = &self->flakes->x;
	while (i < self->count) {
		x0 = (u[0] * r[5] + t[0] * r[4]) * dt + r[0] + move[0] + b[0];
		r[0] = x0;
		if (x0 < (-1.0)) {
			do {
				r[0] += 2.0;
			} while (r[0] < (-1.0));
		}
		if (r[0] >= 1.0) {
			do {
				r[0] -= 2.0;
			} while (r[0] >= 1.0);
		}
		x0 = (u[1] * r[5] + t[1] * r[4]) * dt + r[1] + move[1] + b[1];
		r[1] = x0;
		if (r[1] < (-1.0)) {
			do {
				r[1] += 2.0;
			} while (r[1] < (-1.0));
		}
		if (r[1] >= 1.0) {
			do {
				r[1] -= 2.0;
			} while (r[1] >= 1.0);
		}
		x0 = (u[2] * r[5] + t[2] * r[4]) * dt + (move[2] + move[2]);
		x0 += r[2];
		r[2] = x0;
		if (r[2] < (-1.0f)) {
			do {
				r[2] += 2.0f;
			} while (r[2] < (-1.0f));
		}
		if (r[2] >= 1.0f) {
			do {
				r[2] -= 2.0f;
			} while (r[2] >= 1.0f);
		}
		s = (half * 3.0f) / (r[2] + r[2] + 3.0f);
		r[6] = s * r[0] + cx;
		s7 = cy - s * r[1];
		r[7] = s7;
		w = (1.0f - r[2]) * 13.5f + 1.0f;
		w *= r[3];
		r[8] = r[6] + w;
		r[9] = w + s7;
		r += 10;
		i++;
	}
}

/* ADDRESS: GOLD 0x00415380 */
/* ADDRESS: GOLDTL 0x00416a20 */
/* ADDRESS: GOLDDETL 0x00414e20 */
/* ADDRESS: GOLDDE 0x00415380 */
void d3_RenderSnowLines(D3_SNOW* l)
{
	int span;
	int rem;
	float dt;
	float z;
#ifdef REBREW_GOLD
	D3_TL_VERTEX buf[192];
#else
	SNOW_VERTEX* buf;
#endif
	D3_WEATHER_POINT* s;
	int i;
	int k;
	if (l == 0) {
		return;
	}
	if (l->count_start_tick != l->count_end_tick) {
		if ((unsigned int) gm_GameTicks >= l->count_end_tick) {
			l->count = l->count_end;
		}
		else {
			span = l->count_end_tick - l->count_start_tick;
			rem = l->count_end_tick - (unsigned int) gm_GameTicks;
			l->count = (span - rem) * l->count_end / span + l->count_start * rem / span;
		}
	}
	if (l->wind_start_tick != l->wind_end_tick) {
		if ((unsigned int) gm_GameTicks >= l->wind_end_tick) {
			l->wind_x = l->wind_x_end;
			l->wind_z = l->wind_z_end;
		}
		else {
			span = l->wind_end_tick - l->wind_start_tick;
			rem = l->wind_end_tick - (unsigned int) gm_GameTicks;
			l->wind_x = rem * l->wind_x_start / span + (span - rem) * l->wind_x_end / span;
			l->wind_z = rem * l->wind_z_start / span + (span - rem) * l->wind_z_end / span;
		}
	}
	dt = ((unsigned int) gm_GameTicks - l->tick) * 0.1f;
	l->tick = gm_GameTicks;
	d3_UpdateSnowFlakes(l, dt);
#ifdef REBREW_GOLD
	d3d_BeginScene(0, 0, 1);
	d3d_SetBlendAndAlphaState(1, 1, 0);
	d3d_LastResult = D3D_DEVICE_VTBL->SetTexture(d3d_Device, 0, *(void**) (l->texture + 0x64));
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3_tools\\d3_tools.c",
			0xb7e,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, Snow->Texture->surftext)"
		);
	}
	k = 0;
	for (i = 0, s = l->flakes; i < l->count; s++, i++) {
		if ((float) d3_ViewportRect[0] <= s->x0 && (float) d3_ViewportRect[2] > s->x1 &&
			(float) d3_ViewportRect[1] <= s->y0 && (float) d3_ViewportRect[3] > s->y1) {
			z = (1.0f - s->z) * 0.025f;
			buf[k].x = (s->x0 + s->x1) * 0.5f;
			buf[k].y = s->y0;
			buf[k].z = z;
			buf[k].rhw = 1.0f;
			buf[k].u = 0.5f;
			buf[k].v = 0.0f;
			buf[k].color = 0x50646464;
			buf[k].specular = 0;
			k++;
			buf[k].x = s->x1;
			buf[k].y = s->y1;
			buf[k].z = z;
			buf[k].rhw = 1.0f;
			buf[k].u = 1.0f;
			buf[k].v = 1.0f;
			buf[k].color = 0x50646464;
			buf[k].specular = 0;
			k++;
			buf[k].x = s->x0;
			buf[k].y = s->y1;
			buf[k].z = z;
			buf[k].rhw = 1.0f;
			buf[k].u = 0.0f;
			buf[k].v = 1.0f;
			buf[k].color = 0x50646464;
			buf[k].specular = 0;
			k++;
		}
		if (k >= 0xc0) {
			d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 4, 0x1c4, buf, k, 0x1c);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0xba8,
					"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, VertBuff, n, "
					"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
				);
			}
			k = 0;
		}
	}
	if (k != 0) {
		d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 4, 0x1c4, buf, k, 0x1c);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0xbad,
				"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, VertBuff, n, "
				"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
			);
		}
	}
	d3d_EndScene();
#else
	d3_BeginScenePass(0, 0, 0);
	d3_SetRenderMaterialState(0x7f, 1, 0, 0, 0);
	D3D_DEVICE->vtbl->SetVertexShader(D3D_DEVICE, 0x144);
	D3D_DEVICE->vtbl->SetStreamSource(D3D_DEVICE, 0, SNOW_BUFFER, 0x1c);
	D3D_DEVICE->vtbl->SetIndices(D3D_DEVICE, 0, *(unsigned int*) (l->texture + 0x50));
	k = 0;
	for (i = 0, s = l->flakes; i < l->count; s++, i++) {
		if (k == 0) {
			SNOW_BUFFER->vtbl->Lock(SNOW_BUFFER, 0, 0, (void**) &buf, 0x2000);
		}
		z = (1.0f - s->z) * 0.025f;
		buf[k].x = (s->x0 + s->x1) * 0.5f;
		buf[k].y = s->y0;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].u = 0.5f;
		buf[k].v = 0.0f;
		buf[k].color = 0x50646464;
		k++;
		buf[k].x = s->x1;
		buf[k].y = s->y1;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].u = 1.0f;
		buf[k].v = 1.0f;
		buf[k].color = 0x50646464;
		k++;
		buf[k].x = s->x0;
		buf[k].y = s->y1;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].u = 0.0f;
		buf[k].v = 1.0f;
		buf[k].color = 0x50646464;
		k++;
		if (k >= 0xc0) {
			SNOW_BUFFER->vtbl->Unlock(SNOW_BUFFER);
			D3D_DEVICE->vtbl->DrawPrimitive(D3D_DEVICE, 4, 0, k / 3);
			k = 0;
		}
	}
	if (k != 0) {
		SNOW_BUFFER->vtbl->Unlock(SNOW_BUFFER);
		D3D_DEVICE->vtbl->DrawPrimitive(D3D_DEVICE, 4, 0, k / 3);
	}
	d3_EndScenePass();
#endif
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
/* Particle-system update: advances, reflects, recolors or respawns each of
 * P->count particles (stride 0x54) from E = P->particles. Returns 1 when the
 * update ran; P+0x20 bit 1 is set when no active particle was updated. */
/* ADDRESS: GOLDTL 0x00416d50 */
/* ADDRESS: GOLDDETL 0x00415150 */
/* ADDRESS: GOLDDE 0x004156a0 */
char d3_UpdateParticleSystem(unsigned char* P, int pos)
{
	unsigned char* P_local = P;
	float normal[4]; /* 16-byte slot: d3_NormalizeVector normalizes v3[0..2] */
	unsigned char* E;
	int spawned;
	int killed;
	int i;
	unsigned int d;
	float ratio;
	float f, vx, vy, vz, nlen, len;

	spawned = 0;
	killed = 0;
	*(unsigned*) (P_local + 0x20) &= ~2u;
	ratio = *(float*) (P_local + 0x10) / (2.0f * *(float*) (P_local + 0xc) + *(float*) (P_local + 4));
	E = *(unsigned char**) (P_local + 0x28);

	for (i = 0; i < *(int*) (P_local + D3_PARTICLE_COUNT_OFFSET); i++, E += 0x54) {
		if ((*(unsigned*) (P_local + 0x20) & 1u) == 0 &&
			((E[0x51] & 1u) != 0 || (unsigned) spawned >= *(unsigned*) (P_local + 0x24))) {
			if ((E[0x51] & 1u) == 0) {
				continue;
			}

			d = (unsigned int) pos - *(unsigned int*) (E + 0x30);
			f = (float) d * 0.33333334f;
			*(int*) (E + 0x30) = pos;
			vx = f * *(float*) E + *(float*) (E + 0x38);
			*(float*) (E + 0x38) = f * *(float*) E + *(float*) (E + 0x38);
			vy = f * *(float*) (E + 4) + *(float*) (E + 0x3c);
			*(float*) (E + 0x3c) = f * *(float*) (E + 4) + *(float*) (E + 0x3c);
			vz = f * *(float*) (E + 8) + *(float*) (E + 0x40);
			*(float*) (E + 0x40) = f * *(float*) (E + 8) + *(float*) (E + 0x40);
			len = sqrt(
				*(float*) E * *(float*) E + *(float*) (E + 4) * *(float*) (E + 4) +
				*(float*) (E + 8) * *(float*) (E + 8)
			);
			nlen = len;
			if (!((float) sqrt(vz * vz + vy * vy + vx * vx) <= *(float*) (P_local + 0xc)) ||
				!(nlen > *(float*) (P_local + 0x14))) {
				*(float*) (E + 4) = *(float*) (E + 4) - f * *(float*) (P_local + 0x1c);
			}
			else {
				normal[0] = vx;
				normal[1] = vy;
				normal[2] = vz;
				d3_NormalizeVector(normal);
				if (normal[1] < 0.0f) {
					E[0x51] &= ~1u;
				}
				else {
					{
						float radius = *(float*) (P_local + 0xc);
						*(float*) (E + 0x38) = radius * normal[0];
					}
					{
						float radius = *(float*) (P_local + 0xc);
						*(float*) (E + 0x3c) = radius * normal[1];
					}
					{
						float radius = *(float*) (P_local + 0xc);
						*(float*) (E + 0x40) = radius * normal[2];
					}
					f = (normal[2] * *(float*) (E + 8) + (normal[1] * *(float*) (E + 4) + normal[0] * *(float*) E)) *
						-2.0f;
					vx = normal[0] * f + *(float*) E;
					*(float*) E = vx;
					vy = normal[1] * f + *(float*) (E + 4);
					*(float*) (E + 4) = vy;
					vz = normal[2] * f + *(float*) (E + 8);
					*(float*) (E + 8) = normal[2] * f + *(float*) (E + 8);
					if (nlen > *(float*) (P_local + 0x14)) {
						{
							float damping = *(float*) (P_local + 0x18);
							*(float*) E = damping * vx;
						}
						{
							float damping = *(float*) (P_local + 0x18);
							*(float*) (E + 4) = damping * vy;
						}
						{
							float damping = *(float*) (P_local + 0x18);
							*(float*) (E + 8) = damping * vz;
						}
					}
				}
			}

			f = MIN(1.0f, 0.2f + MAX(0.0f, *(float*) (E + 0x3c) / *(float*) (P_local + 4))) * 255.0f;
			*(float*) (E + 0x10) = f;
			if (f > 0.0 && *(float*) (E + 0x3c) > 0.0f) {
				E[0x4f] = f;
			}
			else {
				E[0x51] &= ~1u;
			}
			killed++;
			continue;
		}

		*(float*) (E + 0x38) = (float) (rand() * 3.0518509e-05f * 10.0) - 5.0f;
		*(float*) (E + 0x3c) = (float) (rand() * 3.0518509e-05f * 10.0) - 5.0f;
		*(float*) (E + 0x40) = (float) (rand() * 3.0518509e-05f * 10.0) - 5.0f;
		*(float*) (E + 0x38) += *(float*) (P_local + 0);
		{
			float velY = *(float*) (P_local + 4);
			*(float*) (E + 0x3c) = velY + *(float*) (E + 0x3c);
		}
		*(float*) (E + 0x40) += *(float*) (P_local + 8);
		*(float*) (E + 4) = -(*(float*) (P_local + 4) - *(float*) (P_local + 0xc));
		*(float*) E =
			(rand() * 3.0518509e-05f) * ((2.0f * *(float*) (P_local + 0xc)) + (2.0f * *(float*) (P_local + 0xc))) -
			(2.0f * *(float*) (P_local + 0xc));
		*(float*) (E + 8) =
			(rand() * 3.0518509e-05f) * ((2.0f * *(float*) (P_local + 0xc)) + (2.0f * *(float*) (P_local + 0xc))) -
			(2.0f * *(float*) (P_local + 0xc));
		*(float*) E *= ratio;
		{
			float r = ratio;
			*(float*) (E + 4) = r * *(float*) (E + 4);
		}
		{
			float r = ratio;
			*(float*) (E + 8) = r * *(float*) (E + 8);
		}
		*(int*) (E + 0x4c) = *(int*) (P_local + D3_PARTICLE_COLOR_OFFSET);
		*(float*) (E + 0x10) = 255.0f;
		*(float*) (E + 0x48) = *(float*) (P_local + 0xe4);
		*(int*) (E + 0x30) = pos;
		E[0x51] |= 1u;
		spawned++;
	}

	*(unsigned*) (P_local + 0x20) &= ~1u;
	if (killed == 0) {
		*(unsigned*) (P_local + 0x20) |= 2u;
	}
	return 1;
}
#undef MAX
#undef MIN

/* ADDRESS: GOLD 0x00415ad0 */
/* ADDRESS: GOLDDETL 0x00415580 */
/* ADDRESS: GOLDDE 0x00415ad0 */
void* d3_CreateObjectParticleEffect(
	char* e,
	const char* name,
	unsigned char flag,
	int kind,
	void* posArg,
	int n,
	int unused,
	float aArg,
	float p0Arg,
	float p1Arg,
	float p2Arg,
	float p3Arg
)
{
	float* pos = posArg;
	D3_PARTICLE_EMITTER* s;
	Bytes4 f;

	s = 0;
	if (e != 0 && *(char**) (e + 0x1cc) != 0 && *(char**) (*(char**) (e + 0x1cc) + D3_OBJECT_SUBSYSTEM_OFFSET) != 0) {
		memset(&f, 0, sizeof(f));
		f.a = 0x7f;
		f.c = (flag & 1) | 2;
		s = (D3_PARTICLE_EMITTER*)
			d3_CreateParticleSystem(n, name, f, aArg, (int) e, (void (*)(void)) d3_UpdateParticleSystem);
		if (s != 0) {
			d3_SetEffectPosition((char*) s, (float*) d3_ZeroVec4);
			s->f_0 = pos[0];
			s->f_4 = pos[1];
			s->f_8 = pos[2];
			s->tickOrColor.s32 = 2;
			s->f_c = *(float*) (*(char**) (*(char**) (e + 0x1cc) + D3_OBJECT_SUBSYSTEM_OFFSET) + 0x1d4);
			s->f_4 = s->f_c + s->f_4;
			s->f_10 = p0Arg;
			s->f_14 = p1Arg;
			s->f_18 = p2Arg;
			s->f_1c = p3Arg;
			s->colorBaseAndRandomMask.s32 = kind;
			s->f_c = s->f_c * 0.75f;
		}
	}
	return s;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
static const double dbl_9_6 = 9.6f;

static const double dbl_2_div_9 = 0.2222222222222222;

static const double dbl_2_div_7 = 0.2857142857142857;

/* ADDRESS: GOLDTL 0x00417270 */
void d3_InitLensFlareParticles(D3_PARTICLE_EMITTER* emitter, float gravity, float alpha_decay_rate, float floor_height)
{
	int particle_index;
	D3_PARTICLE* particle;

	emitter->f_0 = gravity;
	emitter->f_4 = alpha_decay_rate;
	emitter->f_8 = floor_height;
	particle = (D3_PARTICLE*) emitter->particles;
	for (particle_index = 0; particle_index < emitter->particleCapacity; particle_index++) {
		particle->flags.all &= 0xfe;
		particle->red = (rand() & 0x3f) - 0x42;
		particle->green = (rand() & 0x3f) + 0x64;
		particle->blue = (rand() & 0x3f) + 0x32;
		particle++;
	}
}

/* ADDRESS: GOLDTL 0x004172e0 */
unsigned char d3_UpdateLensFlareParticles(D3_PARTICLE_EMITTER* emitter, unsigned int current_tick)
{
	float delta_time;
	int particle_index;
	D3_PARTICLE* particle;

	particle_index = 0;
	if (emitter->f_20.s32 != 0) {
		particle = (D3_PARTICLE*) emitter->particles;
		emitter->f_20.s32 = 0;
		for (; particle_index < emitter->particleCapacity; particle_index++, particle++) {
			if (!(particle->flags.all & 1)) {
				particle->position[0] = (((float) ((((float) rand()) * 3.051851e-5f) * 4.0)) - 2.0f);
				particle->position[1] = (((float) ((((float) rand()) * 3.051851e-5f) * 3.0)) - 1.5f);
				particle->position[2] = (((float) ((((float) rand()) * 3.051851e-5f) * 4.0)) - 2.0f);
				particle->velocity[0] = (((float) ((((float) rand()) * 3.051851e-5f) * 10.0)) - 5.0f);
				particle->velocity[1] = (((((float) rand()) * 3.051851e-5f) * 4.0f) + 0.5f);
				particle->velocity[2] = ((float) ((((float) rand()) * 3.051851e-5f) * dbl_9_6)) - 4.8f;
				particle->direction[0] = ((rand() & 0x7f) + 0x7f);
				particle->size = ((((float) rand()) * 3.051851e-5f) + 1.0f);
				particle->flags.all |= 1;
				particle->tick = current_tick;
			}
		}
	}
	particle = (D3_PARTICLE*) emitter->particles;
	for (particle_index = 0; particle_index < emitter->particleCapacity; particle_index++, particle++) {
		if (particle->flags.all & 1) {
			delta_time = (float) (current_tick - particle->tick) * 0.33333334f;
			particle->tick = current_tick;
			particle->position[0] = delta_time * particle->velocity[0] + particle->position[0];
			particle->position[1] = delta_time * particle->velocity[1] + particle->position[1];
			particle->position[2] = delta_time * particle->velocity[2] + particle->position[2];
			if (particle->position[1] < emitter->f_8) {
				particle->position[1] = emitter->f_8;
				particle->velocity[1] = particle->velocity[1] * -0.37f;
				particle->velocity[0] = particle->velocity[0] - particle->velocity[0] * 0.61f;
				particle->velocity[2] = particle->velocity[2] - particle->velocity[2] * 0.59f;
			}
			else {
				particle->velocity[1] = particle->velocity[1] - delta_time * emitter->f_0;
			}
			particle->direction[0] = particle->direction[0] - delta_time * emitter->f_4;
			if (particle->direction[0] > 0.0) {
				particle->alpha = (int) particle->direction[0];
			}
			else {
				particle->flags.all = particle->flags.all & 0xfe;
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00417530 */
void d3_ResetParticleEmitter(D3_PARTICLE_EMITTER* o, float f, float v)
{
	int i;
	D3_PARTICLE* p;

	o->f_0 = f;
	o->f_4 = v;
	p = (D3_PARTICLE*) o->particles;
	for (i = 0; i < o->particleCapacity; i++) {
		p->flags.all &= ~1;
		p++;
	}
}

/* ADDRESS: GOLDTL 0x00417570 */
unsigned char d3_UpdateParticleEmitter(D3_PARTICLE_EMITTER* obj, int now)
{
	char* rec;
	int i;
	unsigned int dt;
	float f1;
	float fv;
	unsigned char flags;

	rec = obj->particles;
	i = 0;
	if (obj->particleCapacity > 0) {
		do {
			flags = *(unsigned char*) (rec + 0x51);
			if (flags & 1) {
				dt = now - *(int*) (rec + 0x30);
				*(int*) (rec + 0x30) = now;
				f1 = dt * 0.33333334f;
				*(float*) (rec + 0x38) = f1 * *(float*) rec + *(float*) (rec + 0x38);
				*(float*) (rec + 0x3c) = f1 * *(float*) (rec + 4) + *(float*) (rec + 0x3c);
				*(float*) (rec + 0x40) = f1 * *(float*) (rec + 8) + *(float*) (rec + 0x40);
				*(float*) (rec + 0x10) -= f1 * obj->f_4;
				if (*(float*) (rec + 0x10) > 0.0) {
					*(unsigned char*) (rec + 0x4f) = (unsigned char) *(float*) (rec + 0x10);
				}
				else {
					*(unsigned char*) (rec + 0x51) = flags & 0xfe;
				}
			}
			else {
				*(float*) (rec + 0x38) =
					(obj->f_e4.f32 * dbl_2_div_7 + obj->f_e4.f32 * dbl_2_div_7) * (rand() * 3.051851e-5f) -
					obj->f_e4.f32 * dbl_2_div_7;
				*(float*) (rec + 0x3c) =
					(obj->f_e4.f32 * dbl_2_div_9 + obj->f_e4.f32 * dbl_2_div_9) * (rand() * 3.051851e-5f) -
					obj->f_e4.f32 * dbl_2_div_9;
				*(float*) (rec + 0x40) =
					(obj->f_e4.f32 * dbl_2_div_7 + obj->f_e4.f32 * dbl_2_div_7) * (rand() * 3.051851e-5f) -
					obj->f_e4.f32 * dbl_2_div_7;
				*(float*) rec =
					(obj->f_0 * dbl_0_25 + obj->f_0 * dbl_0_25) * (rand() * 3.051851e-5f) - obj->f_0 * dbl_0_25;
				*(float*) (rec + 4) = rand() * 3.051851e-5f - 0.5 + obj->f_0;
				*(float*) (rec + 8) =
					(obj->f_0 * dbl_0_25 + obj->f_0 * dbl_0_25) * (rand() * 3.051851e-5f) - obj->f_0 * dbl_0_25;
				*(unsigned char*) (rec + 0x4e) = rand() & 0x3f;
				*(unsigned char*) (rec + 0x4d) = rand() & 0x3f;
				*(unsigned char*) (rec + 0x4c) = rand() & 0x3f;
				*(float*) (rec + 0x10) = (float) (rand() & 0x3f);
				fv = obj->f_e4.f32 - 2.0f;
				*(float*) (rec + 0x48) = (fv + fv) * (rand() * 3.051851e-5f) - fv + obj->f_e4.f32;
				*(int*) (rec + 0x30) = now;
				*(unsigned char*) (rec + 0x51) |= 1;
			}
			i++;
			rec += 0x54;
		} while (i < obj->particleCapacity);
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004177d0 */
int* d3_CreateLensFlareEmitter(int a1, int n)
{
	Bytes4 f;
	float v[4];
	int* s;

	memset(&f, 0, sizeof(f));
	f.c |= 2;
	f.a = 0x7f;
	s = d3_CreateParticleSystem(n, "Ref-Map-Linse", f, 7.0f, a1, (void (*)(void)) d3_UpdateLensFlareParticles);
	if (s != 0) {
		v[0] = -37.0f;
		v[1] = 35.0f;
		v[2] = 0.0f;
		v[3] = 0.0f;
		d3_InitLensFlareParticles((D3_PARTICLE_EMITTER*) s, 0.9f, 4.0f, -5.0f);
		d3_SetEffectPosition((char*) s, v);
	}
	return s;
}

#endif
#define EMITTER ((D3_PARTICLE_EMITTER*) emitter)
/* Update the animated particle records of an emitter.  Each active record
 * integrates its position, ages the elapsed timer and re-seeds itself when it
 * expires; the live records are counted and, once the emitter is enabled, the
 * free records up to half its capacity are seeded and the dirty flag cleared. */
/* ADDRESS: GOLD 0x00415bb0 */
/* ADDRESS: GOLDTL 0x00417870 */
/* ADDRESS: GOLDDETL 0x00415670 */
/* ADDRESS: GOLDDE 0x00415bb0 */
char d3_UpdateBloodSprayParticles(char* emitter, int timeNow)
{
	D3_PARTICLE* rec;
	char* base;
	int count;
	int half;
	int i;
	unsigned int t;
	float v;
	float f;

	half = (EMITTER->f_20.u32 >> 1);
	count = 0;
	base = EMITTER->particles;
	for (i = 0; i < EMITTER->particleCapacity; i++) {
		rec = (D3_PARTICLE*) base + i;
		if (rec->flags.all & 1) {
			t = (timeNow - ((D3_PARTICLE*) EMITTER->particles + i)->tick);
			v = (float) t * 0.001f;
			((D3_PARTICLE*) EMITTER->particles + i)->position[0] =
				((D3_PARTICLE*) EMITTER->particles + i)->direction[0] +
				((D3_PARTICLE*) EMITTER->particles + i)->velocity[0];
			((D3_PARTICLE*) EMITTER->particles + i)->position[1] =
				((D3_PARTICLE*) EMITTER->particles + i)->direction[1] +
				((D3_PARTICLE*) EMITTER->particles + i)->velocity[1];
			((D3_PARTICLE*) EMITTER->particles + i)->position[2] =
				((D3_PARTICLE*) EMITTER->particles + i)->direction[2] + *(float*) (EMITTER->particles + i * 0x54 + 8);
			((D3_PARTICLE*) EMITTER->particles + i)->size = 0.8f * v + ((D3_PARTICLE*) EMITTER->particles + i)->size;
			((D3_PARTICLE*) EMITTER->particles + i)->velocity[1] =
				((D3_PARTICLE*) EMITTER->particles + i)->velocity[1] - v;
			if (((D3_PARTICLE*) EMITTER->particles + i)->position[1] < -10.0) {
				rec->flags.all &= 0xfe;
			}
			rec->direction[0] = rec->position[0];
			rec->direction[1] = rec->position[1];
			rec->direction[2] = rec->position[2];
			f = rec->position[1] * 1.5f + 50.0f;
			if (0.0f > f) {
				f = 0.0f;
			}
			rec->alpha = (int) f;
		}
		if (!(rec->flags.all & 1)) {
			count++;
		}
	}
	if (!(EMITTER->f_20.s32 & 1) && count >= EMITTER->particleCapacity) {
		return 0;
	}
	if ((EMITTER->f_20.s32 & 1) != 0 && count > half) {
		rec = (D3_PARTICLE*) EMITTER->particles;
		for (i = 0; i < EMITTER->particleCapacity; i++, rec++) {
			if (i >= half) {
				break;
			}
			if (!(rec->flags.all & 1)) {
				rec->flags.all |= 1;
				rec->position[0] = (float) rand() * 3.0518509447574615e-05f - 0.5f;
				rec->position[1] = (EMITTER->f_4 + 1.0f) * (float) rand() * 3.0518509447574615e-05f + EMITTER->f_c;
				rec->position[2] = (float) rand() * 3.0518509447574615e-05f - 0.5f;
				rec->velocity[0] = (float) rand() * EMITTER->f_4 * 6.10370189e-05f - EMITTER->f_4;
				v = (rec->position[1] - 55.0f) * EMITTER->f_8;
				rec->velocity[1] = v - ((float) rand() * 3.05185108e-06f + 0.2f);
				rec->velocity[2] = ((rec->position[1] - 55.0f) + rec->velocity[1]) * EMITTER->f_0 +
								   (float) rand() * 1.5259255e-6f + 0.4f;
				rec->tick = timeNow;
				rec->size = EMITTER->f_e4.f32;
				rec->direction[0] = rec->position[0];
				rec->direction[1] = rec->position[1];
				rec->direction[2] = rec->position[2];
				f = rec->position[1] * 1.5f + 50.0f;
				if (0.0f > f) {
					f = 0.0f;
				}
				rec->alpha = (int) f;
			}
		}
		EMITTER->f_20.s32 &= ~1;
	}
	return 1;
}
#undef EMITTER

/* ADDRESS: GOLD 0x00415e90 */
/* ADDRESS: GOLDTL 0x00417b50 */
/* ADDRESS: GOLDDETL 0x00415950 */
/* ADDRESS: GOLDDE 0x00415e90 */
int* d3_SpawnBlutEffect(
	int attached_scene_object,
	int mode,
	int z_velocity_scale,
	int spray_speed_spread,
	int y_velocity_scale,
	int vertical_spawn_base
)
{
	Bytes4 flags;
	int* result;
	int particle_index;

	memset(&flags, 0, sizeof(flags));
	flags.c |= 2;
	flags.a = 0x7f;
	result = d3_CreateParticleSystem(
		200,
		"Blut",
		flags,
		1.0f,
		attached_scene_object,
		(void (*)(void)) d3_UpdateBloodSprayParticles
	);
	if (result != 0) {
		result[8] = mode * 2 | 1;
		result[0] = z_velocity_scale;
		result[1] = spray_speed_spread;
		result[2] = y_velocity_scale;
		result[3] = vertical_spawn_base;
		for (particle_index = 0; particle_index < ((D3_PARTICLE_EMITTER*) result)->particleCapacity; particle_index++) {
			*((unsigned char*) result[10] + particle_index * 0x54 + 0x51) &= 0xfe;
		}
	}
	return result;
}

/* ADDRESS: GOLD 0x00415f30 */
/* ADDRESS: GOLDTL 0x00417bf0 */
/* ADDRESS: GOLDDETL 0x004159f0 */
/* ADDRESS: GOLDDE 0x00415f30 */
int d3_UpdateExplosionParticles(D3_PARTICLE_EMITTER* track, unsigned int tick)
{
	D3_PARTICLE* keyframes;
	float progress;
	int keyframe_index;

	keyframes = (D3_PARTICLE*) track->particles;
	progress = (float) (tick - keyframes->tick) / (float) track->f_20.u32;
	if (progress >= 0.0 && progress <= 1.0) {
		progress = 1.0f - ((float) cos((progress + 1.0f) * 1.5707964f) + 1.0f);
		for (keyframe_index = 0; keyframe_index < track->particleCapacity; keyframe_index++) {
			keyframes[keyframe_index].position[0] = progress * keyframes[keyframe_index].direction[0];
			keyframes[keyframe_index].position[1] = (keyframes[keyframe_index].direction[1] + track->f_8) * progress;
			keyframes[keyframe_index].position[2] = progress * keyframes[keyframe_index].direction[2];
			keyframes[keyframe_index].size = (progress * 0.4f + 1.0f) * track->f_e4.f32;
			keyframes[keyframe_index].alpha = ((1.0f - progress) * 255.0f);
		}
	}
	return tick < ((D3_PARTICLE*) track->particles)->tick + track->f_20.u32;
}

/* ADDRESS: GOLD 0x00416040 */
/* ADDRESS: GOLDTL 0x00417d00 */
/* ADDRESS: GOLDDETL 0x00415b00 */
/* ADDRESS: GOLDDE 0x00416040 */
int* d3_CreateExplosionEmitter(
	char* attached_scene_object,
	float* emitter_position,
	int particle_count,
	float radial_extent,
	float vertical_extent,
	float third_shape_parameter,
	float base_particle_scale,
	int duration_ticks
)
{
	Bytes4 texture_flags;
	D3_PARTICLE_EMITTER* emitter;
	float* particle;
	float direction_jitter[4];
	float direction_extent;
	float inverse_particle_count;
	float azimuth;

	int count;
	int slow_particle_interval;
	int particle_index;

	memset(&texture_flags, 0, sizeof(texture_flags));
	texture_flags.c |= 1;
	texture_flags.a = 0xff;
	emitter = (D3_PARTICLE_EMITTER*) d3_CreateParticleSystem(
		particle_count,
		"Explosion",
		texture_flags,
		base_particle_scale,
		(int) attached_scene_object,
		(void (*)(void)) d3_UpdateExplosionParticles
	);
	if (emitter != 0) {
		count = emitter->particleCapacity;
		slow_particle_interval = count / 6;
		inverse_particle_count = 1.0f / (float) count;
		d3_SetEffectPosition((char*) emitter, emitter_position);
		emitter->f_0 = radial_extent;
		emitter->f_4 = vertical_extent;
		emitter->f_8 = third_shape_parameter;
		emitter->f_20.s32 = duration_ticks;
		for (particle_index = 0, particle = (float*) emitter->particles; particle_index < emitter->particleCapacity;
			 particle_index++, particle += 0x15) {
			*(unsigned char*) ((char*) particle + 0x51) |= 1;
			direction_jitter[0] = rand() * 3.0518509447574615e-05f;
			direction_jitter[1] = rand() * 3.0518509447574615e-05f;
			direction_jitter[2] = rand() * 3.0518509447574615e-05f;
			direction_jitter[0] = direction_jitter[0] * (emitter->f_4 * 0.1f);
			direction_jitter[1] = direction_jitter[1] * (emitter->f_4 * 0.1f);
			direction_jitter[2] = (emitter->f_4 * 0.1f) * direction_jitter[2];
			direction_jitter[0] = direction_jitter[0] - emitter->f_4 * 0.05f;
			direction_jitter[1] = direction_jitter[1] - emitter->f_4 * 0.025f;
			direction_jitter[2] = direction_jitter[2] - emitter->f_4 * 0.05f;
			azimuth = rand() * 1.9175345e-4f;
			direction_extent =
				(float) sin(((float) particle_index * inverse_particle_count) * 1.5707964f) * emitter->f_4;
			particle[5] = direction_extent;
			direction_extent = sqrt(emitter->f_0 * emitter->f_0 - direction_extent * direction_extent);
			particle[4] = (float) sin(azimuth) * direction_extent + direction_jitter[0];

			particle[5] = direction_jitter[1] + particle[5];

			particle[6] = (float) cos(azimuth) * direction_extent + direction_jitter[2];
			if (particle_index % slow_particle_interval == 0) {
				particle[4] = particle[4] * 0.4f;
				particle[5] = particle[5] * 0.2f;
				particle[6] = particle[6] * 0.4f;
			}
		}
	}
	return (int*) emitter;
}

/* velocity[0] and velocity[1] are the rise and the fall of the alpha here. */
/* ADDRESS: GOLD 0x00416240 */
/* ADDRESS: GOLDTL 0x00417f00 */
/* ADDRESS: GOLDDETL 0x00415d00 */
/* ADDRESS: GOLDDE 0x00416240 */
int d3_UpdateSmokeParticles(D3_PARTICLE_EMITTER* track, unsigned int tick)
{
	D3_PARTICLE* keyframe;
	float progress;
	int inactive_count;
	int keyframe_index;

	inactive_count = 0;
	keyframe_index = 0;
	keyframe = (D3_PARTICLE*) track->particles;
	for (; keyframe_index < track->particleCapacity; keyframe_index++, keyframe++) {
		if (tick >= keyframe->tick && tick <= keyframe->tick + track->f_20.u32) {
			progress = (float) (tick - keyframe->tick) / (float) track->f_20.u32;
			keyframe->position[0] = progress * keyframe->direction[0];
			keyframe->position[1] = progress * keyframe->direction[1];
			keyframe->position[2] = progress * keyframe->direction[2];
			if (progress < keyframe->peak) {
				keyframe->alpha = (keyframe->velocity[0] * track->f_0 * progress);
			}
			else {
				keyframe->alpha = ((1.0 - (progress - keyframe->peak) * keyframe->velocity[1]) * track->f_0);
			}
			keyframe->flags.bits.active = 1;
		}
		else {
			keyframe->flags.bits.active = 0;
		}
		if (!keyframe->flags.bits.active) {
			inactive_count++;
		}
	}
	return inactive_count < track->particleCapacity;
}

/* ADDRESS: GOLD 0x00416340 */
/* ADDRESS: GOLDTL 0x00418000 */
/* ADDRESS: GOLDDETL 0x00415e00 */
/* ADDRESS: GOLDDE 0x00416340 */
int* d3_CreateSmokeEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float base_particle_scale,
	int unused_particle_parameter,
	int vertical_peak_reference,
	float initial_vertical_direction,
	int intensity_scale,
	float direction_jitter_width,
	float* direction,
	int duration_ticks,
	int spawn_interval_ticks,
	Bytes4 color
)
{
	Bytes4 texture_flags;
	float direction_jitter[4];
	int* emitter;
	int start_tick;
	float half_jitter_width;
	unsigned char* particle;
	int spawn_delay_ticks;
	int particle_index;
	int color_variation_mask;

	memset(&texture_flags, 0, sizeof(texture_flags));
	texture_flags.a = 0x7f;
	texture_flags.c |= 2;
	emitter = d3_CreateParticleSystem(
		particle_count,
		"Rauch",
		texture_flags,
		base_particle_scale,
		attached_scene_object,
		(void (*)(void)) d3_UpdateSmokeParticles
	);
	if (emitter != 0) {
		start_tick = gm_GameTicks;
		color_variation_mask = color.d;
		d3_SetEffectPosition((char*) emitter, emitter_position);
		emitter[0] = intensity_scale;
		emitter[1] = vertical_peak_reference;
		emitter[4] = *(int*) &direction[0];
		emitter[5] = *(int*) &direction[1];
		emitter[6] = *(int*) &direction[2];
		emitter[8] = duration_ticks;
		particle_index = 0;
		particle = (unsigned char*) emitter[10];
		if (((D3_PARTICLE_EMITTER*) emitter)->particleCapacity > 0) {
			spawn_delay_ticks = 0;
			half_jitter_width = direction_jitter_width * 0.5f;
			do {
				*(float*) (particle + 0x10) = direction[0];
				*(float*) (particle + 0x14) = direction[1];
				*(float*) (particle + 0x18) = direction[2];
				*(float*) (particle + 0x14) = initial_vertical_direction;
				direction_jitter[0] = RAND_UNIT_FLOAT();
				direction_jitter[1] = RAND_UNIT_FLOAT();
				direction_jitter[2] = RAND_UNIT_FLOAT();
				direction_jitter[0] *= direction_jitter_width;
				direction_jitter[1] *= direction_jitter_width;
				direction_jitter[2] *= direction_jitter_width;
				direction_jitter[0] -= half_jitter_width;
				direction_jitter[1] -= half_jitter_width;
				direction_jitter[2] -= half_jitter_width;
				*(float*) (particle + 0x10) += direction_jitter[0];
				*(float*) (particle + 0x14) += direction_jitter[1];
				*(float*) (particle + 0x18) += direction_jitter[2];
				*(float*) particle =
					1.0f / (*(float*) (particle + 0x1c) =
								(*(float*) (particle + 0x14) - *(float*) (emitter + 1)) / *(float*) (particle + 0x14));
				particle[0x4f] = 0;
				*(float*) (particle + 4) = 1.0f / (1.0f - *(float*) (particle + 0x1c));
				particle[0x4e] = ((rand() & color_variation_mask) + color.c);
				particle[0x4d] = ((rand() & color_variation_mask) + color.b);
				particle[0x4c] = ((rand() & color_variation_mask) + color.a);
				*(int*) (particle + 0x30) = (rand() & 7) + spawn_delay_ticks + start_tick;
				++particle_index;
				spawn_delay_ticks += spawn_interval_ticks;
				particle += 0x54;
			} while (particle_index < ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity);
		}
	}
	return emitter;
}

#define EMITTER ((D3_PARTICLE_EMITTER*) obj)
/* ADDRESS: GOLD 0x00416550 */
/* ADDRESS: GOLDTL 0x00418210 */
/* ADDRESS: GOLDDETL 0x00416010 */
/* ADDRESS: GOLDDE 0x00416550 */
int d3_UpdateRockDebrisParticles(char* obj, int now)
{
	int flags;
	unsigned int n;
	float half;
	int r2;
	float f;
	int color;
	int mask;
	int i;
	int alive;
	int r;
	unsigned char* e;
	char* p;
	float dt;
	float len;

	flags = EMITTER->f_20.s32;
	if (flags & 1) {
		EMITTER->f_20.s32 = flags & ~1;
		n = 1;
		color = EMITTER->tickOrColor.s32;
		e = EMITTER->f_dc;
		mask = ((unsigned char*) &color)[3];
		if (e != 0 && ROCK_SUB_COUNT(e) > 0) {
			n = ROCK_SUB_COUNT(e);
		}
		p = EMITTER->particles;
		for (i = 0; i < EMITTER->particleCapacity; i++, p += 0x54) {
			if ((*(unsigned char*) (p + 0x51) & 1) == 0) {
				r = rand();
				*(unsigned char*) (p + 0x4e) = ((r & mask) + ((unsigned char*) &color)[2]);
				r = rand();
				*(unsigned char*) (p + 0x4d) = ((r & mask) + ((unsigned char*) &color)[1]);
				r = rand();
				*(unsigned char*) (p + 0x4c) = ((r & mask) + ((unsigned char*) &color)[0]);
				*(unsigned char*) (p + 0x50) = (i % n);
				r = rand();
				*(float*) (p + 0x38) = (float) (((float) r * 3.0518509e-05f) * 4.0) - 2.0f;
				r = rand();
				*(float*) (p + 0x3c) = ((float) r * 3.0518509e-05f) * 1.5f;
				r = rand();
				*(float*) (p + 0x40) = (float) (((float) r * 3.0518509e-05f) * 4.0) - 2.0f;
				r = rand();
				*(float*) p = ((float) r * 3.0518509e-05f) * (EMITTER->f_10 * 2.0f) - EMITTER->f_10;
				r = rand();
				*(float*) (p + 4) = ((float) r * 3.0518509e-05f) * EMITTER->f_18 + EMITTER->f_14;
				r = rand();
				*(float*) (p + 8) = ((float) r * 3.0518509e-05f) * (EMITTER->f_10 * 2.0f) - EMITTER->f_10;
				f = sqrt((*(float*) p * *(float*) p + *(float*) (p + 8) * *(float*) (p + 8)));
				if (f > EMITTER->f_10 || f < EMITTER->f_10 * 0.4) {
					half = EMITTER->f_10 * 0.25f;
					r2 = rand();
					f = (((float) r2 * 3.0518509e-05f) * (half * 2.0f) - half + EMITTER->f_10) / f;
					*(float*) p = f * *(float*) p;
					*(float*) (p + 8) = f * *(float*) (p + 8);
				}
				r = rand();
				*(float*) (p + 0x10) = ((r & 0x3f) + 0xc0);
				r = rand();
				{
					unsigned char fb;
					int nnow;
					float fv;

					fb = *(unsigned char*) (p + 0x51);
					nnow = now;
					fv = ((float) r * 3.0518509e-05f) * (EMITTER->f_0 * 2.0f) - EMITTER->f_0 + EMITTER->f_e4.f32;
					*(int*) (p + 0x30) = nnow;
					*(unsigned char*) (p + 0x51) = (fb | 1);
					*(float*) (p + 0x48) = fv;
				}
			}
		}
	}
	p = EMITTER->particles;
	alive = 0;
	for (i = 0; i < EMITTER->particleCapacity; i++, p += 0x54) {
		if (*(unsigned char*) (p + 0x51) & 1) {
			dt = (float) (unsigned int) (now - *(int*) (p + 0x30)) * 0.33333334f;
			*(int*) (p + 0x30) = now;
			*(float*) (p + 0x38) += dt * *(float*) p;
			*(float*) (p + 0x3c) += dt * *(float*) (p + 4);
			*(float*) (p + 0x40) += dt * *(float*) (p + 8);
			if (*(float*) (p + 0x3c) < EMITTER->f_c) {
				*(float*) (p + 0x3c) = EMITTER->f_c;
				*(float*) p = *(float*) p - *(float*) p * 0.29f;
				*(float*) (p + 4) = *(float*) (p + 4) * -0.34f;
				*(float*) (p + 8) = *(float*) (p + 8) - *(float*) (p + 8) * 0.31f;
				len = fabs(*(float*) (p + 4));
				if (len < 0.2) {
					*(float*) p = 0.0f;
					*(float*) (p + 4) = 0.0f;
					*(float*) (p + 8) = 0.0f;
				}
			}
			else {
				if (*(float*) (p + 4) != 0.0f) {
					*(float*) (p + 4) = *(float*) (p + 4) - dt * EMITTER->f_4;
				}
			}
			f = dt * EMITTER->f_8;
			*(float*) (p + 0x10) = *(float*) (p + 0x10) - f;
			if (*(float*) (p + 0x10) > 0.0) {
				*(unsigned char*) (p + 0x4f) = (int) *(float*) (p + 0x10);
			}
			else {
				*(unsigned char*) (p + 0x51) &= (unsigned char) ~1;
			}
		}
		if (!(*(unsigned char*) (p + 0x51) & 1)) {
			alive++;
		}
	}
	if (alive >= EMITTER->particleCapacity && (EMITTER->f_20.s32 & 2) == 0) {
		return 0;
	}
	return 1;
}
#undef EMITTER

/* ADDRESS: GOLD 0x004168e0 */
/* ADDRESS: GOLDTL 0x004185a0 */
/* ADDRESS: GOLDDETL 0x004163a0 */
/* ADDRESS: GOLDDE 0x004168e0 */
int* d3_SpawnRockDebrisEffect(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float base_particle_scale,
	int particle_scale_variation,
	int gravity,
	int opacity_fade_rate,
	int bounce_floor_height,
	int horizontal_launch_speed,
	int minimum_vertical_launch_speed,
	int vertical_launch_speed_spread,
	int packed_particle_color
)
{
	Bytes4 effectFlags;
	int* effectState;

	memset(&effectFlags, 0, sizeof(effectFlags));
	effectFlags.c |= 2;
	effectFlags.a = 0x7f;
	effectState = d3_CreateParticleSystem(
		particle_count,
		"Erdbrocken_an0",
		effectFlags,
		base_particle_scale,
		attached_scene_object,
		(void (*)(void)) d3_UpdateRockDebrisParticles
	);
	if (effectState != 0) {
		d3_SetEffectPosition((char*) effectState, emitter_position);
		effectState[0] = particle_scale_variation;
		effectState[1] = gravity;
		effectState[2] = opacity_fade_rate;
		effectState[3] = bounce_floor_height;
		effectState[4] = horizontal_launch_speed;
		effectState[5] = minimum_vertical_launch_speed;
		effectState[6] = vertical_launch_speed_spread;
		effectState[8] = 1;
		effectState[9] = packed_particle_color;
	}
	return effectState;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00416980 */
/* ADDRESS: GOLDDE 0x00416980 */
void d3_InitSnowMipMaps(void)
{
	SNOW_SURFACE_DESC descriptor;
	char palette[4096];
	SCENE_RESOURCE* texture;
	void* surface;
	void* palette_object;
	float* temporary;
	float* pixel;
	float* above;
	float* below;
	int level;
	int width;
	int height;
	int area;
	int i;
	int pass;
	int row;
	int column;
	int samples;
	float sum;
	float maximum;
	float minimum;
	float negative_minimum;
	float scale;
	float value;
	texture = d3_LoadOrReuseTexture("snow_256_ns", 0, 0, 0);
	palette_object = 0;
	if (texture != 0) {
		d3_SetTextureColorKey(texture, 1);
		d3_LoadTextureSurface(texture, 0);
		surface = texture->com60;
		if (surface == 0) {
			d3_ReleaseTexture(texture);
			texture = 0;
			goto allocate_source;
		}
		{
			char* q;
			int n;

			n = sizeof(descriptor);
			q = (char*) &descriptor;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (q);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
		__asm {
			mov edi, q           ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle clear_tail       ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		clear_tail:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		}
		descriptor.size = 124;
		surface = texture->com60;
		d3d_LastResult = ((int(__stdcall*)(void*, void*, void*, int, void*))(
			*(int**) surface
		)[25])(surface, 0, &descriptor, 0x11, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0xea5,
				"snow_tex->surf->lpVtbl->Lock(snow_tex->surf, 0, &snow_ddsd, DDLOCK_WAIT|DDLOCK_READONLY, NULL)"
			);
			if (d3d_LastResult != 0) {
				d3_ReleaseTexture(texture);
				texture = 0;
				goto allocate_source;
			}
		}
		if (descriptor.format.flags & 0x20) {
			surface = texture->com60;
			d3d_LastResult = ((int(__stdcall*)(void*, void**))(*(int**) surface)[20])(surface, &palette_object);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0xeae,
					"snow_tex->surf->lpVtbl->GetPalette(snow_tex->surf, &lppal)"
				);
				if (d3d_LastResult != 0) {
					surface = texture->com60;
					d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(int**) surface)[32])(surface, 0);
					if (d3d_LastResult != 0) {
						d3d_LogResultError(
							"D:\\develop\\Units\\d3_tools\\d3_tools.c",
							0xeb2,
							"snow_tex->surf->lpVtbl->Unlock(snow_tex->surf, NULL)"
						);
					}
					d3_ReleaseTexture(texture);
					texture = 0;
					goto allocate_source;
				}
			}
			d3d_LastResult = ((int(__stdcall*)(void*, int, int, int, void*))(
				*(int**) palette_object
			)[4])(palette_object, 0, 0, 256, palette);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0xeb8,
					"lppal->lpVtbl->GetEntries(lppal, 0, 0, 256, pal)"
				);
			}
		}
		goto source_ready;
	}
allocate_source:
	descriptor.size = 124;
	descriptor.width = 256;
	descriptor.height = 256;
	descriptor.format.size = 32;
	descriptor.format.flags = 32;
	descriptor.format.fourcc = 0;
	descriptor.format.bits = 0;
	descriptor.format.red_mask = 0;
	descriptor.format.green_mask = 0;
	descriptor.format.blue_mask = 0;
	descriptor.format.alpha_mask = 0;
	descriptor.pitch = 256;
	descriptor.pixels = m_alloc(65536, "d3t:snow_ddsd");
	if (descriptor.pixels == 0) {
		return;
	}
source_ready:
	d3_SnowMips8[8].size = 124;
	d3_SnowMips8[8].width = 256;
	d3_SnowMips8[8].height = 256;
	d3_SnowMips8[8].format.size = 32;
	d3_SnowMips8[8].format.flags = 32;
	d3_SnowMips8[8].format.fourcc = 0;
	d3_SnowMips8[8].format.bits = 8;
	d3_SnowMips8[8].format.red_mask = 0;
	d3_SnowMips8[8].format.green_mask = 0;
	d3_SnowMips8[8].format.blue_mask = 0;
	d3_SnowMips8[8].format.alpha_mask = 0;
	d3_SnowMips8[8].pitch = 256;
	d3_SnowMips8[8].pixels = m_alloc(65536, "d3t:SnowMipMap8");
	if (d3_SnowMips8[8].pixels == 0) {
		return;
	}
	d3_ConvertSurfaceFormat(&d3_SnowMips8[8], palette, &descriptor, palette);
	for (level = 0; level < 8; level++) {
		width = 1 << level;
		height = 1 << level;
		d3_SnowMips8[level].size = 124;
		d3_SnowMips8[level].width = width;
		d3_SnowMips8[level].height = height;
		d3_SnowMips8[level].format = d3_SnowMips8[8].format;
		d3_SnowMips8[level].pitch = d3_SnowMips8[level].width;
		d3_SnowMips8[level].pixels = m_alloc(d3_SnowMips8[level].height * d3_SnowMips8[level].pitch, "d3t:SnowMipMap8");
		if (d3_SnowMips8[level].pixels == 0) {
			return;
		}
		d3_ScaleSurface(&d3_SnowMips8[level], &d3_SnowMips8[8]);
	}
	d3_SnowMips16[8].size = 124;
	d3_SnowMips16[8].width = 256;
	d3_SnowMips16[8].height = 256;
	d3_SnowMips16[8].format = d3d_UsedTexFormat.alpha_format;
	d3_SnowMips16[8].pitch = 512;
	d3_SnowMips16[8].pixels = m_alloc(131072, "d3t:SnowMipMap16");
	if (d3_SnowMips16[8].pixels == 0) {
		return;
	}
	d3_ConvertSurfaceFormat(&d3_SnowMips16[8], palette, &descriptor, palette);
	for (level = 0; level < 8; level++) {
		width = 1 << level;
		height = 1 << level;
		d3_SnowMips16[level].size = 124;
		d3_SnowMips16[level].width = width;
		d3_SnowMips16[level].height = height;
		d3_SnowMips16[level].format = d3_SnowMips16[8].format;
		d3_SnowMips16[level].pitch = d3_SnowMips16[level].width * 2;
		d3_SnowMips16[level].pixels =
			m_alloc(d3_SnowMips16[level].height * d3_SnowMips16[level].pitch, "d3t:SnowMipMap16");
		if (d3_SnowMips16[level].pixels == 0) {
			return;
		}
		d3_ScaleSurface(&d3_SnowMips16[level], &d3_SnowMips16[8]);
	}
	d3_SnowMips32[8].size = 124;
	d3_SnowMips32[8].width = 256;
	d3_SnowMips32[8].height = 256;
	d3_SnowMips32[8].format.size = 32;
	d3_SnowMips32[8].format.flags = 64;
	d3_SnowMips32[8].format.fourcc = 0;
	d3_SnowMips32[8].format.bits = 32;
	d3_SnowMips32[8].format.red_mask = 0xff0000;
	d3_SnowMips32[8].format.green_mask = 0xff00;
	d3_SnowMips32[8].format.blue_mask = 0xff;
	d3_SnowMips32[8].format.alpha_mask = 0;
	d3_SnowMips32[8].pitch = 1024;
	d3_SnowMips32[8].pixels = m_alloc(262144, "d3t:SnowMipMap32");
	if (d3_SnowMips32[8].pixels == 0) {
		return;
	}
	d3_ConvertSurfaceFormat(&d3_SnowMips32[8], palette, &descriptor, palette);
	for (level = 0; level < 8; level++) {
		width = 1 << level;
		height = 1 << level;
		d3_SnowMips32[level].size = 124;
		d3_SnowMips32[level].width = width;
		d3_SnowMips32[level].height = height;
		d3_SnowMips32[level].format = d3_SnowMips32[8].format;
		d3_SnowMips32[level].pitch = d3_SnowMips32[level].width * 4;
		d3_SnowMips32[level].pixels =
			m_alloc(d3_SnowMips32[level].height * d3_SnowMips32[level].pitch, "d3t:SnowMipMap32");
		if (d3_SnowMips32[level].pixels == 0) {
			return;
		}
		d3_ScaleSurface(&d3_SnowMips32[level], &d3_SnowMips32[8]);
	}
	if (texture != 0) {
		surface = texture->com60;
		d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(int**) surface)[32])(surface, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0xf36,
				"snow_tex->surf->lpVtbl->Unlock(snow_tex->surf, NULL)"
			);
		}
		d3_ReleaseTexture(texture);
	}
	else {
		m_FreeTracked(descriptor.pixels);
		descriptor.pixels = 0;
	}
	temporary = m_alloc(262144, "d3t:SnowDitherTemp");
	if (temporary == 0) {
		return;
	}
	for (level = 0; level < 9; level++) {
		width = 1 << level;
		height = 1 << level;
		area = width * height;
		for (i = 0; i < area; i++) {
			temporary[i] = (rand() & 255);
		}
		for (pass = 0; pass < 4; pass++) {
			for (row = 0; row < height; row++) {
				for (column = 0; column < width; column++) {
					above = &temporary[(row - 1) * width + column];
					below = &temporary[(row + 1) * width + column];
					pixel = &temporary[row * width + column];
					sum = *pixel;
					samples = 1;
					if (column > 0) {
						sum += pixel[-1];
						samples++;
					}
					if (column < width - 1) {
						sum += pixel[1];
						samples++;
					}
					if (row > 0) {
						sum += *above;
						samples++;
					}
					if (row < height - 1) {
						sum += *below;
						samples++;
					}
					*pixel = sum / samples;
				}
			}
		}
		minimum = 1.0e35f;
		maximum = -1.0e35f;
		for (i = 0; i < area; i++) {
			if (temporary[i] < minimum) {
				minimum = temporary[i];
			}
			if (maximum < temporary[i]) {
				maximum = temporary[i];
			}
		}
		negative_minimum = -minimum;
		scale = 255.0f / (maximum - minimum);
		for (i = 0; i < area; i++) {
			value = (negative_minimum + temporary[i]) * scale;
			temporary[i] = __min(__max(0.0f, value), 255.0f);
		}
		{
			SNOW_SURFACE_DESC* desc = &d3_SnowDither[level];
			desc->size = 124;
			desc->width = width;
			desc->height = height;
		}
		d3_SnowDither[level].format.flags = 32;
		d3_SnowDither[level].format.bits = 8;
		d3_SnowDither[level].pitch = width;
		d3_SnowDither[level].pixels = m_alloc(width * width, "d3t:SnowDither");
		if (d3_SnowDither[level].pixels == 0) {
			return;
		}
		for (i = 0; i < area; i++) {
			((unsigned char*) d3_SnowDither[level].pixels)[i] = temporary[i];
		}
	}
	m_FreeTracked(temporary);
}

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0xc */
/* ADDRESS: GOLDDETL 0x00416440 */
void d3_ReleaseRenderVertexBuffers(void)
{
	void** p;

	p = (void**) *(int*) &d3_RainVertexBuffer;
	if (p != 0) {
		*(int*) &d3_LastReleaseRefCount = ((D3_VBUF_VTBL*) p[0])->release(p);
		*(int*) &d3_RainVertexBuffer = 0;
	}
	p = (void**) *(int*) &d3_SnowVertexBuffer;
	if (p != 0) {
		*(int*) &d3_LastReleaseRefCount = ((D3_VBUF_VTBL*) p[0])->release(p);
		*(int*) &d3_SnowVertexBuffer = 0;
	}
}

/* SIZE 0x60 */
/* ADDRESS: GOLDDETL 0x00416480 */
void d3_CreateRenderVertexBuffers(void)
{
	void* obj;
	d3_CreateRenderVertexBuffers_vtbl* vt;

	obj = d3_Direct3DDevice8;
	vt = (d3_CreateRenderVertexBuffers_vtbl*) *(int**) obj;
	vt->setup(obj, 0xa00, 0x208, 0x44, 0, (int) &d3_RainVertexBuffer);
	obj = d3_Direct3DDevice8;
	vt = (d3_CreateRenderVertexBuffers_vtbl*) *(int**) obj;
	vt->setup(obj, 0x1500, 0x208, 0x144, 0, (int) &d3_SnowVertexBuffer);
}

/* ADDRESS: GOLDDETL 0x004164c0 */
void d3_InitRenderVertexBuffers(int a1)
{
	((void (*)(int)) d3_CreateRenderVertexBuffers)(a1);
}

#endif
/* ADDRESS: GOLDDETL 0x004164d0 */
/* ADDRESS: GOLDDE 0x00417150 */
void StopSonnenstrahlen(char* objekt, int phase)
{
	SonnenstrahlenAktiv = -1;
	SonnenstrahlenStartZeit = gm_GameTicks;
	SonnenstrahlenPhase = phase;
}

/* ADDRESS: GOLDDETL 0x004164f0 */
/* ADDRESS: GOLDDE 0x00417170 */
void StartSonnenstrahlen(char* unused)
{
	int value;
	value = gm_GameTicks;
	SonnenstrahlenAktiv = 1;
	SonnenstrahlenStartZeit = value;
	SonnenstrahlenPhase = 0;
}

/* ADDRESS: GOLDDETL 0x00416510 */
/* ADDRESS: GOLDDE 0x00417190 */
char* CreateSonnenstrahlen(void)
{
	float rotation[3];
	float position[4];
	char* licht;
	float value;

	licht = d3_FindSceneObject(0, 8, 0, "pLicht");
	rotation[0] = 0.0f;
	value = *(float*) (licht + 0x88);
	rotation[2] = 0.0f;
	rotation[1] = value;
	value = *(float*) (d3_ActiveCamera + 0x4c);
	position[0] = value;
	value = *(float*) (d3_ActiveCamera + 0x50);
	position[1] = value;
	value = *(float*) (d3_ActiveCamera + 0x54);
	position[2] = value;
	SonnenstrahlenObjekt = d3_CreateSceneModelObject(0, position, rotation, "sonnenstrahlen");
#ifdef REBREW_GOLD
	SonnenstrahlenObjekt[0x212] |= 0x0c;
	SonnenstrahlenObjekt[0x211] &= ~2;
#else
	SonnenstrahlenObjekt[0x216] |= 3;
	SonnenstrahlenObjekt[0x214] &= 0x7f;
#endif
	((D3_OBJECT*) SonnenstrahlenObjekt)->scene_kind = 5;
	((D3_OBJECT*) SonnenstrahlenObjekt)->pick_mask = 1;
#ifdef REBREW_GOLD
	SonnenstrahlenObjekt[0x213] &= ~4;
#else
	SonnenstrahlenObjekt[0x217] &= ~1;
#endif
	StartSonnenstrahlen(SonnenstrahlenObjekt);
	d3_UpdateSunRays(SonnenstrahlenObjekt);
	return SonnenstrahlenObjekt;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
/* ADDRESS: GOLDDETL 0x004165f0 */
/* ADDRESS: GOLDDE 0x00417270 */
float d3_Smoothstep(float lo, float hi, float x)
{
	float t;

	t = MIN(MAX((x - lo) / (hi - lo), 0.0f), 1.0f);
	return t * t * (3.0f - (t + t));
}
#undef MAX
#undef MIN

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_SetNodePosition ((void (*)(char*, float*)) d3_SetNodePosition)
#endif
#if defined(REBREW_GOLD)
#define d3_FindSceneObject ((D3_OBJECT_VIEW_GOLD * (*)(char*, int, char*, char*) ) d3_FindSceneObject)
#endif
#if !defined(REBREW_GOLD)
#define d3_FindSceneObject ((D3_OBJECT_VIEW_TL * (*)(char*, int, char*, char*) ) d3_FindSceneObject)
#endif
/* ADDRESS: GOLD 0x004172e0 */
/* ADDRESS: GOLDDE 0x004172e0 */
void d3_UpdateSunRays(char* object)
{
	float position[4];
	float x;
	float result = 0.0f;
	float a;

	if (object == 0 || *(int*) (object + 0x1cc) == 0 || d3_ActiveCamera == 0) {
		return;
	}
	a = *(float*) (d3_ActiveCamera + 0x4c);
	position[0] = a;
	a = *(float*) (d3_ActiveCamera + 0x50);
	position[1] = a;
	a = *(float*) (d3_ActiveCamera + 0x54);
	position[2] = a;
	if (!CompareVector3WithinTolerance(position, (float*) (object + 0x4c), 0.0001f)) {
		d3_SetNodePosition(object, position);
	}
	{
		D3_OBJECT_VIEW_GOLD* light;
		float rotation[3];

		light = d3_FindSceneObject(0, 8, 0, "pLicht");
		if (light != 0) {
			a = light->rotationY.f32 - *(float*) (object + 0x88);
			if (fabs(a) >= 0.009999999776482582) {
				a = (a > 0.0f ? 0.0002f : -0.0002f) + *(float*) (object + 0x88);
				rotation[0] = 0.0f;
				rotation[1] = a;
				rotation[2] = 0.0f;
				d3_SetObjectRotation(object, rotation);
			}
		}
	}
	{
		char* camera;
		float v;
		camera = d3_ActiveCamera;
		a = fmod(*(float*) (object + 0x88) - *(float*) (camera + 0x88), 6.2831854820251465);
		if (a < 0.0f) {
			a += 6.2831855f;
		}
		v = fmod(a, 6.2831854820251465);
		a = v > 3.1415927f ? 3.1415927f - (v - 3.1415927f) : v;
		x = d3_Smoothstep(1.0995574f, 3.1415927f, a);
		a = fmod(*(float*) (camera + 0x84), 6.2831854820251465);
		result = fmod(a, 6.2831854820251465);
		result = d3_Smoothstep(-1.1780972f, 0.0f, result);
	}
	if (SonnenstrahlenAktiv == 1) {
		a = (float) ((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * 0.002f;
		if (a >= 1.0) {
			SonnenstrahlenAktiv = 0;
		}
	}
	else if (SonnenstrahlenAktiv == -1) {
		a = 1.0f - (float) ((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * 0.002f;
		if (a <= 0.0f) {
			SonnenstrahlenAktiv = 0;
			d3_DestroySunRayObject(object);
			SonnenstrahlenObjekt = 0;
			return;
		}
	}
	else {
		a = 1.0f;
	}
	{
		SUNRAY_COLOR color;
		float factor;

		factor = result * a;
		memset(&color, 0, sizeof(color));
		color.c = 1;
		color.a = (factor * x * 128.0f);
		d3_ChangeObjectTransparency(object, *(char**) (object + 0x1cc), color);
	}
}
#if !defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
#undef d3_SetNodePosition
#endif

#endif

#if !defined(REBREW_GOLD)
static const float flt_0_002 = 0.002f;

#if defined(REBREW_GOLD)
#define d3_SetNodePosition ((void (*)(char*, float*)) d3_SetNodePosition)
#endif
#if defined(REBREW_GOLD)
#define d3_FindSceneObject ((D3_OBJECT_VIEW_GOLD * (*)(char*, int, char*, char*) ) d3_FindSceneObject)
#endif
#if !defined(REBREW_GOLD)
#define d3_FindSceneObject ((D3_OBJECT_VIEW_TL * (*)(char*, int, char*, char*) ) d3_FindSceneObject)
#endif
/* ADDRESS: GOLDTL 0x00418860 */
/* ADDRESS: GOLDDETL 0x00416660 */
void d3_UpdateSunRays(char* object)
{
	float position[4];
	float x;
	float result = 0.0f;
	float a;

	if (object == 0 || *(int*) (object + 0x1cc) == 0 || d3_ActiveCamera == 0) {
		return;
	}
	a = *(float*) (d3_ActiveCamera + 0x4c);
	position[0] = a;
	a = *(float*) (d3_ActiveCamera + 0x50);
	position[1] = a;
	a = *(float*) (d3_ActiveCamera + 0x54);
	position[2] = a;
	if (!CompareVector3WithinTolerance(position, (float*) (object + 0x4c), 0.0001f)) {
		d3_SetNodePosition(object, position);
	}
	{
		D3_OBJECT_VIEW_TL* light;
		float rotation[3];

		light = d3_FindSceneObject(0, 8, 0, "pLicht");
		if (light != 0) {
			a = light->rotationY.f32 - *(float*) (object + 0x88);
			if (fabs(a) >= 0.009999999776482582) {
				a = (a > 0.0f ? 0.0002f : -0.0002f) + *(float*) (object + 0x88);
				rotation[0] = 0.0f;
				rotation[1] = a;
				rotation[2] = 0.0f;
				d3_SetObjectRotation(object, rotation);
			}
		}
	}
	{
		char* camera;
		float v;
		camera = d3_ActiveCamera;
		a = fmod(*(float*) (object + 0x88) - *(float*) (camera + 0x88), 6.2831854820251465);
		if (a < 0.0f) {
			a += 6.2831855f;
		}
		v = fmod(a, 6.2831854820251465);
		a = v > 3.1415927f ? 3.1415927f - (v - 3.1415927f) : v;
		x = d3_Smoothstep(1.0995574f, 3.1415927f, a);
		a = fmod(*(float*) (camera + 0x84), 6.2831854820251465);
		result = fmod(a, 6.2831854820251465);
		result = d3_Smoothstep(-1.1780972f, 0.0f, result);
	}
	if (SonnenstrahlenAktiv == 1) {
		a = (float) ((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * 0.002f;
		if (a >= 1.0) {
			SonnenstrahlenAktiv = 0;
		}
	}
	else if (SonnenstrahlenAktiv == -1) {
		a = 1.0f - (float) ((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * 0.002f;
		if (a <= 0.0) {
			SonnenstrahlenAktiv = 0;
			d3_DestroySunRayObject(object);
			SonnenstrahlenObjekt = 0;
			return;
		}
	}
	else {
		a = 1.0f;
	}
	{
		SUNRAY_COLOR color;
		float factor;

		factor = result * a;
		memset(&color, 0, sizeof(color));
		color.c = 1;
		color.a = (factor * x * 128.0f);
		d3_ChangeObjectTransparency(object, *(char**) (object + 0x1cc), color);
	}
}
#if !defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
#undef d3_SetNodePosition
#endif

#endif
/* ADDRESS: GOLD 0x00417560 */
/* ADDRESS: GOLDDETL 0x004168e0 */
/* ADDRESS: GOLDDE 0x00417560 */
void d3_DestroySunRayObject(char* object)
{
	int context;
	int saved;

	saved = d3_CurrentContextIndex;
	context = -1;
	if (*(int*) (object + OBJECT_SCENE) != d3_ActiveScene) {
		context = d3_GetContextIndex(*(int*) (object + OBJECT_SCENE));
		d3_SelectSceneContext(context, 1);
	}
	d3_DestroyObject((void*) object);
	SonnenstrahlenAktiv = 0;
	if (context != -1) {
		d3_SelectSceneContext(saved, 1);
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004175c0 */
/* ADDRESS: GOLDDE 0x004175c0 */
void d3_FreeSlotBufferTables(void)
{
	int p;

	for (p = ((int) ((unsigned int (*)[31]) d3_SnowMips8) + 0x24); p < ((int) &d3_SnowMips8 + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
	for (p = ((int) ((unsigned int (*)[31]) d3_SnowMips16) + 0x24); p < ((int) &d3_SnowMips16 + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
	for (p = ((int) ((unsigned int (*)[31]) d3_SnowMips32) + 0x24); p < ((int) &d3_SnowMips32 + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
	for (p = ((int) ((unsigned int (*)[31]) d3_SnowDither) + 0x24); p < ((int) &d3_SnowDither + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char* d3_LoadAndRegisterBinaryAnim(const char* name, char* a, int b)
{
	char buf[0x100];
	char* o;

	strcpy(buf, name);
	o = d3_LoadBinaryAnimStream(buf, a, b);
	if (o != 0) {
		*(char**) (o + 0x164) = d3_AnimListTail;
		d3_AnimListTail = o;
		*(char**) (o + 0x160) = d3_AnimListSentinel;
		*(char**) (*(char**) (o + 0x164) + 0x160) = o;
	}
	return o;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00416940 */
int d3_FreeRenderVertexBuffers(void)
{
	return ((int (*)(void)) d3_ReleaseRenderVertexBuffers)();
}

#endif
/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")

#endif
