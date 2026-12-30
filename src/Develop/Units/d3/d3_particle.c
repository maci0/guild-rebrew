/* clang-format off */
#include "Develop/Units/d3/d3_emitter_particle.h"
#include "Units/d3/d3_storage.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/d3/d3_particle_system.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_particle_emitter.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define PARTICLE_STRIDE 0x54
#define RAND_TO_UNIT_FLOAT 0.000030518509447574615f
#define TWO_PI_FLOAT 6.2831855f
#define RANDOM_UNIT() ((float) rand() * RAND_TO_UNIT_FLOAT)
#define RANDOM_PHASE() (TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT))
#define RANDOM_SCALED(limit) ((limit) * ((float) rand() * RAND_TO_UNIT_FLOAT))
#define TWO_PI_DOUBLE 6.2831854820251465

#if defined(REBREW_GOLD)
/* Offsets of the scene, the texture and two owned blocks of an effect. */
#define EFFECT_SCENE 0x2f0
#define EFFECT_TEXTURE 0xd4
#define EFFECT_BLOCK_B 0xdc
#define EFFECT_BLOCK_C 0xe0
#define TEXTURE_FRAME_COUNT 0x70
/* Offset of the emitter settings in a particle system */
#define EMITTER_SETTINGS 0x2c
#else
#define VERTEX_BUFFER ((int) d3_particle_Storage.d3ps_Tail + 0x31c)
/* Offsets of the scene, the texture and two owned blocks of an effect. */
#define EFFECT_SCENE 0x2f4
#define EFFECT_TEXTURE 0xdc
#define EFFECT_BLOCK_B 0x2c
#define EFFECT_BLOCK_C 0x30
#define D3_PARTICLE_SYSTEM_d3_CreateParticleSystem D3_PARTICLE_SYSTEM
#define TEXTURE_FRAME_COUNT 0x5c
/* Offset of the emitter settings in a particle system */
#define EMITTER_SETTINGS 0x34
#endif

#if !defined(REBREW_GOLD)
typedef long(__stdcall* D3_DEVICE_CREATE_VERTEX_BUFFER_FN)(
	D3D_DEVICE_VIEW*,
	unsigned int,
	unsigned long,
	unsigned long,
	int,
	void**
);

typedef int(__stdcall* D3_VB_RELEASE_BUFFER_FN)(void* self);

typedef int(__stdcall* D3_VB_RELEASE_FN)(void*);

typedef int(__stdcall* D3_VB_CREATE_FN)(void* self, int len, int usage, int fvf, int pool, void** out);

#endif

#if defined(REBREW_GOLD)
typedef struct SCENE_RESOURCE {
	char name[0x40];
	int level;
	void* tracked;
	char pad48[4];
	int alias;
	int id;
	char pad54[0x0c];
	void* com60;
	void* com64;
	unsigned char flags;
	char pad69[3];
	unsigned char alpha;
	char pad6d;
	unsigned char color_flags;
	char pad6f;
	unsigned char byte70;
	unsigned char byte71;
	char pad72[2];
	unsigned int shifted;
	unsigned int value;
	unsigned char result;
	unsigned char extra;
	char pad7e[2];
} SCENE_RESOURCE;

typedef struct D3_PARTICLE_SYSTEM_d3_CreateParticleSystem {
	int f_0;
	union {
		float f32;
		int s32;
	} f_4;
	int f_8;
	int f_c;
	int f_10;
	int f_14;
	int f_18;
	int f_1c;
	int f_20;
	int f_24;
	union {
		char* p;
		int s32;
	} particles;
	unsigned char pad_2c[0xa4];
	union {
		int s32;
		unsigned int u32;
	} particle_count;
	int texture;
	int texture_index;
	char* particle_points;
	char* particle_polygons;
	union {
		float f32;
		int s32;
	} initial_point_size;
	unsigned char pad_e8[0x1f8];
	int parent_node;
	unsigned char pad_2e4[0xc];
	int scene_node;
	unsigned char pad_2f4[7];
	unsigned char object_flags;
	unsigned char pad_2fc[0x14];
	int update_callback;
	char* next;
	char* prev;
} D3_PARTICLE_SYSTEM_d3_CreateParticleSystem;

#endif
typedef int (*D3_EVENT_HANDLER_FN)(char*, int, char*);

#if defined(REBREW_GOLD)
typedef struct {
	float x, y, z;    /* 0x00 */
	char pad0c[4];    /* 0x0c */
	float sx, sy;     /* 0x10 */
	char pad18[4];    /* 0x18 */
	float inv_z;      /* 0x1c */
	char pad20[0x20]; /* 0x20 */
	union {
		unsigned int value;
		unsigned char c[4];
	} color;                /* 0x40 */
	char pad44[8];          /* 0x44 */
	unsigned char left : 1; /* 0x4c */
	unsigned char right : 1;
	unsigned char top : 1;
	unsigned char bottom : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char visible : 1;
	char pad4d[2];     /* 0x4d */
	unsigned char fog; /* 0x4f */
} EFFECT_VERTEX;

typedef struct {
	EFFECT_VERTEX* verts[3]; /* 0x00 */
	int* material;           /* 0x0c */
	int* uvs;                /* 0x10 */
	char* texture;           /* 0x14 */
	char pad18[0x0c];        /* 0x18 */
	unsigned char b0 : 7;    /* 0x24 */
	unsigned char visible : 1;
	char pad25[3]; /* 0x25 */
} EFFECT_FACE;

#endif
typedef struct {
	char pad00[0x38];
	float x, y, z;          /* 0x38 */
	char pad44[4];          /* 0x44 */
	float size;             /* 0x48 */
	unsigned char color[4]; /* 0x4c */
	unsigned char variant;  /* 0x50 */
	unsigned char flags;    /* 0x51 */
	char pad52[2];          /* 0x52 */
} EFFECT_PARTICLE;

#if defined(REBREW_GOLD)
typedef struct {
	float x, y, z;
	float w; /* written by the transform, never read */
} EFFECT_POSITION;

typedef struct {
	int key;
	EFFECT_FACE* face;
} EFFECT_SORT_ENTRY;

typedef struct {
	char pad00[0x28];
	EFFECT_PARTICLE* particles; /* 0x28 */
	char pad2c[0xa4];
	int count;            /* 0xd0 */
	char* texture;        /* 0xd4 */
	int texture_index;    /* 0xd8 */
	EFFECT_VERTEX* verts; /* 0xdc */
	EFFECT_FACE* faces;   /* 0xe0 */
	char pade4[4];
	char matrix[0x210];  /* 0xe8 */
	unsigned char flags; /* 0x2f8 */
	char pad2f9[0x17];
	char (*update)(void* effect, unsigned int ticks); /* 0x310 */
} EFFECT_OBJECT;

#endif

#if !defined(REBREW_GOLD)
typedef struct {
	char pad00[0x28];
	EFFECT_PARTICLE* particles; /* 0x28 */
	char** textures;            /* 0x2c */
	EFFECT_PARTICLE** visible;  /* 0x30 */
	char pad34[0xa4];
	int count;         /* 0xd8 */
	char* texture;     /* 0xdc */
	int texture_index; /* 0xe0 */
	char pade4[4];
	char matrix[0x214];  /* 0xe8 */
	unsigned char flags; /* 0x2fc */
	char pad2fd[0x13];
	char (*update)(void* effect, unsigned int ticks); /* 0x310 */
} EFFECT_OBJECT;

typedef long(__stdcall* SetVertexShaderFn)(D3D_DEVICE_VIEW*, unsigned int);

typedef long(__stdcall* SetStreamSourceFn)(D3D_DEVICE_VIEW*, unsigned int, void*, unsigned int);

#endif
typedef struct EMITTER_PARTICLE {
	float velocityX;
	float velocityY;
	float velocityZ;
	float opacityPhase;
	float positionPhaseX;
	float positionPhaseY;
	float positionPhaseZ;
	float sizePhase;
	float positionX;
	float positionY;
	float positionZ;
	float f2c;
	unsigned int lastUpdateTick;
	unsigned int birthTick;
	float renderPositionX;
	float renderPositionY;
	float renderPositionZ;
	float opacity;
	float pointSize;
	char blue;
	char green;
	char red;
	char alpha;
	char animationFrame;
	char flags;
	char pad52[2];
} EMITTER_PARTICLE;

typedef struct PARTICLE_EMITTER {
	char pad00[0x20];
	int expiredCount;
	int lastUpdateTick;
	EMITTER_PARTICLE* particles;
#ifdef REBREW_GOLD
	char pad2c[4];
#else
	char pad2c[0x0c];
#endif
	float fadeInReciprocal;
	float fadeOutReciprocal;
	float radiusSpanReciprocal;
	char pad44[4];
	float positionAmplitudeX;
	float positionAmplitudeY;
	float positionAmplitudeZ;
	float sizeAmplitude;
	float positionPhaseRateX;
	float positionPhaseRateY;
	float positionPhaseRateZ;
	float sizePhaseRate;
	float startRadius;
	float endRadius;
	char pad70[4];
	float radialSpeedVector[3];
	float baseVelocityX;
	float baseVelocityY;
	float baseVelocityZ;
	float initialVelocityRangeX;
	float initialVelocityRangeY;
	float initialVelocityRangeZ;
	float accelerationX;
	float accelerationY;
	float accelerationZ;
	float limitVelocityScaleX;
	float limitVelocityScaleY;
	float limitVelocityScaleZ;
	float positionLimitZ;
	float particleCapacityFraction;
	float opacityAmplitude;
	float opacityPhaseRate;
	float baseOpacity;
	int fadeInEndAge;
	int fadeOutStartAge;
	int lifetimeEndAge;
	char baseBlue;
	char baseGreen;
	char baseRed;
	char colorRandomMask;
	char animationAndSpawnFlags;
	char completionAndSpawnFlags;
	char padD6[2];
	int count;
	void* textureInfo;
#ifdef REBREW_GOLD
	char padE0[0x0c];
#else
	char padE0[4];
#endif
	float basePointSize;
} PARTICLE_EMITTER;

typedef struct EMITTER_TEXTURE_INFO {
	char pad00[TEXTURE_FRAME_COUNT];
	unsigned char frameCount;
} EMITTER_TEXTURE_INFO;

enum {
	D3_EMITTER_MODE_DIRECTED = 0,
	D3_EMITTER_MODE_DRIFT = 1,
	D3_EMITTER_MODE_STEPPED = 2
};

char* bio_rd_string(void* stream, char* text);
void d3_SetObjectPosition(char*, float*);
void vDir2Matrix(int b, int c, float* m);
void d3_SetObjectAngle(char* p, float* v);
void d3_ComposeObserverMatrix(char*, char*, int, float*);
char d3ps_UpdEmitterCylinder();

#if defined(REBREW_GOLD)
extern int d3_TextureBank;
/* Squared distance of the vertex being fogged. */
extern float d3_FogVertexDistSquared;
extern unsigned char d3_HardwareRendering;
/* Vertices, faces and sort entries of the frame, and the face limit. */
extern int d3_FrameSubmittedVertexCount;
extern int d3_FrameSubmittedFaceCount;
extern int d3_PolyListCount;
extern EFFECT_SORT_ENTRY* d3_PolyListWritePtr;
SCENE_RESOURCE* ts_LoadBMP(const char* name, unsigned int style, unsigned char flags, unsigned char control);
void ts_Validate(SCENE_RESOURCE* resource, int selector);
int bio_rd_int(void* a, void* b);
void d3r_MakeMatrix(char* source, char* view, int flags, float* out);
char* d3ps_Create(
	unsigned int entryCount,
	char* assetName,
	unsigned int textureFlags,
	float initialPointSize,
	int parentNode,
	int updateCallback
);
#else
#if defined(REBREW_GOLDDETL)
#define d3_TextureBank (*(char**) &d3_TextureBankState.bank)
#else
extern char* d3_TextureBank;
#endif
int ts_LoadBMP(char* name, int style, int flags, int control);
void ts_Validate(int texture);
int vfs_ReadDwordTL(void* stream, void* dst);
char* ts_GetFrame(int texture_index, char animation_frame_index);
void d3ps_Add2DrawingQueue(void* arg);

int d3_RenderVertexBufferCapacity = 4096;
unsigned int d3_RenderVertexFvf = 0;
unsigned int d3_RenderVertexStride = 0;
int d3_RenderVertexBufferCursor = 0;
#endif

D3_PARTICLE_STORAGE d3_particle_Storage;

#if defined(REBREW_GOLD)
int d3_EffectFace0U0;
int d3_EffectFace0V0;
float d3_EffectFace0U1;
float d3_EffectFace0V1;
int d3_EffectFace0U2;
float d3_EffectFace0V2;
int d3_EffectFace1U0;
int d3_EffectFace1V0;
float d3_EffectFace1U1;
int d3_EffectFace1V1;
float d3_EffectFace1U2;
float d3_EffectFace1V2;
#endif

D3_RENDER_LIST_SENTINEL d3_SceneRenderListHeadSentinel;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00455620 */
/* ADDRESS: GOLDDE 0x00455630 */
void d3ps_Init(void)
{
	d3_SceneRenderListHeadSentinel.next = d3_particle_Storage.d3ps_Tail;
	(*(int*) ((char*) d3_particle_Storage.d3ps_Tail + 0x314)) = 0;
	d3_SceneRenderListHeadSentinel.prev = 0;
	(*(char**) ((char*) d3_particle_Storage.d3ps_Tail + 0x318)) = (char*) &d3_SceneRenderListHeadSentinel;
	d3_EffectFace0U0 = 0;
	d3_EffectFace0V0 = 0;
	d3_EffectFace0U1 = 1.0f;
	d3_EffectFace0V1 = 1.0f;
	d3_EffectFace0U2 = 0;
	d3_EffectFace0V2 = 1.0f;
	d3_EffectFace1U0 = 0;
	d3_EffectFace1V0 = 0;
	d3_EffectFace1U1 = 1.0f;
	d3_EffectFace1V1 = 0;
	d3_EffectFace1U2 = 1.0f;
	d3_EffectFace1V2 = 1.0f;
}

/* ADDRESS: GOLDDE 0x004556b0 */
void d3ps_Done(void)
{
	int v;

	v = *(int*) &d3_SceneRenderListHeadSentinel.next;
	if (v != ((int) d3_particle_Storage.d3ps_Tail)) {
		do {
			d3ps_Delete((char*) v);
			v = *(int*) &d3_SceneRenderListHeadSentinel.next;
		} while (v != ((int) d3_particle_Storage.d3ps_Tail));
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00447b30 */
void d3_InitRenderVertexBuffer(void)
{
	unsigned int fvf;
	unsigned int stride;

	fvf = ((d3d_DeviceCaps.FVFCaps & 0x100000) | 0x210000) >> 15;
	d3_RenderVertexFvf = fvf;
	stride = ((fvf & 0x20) | 0x80) >> 3;
	d3_SceneRenderListHeadSentinel.next = d3_particle_Storage.d3ps_Tail;
	(*(int*) ((char*) d3_particle_Storage.d3ps_Tail + 0x314)) = 0;
	d3_SceneRenderListHeadSentinel.prev = 0;
	(*(char**) ((char*) d3_particle_Storage.d3ps_Tail + 0x318)) = (char*) &d3_SceneRenderListHeadSentinel;
	d3_RenderVertexStride = stride;
	((D3_DEVICE_CREATE_VERTEX_BUFFER_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[23])(
		(d3_Direct3DDevice8),
		d3_RenderVertexBufferCapacity * stride,
		0x248,
		fvf,
		0,
		&d3_particle_Storage.tp_d3_RenderVertexBuffer
	);
	d3_RenderVertexBufferCursor = 0;
}

/* ADDRESS: GOLDTL 0x00452300 */
/* ADDRESS: GOLDDETL 0x00447bb0 */
void d3_ReleaseRenderVertexBuffer(void)
{
	while (d3_SceneRenderListHeadSentinel.next != d3_particle_Storage.d3ps_Tail) {
		d3ps_Delete(d3_SceneRenderListHeadSentinel.next);
	}
	(*(int*) &d8_vesa_Storage.d3_LastReleaseRefCount) =
		((D3_VB_RELEASE_BUFFER_FN) ((void**) *(*(void***) &d3_particle_Storage.tp_d3_RenderVertexBuffer))[2])(
			(*(void***) &d3_particle_Storage.tp_d3_RenderVertexBuffer)
		);
	(*(void***) &d3_particle_Storage.tp_d3_RenderVertexBuffer) = 0;
}

/* ADDRESS: GOLDDETL 0x00447bf0 */
void d3_ReleaseVertexBufferPtr(void)
{
	void* p;

	p = *(void**) VERTEX_BUFFER;
	*(int*) &d8_vesa_Storage.d3_LastReleaseRefCount = ((D3_VB_RELEASE_FN) ((int*) *(int*) p)[2])(p);
	*(int*) VERTEX_BUFFER = 0;
}

/* ADDRESS: GOLDTL 0x00452360 */
/* ADDRESS: GOLDDETL 0x00447c10 */
void d3_AllocRenderVertexBuffer(void)
{
	((D3_VB_CREATE_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[23])(
		((void**) d3_Direct3DDevice8),
		d3_RenderVertexBufferCapacity * (*(int*) &d3_RenderVertexStride),
		0x248,
		(*(int*) &d3_RenderVertexFvf),
		0,
		&d3_particle_Storage.tp_d3_RenderVertexBuffer
	);
	d3_RenderVertexBufferCursor = 0;
}

#endif
/* ADDRESS: GOLD 0x004556d0 */
/* ADDRESS: GOLDDETL 0x00447c50 */
/* ADDRESS: GOLDDE 0x004556e0 */
void d3ps_RemoveFromList(char* node)
{
	char* owner;

#ifdef REBREW_GOLD
	owner = *(char**) (node + 0x2f0);
#else
	owner = *(char**) (node + 0x2f4);
#endif
	if (*(char**) (node + 0x318) == (char*) &d3_SceneRenderListHeadSentinel) {
		*(char**) (owner + 0xa4) = *(char**) (node + 0x314);
	}
	else {
		*(char**) (*(char**) (node + 0x318) + 0x314) = *(char**) (node + 0x314);
	}
	if (*(char**) (node + 0x314) == d3_particle_Storage.d3ps_Tail) {
		*(char**) (owner + 0xa8) = *(char**) (node + 0x318);
	}
	else {
		*(char**) (*(char**) (node + 0x314) + 0x318) = *(char**) (node + 0x318);
	}
	if (owner == ((char*) d3_ActiveScene)) {
		d3_SceneRenderListHeadSentinel.next = *(char**) (owner + 0xa4);
		(*(char**) ((char*) d3_particle_Storage.d3ps_Tail + 0x318)) = *(char**) (owner + 0xa8);
	}
}

/* ADDRESS: GOLD 0x00455750 */
/* ADDRESS: GOLDDETL 0x00447cd0 */
/* ADDRESS: GOLDDE 0x00455760 */
void d3ps_Delete(char* effect)
{
	char* owner;

	owner = *(char**) (effect + EFFECT_SCENE);
	if (owner == (char*) d3_ActiveScene) {
		*(char**) (*(char**) (effect + 0x314) + 0x318) = *(char**) (effect + 0x318);
		*(char**) (*(char**) (effect + 0x318) + 0x314) = *(char**) (effect + 0x314);
		if (effect == *(char**) (owner + 0xa4)) {
			*(char**) (owner + 0xa4) = *(char**) (effect + 0x314);
		}
		if (effect == *(char**) (owner + 0xa8)) {
			*(char**) (owner + 0xa8) = *(char**) (effect + 0x314);
		}
	}
	else {
		d3ps_RemoveFromList(effect);
	}
	if (*(int*) (effect + EFFECT_TEXTURE) != 0) {
		ts_Delete(*(int*) (effect + EFFECT_TEXTURE));
	}
	m_free_debug(*(void**) (effect + 0x28));
	*(void**) (effect + 0x28) = 0;
	m_free_debug(*(void**) (effect + EFFECT_BLOCK_B));
	*(void**) (effect + EFFECT_BLOCK_B) = 0;
	m_free_debug(*(void**) (effect + EFFECT_BLOCK_C));
	*(void**) (effect + EFFECT_BLOCK_C) = 0;
	m_free_debug(effect);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004524e0 */
/* ADDRESS: GOLDDETL 0x00447d90 */
char* d3ps_Create(
	unsigned int entryCount,
	char* assetName,
	int textureFlags,
	float particleParameter,
	int parentNode,
	int updateCallback
)
{
	D3_PARTICLE_SYSTEM_d3_CreateParticleSystem* s;
	int stamp;
	int assetHandle;
	int i;

	s = 0;
	if (particleParameter > 0.0 && entryCount > 0) {
		assetHandle = ts_LoadBMP(assetName, textureFlags, 0, 0);
		if (assetHandle != 0) {
			ts_Validate(assetHandle);
			s = m_alloc(0x31c, "d3_par:ParticleSystem");
			s->texture = assetHandle;
			i = (assetHandle - (int) d3_TextureBank) / 0x70;
			s->particle_count.s32 = entryCount;
			s->initial_point_size.f32 = particleParameter;
			s->texture_index = i;
			s->update_callback = updateCallback;
			s->particles.p = m_alloc(s->particle_count.u32 * 0x54, "d3_par:Particles");
			s->tex_indices = m_alloc(s->particle_count.u32 * 4, "d3_par:TexIndices");
			s->part_indices = m_alloc(s->particle_count.u32 * 4, "d3_par:PartIndices");
			s->f_0 = 0;
			s->f_4.s32 = 0;
			s->f_8 = 0;
			s->f_c = 0;
			s->f_10 = 0;
			s->f_14 = 0;
			s->f_18 = 0;
			s->f_1c = 0;
			s->f_24 = 0;
			s->f_20 = 0;
			stamp = gm_GameTicks;
			for (i = 0; i < s->particle_count.s32; i++) {

				*(int*) (s->particles.p + i * 0x54 + 0x38) = 0;
				*(int*) (s->particles.p + i * 0x54 + 0x3c) = 0;
				*(int*) (s->particles.p + i * 0x54 + 0x40) = 0;
				*(int*) (s->particles.p + i * 0x54 + 0) = 0;
				*(int*) (s->particles.p + i * 0x54 + 4) = 0;
				*(int*) (s->particles.p + i * 0x54 + 8) = 0;
				*(int*) (s->particles.p + i * 0x54 + 0x30) = stamp;
				*(int*) (s->particles.p + i * 0x54 + 0x48) = s->initial_point_size.s32;
				((D3_EMITTER_PARTICLE*) s->particles.p)[i].flags &= 0xfe;
				((D3_EMITTER_PARTICLE*) s->particles.p)[i].animationFrame = 0;
				*(int*) (s->particles.p + i * 0x54 + 0x4c) = -1;
			}
			s->object_flags |= 2;
			ResetObject(((char*) s) + 0xe8);
			s->parent_node = parentNode;
			s->scene_node = d3_ActiveScene;
			s->prev = (*(char**) ((char*) d3_particle_Storage.d3ps_Tail + 0x318));
			s->next = d3_particle_Storage.d3ps_Tail;
			*(char**) ((*(char**) ((char*) d3_particle_Storage.d3ps_Tail + 0x318)) + 0x314) = (char*) s;
			(*(char**) ((char*) d3_particle_Storage.d3ps_Tail + 0x318)) = (char*) s;
		}
	}
	return (char*) s;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00455820 */
/* ADDRESS: GOLDDE 0x00455830 */
char* d3ps_Create(
	unsigned int entryCount,
	char* assetName,
	unsigned int textureFlags,
	float initialPointSize,
	int parentNode,
	int updateCallback
)
{
	D3_PARTICLE_SYSTEM_d3_CreateParticleSystem* s;
	int stamp;
	int assetHandle;
	int i;

	s = 0;
	if (initialPointSize > 0.0 && entryCount > 0) {
		assetHandle = (int) ts_LoadBMP(assetName, textureFlags, 0, 0);
		if (assetHandle != 0) {
			ts_Validate((SCENE_RESOURCE*) assetHandle, 0);
			s = (D3_PARTICLE_SYSTEM_d3_CreateParticleSystem*) m_alloc(0x31c, "d3_par:ParticleSystem");
			s->texture = assetHandle;
			i = (assetHandle - d3_TextureBank) >> 7;
			s->texture_index = i;
			s->particle_count.s32 = entryCount;
			s->initial_point_size.f32 = initialPointSize;
			s->update_callback = updateCallback;
			s->particles.p = m_alloc(s->particle_count.u32 * 0x54, "d3_par:Particles");
			s->particle_points = m_alloc(s->particle_count.u32 * 0x140, "d3_par:ParticlePoints");
			s->particle_polygons = m_alloc(s->particle_count.u32 * 0x50, "d3_par:ParticlePolys");
			s->f_0 = 0;
			s->f_4.s32 = 0;
			s->f_8 = 0;
			s->f_c = 0;
			s->f_10 = 0;
			s->f_14 = 0;
			s->f_18 = 0;
			s->f_1c = 0;
			s->f_24 = 0;
			s->f_20 = 0;
			stamp = gm_GameTicks;
			for (i = 0; i < s->particle_count.s32; i++) {
				*(int*) (s->particles.p + i * 0x54 + 0x38) = 0;
				*(int*) (s->particles.p + i * 0x54 + 0x3c) = 0;
				*(int*) (s->particles.p + i * 0x54 + 0x40) = 0;
				*(int*) (s->particles.p + i * 0x54 + 0) = 0;
				*(int*) (s->particles.p + i * 0x54 + 4) = 0;
				*(int*) (s->particles.p + i * 0x54 + 8) = 0;
				*(int*) (s->particles.p + i * 0x54 + 0x30) = stamp;
				*(int*) (s->particles.p + i * 0x54 + 0x48) = s->initial_point_size.s32;
				((D3_EMITTER_PARTICLE*) s->particles.p)[i].flags &= 0xfe;
				((D3_EMITTER_PARTICLE*) s->particles.p)[i].animationFrame = 0;
				*(int*) (s->particles.p + i * 0x54 + 0x4c) = -1;
			}
			s->object_flags |= 8;
			ResetObject(((char*) s) + 0xe8);
			s->parent_node = parentNode;
			s->scene_node = d3_ActiveScene;
			s->prev = (*(char**) ((char*) d3_particle_Storage.d3ps_Tail + 0x318));
			s->next = d3_particle_Storage.d3ps_Tail;
			*(char**) ((*(char**) ((char*) d3_particle_Storage.d3ps_Tail + 0x318)) + 0x314) = (char*) s;
			(*(char**) ((char*) d3_particle_Storage.d3ps_Tail + 0x318)) = (char*) s;
		}
	}
	return (char*) s;
}

#endif

/* ADDRESS: GOLD 0x00455a10 */
/* ADDRESS: GOLDTL 0x004526d0 */
/* ADDRESS: GOLDDETL 0x00447f80 */
/* ADDRESS: GOLDDE 0x00455a20 */
void d3ps_SetPosition(char* p, float* position)
{
	if (p == 0) {
		return;
	}
	d3_SetObjectPosition(p + 0xe8, position);
}

/* ADDRESS: GOLD 0x00455a30 */
/* ADDRESS: GOLDTL 0x004526f0 */
/* ADDRESS: GOLDDETL 0x00447fa0 */
/* ADDRESS: GOLDDE 0x00455a40 */
void d3_SetEffectDirection(char* effect, int dir, int angle)
{
	float m[16];
	float v[3];

	if (effect != 0) {
		vDir2Matrix(dir, angle, m);
		vMatGetAngle(m, v);
		d3_SetObjectAngle(effect + 0xe8, v);
	}
}

#if defined(REBREW_GOLD)
#define d3_TextureBank (*(char**) &d3_TextureBank)
/* ADDRESS: GOLD 0x00455a80 */
/* ADDRESS: GOLDDE 0x00455a90 */
void d3ps_Add2DrawingQueue(void* arg)
{
	EFFECT_OBJECT* obj = arg;
	EFFECT_PARTICLE* p;
	EFFECT_VERTEX* v;
	EFFECT_VERTEX* vertBR;
	EFFECT_VERTEX* vertBL;
	EFFECT_VERTEX* vertTR;
	EFFECT_FACE* face;
	EFFECT_FACE* face2;
	char* texture;
	unsigned char color[4];
	unsigned char fog_level;
	unsigned char visible;
	double fog;
	float matrix[16];
	EFFECT_POSITION pos;
	float inv_z;
	float half;
	float center_x;
	float center_y;
	float half_width;
	float half_height;
	int i;
	int count;

	if (obj->update == 0 || obj->update(obj, (unsigned int) gm_GameTicks) == 0) {
		d3ps_Delete((char*) obj);
		return;
	}
	d3_FrameSubmittedFaceCount += obj->count * 2;
	d3_FrameSubmittedVertexCount += obj->count * 4;
	d3r_MakeMatrix(obj->matrix, (obj->flags & 0x80) ? 0 : (char*) d3_ActiveCamera, 0, matrix);
	for (i = 0; i < obj->count; i++) {
		p = &obj->particles[i];
		visible = 0;
		face = &obj->faces[i * 2];
		if ((p->flags & 1) && p->color[3] > 0) {
			half = p->size * 0.5f;
			v = &obj->verts[i * 4];
			pos.x = matrix[4] * p->y + matrix[8] * p->z + matrix[0] * p->x + matrix[12];
			pos.y = matrix[5] * p->y + matrix[9] * p->z + matrix[1] * p->x + matrix[13];
			pos.z = matrix[6] * p->y + matrix[10] * p->z + matrix[2] * p->x + matrix[14];
			inv_z = 1.0f / pos.z;
			pos.w = matrix[7] * p->y + matrix[11] * p->z + matrix[3] * p->x + matrix[15];
			d3_FogVertexDistSquared = pos.x * pos.x + pos.y * pos.y + pos.z * pos.z;
			if (d3_FogVertexDistSquared > d3_FrameDepthBuffers.d3_FogStartSquared) {
				fog = 255.0 -
					  MIN(255.0, (sqrt(d3_FogVertexDistSquared) - D3_FOG_START) * d3_ScanHeadStorage.d3_FogInvRange);
			}
			else {
				fog = 255.0;
			}
			fog_level = (int) fog;
			d3_FrameDepthBuffers.d3_FrameMinDepth = MIN(d3_FrameDepthBuffers.d3_FrameMinDepth, pos.z);
			d3_FrameDepthBuffers.d3_FrameMaxDepth = MAX(d3_FrameDepthBuffers.d3_FrameMaxDepth, pos.z);
			visible = 1;
			center_x = pos.x * (d3_FrameDepthBuffers.d3_ProjectionDist * inv_z) + d3_SceneCtxData.d3_ViewportCenterX;
			center_y = pos.y * (d3_ScanHeadStorage.d3_ProjectionScaleY * inv_z) + d3_ViewportCenterY;
			half_width = d3_FrameDepthBuffers.d3_ProjectionDist * inv_z * half;
			half_height = -(d3_ScanHeadStorage.d3_ProjectionScaleY * inv_z * half);
			if (center_x - half_width >= (float) d3_RootData.d3_ViewportRect[2] ||
				center_x + half_width < (float) d3_RootData.d3_ViewportRect[0] ||
				center_y - half_height >= (float) d3_RootData.d3_ViewportRect[3] ||
				center_y + half_height < (float) d3_RootData.d3_ViewportRect[1] || pos.z >= d3_ViewportZFar ||
				pos.z < d3_SceneCtxData.d3_ViewportZNear) {
				visible = 0;
			}
		}
		face2 = face + 1;
		face->visible = face2->visible = visible;
		if (visible) {
			vertBR = v + 1;
			vertBL = v + 2;
			vertTR = v + 3;
			texture = p->variant > 0 ? (char*) ts_GetFrame(obj->texture_index, p->variant) : obj->texture;
			face->verts[0] = v;
			face->verts[1] = vertBR;
			face->verts[2] = vertBL;
			face->uvs = &d3_EffectFace0U0;
			face->texture = texture;
			face2->verts[0] = v;
			face2->verts[1] = vertTR;
			face2->verts[2] = vertBR;
			face2->uvs = &d3_EffectFace1U0;
			face2->texture = texture;
			if (texture != 0 && (texture[0x6e] & 1)) {
				color[2] = (p->color[2] * p->color[3]) >> 8;
				color[1] = (p->color[1] * p->color[3]) >> 8;
				color[0] = (p->color[0] * p->color[3]) >> 8;
			}
			else {
				*(unsigned int*) color = *(unsigned int*) p->color;
			}
			v->color.value = vertBR->color.value = vertBL->color.value = vertTR->color.value = *(unsigned int*) color;
			v->fog = vertBR->fog = vertBL->fog = vertTR->fog = fog_level;
			v->b4 = vertBR->b4 = vertBL->b4 = vertTR->b4 = 0;
			v->b5 = vertBR->b5 = vertBL->b5 = vertTR->b5 = 0;
			v->visible = vertBR->visible = vertBL->visible = vertTR->visible = 1;

			v->sx = center_x - half_width;
			v->sy = center_y - half_height;
			v->inv_z = inv_z;
			v->x = pos.x - half;
			v->y = pos.y + half;
			v->z = pos.z;
			v->left = vertBL->left = v->sx < (float) d3_RootData.d3_ViewportRect[0];
			v->right = vertBL->right = (float) d3_RootData.d3_ViewportRect[2] <= v->sx;
			v->top = vertTR->top = (float) d3_RootData.d3_ViewportRect[1] > v->sy;
			v->bottom = vertTR->bottom = (float) d3_RootData.d3_ViewportRect[3] <= v->sy;

			vertBR->sx = center_x + half_width;
			vertBR->sy = center_y + half_height;
			vertBR->inv_z = inv_z;
			vertBR->x = pos.x + half;
			vertBR->y = pos.y - half;
			vertBR->z = pos.z;
			vertBR->left = vertTR->left = vertBR->sx < (float) d3_RootData.d3_ViewportRect[0];
			vertBR->right = vertTR->right = (float) d3_RootData.d3_ViewportRect[2] <= vertBR->sx;
			vertBR->top = vertBL->top = (float) d3_RootData.d3_ViewportRect[1] > vertBR->sy;
			vertBR->bottom = vertBL->bottom = (float) d3_RootData.d3_ViewportRect[3] <= vertBR->sy;

			vertBL->sx = center_x - half_width;
			vertBL->sy = center_y + half_height;
			vertBL->inv_z = inv_z;
			vertBL->x = pos.x - half;
			vertBL->y = pos.y - half;
			vertBL->z = pos.z;

			vertTR->sx = center_x + half_width;
			vertTR->sy = center_y - half_height;
			vertTR->inv_z = inv_z;
			vertTR->x = pos.x + half;
			vertTR->y = pos.y + half;
			vertTR->z = pos.z;
		}
	}
	count = MIN(obj->count * 2, *(int*) (d3_SceneCtxData.d3_InitConfig + 0x18) - d3_PolyListCount);
	if (d3_HardwareRendering) {
		face = obj->faces;
		for (i = 0; i < count; i++, face++) {
			if (face->visible) {
				texture = face->texture;
				d3_PolyListWritePtr->face = face;
				if (texture != 0) {
					d3_PolyListWritePtr->key = ((texture - d3_TextureBank) >> 7) + 0x8000;
					*(int*) (texture + 0x54) = d3_CurrentTick;
				}
				else {
					d3_PolyListWritePtr->key = 0;
				}
				face->material = &D3_DEFAULT_EFFECT_MATERIAL;
				d3_PolyListWritePtr++;
				d3_PolyListCount++;
			}
		}
		return;
	}
	v = obj->verts;
	for (i = 0; i < obj->count * 4; i++, v++) {
		if (v->visible) {
			v->color.c[2] = (int) ((v->color.c[0] * 0.11f + v->color.c[2] * 0.3f + v->color.c[1] * 0.59f) * 0.25f);
		}
	}
	face = obj->faces;
	for (i = 0; i < count; i++, face++) {
		if (face->visible) {
			d3_PolyListWritePtr->face = face;
			face->material = &D3_DEFAULT_EFFECT_MATERIAL;
			d3_PolyListWritePtr->key = (int) ((D3_INV_VIEWPORT_ZFAR * 16777216.0f) * face->verts[0]->z * 3.0);
			d3_PolyListWritePtr++;
			d3_PolyListCount++;
		}
	}
}
#undef d3_TextureBank

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00452740 */
/* ADDRESS: GOLDDETL 0x00447ff0 */
void d3ps_Add2DrawingQueue(void* arg)
{
	int k;
	int cnt;
	EFFECT_OBJECT* obj;
	int emitted;
	EFFECT_PARTICLE* particle;
	int i;
	int cur;
	float matrix[16];
	char* texture;

	obj = arg;
	if (obj->update == 0 || obj->update(obj, (unsigned int) gm_GameTicks) == 0) {
		d3ps_Delete((char*) obj);
		return;
	}
	d3_FrameDepthBuffers.d3_FrameFaceCount += obj->count * 2;
	D3_FRAME_VERTEX_COUNT += obj->count * 4;
	cnt = 0;
	for (i = 0; i < obj->count; i++) {
		particle = obj->particles + i;
		if ((particle->flags & 1) && particle->color[3] > 0) {
			obj->textures[cnt++] =
				particle->variant > 0 ? (char*) ts_GetFrame(obj->texture_index, particle->variant) : obj->texture;
			obj->visible[cnt - 1] = particle;
		}
	}
	d3_ComposeObserverMatrix(obj->matrix, (obj->flags & 0x20) ? 0 : (char*) d3_ActiveCamera, 0, matrix);
	(*(int(__stdcall**)(void*, int, float*))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x94))(
		d3_Direct3DDevice8,
		0x100,
		matrix
	);
	for (k = 0; k < cnt; k++) {
		texture = obj->textures[k];
		if (texture != 0) {
			(*(int(__stdcall**)(void*, int, void*))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0xf4))(
				d3_Direct3DDevice8,
				0,
				*(void**) (texture + 0x50)
			);
			d3_SetRenderMaterialState(
				*(unsigned char*) (texture + 0x58),
				*(unsigned char*) (texture + 0x5a) & 1,
				*(int*) (texture + 0x6c),
				(*(unsigned char*) (texture + 0x5a) >> 1) & 1,
				1
			);
			if (cnt - k > d3_RenderVertexBufferCapacity - d3_RenderVertexBufferCursor) {
				d3_RenderVertexBufferCursor = 0;
			}
			cur = d3_RenderVertexBufferCursor;
			emitted = 0;
			if ((unsigned char) d3_RenderVertexFvf & 0x20) {
				float* vertex;
				EFFECT_PARTICLE* p1;

				(*(int(__stdcall**)(void*, int, unsigned int, void**, int))(*(char**) d3_particle_Storage.tp_d3_RenderVertexBuffer + 0x2c))(
					d3_particle_Storage.tp_d3_RenderVertexBuffer,
					d3_RenderVertexStride* cur,
					(cnt - k) * d3_RenderVertexStride,
					(void**) &vertex,
					cur ? 0x1000 : 0x2000
				);
				for (i = k; i < cnt; i++) {
					if (obj->textures[i] == obj->textures[k]) {
						int a;

						p1 = obj->visible[i];
						vertex[0] = p1->x;
						vertex[1] = p1->y;
						vertex[2] = p1->z;
						vertex[3] = p1->size;
						if (texture[0x5a] & 1) {
							a = p1->color[3];
							((unsigned int*) vertex)[4] =
								((unsigned int) a << 24) | (((p1->color[2] * a) >> 8 & 0xff) << 16) |
								(((p1->color[1] * a) >> 8 & 0xff) << 8) | ((p1->color[0] * a) >> 8 & 0xff);
						}
						else {
							((unsigned int*) vertex)[4] = *(unsigned int*) p1->color;
						}
						vertex += 5;
						emitted++;
						if (i > k) {
							obj->textures[i] = 0;
						}
					}
				}
			}
			else {
				float* vertex2;
				EFFECT_PARTICLE* p2;
				float size;

				size = 0.0f;
				(*(int(__stdcall**)(void*, int, unsigned int, void**, int))(*(char**) d3_particle_Storage.tp_d3_RenderVertexBuffer + 0x2c))(
					d3_particle_Storage.tp_d3_RenderVertexBuffer,
					d3_RenderVertexStride* cur,
					(cnt - k) * d3_RenderVertexStride,
					(void**) &vertex2,
					cur ? 0x1000 : 0x2000
				);
				for (i = k; i < cnt; i++) {
					if (obj->textures[i] == obj->textures[k]) {
						int a;

						p2 = obj->visible[i];
						vertex2[0] = p2->x;
						vertex2[1] = p2->y;
						vertex2[2] = p2->z;
						size += p2->size;
						if (texture[0x5a] & 1) {
							a = p2->color[3];
							((unsigned int*) vertex2)[3] =
								((unsigned int) a << 24) | (((p2->color[2] * a) >> 8 & 0xff) << 16) |
								(((p2->color[1] * a) >> 8 & 0xff) << 8) | ((p2->color[0] * a) >> 8 & 0xff);
						}
						else {
							((unsigned int*) vertex2)[3] = *(unsigned int*) p2->color;
						}
						vertex2 += 4;
						emitted++;
						if (i > k) {
							obj->textures[i] = 0;
						}
					}
				}
				size /= emitted;
				(*(int(__stdcall**)(void*, int, int))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0xc8))(
					d3_Direct3DDevice8,
					0x9a,
					*(int*) &size
				);
			}
			(*(int(__stdcall**)(void*))(*(char**) d3_particle_Storage.tp_d3_RenderVertexBuffer + 0x30))(
				d3_particle_Storage.tp_d3_RenderVertexBuffer
			);
			(*(int(__stdcall**)(void*, int, int, int))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x118))(
				d3_Direct3DDevice8,
				1,
				d3_RenderVertexBufferCursor,
				emitted
			);
			d3_RenderVertexBufferCursor += cnt;
			obj->textures[k] = 0;
		}
	}
	d3_SceneCtxData.d3_RenderedVertexCount += cnt;
	d3_ModelListTables.d3_RenderedFaceCount += cnt;
}

/* ADDRESS: GOLDDETL 0x00448470 */
void d3_RenderSceneList(void)
{
	char* p;
	char* next;

	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8d, 1);
	((SetStreamSourceFn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x14c / 4])(
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8),
		0,
		d3_particle_Storage.tp_d3_RenderVertexBuffer,
		d3_RenderVertexStride
	);
	((SetVertexShaderFn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x130 / 4])(
		(d3_Direct3DDevice8),
		d3_RenderVertexFvf
	);
	for (p = d3_SceneRenderListHeadSentinel.next; p != d3_particle_Storage.d3ps_Tail; p = next) {
		next = *(char**) (p + 0x314);
		d3ps_Add2DrawingQueue(p);
	}
	((SetStreamSourceFn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
							  ->vtbl)[0x14c / 4])((d3_Direct3DDevice8), 0, 0, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8d, 0);
}

#endif
#pragma data_seg(".text")

/* ADDRESS: GOLDTL 0x00452c60 */
/* ADDRESS: GOLD 0x00456340 */
/* ADDRESS: GOLDDE 0x00456350 */
/* ADDRESS: GOLDDETL 0x00448510 */
unsigned char d3ps_UpdEmitterSphere(PARTICLE_EMITTER* emitter, unsigned int tick)
{
	EMITTER_PARTICLE* particle;
	int spawned_count;
	char active_flags;
	int frame_count;
	int slot_index;
	int spawn_limit;
	int age;
	float radial_speed;
	float elapsed_ticks;
	float r;
	float min_spawn_radius;
	float max_spawn_radius;
	float scratch_vector[4];
	float direction_length;

	frame_count = 1;
	if (emitter->lastUpdateTick == tick) {
		return 1;
	}
	direction_length = sqrt(
		emitter->radialSpeedVector[0] * emitter->radialSpeedVector[0] +
		emitter->radialSpeedVector[1] * emitter->radialSpeedVector[1] +
		emitter->radialSpeedVector[2] * emitter->radialSpeedVector[2]
	);
	radial_speed = direction_length;
	if (emitter->startRadius > emitter->endRadius) {
		radial_speed = -radial_speed;
	}
	spawn_limit = (emitter->animationAndSpawnFlags & 0x80) ? (int) (emitter->count * emitter->particleCapacityFraction)
														   : emitter->count;
	if (emitter->textureInfo != 0 && ((EMITTER_TEXTURE_INFO*) emitter->textureInfo)->frameCount > 0) {
		frame_count = ((EMITTER_TEXTURE_INFO*) emitter->textureInfo)->frameCount;
	}
	emitter->fadeInReciprocal = 1.0f / emitter->fadeInEndAge;
	emitter->fadeOutReciprocal = 1.0f / (emitter->lifetimeEndAge - emitter->fadeOutStartAge);
	emitter->radiusSpanReciprocal = 1.0f / (float) fabs(emitter->endRadius - emitter->startRadius);
	particle = emitter->particles;
	spawned_count = 0;
	for (slot_index = 0; slot_index < emitter->count; slot_index++, particle++) {
		if (!(particle->flags & 1)) {
			if (spawned_count >= spawn_limit) {
				continue;
			}
			if ((emitter->animationAndSpawnFlags & 0x80) && !(emitter->completionAndSpawnFlags & 2)) {
				continue;
			}
			spawned_count++;
			particle->positionPhaseX = RANDOM_PHASE();
			particle->positionPhaseY = RANDOM_PHASE();
			particle->positionPhaseZ = RANDOM_PHASE();
			particle->sizePhase = RANDOM_PHASE();
			particle->opacityPhase = RANDOM_PHASE();
			particle->animationFrame = (slot_index % frame_count);
			particle->red = ((rand() & emitter->colorRandomMask) + emitter->baseRed);
			particle->green = ((rand() & emitter->colorRandomMask) + emitter->baseGreen);
			particle->blue = ((rand() & emitter->colorRandomMask) + emitter->baseBlue);
			particle->alpha = 0;
			particle->lastUpdateTick = tick;
			scratch_vector[0] = RANDOM_UNIT() - 0.5f;
			scratch_vector[1] = RANDOM_UNIT() - 0.5f;
			scratch_vector[2] = RANDOM_UNIT() - 0.5f;
			vNormalize(scratch_vector);
			if (!(emitter->animationAndSpawnFlags & 0x60)) {
				particle->birthTick = tick;
				particle->positionX = scratch_vector[0] * (emitter->startRadius * 1.0f);
				particle->positionY = scratch_vector[1] * (emitter->startRadius * 1.0f);
				particle->positionZ = scratch_vector[2] * (emitter->startRadius * 1.0f);
			}
			else {
				r = RANDOM_UNIT();
				particle->birthTick = (int) ((double) tick - emitter->lifetimeEndAge * r);
				min_spawn_radius = MIN(emitter->startRadius, emitter->endRadius);
				max_spawn_radius = MAX(emitter->startRadius, emitter->endRadius);
				r = min_spawn_radius + (max_spawn_radius - min_spawn_radius) * r;
				particle->positionX = scratch_vector[0] * r;
				particle->positionY = scratch_vector[1] * r;
				particle->positionZ = scratch_vector[2] * r;
			}
			particle->velocityX = scratch_vector[0] * radial_speed;
			particle->velocityY = scratch_vector[1] * radial_speed;
			particle->velocityZ = scratch_vector[2] * radial_speed;
			scratch_vector[0] = RANDOM_UNIT();
			scratch_vector[1] = RANDOM_UNIT();
			scratch_vector[2] = RANDOM_UNIT();
			scratch_vector[0] *= emitter->initialVelocityRangeX;
			scratch_vector[1] *= emitter->initialVelocityRangeY;
			scratch_vector[2] *= emitter->initialVelocityRangeZ;
			particle->velocityX += scratch_vector[0];
			particle->velocityY += scratch_vector[1];
			particle->velocityZ += scratch_vector[2];
			scratch_vector[0] = sin(particle->positionPhaseX);
			scratch_vector[1] = sin(particle->positionPhaseY);
			scratch_vector[2] = sin(particle->positionPhaseZ);
			scratch_vector[3] = sin(particle->sizePhase);
			/* The native update stores the point size before the active flag. */
			active_flags = *(volatile char*) &particle->flags | 1;
			particle->renderPositionX = scratch_vector[0] * emitter->positionAmplitudeX + particle->positionX;
			particle->renderPositionY = scratch_vector[1] * emitter->positionAmplitudeY + particle->positionY;
			particle->renderPositionZ = scratch_vector[2] * emitter->positionAmplitudeZ + particle->positionZ;
			*(volatile float*) &particle->pointSize =
				scratch_vector[3] * emitter->sizeAmplitude + emitter->basePointSize;
			*(volatile char*) &particle->flags = active_flags;
		}
		else {
			unsigned int tick_delta;

			tick_delta = tick - particle->lastUpdateTick;
			elapsed_ticks = tick_delta;
			if (elapsed_ticks > 150.0f) {
				particle->birthTick += tick - particle->lastUpdateTick;
				elapsed_ticks = 0.0f;
			}
			age = (tick - particle->birthTick);
			particle->lastUpdateTick = tick;
			if (emitter->animationAndSpawnFlags & 0x1f) {
				particle->animationFrame = ((age / (emitter->animationAndSpawnFlags & 0x1f)) % frame_count);
			}
			particle->positionPhaseX += elapsed_ticks * emitter->positionPhaseRateX;
			particle->positionPhaseY += elapsed_ticks * emitter->positionPhaseRateY;
			particle->positionPhaseZ += elapsed_ticks * emitter->positionPhaseRateZ;
			particle->sizePhase += elapsed_ticks * emitter->sizePhaseRate;
			particle->positionPhaseX = fmod(particle->positionPhaseX, 6.2831854820251465);
			particle->positionPhaseY = fmod(particle->positionPhaseY, 6.2831854820251465);
			particle->positionPhaseZ = fmod(particle->positionPhaseZ, 6.2831854820251465);
			particle->sizePhase = fmod(particle->sizePhase, 6.2831854820251465);
			particle->opacityPhase =
				fmod(particle->opacityPhase + elapsed_ticks * emitter->opacityPhaseRate, 6.2831854820251465);
			particle->velocityX += elapsed_ticks * emitter->accelerationX;
			particle->velocityY += elapsed_ticks * emitter->accelerationY;
			particle->velocityZ += elapsed_ticks * emitter->accelerationZ;
			scratch_vector[0] = emitter->baseVelocityX + particle->velocityX;
			scratch_vector[1] = emitter->baseVelocityY + particle->velocityY;
			scratch_vector[2] = emitter->baseVelocityZ + particle->velocityZ;
			particle->positionX += elapsed_ticks * scratch_vector[0];
			particle->positionY += elapsed_ticks * scratch_vector[1];
			particle->positionZ += elapsed_ticks * scratch_vector[2];
			scratch_vector[0] = sin(particle->positionPhaseX);
			scratch_vector[1] = sin(particle->positionPhaseY);
			scratch_vector[2] = sin(particle->positionPhaseZ);
			scratch_vector[3] = sin(particle->sizePhase);
			particle->renderPositionX = scratch_vector[0] * emitter->positionAmplitudeX + particle->positionX;
			particle->renderPositionY = scratch_vector[1] * emitter->positionAmplitudeY + particle->positionY;
			particle->renderPositionZ = scratch_vector[2] * emitter->positionAmplitudeZ + particle->positionZ;
			particle->pointSize = scratch_vector[3] * emitter->sizeAmplitude + emitter->basePointSize;
			particle->opacity = (float) sin(particle->opacityPhase) * emitter->opacityAmplitude + emitter->baseOpacity;
			if ((emitter->positionLimitZ < 0.0f && particle->renderPositionZ < emitter->positionLimitZ) ||
				(emitter->positionLimitZ > 0.0f && particle->renderPositionZ > emitter->positionLimitZ)) {
				particle->renderPositionZ = emitter->positionLimitZ;
				particle->velocityX *= emitter->limitVelocityScaleX;
				particle->velocityY *= emitter->limitVelocityScaleY;
				particle->velocityZ *= emitter->limitVelocityScaleZ;
			}
			if (age < emitter->fadeInEndAge) {
				particle->alpha = (char) MAX(
					0.0f,
					MIN(255.0f,
						(1.0f - (float) (emitter->fadeInEndAge - age) * emitter->fadeInReciprocal) * particle->opacity)
				);
			}
			else if (age < emitter->fadeOutStartAge) {
				particle->alpha = (char) MAX(0.0f, MIN(255.0f, particle->opacity));
			}
			else if (age < emitter->lifetimeEndAge) {
				r = (float) (emitter->lifetimeEndAge - age) * particle->opacity;
				particle->alpha = (char) MAX(0.0f, MIN(255.0f, r * emitter->fadeOutReciprocal));
			}
			else {
				particle->flags = particle->flags & 0xfe;
				emitter->expiredCount++;
			}
		}
	}
	if (emitter->animationAndSpawnFlags & 0x20) {
		emitter->animationAndSpawnFlags = emitter->animationAndSpawnFlags & 0xdf;
	}
	if (emitter->completionAndSpawnFlags & 2) {
		emitter->completionAndSpawnFlags = emitter->completionAndSpawnFlags & 0xfd;
	}
	emitter->lastUpdateTick = tick;
	return ((emitter->completionAndSpawnFlags & 1) && emitter->expiredCount >= spawn_limit) ? 0 : 1;
}

/* Emitter update, drift variant: spawn random-angle particles aimed along a
   random direction, integrate live slots by the elapsed time, fade and retire
   expired slots. Returns 0 once the slot budget is filled. */
/* ADDRESS: GOLDTL 0x00453470 */
/* ADDRESS: GOLD 0x00456b50 */
/* ADDRESS: GOLDDE 0x00456b60 */
/* ADDRESS: GOLDDETL 0x00448d20 */
char d3ps_UpdEmitterCylinder(void* emitter_arg, unsigned int tick)
{
	char* emitter;
	char* particle;
	int spawned_count;
	int frame_count;
	int slot_index;
	int spawn_limit;
	int age;
	float elapsed_ticks;
	float drift_speed;
	float spawn_scale;
	float direction_length;
	float scratch_vector[4];

	emitter = emitter_arg;
	frame_count = 1;
	if (((D3_PARTICLE_EMITTER*) emitter)->tickOrColor.s32 == tick) {
		return 1;
	}
	direction_length = sqrt(
		((D3_PARTICLE_EMITTER*) emitter)->radialSpeedX * ((D3_PARTICLE_EMITTER*) emitter)->radialSpeedX +
		((D3_PARTICLE_EMITTER*) emitter)->radialSpeedY * ((D3_PARTICLE_EMITTER*) emitter)->radialSpeedY +
		((D3_PARTICLE_EMITTER*) emitter)->radialSpeedZ * ((D3_PARTICLE_EMITTER*) emitter)->radialSpeedZ
	);
	drift_speed = direction_length;
	if (((D3_PARTICLE_EMITTER*) emitter)->animationAndSpawnFlags & 0x80) {
		spawn_limit =
			((float) ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity *
			 ((D3_PARTICLE_EMITTER*) emitter)->particleCapacityFraction);
	}
	else {
		spawn_limit = ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity;
	}
	if ((int) ((D3_PARTICLE_EMITTER*) emitter)->textureInfo != 0 &&
		*(unsigned char*) ((int) ((D3_PARTICLE_EMITTER*) emitter)->textureInfo + TEXTURE_FRAME_COUNT) > 0) {
		frame_count = *(unsigned char*) ((int) ((D3_PARTICLE_EMITTER*) emitter)->textureInfo + TEXTURE_FRAME_COUNT);
	}
	((D3_PARTICLE_EMITTER*) emitter)->fadeInReciprocal = 1.0f / (float) ((D3_PARTICLE_EMITTER*) emitter)->fadeInEndAge;
	((D3_PARTICLE_EMITTER*) emitter)->fadeOutReciprocal =
		1.0f /
		(float) (((D3_PARTICLE_EMITTER*) emitter)->lifetimeEndAge - ((D3_PARTICLE_EMITTER*) emitter)->fadeOutStartAge);
	((D3_PARTICLE_EMITTER*) emitter)->spanReciprocal = 1.0f / ((D3_PARTICLE_EMITTER*) emitter)->shapeExtentZ;
	((D3_PARTICLE_EMITTER*) emitter)->endToStartRadiusRatio =
		((D3_PARTICLE_EMITTER*) emitter)->shapeExtentY / ((D3_PARTICLE_EMITTER*) emitter)->shapeExtentX;
	particle = ((D3_PARTICLE_EMITTER*) emitter)->particles;
	spawned_count = 0;
	for (slot_index = 0; slot_index < ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity;
		 slot_index++, particle += PARTICLE_STRIDE) {
		if (!(((D3_EMITTER_PARTICLE*) particle)->flags & 1)) {
			if (spawned_count >= spawn_limit) {
				continue;
			}
			if (((D3_PARTICLE_EMITTER*) emitter)->animationAndSpawnFlags & 0x80 &&
				!(((D3_PARTICLE_EMITTER*) emitter)->completionAndSpawnFlags & 2)) {
				continue;
			}
			spawned_count++;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseX = RANDOM_PHASE();
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseY = RANDOM_PHASE();
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ = RANDOM_PHASE();
			((D3_EMITTER_PARTICLE*) particle)->sizePhase = RANDOM_PHASE();
			((D3_EMITTER_PARTICLE*) particle)->opacityPhase = RANDOM_PHASE();
			((D3_EMITTER_PARTICLE*) particle)->animationFrame = (slot_index % frame_count);
			((D3_EMITTER_PARTICLE*) particle)->red =
				(unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[3]) +
				((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[2];
			((D3_EMITTER_PARTICLE*) particle)->green =
				(unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[3]) +
				((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[1];
			((D3_EMITTER_PARTICLE*) particle)->blue =
				(unsigned char) (rand() & ((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[3]) +
				((D3_PARTICLE_EMITTER*) emitter)->colorBaseAndRandomMask.u8[0];
			((D3_EMITTER_PARTICLE*) particle)->alpha.u8 = 0;
			((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
			scratch_vector[0] = RANDOM_UNIT() - 0.5f;
			scratch_vector[1] = RANDOM_UNIT() - 0.5f;
			scratch_vector[2] = 0.0f;
			vNormalize(scratch_vector);
			if (!(((D3_PARTICLE_EMITTER*) emitter)->animationAndSpawnFlags & 0x60)) {
				((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 = tick;
				spawn_scale = RANDOM_SCALED(((D3_PARTICLE_EMITTER*) emitter)->shapeExtentX);
				((D3_EMITTER_PARTICLE*) particle)->positionX = scratch_vector[0] * spawn_scale;
				((D3_EMITTER_PARTICLE*) particle)->positionY = scratch_vector[1] * spawn_scale;
				((D3_EMITTER_PARTICLE*) particle)->positionZ = scratch_vector[2] * spawn_scale;
				if (((D3_PARTICLE_EMITTER*) emitter)->shapeExtentX != 0.0f) {
					spawn_scale = spawn_scale * ((D3_PARTICLE_EMITTER*) emitter)->endToStartRadiusRatio;
				}
				else {
					((D3_EMITTER_PARTICLE*) particle)->positionX = 0.0f;
					((D3_EMITTER_PARTICLE*) particle)->positionY = 0.0f;
					((D3_EMITTER_PARTICLE*) particle)->positionZ = 0.0f;
					spawn_scale = RANDOM_SCALED(((D3_PARTICLE_EMITTER*) emitter)->shapeExtentY);
				}
				scratch_vector[0] = scratch_vector[0] * spawn_scale;
				scratch_vector[1] = scratch_vector[1] * spawn_scale;
				scratch_vector[2] = ((D3_PARTICLE_EMITTER*) emitter)->shapeExtentZ;
				scratch_vector[0] -= ((D3_EMITTER_PARTICLE*) particle)->positionX;
				scratch_vector[1] -= ((D3_EMITTER_PARTICLE*) particle)->positionY;
				scratch_vector[2] -= ((D3_EMITTER_PARTICLE*) particle)->positionZ;
				vNormalize(scratch_vector);
				((D3_EMITTER_PARTICLE*) particle)->velocityX = scratch_vector[0] * drift_speed;
				((D3_EMITTER_PARTICLE*) particle)->velocityY = scratch_vector[1] * drift_speed;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ = scratch_vector[2] * drift_speed;
			}
			else {
				if (((D3_PARTICLE_EMITTER*) emitter)->shapeExtentX != 0.0f) {
					spawn_scale = RANDOM_SCALED(((D3_PARTICLE_EMITTER*) emitter)->shapeExtentX);
					((D3_EMITTER_PARTICLE*) particle)->positionX = scratch_vector[0] * spawn_scale;
					((D3_EMITTER_PARTICLE*) particle)->positionY = scratch_vector[1] * spawn_scale;
					((D3_EMITTER_PARTICLE*) particle)->positionZ = scratch_vector[2] * spawn_scale;
					spawn_scale = spawn_scale * ((D3_PARTICLE_EMITTER*) emitter)->endToStartRadiusRatio;
				}
				else {
					((D3_EMITTER_PARTICLE*) particle)->positionX = 0.0f;
					((D3_EMITTER_PARTICLE*) particle)->positionY = 0.0f;
					((D3_EMITTER_PARTICLE*) particle)->positionZ = 0.0f;
					spawn_scale = RANDOM_SCALED(((D3_PARTICLE_EMITTER*) emitter)->shapeExtentY);
				}
				scratch_vector[0] = scratch_vector[0] * spawn_scale;
				scratch_vector[1] = scratch_vector[1] * spawn_scale;
				scratch_vector[2] = ((D3_PARTICLE_EMITTER*) emitter)->shapeExtentZ;
				scratch_vector[0] -= ((D3_EMITTER_PARTICLE*) particle)->positionX;
				scratch_vector[1] -= ((D3_EMITTER_PARTICLE*) particle)->positionY;
				scratch_vector[2] -= ((D3_EMITTER_PARTICLE*) particle)->positionZ;
				vNormalize(scratch_vector);
				spawn_scale = RANDOM_UNIT();
				((D3_EMITTER_PARTICLE*) particle)->birthTick.s32 =
					((double) tick - (float) ((D3_PARTICLE_EMITTER*) emitter)->lifetimeEndAge * spawn_scale);
				spawn_scale = spawn_scale * ((D3_PARTICLE_EMITTER*) emitter)->shapeExtentZ;
				((D3_EMITTER_PARTICLE*) particle)->positionX += scratch_vector[0] * spawn_scale;
				((D3_EMITTER_PARTICLE*) particle)->positionY += scratch_vector[1] * spawn_scale;
				((D3_EMITTER_PARTICLE*) particle)->positionZ += scratch_vector[2] * spawn_scale;
				((D3_EMITTER_PARTICLE*) particle)->velocityX = scratch_vector[0] * drift_speed;
				((D3_EMITTER_PARTICLE*) particle)->velocityY = scratch_vector[1] * drift_speed;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ = scratch_vector[2] * drift_speed;
			}
			scratch_vector[0] = RANDOM_UNIT();
			scratch_vector[1] = RANDOM_UNIT();
			scratch_vector[2] = RANDOM_UNIT();
			scratch_vector[0] *= ((D3_PARTICLE_EMITTER*) emitter)->initialVelocityRangeX;
			scratch_vector[1] *= ((D3_PARTICLE_EMITTER*) emitter)->initialVelocityRangeY;
			scratch_vector[2] *= ((D3_PARTICLE_EMITTER*) emitter)->initialVelocityRangeZ;
			((D3_EMITTER_PARTICLE*) particle)->velocityX += scratch_vector[0];
			((D3_EMITTER_PARTICLE*) particle)->velocityY += scratch_vector[1];
			((D3_EMITTER_PARTICLE*) particle)->velocityZ += scratch_vector[2];
			scratch_vector[0] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseX);
			scratch_vector[1] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseY);
			scratch_vector[2] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ);
			scratch_vector[3] = sin(((D3_EMITTER_PARTICLE*) particle)->sizePhase);
			((D3_EMITTER_PARTICLE*) particle)->renderPositionX =
				scratch_vector[0] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeX +
				((D3_EMITTER_PARTICLE*) particle)->positionX;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionY =
				scratch_vector[1] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeY +
				((D3_EMITTER_PARTICLE*) particle)->positionY;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 =
				scratch_vector[2] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeZ +
				((D3_EMITTER_PARTICLE*) particle)->positionZ;
			((D3_EMITTER_PARTICLE*) particle)->pointSize =
				scratch_vector[3] * ((D3_PARTICLE_EMITTER*) emitter)->sizeAmplitude +
				((D3_PARTICLE_EMITTER*) emitter)->basePointSize.f32;
			((D3_EMITTER_PARTICLE*) particle)->flags |= 1;
		}
		else {
			unsigned int tick_delta;

			tick_delta = tick - ((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick;
			elapsed_ticks = tick_delta;
			if (elapsed_ticks > 150.0f) {
				((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 +=
					tick - ((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick;
				elapsed_ticks = 0.0f;
			}
			age = (tick - ((D3_EMITTER_PARTICLE*) particle)->birthTick.u32);
			((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
			if (((D3_PARTICLE_EMITTER*) emitter)->animationAndSpawnFlags & 0x1f) {
				((D3_EMITTER_PARTICLE*) particle)->animationFrame =
					((age / (((D3_PARTICLE_EMITTER*) emitter)->animationAndSpawnFlags & 0x1f)) % frame_count);
			}
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseX +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->positionPhaseRateX;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseY +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->positionPhaseRateY;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->positionPhaseRateZ;
			((D3_EMITTER_PARTICLE*) particle)->sizePhase +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->sizePhaseRate;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseX =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseX, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseY =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseY, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) particle)->sizePhase =
				fmod(((D3_EMITTER_PARTICLE*) particle)->sizePhase, 6.2831854820251465);
			((D3_EMITTER_PARTICLE*) particle)->opacityPhase = fmod(
				((D3_EMITTER_PARTICLE*) particle)->opacityPhase +
					elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->opacityPhaseRate,
				6.2831854820251465
			);
			((D3_EMITTER_PARTICLE*) particle)->velocityX +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->accelerationX;
			((D3_EMITTER_PARTICLE*) particle)->velocityY +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->accelerationY;
			((D3_EMITTER_PARTICLE*) particle)->velocityZ +=
				elapsed_ticks * ((D3_PARTICLE_EMITTER*) emitter)->accelerationZ;
			scratch_vector[0] =
				((D3_PARTICLE_EMITTER*) emitter)->baseVelocityX + ((D3_EMITTER_PARTICLE*) particle)->velocityX;
			scratch_vector[1] =
				((D3_PARTICLE_EMITTER*) emitter)->baseVelocityY + ((D3_EMITTER_PARTICLE*) particle)->velocityY;
			scratch_vector[2] =
				((D3_PARTICLE_EMITTER*) emitter)->baseVelocityZ + ((D3_EMITTER_PARTICLE*) particle)->velocityZ;
			((D3_EMITTER_PARTICLE*) particle)->positionX += elapsed_ticks * scratch_vector[0];
			((D3_EMITTER_PARTICLE*) particle)->positionY += elapsed_ticks * scratch_vector[1];
			((D3_EMITTER_PARTICLE*) particle)->positionZ += elapsed_ticks * scratch_vector[2];
			scratch_vector[0] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseX);
			scratch_vector[1] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseY);
			scratch_vector[2] = sin(((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ);
			scratch_vector[3] = sin(((D3_EMITTER_PARTICLE*) particle)->sizePhase);
			((D3_EMITTER_PARTICLE*) particle)->renderPositionX =
				scratch_vector[0] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeX +
				((D3_EMITTER_PARTICLE*) particle)->positionX;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionY =
				scratch_vector[1] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeY +
				((D3_EMITTER_PARTICLE*) particle)->positionY;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 =
				scratch_vector[2] * ((D3_PARTICLE_EMITTER*) emitter)->positionAmplitudeZ +
				((D3_EMITTER_PARTICLE*) particle)->positionZ;
			((D3_EMITTER_PARTICLE*) particle)->pointSize =
				scratch_vector[3] * ((D3_PARTICLE_EMITTER*) emitter)->sizeAmplitude +
				((D3_PARTICLE_EMITTER*) emitter)->basePointSize.f32;
			((D3_EMITTER_PARTICLE*) particle)->opacity =
				((D3_PARTICLE_EMITTER*) emitter)->opacityAmplitude *
					(float) sin(((D3_EMITTER_PARTICLE*) particle)->opacityPhase) +
				((D3_PARTICLE_EMITTER*) emitter)->baseOpacity;
			if ((((D3_PARTICLE_EMITTER*) emitter)->positionLimitZ.f32 < 0.0f &&
				 ((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 <
					 ((D3_PARTICLE_EMITTER*) emitter)->positionLimitZ.f32) ||
				(((D3_PARTICLE_EMITTER*) emitter)->positionLimitZ.f32 > 0.0f &&
				 ((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 >
					 ((D3_PARTICLE_EMITTER*) emitter)->positionLimitZ.f32)) {
				((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.s32 =
					((D3_PARTICLE_EMITTER*) emitter)->positionLimitZ.s32;
				((D3_EMITTER_PARTICLE*) particle)->velocityX *= ((D3_PARTICLE_EMITTER*) emitter)->limitVelocityScaleX;
				((D3_EMITTER_PARTICLE*) particle)->velocityY *= ((D3_PARTICLE_EMITTER*) emitter)->limitVelocityScaleY;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ *= ((D3_PARTICLE_EMITTER*) emitter)->limitVelocityScaleZ;
			}
			if (age < ((D3_PARTICLE_EMITTER*) emitter)->fadeInEndAge) {
				particle[0x4f] = (char) MAX(
					0.0f,
					MIN(255.0f,
						(1.0f - (float) (((D3_PARTICLE_EMITTER*) emitter)->fadeInEndAge - age) *
									((D3_PARTICLE_EMITTER*) emitter)->fadeInReciprocal) *
							*(float*) (particle + 0x44))
				);
			}
			else if (age < ((D3_PARTICLE_EMITTER*) emitter)->fadeOutStartAge) {
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, *(float*) (particle + 0x44)));
			}
			else if (age < ((D3_PARTICLE_EMITTER*) emitter)->lifetimeEndAge) {
				particle[0x4f] = (char) MAX(
					0.0f,
					MIN(255.0f,
						(float) (((D3_PARTICLE_EMITTER*) emitter)->lifetimeEndAge - age) * *(float*) (particle + 0x44) *
							((D3_PARTICLE_EMITTER*) emitter)->fadeOutReciprocal)
				);
			}
			else {
				((D3_EMITTER_PARTICLE*) particle)->flags &= 0xfe;
				(((D3_PARTICLE_EMITTER*) emitter)->f_20.s32)++;
			}
		}
	}
	if (((D3_PARTICLE_EMITTER*) emitter)->animationAndSpawnFlags & 0x20) {
		((D3_PARTICLE_EMITTER*) emitter)->animationAndSpawnFlags &= 0xdf;
	}
	if (((D3_PARTICLE_EMITTER*) emitter)->completionAndSpawnFlags & 2) {
		((D3_PARTICLE_EMITTER*) emitter)->completionAndSpawnFlags &= 0xfd;
	}
	((D3_PARTICLE_EMITTER*) emitter)->tickOrColor.u32 = tick;
	return (((D3_PARTICLE_EMITTER*) emitter)->completionAndSpawnFlags & 1) &&
				   ((D3_PARTICLE_EMITTER*) emitter)->f_20.s32 >= spawn_limit
			   ? 0
			   : 1;
}

/* Emitter update: integrate every particle slot by the elapsed time, retire
   expired slots, replenish the pool up to the wanted count and write the
   transformed positions. Returns 0 once the slot budget is filled. */
/* ADDRESS: GOLDTL 0x00453d80 */
/* ADDRESS: GOLD 0x00457450 */
/* ADDRESS: GOLDDE 0x00457460 */
/* ADDRESS: GOLDDETL 0x00449630 */
unsigned char d3ps_UpdEmitterBox(void* emitterArg, unsigned int tick)
{
	D3_PARTICLE_EMITTER* emitter;
	char* particle;
	int slot_index;
	int frame_count;
	int spawned_count;
	int spawn_limit;
	int age;
	float elapsed_ticks;
	float fade_factor;
	float random_age_fraction;

	float scratch_vector[4];
	float phase_x;
	float phase_y;
	float phase_z;
	float size_phase;

	emitter = emitterArg;
	frame_count = 1;
	if (emitter->tickOrColor.s32 == tick) {
		return 1;
	}
	if (emitter->animationAndSpawnFlags & 0x80) {
		spawn_limit = ((float) emitter->particleCapacity * emitter->particleCapacityFraction);
	}
	else {
		spawn_limit = emitter->particleCapacity;
	}
	if (emitter->textureInfo != 0 && *(unsigned char*) (emitter->textureInfo + TEXTURE_FRAME_COUNT) > 0) {
		frame_count = *(unsigned char*) (emitter->textureInfo + TEXTURE_FRAME_COUNT);
	}
	emitter->fadeInReciprocal = 1.0f / (float) emitter->fadeInEndAge;
	emitter->fadeOutReciprocal = 1.0f / (float) (emitter->lifetimeEndAge - emitter->fadeOutStartAge);
	particle = emitter->particles;
	spawned_count = 0;
	slot_index = 0;
	while (slot_index < emitter->particleCapacity) {
		if (!(((D3_EMITTER_PARTICLE*) particle)->flags & 1)) {
			if (spawned_count < spawn_limit &&
				(!(emitter->animationAndSpawnFlags & 0x80) || emitter->completionAndSpawnFlags & 2)) {
				spawned_count++;
				((D3_EMITTER_PARTICLE*) particle)->positionPhaseX =
					TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT);
				((D3_EMITTER_PARTICLE*) particle)->positionPhaseY =
					TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT);
				((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ =
					TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT);
				((D3_EMITTER_PARTICLE*) particle)->sizePhase = TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT);
				((D3_EMITTER_PARTICLE*) particle)->opacityPhase = TWO_PI_FLOAT * ((float) rand() * RAND_TO_UNIT_FLOAT);
				((D3_EMITTER_PARTICLE*) particle)->animationFrame = (slot_index % frame_count);
				((D3_EMITTER_PARTICLE*) particle)->red =
					(unsigned char) (rand() & emitter->colorBaseAndRandomMask.u8[3]) +
					emitter->colorBaseAndRandomMask.u8[2];
				((D3_EMITTER_PARTICLE*) particle)->green =
					(unsigned char) (rand() & emitter->colorBaseAndRandomMask.u8[3]) +
					emitter->colorBaseAndRandomMask.u8[1];
				((D3_EMITTER_PARTICLE*) particle)->blue =
					(unsigned char) (rand() & emitter->colorBaseAndRandomMask.u8[3]) +
					emitter->colorBaseAndRandomMask.u8[0];
				((D3_EMITTER_PARTICLE*) particle)->alpha.u8 = 0;
				((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
				scratch_vector[0] = 2.0f * ((float) rand() * RAND_TO_UNIT_FLOAT) - 1.0f;
				scratch_vector[1] = 2.0f * ((float) rand() * RAND_TO_UNIT_FLOAT) - 1.0f;
				scratch_vector[2] = 2.0f * ((float) rand() * RAND_TO_UNIT_FLOAT) - 1.0f;
				((D3_EMITTER_PARTICLE*) particle)->positionX = scratch_vector[0] * emitter->shapeExtentX;
				((D3_EMITTER_PARTICLE*) particle)->positionY = scratch_vector[1] * emitter->shapeExtentY;
				((D3_EMITTER_PARTICLE*) particle)->positionZ = scratch_vector[2] * emitter->shapeExtentZ;
				if (emitter->animationAndSpawnFlags & 0x40) {
					random_age_fraction = (float) rand() * RAND_TO_UNIT_FLOAT;
					((D3_EMITTER_PARTICLE*) particle)->birthTick.s32 =
						((float) tick - random_age_fraction * (float) emitter->lifetimeEndAge);
				}
				else {
					((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 = tick;
				}
				((D3_EMITTER_PARTICLE*) particle)->velocityX = (float) rand() * RAND_TO_UNIT_FLOAT;
				((D3_EMITTER_PARTICLE*) particle)->velocityY = (float) rand() * RAND_TO_UNIT_FLOAT;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ = (float) rand() * RAND_TO_UNIT_FLOAT;
				((D3_EMITTER_PARTICLE*) particle)->velocityX *= emitter->initialVelocityRangeX;
				((D3_EMITTER_PARTICLE*) particle)->velocityY *= emitter->initialVelocityRangeY;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ *= emitter->initialVelocityRangeZ;
				((D3_EMITTER_PARTICLE*) particle)->flags |= 1;
			}
		}
		else {
			elapsed_ticks = (tick - ((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick);
			if (elapsed_ticks > 150.0f) {
				((D3_EMITTER_PARTICLE*) particle)->birthTick.u32 +=
					tick - ((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick;
				elapsed_ticks = 0.0f;
			}
			((D3_EMITTER_PARTICLE*) particle)->lastUpdateTick = tick;
			if (emitter->animationAndSpawnFlags & 0x1f) {
				((D3_EMITTER_PARTICLE*) particle)->animationFrame =
					((int) (tick - ((D3_EMITTER_PARTICLE*) particle)->birthTick.u32) /
					 (emitter->animationAndSpawnFlags & 0x1f) % frame_count);
			}
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseX += elapsed_ticks * emitter->positionPhaseRateX;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseY += elapsed_ticks * emitter->positionPhaseRateY;
			((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ += elapsed_ticks * emitter->positionPhaseRateZ;
			((D3_EMITTER_PARTICLE*) particle)->sizePhase += elapsed_ticks * emitter->sizePhaseRate;
			phase_x = ((D3_EMITTER_PARTICLE*) particle)->positionPhaseX =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseX, TWO_PI_DOUBLE);
			phase_y = ((D3_EMITTER_PARTICLE*) particle)->positionPhaseY =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseY, TWO_PI_DOUBLE);
			phase_z = ((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ =
				fmod(((D3_EMITTER_PARTICLE*) particle)->positionPhaseZ, TWO_PI_DOUBLE);
			size_phase = ((D3_EMITTER_PARTICLE*) particle)->sizePhase =
				fmod(((D3_EMITTER_PARTICLE*) particle)->sizePhase, TWO_PI_DOUBLE);
			((D3_EMITTER_PARTICLE*) particle)->opacityPhase = fmod(
				((D3_EMITTER_PARTICLE*) particle)->opacityPhase + elapsed_ticks * emitter->opacityPhaseRate,
				TWO_PI_DOUBLE
			);
			((D3_EMITTER_PARTICLE*) particle)->velocityX += elapsed_ticks * emitter->accelerationX;
			((D3_EMITTER_PARTICLE*) particle)->velocityY += elapsed_ticks * emitter->accelerationY;
			((D3_EMITTER_PARTICLE*) particle)->velocityZ += elapsed_ticks * emitter->accelerationZ;
			scratch_vector[0] = emitter->baseVelocityX + ((D3_EMITTER_PARTICLE*) particle)->velocityX;
			scratch_vector[1] = emitter->baseVelocityY + ((D3_EMITTER_PARTICLE*) particle)->velocityY;
			scratch_vector[2] = emitter->baseVelocityZ + ((D3_EMITTER_PARTICLE*) particle)->velocityZ;
			((D3_EMITTER_PARTICLE*) particle)->positionX += elapsed_ticks * scratch_vector[0];
			((D3_EMITTER_PARTICLE*) particle)->positionY += elapsed_ticks * scratch_vector[1];
			((D3_EMITTER_PARTICLE*) particle)->positionZ += elapsed_ticks * scratch_vector[2];
			scratch_vector[0] = sin(phase_x);
			scratch_vector[1] = sin(phase_y);
			scratch_vector[2] = sin(phase_z);
			scratch_vector[3] = sin(size_phase);
			((D3_EMITTER_PARTICLE*) particle)->renderPositionX =
				emitter->positionAmplitudeX * scratch_vector[0] + ((D3_EMITTER_PARTICLE*) particle)->positionX;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionY =
				emitter->positionAmplitudeY * scratch_vector[1] + ((D3_EMITTER_PARTICLE*) particle)->positionY;
			((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 =
				emitter->positionAmplitudeZ * scratch_vector[2] + ((D3_EMITTER_PARTICLE*) particle)->positionZ;
			((D3_EMITTER_PARTICLE*) particle)->pointSize =
				emitter->sizeAmplitude * scratch_vector[3] + emitter->basePointSize.f32;
			((D3_EMITTER_PARTICLE*) particle)->opacity =
				emitter->opacityAmplitude * (float) sin(((D3_EMITTER_PARTICLE*) particle)->opacityPhase) +
				emitter->baseOpacity;
			if ((emitter->positionLimitZ.f32 < 0.0f &&
				 ((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 < emitter->positionLimitZ.f32) ||
				(emitter->positionLimitZ.f32 > 0.0f &&
				 ((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.f32 > emitter->positionLimitZ.f32)) {
				((D3_EMITTER_PARTICLE*) particle)->renderPositionZ.s32 = emitter->positionLimitZ.s32;
				((D3_EMITTER_PARTICLE*) particle)->velocityX *= emitter->limitVelocityScaleX;
				((D3_EMITTER_PARTICLE*) particle)->velocityY *= emitter->limitVelocityScaleY;
				((D3_EMITTER_PARTICLE*) particle)->velocityZ *= emitter->limitVelocityScaleZ;
			}
			age = (tick - ((D3_EMITTER_PARTICLE*) particle)->birthTick.u32);
			if (age < emitter->fadeInEndAge) {
				fade_factor = 1.0f - (float) (emitter->fadeInEndAge - age) * emitter->fadeInReciprocal;
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, fade_factor * *(float*) (particle + 0x44)));
			}
			else if (age < emitter->fadeOutStartAge) {
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, *(float*) (particle + 0x44)));
			}
			else if (age < emitter->lifetimeEndAge) {
				fade_factor = (float) (emitter->lifetimeEndAge - age) * emitter->fadeOutReciprocal;
				particle[0x4f] = (char) MAX(0.0f, MIN(255.0f, fade_factor * *(float*) (particle + 0x44)));
			}
			else {
				((D3_EMITTER_PARTICLE*) particle)->flags &= 0xfe;
				(emitter->f_20.s32)++;
			}
		}
		slot_index++;
		particle += PARTICLE_STRIDE;
	}
	if (emitter->animationAndSpawnFlags & 0x20) {
		emitter->animationAndSpawnFlags &= 0xdf;
	}
	if (emitter->completionAndSpawnFlags & 2) {
		emitter->completionAndSpawnFlags &= 0xfd;
	}
	emitter->tickOrColor.u32 = tick;
	return (emitter->completionAndSpawnFlags & 1) && emitter->f_20.s32 >= spawn_limit ? 0 : 1;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00454460 */
/* ADDRESS: GOLDDETL 0x00449d10 */
/* ADDRESS: GOLD 0x00457b20 */
/* ADDRESS: GOLDDE 0x00457b30 */
int d3ps_CreateEmitter(
	int particleParameter,
	int effectPosition,
	int entryCount,
	int assetName,
	int* textureFlags,
	int particleSetting,
	int* emitterSettings
)
{
	D3_PARTICLE_SYSTEM* s;
	int v;

	s = 0;
	v = *emitterSettings;
	if (v == D3_EMITTER_MODE_DIRECTED) {
		s = ((D3_PARTICLE_SYSTEM * (*)(int, int, int, int, int, int) ) d3ps_Create)(
			entryCount,
			assetName,
			(int) textureFlags,
			particleSetting,
			particleParameter,
			(int) d3ps_UpdEmitterSphere
		);
	}
	else if (v == D3_EMITTER_MODE_DRIFT) {
		s = ((D3_PARTICLE_SYSTEM * (*)(int, int, int, int, int, int) ) d3ps_Create)(
			entryCount,
			assetName,
			(int) textureFlags,
			particleSetting,
			particleParameter,
			(int) d3ps_UpdEmitterCylinder
		);
	}
	else if (v == D3_EMITTER_MODE_STEPPED) {
		s = ((D3_PARTICLE_SYSTEM * (*)(int, int, int, int, int, int) ) d3ps_Create)(
			entryCount,
			assetName,
			(int) textureFlags,
			particleSetting,
			particleParameter,
			(int) d3ps_UpdEmitterBox
		);
	}
	if (s != 0) {
		d3ps_SetPosition((char*) s, (float*) effectPosition);
		particleSetting = 0xa4;
		textureFlags = (int*) ((char*) s + EMITTER_SETTINGS);
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (textureFlags);
			const char* copy_src_ = (const char*) (emitterSettings);
			int copy_len_ = (int) (particleSetting);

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
			mov edi, textureFlags    ; edi = destination
			mov esi, emitterSettings ; esi = source
			mov ebx, particleSetting ; ebx = byte count
			lea ecx, [edi+edi*2]     ; ecx = 3 * destination
			and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx             ; bytes left after the head
			jle short copy_tail      ; too short for the aligned path: do it all bytewise
			rep movsb                ; copy one byte at a time
			mov ecx, ebx             ; ecx = bytes after the head
			and ebx, 3               ; ebx = tail bytes
			shr ecx, 2               ; ecx = whole dwords
			rep movsd                ; copy four bytes at a time
copy_tail:
			add ecx, ebx             ; ecx = remaining bytes
			rep movsb                ; copy one byte at a time
		}
		/* clang-format on */
#endif
		d3_SetEffectDirection((char*) s, (int) ((char*) s + EMITTER_SETTINGS + 0x40), 0);
		if (((char*) s)[EMITTER_SETTINGS + 0xa1] & 1) {
			s->f_20 = 0;
			((char*) s)[EMITTER_SETTINGS + 0xa1] |= 2;
		}
	}
	return (int) s;
}
#pragma optimize("", on)

/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")
