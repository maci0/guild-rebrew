/* clang-format off */
#define CreateParticle CreateParticle_in_header
#include "Develop/client_types.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_building_anim_slot.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include <stdlib.h>
#include "Develop/Units/d3/d3_gold_scene_visit.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

#if !defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/command/command_internal.h"
#endif
#include "Develop/Units/Error/error.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <windows.h>
#include "Develop/rebrew_types.h"
#include "Develop/rebrew_globals.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/d3_camera.h"
#undef CreateParticle

#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
/* clang-format on */

#define VA_40EFF0 ((int) AttachAnimLooped)
#define NO_TEXTURES ((int) &d3_NoTextures)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#if defined(REBREW_GOLD)
#define EMITTER_AMPLITUDE_OFFSET 0x40
#endif

#if !defined(REBREW_GOLD)
#define EMITTER_AMPLITUDE_OFFSET 0x48
#endif

#if defined(REBREW_GOLD)
#define EMITTER_PHASESPEED_OFFSET 0x50
#endif

#if !defined(REBREW_GOLD)
#define EMITTER_PHASESPEED_OFFSET 0x58
#endif

#if defined(REBREW_GOLD)
#define EMITTER_ACCELERATION_OFFSET 0x90
#endif

#if !defined(REBREW_GOLD)
#define EMITTER_ACCELERATION_OFFSET 0x98
#endif

#if defined(REBREW_GOLD)
#define EMITTER_RANDOM_VELOCITY 0x84
#endif

#if !defined(REBREW_GOLD)
#define EMITTER_RANDOM_VELOCITY 0x8c
#endif

#if defined(REBREW_GOLD)
#define EMITTER_PLANE 0x9c
#endif

#if !defined(REBREW_GOLD)
#define EMITTER_PLANE 0xa4
#endif

#if defined(REBREW_GOLD)
/* Offset of the texture-mode bits in the emitter object. */
#define TEXTURE_MODE_BITS 0xcc
#endif

#if !defined(REBREW_GOLD)
/* Offset of the texture-mode bits in the emitter object. */
#define TEXTURE_MODE_BITS 0xd4
#endif

#if defined(REBREW_GOLD)
#define EMITTER_FLAGS_OFFSET 0xcc
#endif

#if !defined(REBREW_GOLD)
#define EMITTER_FLAGS_OFFSET 0xd4
#endif

#if defined(REBREW_GOLD)
#define EMITTER_MAX_TRIGGER 0xac
#endif

#if !defined(REBREW_GOLD)
#define EMITTER_MAX_TRIGGER 0xb4
#endif

/* SIZE 0xc4 */
typedef struct {
	int list[0x20];
	int count;
	char name[0x40];
} Query;

/* SIZE 0xcc */
typedef struct {
	char name[0x40];
	char name2[0x80];
	int a;
	int b;
	int found;
} Query_AttachAnimLoopedToAll;

/* SIZE 0xcc */
struct query_40f400 {
	char name[0x40];
	char found[0x80];
	int count;
	int result;
	char flag;
};

/* SIZE 0xcc */
struct query_40f4b0 {
	char name[0x40];
	char found[0x80];
	int count;
	int result;
	char flag;
};

typedef struct {
	float velocity_x;
	float velocity_y;
	float velocity_z;
	int pad0c;
	float position_x;
	float position_y;
	float position_z;
	int pad1c;
	int pad20;
	int pad24;
	int pad28;
	int pad2c;
	int spawn_time;
	int pad34;
	float next_position_x;
	float next_position_y;
	float next_position_z;
	int pad44;
	float point_size;
	unsigned char blue;
	unsigned char green;
	unsigned char red;
	unsigned char alpha;
	unsigned char unknown50[4];
} PARTICLE;

typedef struct {
	unsigned char pad00[0x28];
	PARTICLE* items;
#if defined(REBREW_GOLD)
	unsigned char pad2c[0xd0 - 0x2c];
	int count;
	unsigned char padd4[0xe4 - 0xd4];
#else
	unsigned char pad2c[0xd8 - 0x2c];
	int count;
	unsigned char pade0[0xe4 - 0xdc];
#endif
	int initial_point_size;
} PARTICLE_CTX;

typedef union {
	unsigned int word;
	struct {
		unsigned char a, b, c, d;
	} bytes;
} Flags;

typedef union {
	unsigned int word;
	float value;
} Channel;

typedef struct {
	float x00, x04, x08;
	int pad0c;
	unsigned int x10, x14, x18;
	char pad1c[0x1c];
	unsigned int x38;
	Channel x3c;
	unsigned int x40;
	char pad44[0x0b];
	unsigned char x4f;
	char pad50[4];
} Particle;

typedef struct {
	char pad00[0x28];
	Particle* items;
} Emitter;

#if !defined(REBREW_GOLD)
/* SIZE 0x217 */
typedef struct {
	char pad[0x216];
	unsigned char b0 : 2;
	unsigned char b2 : 1;
} S40fe00;

/* SIZE 0x217 */
typedef struct {
	char pad[0x216];
	unsigned char b0 : 2;
} S40fe50;

#endif
typedef struct EMITTER_CONFIG EMITTER_CONFIG;

/* 0xa4 bytes at g_14cfb60. */
/* SIZE 0xa4 */
struct EMITTER_CONFIG {
	int head;
	char pad4[0x30];
	float f10;
	float f50;
	float f30;
	float v60;
	float v64;
	float v68;
	char pad4c[0x34];
	float one;
	char pad84[8];
	float f255;
	int n14;
	int na0;
	int nb4;
	unsigned char b9c;
	unsigned char b9d;
	unsigned char b9e;
	unsigned char b9f;
	unsigned char flags;
	unsigned char pada1[3];
};

/* The 24-byte fill is the hand-written alignment prelude (lea ecx,[edi+edi*2]
 * / and 3 / sub ebx,ecx / jle / rep stosb / rep stosd / rep stosb). A plain
 * memset emits only two reps. Same block as m_init. */
union word4 {
	int* p;
	unsigned char b[4];
	int bits;
};

#if defined(REBREW_GOLD)
/* SIZE 0x2 */
typedef struct {
	unsigned char kind : 5;
	unsigned char flag5 : 1;
	unsigned char flag6 : 1;
	unsigned char flag7 : 1;
	unsigned char flag8 : 1;
} EVT_EMITTER_FLAGS;

typedef struct {
	char pad[0xcc];
	unsigned char fillKind : 5;
	unsigned char initFill : 1;
} EMITTER_INIT_FILL;

#endif
typedef struct {
	unsigned char textureMode : 5;
	unsigned char flag5 : 1;
	unsigned char flag6 : 1;
	unsigned char isTrigger : 1;
	unsigned char triggerOnce : 1;
} EMITTER_MODE_FLAGS;

#if defined(REBREW_GOLD)
/* SIZE 0xcd */
typedef struct {
	char pad[0xcc];
	unsigned char b0 : 6;
	unsigned char b6 : 1;
} S410600;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_GOLD)
/* Emitter tail: time alpha at +0xc0, xyz at +0xc4. */
typedef struct {
	char pad_0[0xc0];
	float time_alpha;
	int positionX;
	int positionY;
	int positionZ;
} EMITTER_TIME_ALPHA;

#endif
#pragma pack(pop)

#if !defined(REBREW_GOLD)
/* SIZE 0xd5 */
typedef struct {
	char pad[0xd4];
	unsigned char b0 : 5;
	unsigned char initFill : 1;
} EMITTER_INIT_FILL;

/* SIZE 0xd5 */
typedef struct {
	char pad[0xd4];
	unsigned char b0 : 6;
	unsigned char rebirthFill : 1;
} EMITTER_REBIRTH_FILL;

#endif
typedef struct {
	unsigned char pad_000[EMITTER_FLAGS_OFFSET];
	unsigned char rest : 7;
	unsigned char f7 : 1;
} H_4106b0;

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, void (*cb)(void), Query* context);
#endif

#if defined(REBREW_GOLD)
char* d3_CreateSceneModelObject(char* parent, float* pos, float* rot, char* name);
char d3_UpdateObjectLighting(char* o);
#endif

#if !defined(REBREW_GOLD)
void d3_CreateSceneModelObject(int, int*, float*, int);
#endif
void d3_TransformPoint(char*, char*, char*);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_SetNodePosition(char* h, float* pos);
void d3_SetObjectRotation(char* h, float* v);
void d3_ReplaceObjectModel(char* object, int model_name);
int gm_EntityAccumulate(void*);
int gm_RemoveLinkedNodeById(int*, int);
int d3_RemoveObjectAnim(int);
extern char SelectTextureSet(void* e, void* o, unsigned char lod, char refresh);
extern char str_empty[];
extern unsigned char d3_NoTextures;
void d3_BlendSceneLightingPreset(int, float, float, int);
int d3_StartCameraFlight(int duration, int count, ...);
void d3_CreateFlightAnimation(int, int, int, int*);
int d3_DestroyRain(int value);
extern Emitter* d3_CreateParticleSystem(int, const char*, Flags, float, int, void (*)(void));
/* d3_StopCameraFlight: d3_FreeObjectAnimation(d3_ActiveCamera); zero [0x6310e8] and [0x6310e4]. */
void d3_FreeObjectAnimation(void*);
extern EMITTER_CONFIG evt_DefaultEmitterConfig;
void d3_CreateParticleEmitter(int a, float* b, int c, int d, int tag, float e, EMITTER_CONFIG* buf);

#if !defined(REBREW_GOLD)
int ecmd_KillParticle(int cmd);
void ecmd_SetBlocked(void);
void ecmd_SetTransient(void);
void ecmd_KillEmitter(void);
void evt_SetEmitterDirection(void);
void SetEmitterSize(void);
void d3_UpdateParticleTimeAndAlpha(void);
void evt_SetEmitterColor(void);
void evt_SetEmitterFlags(void);
void evt_SetEmitterInitFill(void);
void evt_SetEmitterRebirthFill(void);
void evt_SetEmitterTriggerOnce(void);
void d3_TriggerEmitter(void);
#endif
void d3_RemoveCameraAnim();
int SetBlocked();
int SetTransient();
void CreateEmitter();
int SetEmitterInitFill();
int SetEmitterRebirthFill();

#if !defined(REBREW_GOLD)
void CreateObject(int* x, int* y, int* z, int* nameRef);
#endif

EMITTER_CONFIG evt_DefaultEmitterConfig;

#if !defined(REBREW_GOLD)
#define d3_FindSceneObject ((int (*)(int, int, int, int)) d3_FindSceneObject)
#endif
/* ADDRESS: GOLDDETL 0x0040d3b0 */
/* ADDRESS: GOLDDE 0x0040d680 */
int GetObjectHandle(int* id)
{
	char buf[0x200];
	int r;

	r = (int) d3_FindSceneObject(0, 0x140, 0, *id);
	if (r == 0) {
		sprintf(buf, "GetObjectHandle: Could not find object '%s'", *id);
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), buf);
		return 0;
	}
	return r;
}
#if !defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

/* ADDRESS: GOLDDETL 0x0040d410 */
/* ADDRESS: GOLDDE 0x0040d6e0 */
int d3_CollectMatchingSubObjects(char* name, char* query)
{
	if (strstr(name, query + 0x84) != 0) {
		((char**) query)[*(int*) (query + 0x80)] = name;
		(*(int*) (query + 0x80))++;
	}
	return *(int*) (query + 0x80) < 0x20;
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
/* ADDRESS: GOLDDETL 0x0040d460 */
/* ADDRESS: GOLDDE 0x0040d730 */
int GetRndObjectHandle(char** name)
{
	Query q;

	memset(&q, 0, sizeof(q));
	strcpy(q.name, *name);
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x140, d3_CollectMatchingSubObjects, &q);
	if (q.count == 0) {
		return 0;
	}
	return q.list[rand() % q.count];
}
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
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
/* ADDRESS: GOLD 0x0040d7b0 */
/* ADDRESS: GOLDTL 0x0040e6e0 */
/* ADDRESS: GOLDDETL 0x0040d4e0 */
/* ADDRESS: GOLDDE 0x0040d7b0 */
int GetRndSubObjectHandle(int* a, char** name)
{
	Query q;

	if (*a == 0) {
		return 0;
	}
	if (!m_is_tracked((void*) *a)) {
		return 0;
	}
	memset(&q, 0, sizeof(q));
	strcpy(q.name, *name);
	d3_VisitSceneObjects(d3_ActiveScene, *a, 0x340, d3_CollectMatchingSubObjects, &q);
	if (q.count == 0) {
		return 0;
	}
	return q.list[rand() % q.count];
}
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif

#if !defined(REBREW_GOLD)
#define d3_FindSceneObject ((int (*)(int, int, int, char*)) d3_FindSceneObject)
#endif
/* ADDRESS: GOLDDETL 0x0040d590 */
/* ADDRESS: GOLDDE 0x0040d860 */
int ecmd_GetSubObjectHandle(int* parent, char** name)
{
	char buf[0x200];
	int handle;

	handle = (int) d3_FindSceneObject(*parent, 0x140, 0, *name);
	if (handle == 0) {
		sprintf(buf, "GetSubObjectHandle: Could not find object '%s'", *name);
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), buf);
	}
	return handle;
}
#if !defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0040d8d0 */
/* ADDRESS: GOLDDE 0x0040d8d0 */
char* CreateObject(int* x, int* y, int* z, char** model)
{
	int pos[4];
	int rot[3];
	char* createdObject;

	rot[0] = 0;
	pos[0] = *x;
	pos[1] = *y;
	pos[2] = *z;
	rot[1] = 0;
	rot[2] = 0;
	createdObject = d3_CreateSceneModelObject(0, (float*) pos, (float*) rot, *model);
	if (createdObject) {
		d3_UpdateObjectLighting(createdObject);
	}
	return createdObject;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0040d600 */
void CreateObject(int* x, int* y, int* z, int* nameRef)
{
	float rotation[3];
	int position[4];

	rotation[0] = 0.0f;
	rotation[1] = 0.0f;
	position[0] = *x;
	position[1] = *y;
	rotation[2] = 0.0f;
	position[2] = *z;
	d3_CreateSceneModelObject(0, position, rotation, *nameRef);
}

#endif
#if defined(REBREW_GOLD)
#define d3_UpdateObjectLighting ((void (*)(int)) d3_UpdateObjectLighting)
#endif
/* ADDRESS: GOLDDETL 0x0040d660 */
/* ADDRESS: GOLDDE 0x0040d940 */
int CreateObjectAtDummy(int* a1, char** dummy)
{
	char transformedPosition[0x10];
#if defined(REBREW_GOLD)
	int createdObject;
#endif

	if (*dummy == 0) {
		return 0;
	}
	d3_TransformPoint(*dummy, *dummy + 0x4c, transformedPosition);
#if defined(REBREW_GOLD)
	createdObject =
		((int (*)(int, char*, char*, int)) d3_CreateSceneModelObject)(0, transformedPosition, *dummy + 0x84, *a1);
	if (createdObject != 0) {
		d3_UpdateObjectLighting(createdObject);
	}
	return createdObject;
#else
	return ((int (*)(int, char*, char*, int)) d3_CreateSceneModelObject)(0, transformedPosition, *dummy + 0x84, *a1);
#endif
}
#if defined(REBREW_GOLD)
#undef d3_UpdateObjectLighting
#endif

/* ADDRESS: GOLDDETL 0x0040d6b0 */
/* ADDRESS: GOLD 0x0040d9a0 */
/* ADDRESS: GOLDDE 0x0040d9a0 */
int CreateObjectGroupAtDummy(char** name, char** a)
{
	float rot[3];
	float pos[4];
	int h;

	if (*a == 0) {
		return 0;
	}
	d3_TransformPoint(*a, *a + 0x4c, pos);
	h = ((int (*)(char* name, int a, int b)) d3_LoadObjectFile)(*name, 0, 0);
	d3_SetNodePosition((char*) h, pos);
	d3_GetObjectEulerRotation(*a, rot);
	d3_SetObjectRotation((char*) h, rot);
#if defined(REBREW_GOLD)
	if (h != 0) {
		d3_UpdateObjectHierarchyLighting((char*) h);
	}
#endif
	return h;
}

/* ADDRESS: GOLDDETL 0x0040d720 */
/* ADDRESS: GOLDDE 0x0040da10 */
int ecmd_KillObject(void* objectRef)
{
	void* p;

	p = *(void**) objectRef;
	if (p != 0) {
		d3_DestroyObject((p));
		return 1;
	}
	evt_LogScriptError(
		((int*) evt_CurrentScript),
		*(int*) ((char*) ((int*) evt_CurrentScript) + 0x118),
		"ecmd_KillObject: Could not find object to kill..."
	);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040d760 */
/* ADDRESS: GOLDDE 0x0040da50 */
int ecmd_SetPos(char** objectRef, int* posX, int* posY, int* posZ)
{
	if (*objectRef != 0) {
		*(int*) (*objectRef + 0x4c) = *posX;
		*(int*) (*objectRef + 0x50) = *posY;
		*(int*) (*objectRef + 0x54) = *posZ;
		d3_SetNodePosition(*objectRef, *objectRef + 0x4c);
		return 0;
	}
	evt_LogScriptError(
		evt_CurrentScript,
		*(int*) (evt_CurrentScript + 0x118),
		"ecmd_SetPos: Could not find object to set pos..."
	);
	return 0;
}

/* ADDRESS: GOLDTL 0x0040e9c0 */
/* ADDRESS: GOLDDETL 0x0040d7c0 */
/* ADDRESS: GOLDDE 0x0040dab0 */
int ecmd_SetAngle(char** a, float* x, float* y, float* z)
{
	if (*a != 0) {
		*(float*) (*a + 0x84) = *x * 0.017453292f;
		*(float*) (*a + 0x88) = *y * 0.017453292f;
		*(float*) (*a + 0x8c) = *z * 0.017453292f;
#if defined(REBREW_GOLD)
		*(unsigned char*) (*a + 0x210) |= 4;
#else
		*(unsigned char*) (*a + 0x214) |= 4;
#endif
		return 0;
	}
	evt_LogScriptError(
		evt_CurrentScript,
		*(int*) (evt_CurrentScript + 0x118),
		"ecmd_SetAngle: Could not find object to set the angle..."
	);
	return 0;
}

/* ADDRESS: GOLD 0x0040db30 */
/* ADDRESS: GOLDTL 0x0040ea40 */
/* ADDRESS: GOLDDETL 0x0040d840 */
/* ADDRESS: GOLDDE 0x0040db30 */
int ecmd_MoveObject(char** a, int* x, int* y, int* z, int* w)
{
	if (*a != 0) {
		d3_AnimateObjectToTransform(
			*a,
			*x,
			*y,
			*z,
			*(float*) (*a + 0x84),
			*(float*) (*a + 0x88),
			*(float*) (*a + 0x8c),
			*w,
			0
		);
		return 0;
	}
	evt_LogScriptError(
		evt_CurrentScript,
		*(int*) (evt_CurrentScript + 0x118),
		"ecmd_MoveObject: Could not find object to move..."
	);
	return 0;
}

/* ADDRESS: GOLD 0x0040dbb0 */
/* ADDRESS: GOLDTL 0x0040eac0 */
/* ADDRESS: GOLDDETL 0x0040d8c0 */
/* ADDRESS: GOLDDE 0x0040dbb0 */
char** ecmd_RotateObject(char** a, int* x, int* y, int* z, int* w)
{
	if (*a != 0) {
		d3_AnimateObjectToTransform(
			*a,
			*(float*) (*a + 0x4c),
			*(float*) (*a + 0x50),
			*(float*) (*a + 0x54),
			*x * 0.017453292f,
			*y * 0.017453292f,
			*z * 0.017453292f,
			*w,
			0
		);
		return a;
	}
	evt_LogScriptError(
		evt_CurrentScript,
		*(int*) (evt_CurrentScript + 0x118),
		"ecmd_RotateObject: Could not find object to rotate..."
	);
	return a;
}

/* ADDRESS: GOLD 0x0040dc30 */
/* ADDRESS: GOLDTL 0x0040eb40 */
/* ADDRESS: GOLDDETL 0x0040d940 */
/* ADDRESS: GOLDDE 0x0040dc30 */
int ecmd_MoveObjectRelative(char** a, int* x, int* y, int* z, int* w)
{
	if (*a != 0) {
		d3_AnimateObjectToTransform(
			*a,
			*x + *(float*) (*a + 0x4c),
			*y + *(float*) (*a + 0x50),
			*z + *(float*) (*a + 0x54),
			*(float*) (*a + 0x84),
			*(float*) (*a + 0x88),
			*(float*) (*a + 0x8c),
			*w,
			0
		);
		return 0;
	}
	evt_LogScriptError(
		evt_CurrentScript,
		*(int*) (evt_CurrentScript + 0x118),
		"ecmd_MoveObjectRelative: Could not find object to move..."
	);
	return 0;
}

/* ADDRESS: GOLD 0x0040dcb0 */
/* ADDRESS: GOLDTL 0x0040ebc0 */
/* ADDRESS: GOLDDETL 0x0040d9c0 */
/* ADDRESS: GOLDDE 0x0040dcb0 */
int ecmd_RotateObjectRelative(char** a, int* x, int* y, int* z, int* w)
{
	if (*a != 0) {
		d3_AnimateObjectToTransform(
			*a,
			*(float*) (*a + 0x4c),
			*(float*) (*a + 0x50),
			*(float*) (*a + 0x54),
			*x * 0.017453292f + *(float*) (*a + 0x84),
			*y * 0.017453292f + *(float*) (*a + 0x88),
			*z * 0.017453292f + *(float*) (*a + 0x8c),
			*w,
			0
		);
		return 1;
	}
	evt_LogScriptError(
		evt_CurrentScript,
		*(int*) (evt_CurrentScript + 0x118),
		"ecmd_RotateObjectRelative: Could not find object to rotate..."
	);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040da60 */
/* ADDRESS: GOLDDE 0x0040dd50 */
int d3_SetSceneLightColor(int* a, int* b, int* c)
{
	d3_SceneAmbientColor.x = *a;
	d3_SceneAmbientColor.y = *b;
	d3_SceneAmbientColor.z = *c;
	UpdateSceneLighting(1);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040daa0 */
/* ADDRESS: GOLDDE 0x0040dd90 */
int LightCalc(char* p)
{
	UpdateSceneLighting(*p);
	return 1;
}

/* ADDRESS: GOLD 0x0040ddb0 */
/* ADDRESS: GOLDTL 0x0040ecc0 */
/* ADDRESS: GOLDDETL 0x0040dac0 */
/* ADDRESS: GOLDDE 0x0040ddb0 */
int ecmd_ReplaceObject(char** a, int* v)
{
	if (*a != 0) {
		d3_ReplaceObjectModel(*a, *v);
		return 1;
	}
	evt_LogScriptError(
		evt_CurrentScript,
		*(int*) (evt_CurrentScript + 0x118),
		"ecmd_ReplaceObject: Could not find object to replace..."
	);
	return 1;
}

/* ADDRESS: GOLDTL 0x0040ed00 */
/* ADDRESS: GOLDDETL 0x0040db00 */
/* ADDRESS: GOLD 0x0040ddf0 */
/* ADDRESS: GOLDDE 0x0040ddf0 */
int ecmd_LoadScene(char** filename)
{
	if (!d3_LoadScene(*filename, 0, 0)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(unsigned int*) (evt_CurrentScript + 0x118),
			"ecmd_LoadScene: Could not find scene on disk..."
		);
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x0040ed40 */
/* ADDRESS: GOLDDETL 0x0040db40 */
/* ADDRESS: GOLD 0x0040de30 */
/* ADDRESS: GOLDDE 0x0040de30 */
int AttachAnim(char** character, char** animation, int* kind)
{
#if defined(REBREW_GOLD)
#define ATTACH_ANIM_SLOTS 0x178
#else
#define ATTACH_ANIM_SLOTS 0x484
#endif
	D3_ANIMATION_OPTIONS options;
	char path[256];
	char name[256];
	char* object;
	char* draw;
	char** slot;
	int i;
	char copied;

	object = *character;
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) AttachAnim) {
		draw = *(char**) (object + 0x1ec);
		i = 0;
		slot = (char**) (draw + ATTACH_ANIM_SLOTS);
		for (; i < 3; i++, slot = (char**) ((char*) slot + 0x7c)) {
			if (*slot != 0) {
				*(void**) (evt_CurrentScript + 0xc60) = (void*) AttachAnim;
				return 0;
			}
		}
		return 0;
	}
	strcpy(path, *animation);
	strcat(path, ".baf");
	i = 0;
	do {
		copied = path[i];
		name[i] = copied;
		i++;
	} while (copied != 0);
	StripPathAndExt(name);
	if (path[0] != 0 && object != 0 && *(char**) (object + 0x1cc) != 0) {
		if (d3_FindAnimByName(name) == 0) {
			d3_LoadAnimStream(path, name, 0);
		}
		memset(&options, 0, sizeof(options));
		*(int*) &options = 0;
		options.layer = ((*kind == 0) ? 0x08 : 0);
		options.queue = 1;
		options.layer |= 0x10;
		options.mode = 0;
		options.reverse = 0;
		options.loop = 1;
		d3_AttachAnimationToContext(*(char**) (object + 0x1cc), name, options);
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) AttachAnim;
	}
	return 0;
#undef ATTACH_ANIM_SLOTS
}

/* ADDRESS: GOLDTL 0x0040eed0 */
/* ADDRESS: GOLDDETL 0x0040dcd0 */
/* ADDRESS: GOLDDE 0x0040dfc0 */
int PreloadAnim(char*** arg1, char** arg2)
{
	D3_ANIMATION_OPTIONS opt;
	char buf1[0x100];
	char buf2[0x100];
	char* anim;
	char* obj;

	obj = (char*) *arg1;
	strcpy(buf1, *arg2);
	strcat(buf1, ".baf");
	strcpy(buf2, buf1);
	anim = StripPathAndExt(buf2);
	if (buf1[0] != 0 && obj != 0 && *(char**) (obj + 0x1cc) != 0) {
		if (d3_FindAnimByName(buf2) == 0) {
			d3_LoadAnimStream(buf1, buf2, 0);
		}
		memset(&opt, 0, sizeof(opt));
		*(int*) &opt = 0;
		opt.layer = 0x10;
		opt.queue = 1;
		opt.mode = 0;
		opt.reverse = 0;
		opt.loop = 1;
		d3_AttachAnimationToContext(*(char**) (obj + 0x1cc), anim, opt);
		d3_RemoveObjectAnimation(*(char**) (obj + 0x1cc), anim);
	}
	return 0;
}

/* ADDRESS: GOLD 0x0040e0e0 */
/* ADDRESS: GOLDTL 0x0040eff0 */
/* ADDRESS: GOLDDETL 0x0040ddf0 */
/* ADDRESS: GOLDDE 0x0040e0e0 */
int AttachAnimLooped(char** character, char** animation, int* kind)
{
	D3_ANIMATION_OPTIONS options;
	char path[256];
	char name[256];
	char resolved[256];
	char* object;
	char* short_name;
	char* draw;
	char** slot;
	int i;
	char copied;

	object = *character;
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) AttachAnimLooped) {
		draw = *(char**) (object + 0x1ec);
		/* Native pointer-cell views; complete slot records remain unresolved. */
#ifdef REBREW_GOLD
		slot = (char**) (draw + 0x178);
#else
		slot = (char**) (draw + 0x484);
#endif
		for (i = 0; i < 3; i++, slot = (char**) ((char*) slot + 0x7c)) {
			if (draw != 0 && *slot != 0) {
				*(void**) (evt_CurrentScript + 0xc60) = (void*) AttachAnimLooped;
				return 0;
			}
		}
		return 0;
	}
	strcpy(path, *animation);
	strcat(path, ".baf");
	i = 0;
	do {
		copied = path[i];
		name[i] = copied;
		i++;
	} while (copied != 0);
	short_name = StripPathAndExt(name);
	if (short_name != 0) {
		strcpy(resolved, short_name);
	}
	if (path[0] != 0 && object != 0 && *(char**) (object + 0x1cc) != 0) {
		if (d3_FindAnimByName(name) == 0) {
			d3_LoadAnimStream(path, name, 0);
		}
		memset(&options, 0, sizeof(options));
		*(int*) &options = 0;
		options.queue = 1;
		options.layer = *kind == 1 ? 0x10 : 0;
		options.mode = *kind;
		options.reverse = 0;
		options.loop = 1;
		if (d3_AttachAnimationToContext(*(char**) (object + 0x1cc), name, options) == 0) {
			evt_LogScriptError(
				evt_CurrentScript,
				*(unsigned int*) (evt_CurrentScript + 0x118),
				"AttachAnimLooped(): Could not find animation-file..."
			);
		}
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) AttachAnimLooped;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0040e2b0 */
/* ADDRESS: GOLDTL 0x0040f1c0 */
/* ADDRESS: GOLDDETL 0x0040dfc0 */
/* ADDRESS: GOLDDE 0x0040e2b0 */
char d3_AttachMatchingAnimation(char* scene_object, char* motion_record)
{
	D3_ANIMATION_OPTIONS options;
	char path[256];
	char name[256];
	char resolved[256];
	char* short_name;
	char* anim;
	char* object;
	char* motion;
	int frame;
	int i;
	char copied;

	object = scene_object;
	motion = motion_record;
	if (strstr(object, motion) == 0) {
		return 1;
	}
	strcpy(path, motion + 0x40);
	strcat(path, ".baf");
	i = 0;
	do {
		copied = path[i];
		name[i] = copied;
		i++;
	} while (copied != 0);
	short_name = StripPathAndExt(name);
	if (short_name != 0) {
		strcpy(resolved, short_name);
	}
	if (path[0] != 0 && object != 0 && *(char**) (object + 0x1cc) != 0) {
		if (d3_FindAnimByName(name) == 0) {
			d3_LoadAnimStream(path, name, 0);
		}
		memset(&options, 0, sizeof(options));
		*(int*) &options = 0;
		options.queue = 1;
		options.layer = *(int*) (motion + 0xc0) == 1 ? 0x10 : 0;
		options.mode = *(int*) (motion + 0xc0);
		options.reverse = 0;
		options.loop = 1;
		anim = d3_AttachAnimationToContext(*(char**) (object + 0x1cc), name, options);
		if (anim != 0 && *(int*) (motion + 0xc4) != 0) {
			frame = rand() % (*(int*) (((D3_BUILDING_ANIM_SLOT*) anim)->f_68.s32 + 0x148) - 1);
			((D3_BUILDING_ANIM_SLOT*) anim)->f_0 = frame;
			((D3_BUILDING_ANIM_SLOT*) anim)->f_4 = frame + 1;
		}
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
#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((void (*)(int, int, int, void*, Query_AttachAnimLoopedToAll*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLDDETL 0x0040e140 */
/* ADDRESS: GOLDDE 0x0040e430 */
int AttachAnimLoopedToAll(char** name, char** name2, int* a, int* b)
{
	Query_AttachAnimLoopedToAll q;

	strcpy(q.name, *name);
	strcpy(q.name2, *name2);
	q.a = *a;
	q.b = *b;
	if (q.name[0] != 0) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, d3_AttachMatchingAnimation, &q);
	}
	return 0;
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif

/* ADDRESS: GOLDDETL 0x0040e1d0 */
/* ADDRESS: GOLDDE 0x0040e4c0 */
char d3_RemoveAnimationIfNameContains(int a, int b)
{
	if (strstr((char*) a, (char*) b) != 0) {
		d3_RemoveObjectAnim(a);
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
#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((void (*)(char*, int, int, void*, struct query_40f400*)) d3_VisitSceneObjects)
#endif
/* Script command: runs the name query callback over every object of the
 * current room. */
/* ADDRESS: GOLD 0x0040e4f0 */
/* ADDRESS: GOLDTL 0x0040f400 */
/* ADDRESS: GOLDDETL 0x0040e200 */
/* ADDRESS: GOLDDE 0x0040e4f0 */
int DetachAnimFromAll(char** args)
{
	struct query_40f400 q;

	strcpy(q.name, *args);
	strcpy(q.found, "");
	q.count = 0;
	q.result = 0;
	if (q.name[0] != 0) {
		d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0xc0, d3_RemoveAnimationIfNameContains, &q);
	}
	return 0;
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif

/* ADDRESS: GOLD 0x0040e560 */
/* ADDRESS: GOLDTL 0x0040f470 */
/* ADDRESS: GOLDDETL 0x0040e270 */
/* ADDRESS: GOLDDE 0x0040e560 */
char d3_SelectMatchingTextureSet(void* self, void* other)
{
	if (*(void**) ((char*) self + 0x1cc) != 0) {
		if (strstr((char*) self, (char*) other) != 0) {
			SelectTextureSet(self, *(void**) ((char*) self + 0x1cc), *(unsigned char*) ((char*) other + 0xc8), 1);
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x0040f4b0 */
/* ADDRESS: GOLDDETL 0x0040e2b0 */
/* ADDRESS: GOLDDE 0x0040e5a0 */
/* ADDRESS: GOLD 0x0040e5a0 */
int SelectAllTextureSets(char** args, char* pflag)
{
	struct query_40f4b0 q;

	strcpy(q.name, *args);
	q.found[0] = (*str_empty);
	q.count = 0;
	q.result = 0;
	q.flag = *pflag;
	if (q.name[0] != 0) {
		d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0xc0, d3_SelectMatchingTextureSet, &q);
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0040f530 */
/* ADDRESS: GOLDDETL 0x0040e330 */
/* ADDRESS: GOLD 0x0040e620 */
/* ADDRESS: GOLDDE 0x0040e620 */
int SetNoTextures(int* value)
{
	*(int*) NO_TEXTURES = *value;
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040e350 */
/* ADDRESS: GOLDDE 0x0040e640 */
int SetLightSet(int* a1)
{
	d3_BlendSceneLightingPreset(a1[0], 1.0f, 1.0f, 0);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040e380 */
/* ADDRESS: GOLDDE 0x0040e670 */
int SetFogSet(int* a, int* b, int* pct)
{
	d3_InterpolateSceneFog(*a, *b, MAX(MIN(*pct * 0.01f, 1.0f), 0.0f));
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040e400 */
/* ADDRESS: GOLDDE 0x0040e6f0 */
int CameraFlight(int* script_duration, int* waypoint_name_1, int* waypoint_name_2)
{
	if (((int (*)(int, int, int, int))
			 d3_StartCameraFlight)(*script_duration / 17, 2, *waypoint_name_1, *waypoint_name_2) == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"CameraFlight(): Could not find one or few dummies"
		);
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040e460 */
/* ADDRESS: GOLDDE 0x0040e750 */
int CameraFlightEnhanced(
	int* script_duration,
	int* waypoint_name_1,
	int* waypoint_name_2,
	int* waypoint_name_3,
	int* waypoint_name_4,
	int* waypoint_name_5,
	int* waypoint_name_6
)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) CameraFlightEnhanced) {
		if (d3_CameraAnimating == 0 && d3_ActiveCameraAnimation == 0) {
			return 0;
		}
		*(void**) (evt_CurrentScript + 0xc60) = (void*) CameraFlightEnhanced;
		return 0;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) CameraFlightEnhanced;
	}
	if (!((int (*)(int a, int b, int c, int d, int e, int f, int g, int h)) d3_StartCameraFlight)(
			*script_duration / 17,
			6,
			*waypoint_name_1,
			*waypoint_name_2,
			*waypoint_name_3,
			*waypoint_name_4,
			*waypoint_name_5,
			*waypoint_name_6
		)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"CameraFlight(): Could not find one or few dummies"
		);
	}
	return 1;
}

/* Script command: forwards its seven arguments to d3_StartCameraFlight, the first
 * divided by 14; while the script is suspended it re-arms itself. */
/* ADDRESS: GOLDTL 0x0040f720 */
/* ADDRESS: GOLDDETL 0x0040e520 */
/* ADDRESS: GOLD 0x0040e810 */
/* ADDRESS: GOLDDE 0x0040e810 */
int NewCameraFlight(
	int* script_duration,
	int* waypoint_name_1,
	int* waypoint_name_2,
	int* waypoint_name_3,
	int* waypoint_name_4,
	int* waypoint_name_5,
	int* waypoint_name_6
)
{
	if (evt_WaitingScriptTask != 0 && *(int (**)())(evt_WaitingScriptTask + 0x44) == (int (*)()) NewCameraFlight) {
		if (d3_CameraAnimating == 0 && d3_ActiveCameraAnimation == 0) {
			return 0;
		}
		*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) NewCameraFlight;
		return 0;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) NewCameraFlight;
	}
	((void (*)(int, int, int, int, int, int, int, int)) d3_StartCameraFlight)(
		*script_duration / 14,
		6,
		*waypoint_name_1,
		*waypoint_name_2,
		*waypoint_name_3,
		*waypoint_name_4,
		*waypoint_name_5,
		*waypoint_name_6
	);
	return 1;
#if defined(REBREW_GOLD)
#undef d3_CameraAnimating
#undef d3_ActiveCameraAnimation
#endif
}

#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#define d3_FindSceneObject(a, b, c, d) ((int) d3_FindSceneObject((char*) (a), (b), (char*) (c), (char*) (d)))
#endif
#if !defined(REBREW_GOLD)
#define d3_FindSceneObject ((int (*)(int, int, int, int)) d3_FindSceneObject)
#endif
/* ADDRESS: GOLDTL 0x0040f7c0 */
/* ADDRESS: GOLDDETL 0x0040e5c0 */
/* ADDRESS: GOLDDE 0x0040e8b0 */
int ObjectFlight(
	int* animated_object,
	int* script_duration,
	int* waypoint_name_1,
	int* waypoint_name_2,
	int* waypoint_name_3,
	int* waypoint_name_4,
	int* waypoint_name_5
)
{
	int waypoint_objects[5];
	int waypoint_index;
	int waypoint_count = 0;
	int waiting_script_task;
	int flight_handler;
	int* current_script;

	waiting_script_task = (int) evt_WaitingScriptTask;
	flight_handler = (int) ObjectFlight;
	if (waiting_script_task != 0 && *(int*) (waiting_script_task + 0x44) == flight_handler) {
		if (d3_CameraAnimating == 0 && d3_ActiveCameraAnimation == 0) {
			return 0;
		}
		*(int*) (evt_CurrentScript + 0xc60) = flight_handler;
		return 0;
	}
	current_script = (int*) evt_CurrentScript;
	if (*(int*) ((int) current_script + 0xc84) == 1) {
		*(int*) ((int) current_script + 0xc60) = flight_handler;
		current_script = (int*) evt_CurrentScript;
	}
	if (*animated_object == 0) {
		evt_LogScriptError(
			current_script,
			*(int*) ((int) current_script + 0x118),
			"ObjectFlight(): Could not find object"
		);
		return 0;
	}
	waypoint_objects[0] = d3_FindSceneObject(0, 0x140, 0, *waypoint_name_1);
	waypoint_objects[1] = d3_FindSceneObject(0, 0x140, 0, *waypoint_name_2);
	waypoint_objects[2] = d3_FindSceneObject(0, 0x140, 0, *waypoint_name_3);
	waypoint_objects[3] = d3_FindSceneObject(0, 0x140, 0, *waypoint_name_4);
	waypoint_objects[4] = d3_FindSceneObject(0, 0x140, 0, *waypoint_name_5);
	for (waypoint_index = 0; waypoint_index < 5; waypoint_index++) {
		if (waypoint_objects[waypoint_index] != 0) {
			waypoint_count++;
		}
	}
	d3_CreateFlightAnimation(*animated_object, *script_duration / 0xe, waypoint_count, waypoint_objects);
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif

#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#define d3_FindSceneObject(a, b, c, d) ((int) d3_FindSceneObject((char*) (a), (b), (char*) (c), (char*) (d)))
#endif
#if !defined(REBREW_GOLD)
#define d3_FindSceneObject ((int (*)(int, int, int, int)) d3_FindSceneObject)
#endif
/* ADDRESS: GOLDTL 0x0040f910 */
/* ADDRESS: GOLDDETL 0x0040e710 */
/* ADDRESS: GOLDDE 0x0040ea00 */
int ecmd_ZoomOnObject(int* duration, int* object_name)
{
	int handle;

	if (evt_WaitingScriptTask != 0 && *(int*) (evt_WaitingScriptTask + 0x44) == (int) ecmd_ZoomOnObject) {
		if (d3_CameraAnimating != 0 || d3_ActiveCameraAnimation != 0) {
			*(int*) (evt_CurrentScript + 0xc60) = (int) ecmd_ZoomOnObject;
			return 0;
		}
		return 0;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int*) (evt_CurrentScript + 0xc60) = (int) ecmd_ZoomOnObject;
	}
	handle = d3_FindSceneObject(0, 0x160, 0, *object_name);
	if (handle != 0) {
		d3_AnimateCameraToNode(handle, *duration / 17);
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif

/* ADDRESS: GOLDTL 0x0040f9a0 */
/* ADDRESS: GOLDDETL 0x0040e7a0 */
/* ADDRESS: GOLDDE 0x0040ea90 */
int CreateRain(int* arg)
{
	return d3_CreateRain(*arg);
}

/* ADDRESS: GOLDTL 0x0040f9b0 */
/* ADDRESS: GOLDDETL 0x0040e7b0 */
/* ADDRESS: GOLDDE 0x0040eaa0 */
int DeleteRain(int* arg)
{
	d3_DestroyRain(*arg);
	return 0;
}

/* ADDRESS: GOLDTL 0x0040f9d0 */
/* ADDRESS: GOLDDETL 0x0040e7d0 */
/* ADDRESS: GOLD 0x0040eac0 */
/* ADDRESS: GOLDDE 0x0040eac0 */
void d3_UpdateBloodParticles(PARTICLE_CTX* ctx, int current_time)
{
	int particle_index;

	double elapsed_seconds;

	for (particle_index = 0; particle_index < ctx->count; particle_index++) {

		elapsed_seconds = (unsigned int) (current_time - ctx->items[particle_index].spawn_time) * 0.001;
		ctx->items[particle_index].next_position_x =
			ctx->items[particle_index].position_x + ctx->items[particle_index].velocity_x;
		ctx->items[particle_index].next_position_y =
			ctx->items[particle_index].position_y + ctx->items[particle_index].velocity_y;
		ctx->items[particle_index].next_position_z =
			ctx->items[particle_index].position_z + ctx->items[particle_index].velocity_z;
		ctx->items[particle_index].point_size =
			(elapsed_seconds + elapsed_seconds + ctx->items[particle_index].point_size);
		ctx->items[particle_index].velocity_y = (ctx->items[particle_index].velocity_y - elapsed_seconds);
		if (ctx->items[particle_index].next_position_y < 0.0) {
			ctx->items[particle_index].next_position_x = 0.0f;
			ctx->items[particle_index].next_position_y = 100.0f;
			ctx->items[particle_index].next_position_z = 0.0f;
			ctx->items[particle_index].velocity_x = (rand() * 3.051851e-05f * 0.2 - 0.1);
			ctx->items[particle_index].velocity_y = (0.1 - (rand() * 3.051851e-05f + 1.0) * 0.2);
			ctx->items[particle_index].velocity_z = (-0.5 - ctx->items[particle_index].velocity_y);
			ctx->items[particle_index].spawn_time = current_time;
			ctx->items[particle_index].point_size = *(float*) &ctx->initial_point_size;
		}
		ctx->items[particle_index].position_x = ctx->items[particle_index].next_position_x;
		ctx->items[particle_index].position_y = ctx->items[particle_index].next_position_y;
		ctx->items[particle_index].position_z = ctx->items[particle_index].next_position_z;
		ctx->items[particle_index].alpha =
			(0.0 > ctx->items[particle_index].next_position_y * 1.5 - 20.0
				 ? 0.0
				 : ctx->items[particle_index].next_position_y * 1.5 - 20.0);
	}
}

/* ADDRESS: GOLDTL 0x0040fb80 */
/* ADDRESS: GOLDDETL 0x0040e980 */
/* ADDRESS: GOLD 0x0040ec70 */
/* ADDRESS: GOLDDE 0x0040ec70 */
Emitter* CreateParticle(int* arg)
{
	Flags flags;
	Emitter* emitter;
	int i;
	double alpha;
	float height;

	memset(&flags, 0, sizeof(flags));
	flags.bytes.c |= 3;
	flags.bytes.a = 0x7f;
	emitter = d3_CreateParticleSystem(100, "blut", flags, 1.0f, *arg, d3_UpdateBloodParticles);
	for (i = 0; i < 100; ++i) {
		height = (float) i;
		emitter->items[i].x38 = 0;
		emitter->items[i].x3c.value = height * 0.16f;
		emitter->items[i].x40 = 0;
		emitter->items[i].x10 = emitter->items[i].x38;
		emitter->items[i].x14 = emitter->items[i].x3c.word;
		emitter->items[i].x18 = emitter->items[i].x40;
		emitter->items[i].x00 = rand() * 3.051851e-5f * 0.2 - 0.1;
		emitter->items[i].x04 = 0.1 - (rand() * 3.051851e-5f + 1.0) * 0.2;
		emitter->items[i].x08 = -0.5 - emitter->items[i].x04;
		alpha = emitter->items[i].x3c.value * 1.5 - 20.0;
		emitter->items[i].x4f = (unsigned char) (0.0 > alpha ? 0.0 : alpha);
	}
	return emitter;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_FreeMeshObject ((void (*)(int)) d3_FreeMeshObject)
#endif
#if defined(REBREW_GOLD)
#define evt_LogScriptError ((void (*)(int, int, int)) evt_LogScriptError)
#endif
#if !defined(REBREW_GOLD)
#define d3_FreeMeshObject ((int (*)(int)) d3_FreeMeshObject)
#endif
#if !defined(REBREW_GOLD)
#define evt_LogScriptError ((int (*)(void*, int, char*)) evt_LogScriptError)
#endif
/* ADDRESS: GOLD 0x0040edc0 */
/* ADDRESS: GOLDDE 0x0040edc0 */
int ecmd_KillParticle(int* p)
{
	int g;

	if (m_is_tracked((void*) *p) != 0) {
		d3_FreeMeshObject(*p);
		return 0;
	}
	g = *(int*) &evt_CurrentScript;
	/* GOLD string at 0x5f2908: "ecmd_KillParticle: invalid handle..."; no named data row yet. */
	evt_LogScriptError(g, *(int*) (g + 0x118), ((int) "ecmd_KillParticle: invalid handle..."));
	return 0;
}
#if !defined(REBREW_GOLD)
#undef evt_LogScriptError
#endif
#if !defined(REBREW_GOLD)
#undef d3_FreeMeshObject
#endif
#if defined(REBREW_GOLD)
#undef evt_LogScriptError
#endif
#if defined(REBREW_GOLD)
#undef d3_FreeMeshObject
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_FreeMeshObject ((void (*)(int)) d3_FreeMeshObject)
#endif
#if defined(REBREW_GOLD)
#define evt_LogScriptError ((void (*)(int, int, int)) evt_LogScriptError)
#endif
#if !defined(REBREW_GOLD)
#define d3_FreeMeshObject ((int (*)(int)) d3_FreeMeshObject)
#endif
#if !defined(REBREW_GOLD)
#define evt_LogScriptError ((int (*)(void*, int, char*)) evt_LogScriptError)
#endif
/* ADDRESS: GOLDTL 0x0040fcd0 */
/* ADDRESS: GOLDDETL 0x0040ead0 */
int ecmd_KillParticle(int cmd)
{
	void* e;
	e = m_is_tracked(*(int*) cmd);
	if (e != 0) {
		d3_FreeMeshObject(*(int*) cmd);
	}
	else {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"ecmd_KillParticle: invalid handle..."
		);
	}
	return 0;
}
#if !defined(REBREW_GOLD)
#undef evt_LogScriptError
#endif
#if !defined(REBREW_GOLD)
#undef d3_FreeMeshObject
#endif
#if defined(REBREW_GOLD)
#undef evt_LogScriptError
#endif
#if defined(REBREW_GOLD)
#undef d3_FreeMeshObject
#endif

#endif
/* ADDRESS: GOLD 0x0040ee10 */
/* ADDRESS: GOLDTL 0x0040fd20 */
/* ADDRESS: GOLDDETL 0x0040eb20 */
/* ADDRESS: GOLDDE 0x0040ee10 */
int SetCameraToDummy(char** name)
{
	char buf[0x80];
	char* o;

	o = d3_FindSceneObjectByName(*name, 2);
	if (o != 0) {
		d3_SetNodePosition(d3_ActiveCamera, o + 0x5c);
		d3_SetObjectRotation(d3_ActiveCamera, o + 0x90);
		return 0;
	}
	sprintf(buf, "SetCameraToDummy(): Could not find Cameradummy '%s'!", *name);
	evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), buf);
	return 0;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x0040eea0 */
void d3_StopCameraFlight(void)
{
	d3_FreeObjectAnimation(d3_ActiveCamera);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0040ebb0 */
void d3_RemoveCameraAnim(void)
{
	d3_FreeObjectAnimation(d3_ActiveCamera);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
}

#endif
/* ADDRESS: GOLDDETL 0x0040ebd0 */
/* ADDRESS: GOLDDE 0x0040eec0 */
int RenameObject(int* destinationNameRef, int* sourceNameRef)
{
	char* destinationName;

	destinationName = (char*) *destinationNameRef;
	if (destinationName == 0) {
		return 0;
	}
	strcpy(destinationName, (char*) *sourceNameRef);
	return 1;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0040eef0 */
/* ADDRESS: GOLDDE 0x0040eef0 */
int ecmd_SetBlocked(int* slot, unsigned char* tag)
{
	int obj;
	int g;
	unsigned char cur;
	unsigned char t;

	obj = *slot;
	if (obj == 0) {
		g = *(int*) &evt_CurrentScript;
		evt_LogScriptError(g, *(int*) (g + 0x118), ((int) "SetBlocked: Illegal object..."));
		return 0;
	}
	cur = *(unsigned char*) (obj + 0x212);
	t = *tag;
	*(unsigned char*) (obj + 0x212) = ((cur & ~0x10) | ((t << 4) & 0x10));
	return 1;
}

/* ADDRESS: GOLD 0x0040ef40 */
/* ADDRESS: GOLDDE 0x0040ef40 */
int ecmd_SetTransient(int* slot, unsigned char* tag)
{
	int obj;
	int g;
	unsigned char cur;
	unsigned char t;

	obj = *slot;
	if (obj == 0) {
		g = *(int*) &evt_CurrentScript;
		evt_LogScriptError(g, *(int*) (g + 0x118), ((int) "SetTransient: Illegal object..."));
		return 0;
	}
	cur = *(unsigned char*) (obj + 0x212);
	t = *tag;
	*(unsigned char*) (obj + 0x212) = ((cur & ~0x0c) | ((t << 2) & 0x0c));
	return 1;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0040ec00 */
int SetBlocked(S40fe00** a1, char* blocked)
{
	S40fe00* p;

	p = *a1;
	if (p == 0) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			"SetBlocked: Illegal object..."
		);
		return 0;
	}
	p->b2 = *blocked;
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040ec50 */
int SetTransient(S40fe50** a1, char* value)
{
	S40fe50* obj;

	obj = *a1;
	if (obj == 0) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			"SetTransient: Illegal object..."
		);
		return 0;
	}
	obj->b0 = *value;
	return 1;
}

#endif
#pragma optimize("y", off)
/* ADDRESS: GOLD 0x0040ef90 */
/* ADDRESS: GOLDTL 0x0040fea0 */
/* ADDRESS: GOLDDETL 0x0040eca0 */
/* ADDRESS: GOLDDE 0x0040ef90 */
void CreateEmitter(
	union word4 u,
	int* emitterKind,
	int* count,
	int* scale,
	int* parentNode,
	unsigned char* tagLow,
	unsigned char* tagFlag
)
{
	int len;

	len = 0xa4;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (&evt_DefaultEmitterConfig);
		int fill_len_ = (int) (len);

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
		mov edi, offset evt_DefaultEmitterConfig ; edi = destination
		mov ebx, len                             ; ebx = byte count
		xor eax, eax                             ; fill value 0
		lea ecx, [edi+edi*2]                     ; ecx = 3 * destination
		and ecx, 3                               ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                             ; bytes left after the head
		jle short fea0_aligned                   ; too short for the aligned path: do it all bytewise
		rep stosb                                ; fill one byte at a time
		mov ecx, ebx                             ; ecx = bytes after the head
		and ebx, 3                               ; ebx = tail bytes
		shr ecx, 2                               ; ecx = whole dwords
		rep stosd                                ; fill four bytes at a time
	fea0_aligned:
		add ecx, ebx                             ; ecx = remaining bytes
		rep stosb                                ; fill one byte at a time
	}
	/* clang-format on */
#endif
	evt_DefaultEmitterConfig.head = *u.p;
	evt_DefaultEmitterConfig.f10 = 10.0f;
	evt_DefaultEmitterConfig.f50 = 50.0f;
	evt_DefaultEmitterConfig.f30 = 30.0f;
	evt_DefaultEmitterConfig.v60 = d3_BasisUpX;
	evt_DefaultEmitterConfig.v64 = d3_BasisUpY;
	evt_DefaultEmitterConfig.v68 = d3_BasisUpZ;
	evt_DefaultEmitterConfig.one = 1.0f;
	evt_DefaultEmitterConfig.f255 = 255.0f;
	evt_DefaultEmitterConfig.n14 = 0x14;
	evt_DefaultEmitterConfig.na0 = 0xa0;
	evt_DefaultEmitterConfig.nb4 = 0xb4;
	evt_DefaultEmitterConfig.b9e = 0xff;
	evt_DefaultEmitterConfig.b9d = 0xff;
	evt_DefaultEmitterConfig.b9c = 0xff;
	evt_DefaultEmitterConfig.b9f = 0;
	evt_DefaultEmitterConfig.flags |= 0x20;
	/* Blend bit 0 of byte 2 with *tagFlag, then set bit 1. The xor form keeps
	 * the old byte in al so it cannot rise above the 0xff stores. */
	u.b[2] = (((u.b[2] ^ *tagFlag) & 1) ^ u.b[2]);
	u.b[2] = (u.b[2] | 2);
	u.b[0] = *tagLow;
	d3_CreateParticleEmitter(*emitterKind, d3_ZeroVec4, *count, *parentNode, u.bits, *scale, &evt_DefaultEmitterConfig);
}
#pragma optimize("", on)

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0040f0c0 */
/* ADDRESS: GOLDDE 0x0040f0c0 */
int ecmd_KillEmitter(int* p)
{
	int g;

	if (m_is_tracked((void*) *p) != 0) {
		d3_FreeMeshObject(*p);
		return 0;
	}
	g = *(int*) &evt_CurrentScript;
	evt_LogScriptError(g, *(int*) (g + 0x118), ((int) "KillEmitter: invalid handle..."));
	return 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0040ffd0 */
/* ADDRESS: GOLDDETL 0x0040edd0 */
int KillEmitter(int* allocation)
{
	if (m_is_tracked((void*) *allocation) != 0) {
		d3_FreeMeshObject(*allocation);
	}
	else {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "KillEmitter: invalid handle...");
	}
	return 0;
}

#endif
/* ADDRESS: GOLDDETL 0x0040ee20 */
/* ADDRESS: GOLD 0x0040f110 */
/* ADDRESS: GOLDTL 0x00410020 */
/* ADDRESS: GOLDDE 0x0040f110 */
int SetEmitterAmplitude(char** a, int* x, int* y, int* z, int* w, int* v)
{
	char* e;
	float fx;
	float fy;
	float fz;
	float fw;
	float fv;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterAmplitude: invalid handle..."
		);
		return 0;
	}
	fx = *x * 0.01f;
	fy = *y * 0.01f;
	fz = *z * 0.01f;
	fv = *v * 0.01f;
	fw = *w * 0.01f;
	*(float*) (e + EMITTER_AMPLITUDE_OFFSET) = fx;
	*(float*) (e + EMITTER_AMPLITUDE_OFFSET + 4) = fy;
	*(float*) (e + EMITTER_AMPLITUDE_OFFSET + 8) = fz;
	*(float*) (e + EMITTER_AMPLITUDE_OFFSET + 12) = fw;
	*(float*) (e + EMITTER_AMPLITUDE_OFFSET + 0x70) = fv;
	return 0;
}

/* ADDRESS: GOLDTL 0x004100c0 */
/* ADDRESS: GOLDDETL 0x0040eec0 */
/* ADDRESS: GOLD 0x0040f1b0 */
/* ADDRESS: GOLDDE 0x0040f1b0 */
int SetEmitterPhasespeed(char** a, int* x, int* y, int* z, int* w, int* v)
{
	char* e;
	float fx;
	float fy;
	float fz;
	float fw;
	float fv;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterPhasespeed: invalid handle..."
		);
		return 0;
	}
	fx = *x * 0.01f;
	fy = *y * 0.01f;
	fz = *z * 0.01f;
	fv = *v * 0.01f;
	fw = *w * 0.01f;
	*(float*) (e + EMITTER_PHASESPEED_OFFSET) = fx;
	*(float*) (e + EMITTER_PHASESPEED_OFFSET + 4) = fy;
	*(float*) (e + EMITTER_PHASESPEED_OFFSET + 8) = fz;
	*(float*) (e + EMITTER_PHASESPEED_OFFSET + 12) = fw;
	*(float*) (e + EMITTER_PHASESPEED_OFFSET + 0x64) = fv;
	return 0;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0040f250 */
/* ADDRESS: GOLDDE 0x0040f250 */
int evt_SetEmitterDirection(char** a, int* x, int* y, int* z)
{
	char* e;
	float fx;
	float fy;
	float fz;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterDirection: invalid handle..."
		);
		return 0;
	}
	fx = *x * 0.01f;
	fy = *y * 0.01f;
	fz = *z * 0.01f;
	*(float*) (e + 0x6c) = fx;
	*(float*) (e + 0x70) = fy;
	*(float*) (e + 0x74) = fz;
	return 0;
}

/* ADDRESS: GOLD 0x0040f2c0 */
/* ADDRESS: GOLDDE 0x0040f2c0 */
int SetEmitterSize(char** objectRef, int* firstValue, int* secondValue, int* thirdValue)
{
	char* p;
	char* script;

	p = *objectRef;
	if (m_is_tracked(p) == 0) {
		script = evt_CurrentScript;
		evt_LogScriptError(script, *(int*) (script + 0x118), "SetEmitterSize: invalid handle...");
		return 0;
	}
	*(float*) (p + 0x60) = *firstValue;
	*(float*) (p + 0x64) = *secondValue;
	*(float*) (p + 0x68) = *thirdValue;
	return 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00410160 */
/* ADDRESS: GOLDDETL 0x0040ef60 */
int SetEmitterDirection(char** a, int* x, int* y, int* z)
{
	char* e;
	float fx;
	float fy;
	float fz;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterDirection: invalid handle..."
		);
		return 0;
	}
	fx = *x * 0.01f;
	fy = *y * 0.01f;
	fz = *z * 0.01f;
	*(float*) (e + 0x74) = fx;
	*(float*) (e + 0x78) = fy;
	*(float*) (e + 0x7c) = fz;
	return 0;
}

/* ADDRESS: GOLDTL 0x004101d0 */
/* ADDRESS: GOLDDETL 0x0040efd0 */
int evt_SetEmitterSize(char** objectRef, int* firstValue, int* secondValue, int* thirdValue)
{
	char* allocation;

	allocation = *objectRef;
	if (m_is_tracked(allocation) == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "SetEmitterSize: invalid handle...");
		return 0;
	}
	*(float*) (allocation + 0x68) = *firstValue;
	*(float*) (allocation + 0x6c) = *secondValue;
	*(float*) (allocation + 0x70) = *thirdValue;
	return 0;
}

#endif

#if defined(REBREW_GOLD)
/* SetEmitterVelocity: sets a particle emitter's velocity in hundredths. */
/* ADDRESS: GOLD 0x0040f320 */
/* ADDRESS: GOLDDE 0x0040f320 */
int SetEmitterVelocity(char** handle, int* x, int* y, int* z)
{
	char* p;
	char* script;
	float fy, fz;

	p = *handle;
	if (!m_is_tracked(p)) {
		script = evt_CurrentScript;
		evt_LogScriptError(script, *(unsigned int*) (script + 0x118), "SetEmitterVelocity: invalid handle...");
		return 0;
	}
	fy = *y * 0.01f;
	fz = *z * 0.01f;
	*(float*) (p + 0x78) = *x * 0.01f;
	*(float*) (p + 0x7c) = fy;
	*(float*) (p + 0x80) = fz;
	return 0;
}

#endif

#if !defined(REBREW_GOLD)
/* SetEmitterVelocity: sets a particle emitter's velocity in hundredths. */
/* ADDRESS: GOLDTL 0x00410230 */
/* ADDRESS: GOLDDETL 0x0040f030 */
int SetEmitterVelocity(char** obj, int* x, int* y, int* z)
{
	char* o;
	float vx;
	float vy;
	float vz;

	o = *obj;
	if (!m_is_tracked(o)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(unsigned int*) (evt_CurrentScript + 0x118),
			"SetEmitterVelocity: invalid handle..."
		);
		return 0;
	}
	vy = *y * 0.01f;
	vz = *z * 0.01f;
	vx = *x * 0.01f;
	*(float*) (o + 0x80) = vx;
	*(float*) (o + 0x84) = vy;
	*(float*) (o + 0x88) = vz;
	return 0;
}

#endif
#if defined(REBREW_GOLD)
#define m_is_tracked m_is_tracked
#endif
#if !defined(REBREW_GOLD)
#define evt_CurrentScript (*(char (*)[1]) & evt_CurrentScript)
#endif
/* ADDRESS: GOLDTL 0x004102a0 */
/* ADDRESS: GOLDDETL 0x0040f0a0 */
/* ADDRESS: GOLD 0x0040f390 */
/* ADDRESS: GOLDDE 0x0040f390 */
int SetEmitterAcceleration(void** emitter, int* x, int* y, int* z)
{
	char* p;
	float scaledY, scaledZ, scaledX;

	p = *emitter;
	if (!m_is_tracked(p)) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			"SetEmitterAcceleration: invalid handle..."
		);
		return 0;
	}
	scaledY = (float) *y * 0.001f;
	scaledZ = (float) *z * 0.001f;
	scaledX = (float) *x * 0.001f;
	*(float*) (p + EMITTER_ACCELERATION_OFFSET) = scaledX;
	*(float*) (p + EMITTER_ACCELERATION_OFFSET + 4) = scaledY;
	*(float*) (p + EMITTER_ACCELERATION_OFFSET + 8) = scaledZ;
	return 0;
}
#if !defined(REBREW_GOLD)
#undef evt_CurrentScript
#endif
#if defined(REBREW_GOLD)
#undef m_is_tracked
#endif

#if defined(REBREW_GOLD)
#define m_is_tracked m_is_tracked
#endif
/* ADDRESS: GOLDTL 0x00410310 */
/* ADDRESS: GOLDDETL 0x0040f110 */
/* ADDRESS: GOLDDE 0x0040f400 */
int SetEmitterRndVelocity(void** emitter, int* a2, int* a3, int* a4)
{
	char* p;
	float x;
	float y;
	float z;

	p = *emitter;
	if (!m_is_tracked(p)) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			"SetEmitterRndVelocity: invalid handle..."
		);
		return 0;
	}
	x = (float) *a3 * 0.01f;
	y = (float) *a4 * 0.01f;
	z = (float) *a2 * 0.01f;
	*(float*) (p + EMITTER_RANDOM_VELOCITY) = z;
	*(float*) (p + EMITTER_RANDOM_VELOCITY + 4) = x;
	*(float*) (p + EMITTER_RANDOM_VELOCITY + 8) = y;
	return 0;
}
#if defined(REBREW_GOLD)
#undef m_is_tracked
#endif

#if defined(REBREW_GOLD)
#define m_is_tracked m_is_tracked
#endif
/* ADDRESS: GOLDTL 0x00410380 */
/* ADDRESS: GOLDDETL 0x0040f180 */
/* ADDRESS: GOLDDE 0x0040f470 */
int SetEmitterPlane(void** pp, int* normalX, int* normalY, int* normalZ, int* distance)
{
	void* obj;
	float scaledX;
	float scaledY;
	float scaledZ;

	obj = *pp;
	if (!m_is_tracked(obj)) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			"SetEmitterPlane: invalid handle..."
		);
		return 0;
	}
	scaledY = (float) *normalY * 0.01f;
	scaledZ = (float) *normalZ * 0.01f;
	scaledX = (float) *normalX * 0.01f;
	*(float*) ((char*) obj + EMITTER_PLANE) = scaledX;
	*(float*) ((char*) obj + EMITTER_PLANE + 4) = scaledY;
	*(float*) ((char*) obj + EMITTER_PLANE + 8) = scaledZ;
	*(float*) ((char*) obj + EMITTER_PLANE + 12) = *distance;
	return 0;
}
#if defined(REBREW_GOLD)
#undef m_is_tracked
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0040f4f0 */
/* ADDRESS: GOLDDE 0x0040f4f0 */
int d3_UpdateParticleTimeAndAlpha(char** a, int* x, int* y, int* z, int* w)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterTimeAndAlpha: invalid handle..."
		);
		return 0;
	}
	*(int*) (e + 0xbc) = *x;
	*(int*) (e + 0xc0) = *y;
	*(int*) (e + 0xc4) = *z;
	*(float*) (e + 0xb8) = *w;
	return 0;
}

/* ADDRESS: GOLDDE 0x0040f560 */
int evt_SetEmitterColor(char** a, char* r, char* g, char* b, char* al)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterColor: invalid handle..."
		);
		return 0;
	}
	e[0xca] = *r;
	e[0xc9] = *g;
	e[0xc8] = *b;
	e[0xcb] = *al;
	return 0;
}

/* ADDRESS: GOLD 0x0040f5d0 */
/* ADDRESS: GOLDDE 0x0040f5d0 */
int evt_SetEmitterFlags(
	char** objectRef,
	int* scale,
	unsigned char* kind,
	unsigned char* flag5,
	unsigned char* flag6,
	unsigned char* flag7,
	unsigned char* flag8
)
{
	char* allocation;

	allocation = *objectRef;
	if (!m_is_tracked(allocation)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterFlags: invalid handle..."
		);
		return 0;
	}
	*(float*) (allocation + 0xac) = *scale * 0.01f;
	((EVT_EMITTER_FLAGS*) (allocation + 0xcc))->kind = *kind;
	((EVT_EMITTER_FLAGS*) (allocation + 0xcc))->flag5 = *flag5;
	((EVT_EMITTER_FLAGS*) (allocation + 0xcc))->flag6 = *flag6;
	((EVT_EMITTER_FLAGS*) (allocation + 0xcc))->flag7 = *flag7;
	((EVT_EMITTER_FLAGS*) (allocation + 0xcc))->flag8 = *flag8;
	return 0;
}

/* ADDRESS: GOLD 0x0040f690 */
/* ADDRESS: GOLDDE 0x0040f690 */
int evt_SetEmitterInitFill(EMITTER_INIT_FILL** emitterRef, char* initFillValue)
{
	EMITTER_INIT_FILL* emitter;

	emitter = *emitterRef;
	if (m_is_tracked(emitter) == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterInitFill: invalid handle..."
		);
		return 0;
	}
	emitter->initFill = *initFillValue;
	return 0;
}

/* ADDRESS: GOLDDE 0x0040f6f0 */
int evt_SetEmitterRebirthFill(S410600** objectRef, char* flag)
{
	S410600* p;

	p = *objectRef;
	if (m_is_tracked(p) == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterRebirthFill: invalid handle..."
		);
		return 0;
	}
	p->b6 = *flag;
	return 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00410400 */
/* ADDRESS: GOLDDETL 0x0040f200 */
int SetEmitterTimeAndAlpha(char** objectRef, int* positionX, int* positionY, int* positionZ, int* timeAlpha)
{
	char* emitter;

	emitter = *objectRef;
	if (!m_is_tracked(emitter)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterTimeAndAlpha: invalid handle..."
		);
		return 0;
	}
	((EMITTER_TIME_ALPHA*) emitter)->positionX = *positionX;
	((EMITTER_TIME_ALPHA*) emitter)->positionY = *positionY;
	((EMITTER_TIME_ALPHA*) emitter)->positionZ = *positionZ;
	((EMITTER_TIME_ALPHA*) emitter)->time_alpha = *timeAlpha;
	return 0;
}

/* ADDRESS: GOLDTL 0x00410470 */
/* ADDRESS: GOLDDETL 0x0040f270 */
int SetEmitterColor(char** a, char* r, char* g, char* b, char* al)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterColor: invalid handle..."
		);
		return 0;
	}
	e[0xd2] = *r;
	e[0xd1] = *g;
	e[0xd0] = *b;
	e[0xd3] = *al;
	return 0;
}

/* ADDRESS: GOLDTL 0x004104e0 */
/* ADDRESS: GOLDDETL 0x0040f2e0 */
int SetEmitterFlags(
	char** objectRef,
	int* scalePercent,
	unsigned char* textureMode,
	unsigned char* flag5,
	unsigned char* flag6,
	unsigned char* isTrigger,
	unsigned char* triggerOnce
)
{
	char* emitter;

	emitter = *objectRef;
	if (!m_is_tracked(emitter)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterFlags: invalid handle..."
		);
		return 0;
	}
	*(float*) (emitter + 0xb4) = *scalePercent * 0.01f;
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->textureMode = *textureMode;
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->flag5 = *flag5;
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->flag6 = *flag6;
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->isTrigger = *isTrigger;
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->triggerOnce = *triggerOnce;
	return 0;
}

/* ADDRESS: GOLDTL 0x004105a0 */
/* ADDRESS: GOLDDETL 0x0040f3a0 */
int SetEmitterInitFill(EMITTER_INIT_FILL** emitterHandle, char* fillValue)
{
	EMITTER_INIT_FILL* emitter;

	emitter = *emitterHandle;
	if (m_is_tracked(emitter) == 0) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			"SetEmitterInitFill: invalid handle..."
		);
		return 0;
	}
	emitter->initFill = *fillValue;
	return 0;
}

/* ADDRESS: GOLDTL 0x00410600 */
/* ADDRESS: GOLDDETL 0x0040f400 */
int SetEmitterRebirthFill(EMITTER_REBIRTH_FILL** emitter, char* value)
{
	EMITTER_REBIRTH_FILL* p;

	p = *emitter;
	if (m_is_tracked(p) == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(unsigned int*) (evt_CurrentScript + 0x118),
			"SetEmitterRebirthFill: invalid handle..."
		);
		return 0;
	}
	p->rebirthFill = *value;
	return 0;
}

#endif
/* ADDRESS: GOLD 0x0040f750 */
/* ADDRESS: GOLDTL 0x00410660 */
/* ADDRESS: GOLDDETL 0x0040f460 */
/* ADDRESS: GOLDDE 0x0040f750 */
int SetEmitterTextureMode(char** objectRef, unsigned char* textureMode)
{
	char* emitter;

	emitter = *objectRef;
	if (!m_is_tracked(emitter)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterTextureMode: invalid handle..."
		);
		return 0;
	}
	((EMITTER_MODE_FLAGS*) (emitter + TEXTURE_MODE_BITS))->textureMode = *textureMode;
	return 0;
}

/* ADDRESS: GOLDTL 0x004106b0 */
/* ADDRESS: GOLDDETL 0x0040f4b0 */
/* ADDRESS: GOLD 0x0040f7a0 */
/* ADDRESS: GOLDDE 0x0040f7a0 */
int SetEmitterIsTrigger(int* o, unsigned char* p)
{
	H_4106b0* h;
	int* g;

	h = (H_4106b0*) o[0];
	if (m_is_tracked(h) == 0) {
		g = (int*) evt_CurrentScript;
		evt_LogScriptError(g, *(int*) ((char*) g + 0x118), (int) "SetEmitterIsTrigger: invalid handle...");
		return 0;
	}
	h->f7 = p[0];
	return 0;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0040f800 */
/* ADDRESS: GOLDDE 0x0040f800 */
int evt_SetEmitterTriggerOnce(char** emitterRef, unsigned char* triggerOnce)
{
	char* emitter;

	emitter = *emitterRef;
	if (!m_is_tracked(emitter)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterTriggerOnce: invalid handle..."
		);
		return 0;
	}
	((EMITTER_MODE_FLAGS*) (emitter + 0xcc))->triggerOnce = *triggerOnce;
	return 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00410710 */
/* ADDRESS: GOLDDETL 0x0040f510 */
int SetEmitterTriggerOnce(char** objectRef, unsigned char* triggerOnce)
{
	char* emitter;

	emitter = *objectRef;
	if (!m_is_tracked(emitter)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterTriggerOnce: invalid handle..."
		);
		return 0;
	}
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->triggerOnce = *triggerOnce;
	return 0;
}

#endif
/* ADDRESS: GOLDTL 0x00410760 */
/* ADDRESS: GOLD 0x0040f850 */
/* ADDRESS: GOLDDE 0x0040f850 */
int SetEmitterMaxTrigger(char** a, int* c)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterMaxTrigger: invalid handle..."
		);
		return 0;
	}
	*(float*) (e + EMITTER_MAX_TRIGGER) = *c;
	return 0;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0040f8a0 */
/* ADDRESS: GOLDDE 0x0040f8a0 */
int d3_TriggerEmitter(char** emitterRef)
{
	char* emitter;

	emitter = *emitterRef;
	if (m_is_tracked(emitter) == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "TriggerEmitter: invalid handle...");
		return 0;
	}
	emitter[0xcd] |= 2;
	return 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0040f5b0 */
int TriggerEmitter(char** emitterRef)
{
	char* p;

	p = *emitterRef;
	if (m_is_tracked(p) == 0) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			"TriggerEmitter: invalid handle..."
		);
		return 0;
	}
	p[0xd5] |= 2;
	return 0;
}

#endif
/* ADDRESS: GOLD 0x0040f8f0 */
/* ADDRESS: GOLDTL 0x00410800 */
/* ADDRESS: GOLDDETL 0x0040f600 */
/* ADDRESS: GOLDDE 0x0040f8f0 */
int SetParticlePos(char** a, int* x, int* y, int* z)
{
	float v[4];
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "SetParticlePos: invalid handle...");
		return 0;
	}
	v[0] = *x;
	v[1] = *y;
	v[2] = *z;
	d3_SetEffectPosition(e, v);
	return 0;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define CreateObject ((void (*)()) CreateObject)
#endif
#if defined(REBREW_GOLD)
#define ecmd_KillParticle ((void (*)(void)) ecmd_KillParticle)
#endif
#if defined(REBREW_GOLD)
#define ecmd_SetBlocked ((void (*)(void)) ecmd_SetBlocked)
#endif
#if defined(REBREW_GOLD)
#define ecmd_SetTransient ((void (*)(void)) ecmd_SetTransient)
#endif
#if defined(REBREW_GOLD)
#define ecmd_KillEmitter ((void (*)(void)) ecmd_KillEmitter)
#endif
#if defined(REBREW_GOLD)
#define evt_SetEmitterDirection ((void (*)(void)) evt_SetEmitterDirection)
#endif
#if defined(REBREW_GOLD)
#define SetEmitterSize ((void (*)(void)) SetEmitterSize)
#endif
#if defined(REBREW_GOLD)
#define d3_UpdateParticleTimeAndAlpha ((void (*)(void)) d3_UpdateParticleTimeAndAlpha)
#endif
#if defined(REBREW_GOLD)
#define evt_SetEmitterColor ((void (*)(void)) evt_SetEmitterColor)
#endif
#if defined(REBREW_GOLD)
#define evt_SetEmitterFlags ((void (*)(void)) evt_SetEmitterFlags)
#endif
#if defined(REBREW_GOLD)
#define evt_SetEmitterInitFill ((void (*)(void)) evt_SetEmitterInitFill)
#endif
#if defined(REBREW_GOLD)
#define evt_SetEmitterRebirthFill ((void (*)(void)) evt_SetEmitterRebirthFill)
#endif
#if defined(REBREW_GOLD)
#define evt_SetEmitterTriggerOnce ((void (*)(void)) evt_SetEmitterTriggerOnce)
#endif
#if defined(REBREW_GOLD)
#define d3_TriggerEmitter ((void (*)(void)) d3_TriggerEmitter)
#endif
/* 62 straight-line evt_ImportCommand calls: name string, handler address, then the
 * argument list. DATA TODO: the name strings
 * (0x5f2cc0..0x5f30f8) and handlers (0x40d680..0x40f8f0) are raw addresses. */
/* ADDRESS: GOLD 0x0040f960 */
/* ADDRESS: GOLDDE 0x0040f960 */
void evt_RegisterSceneCommands(void)
{
	evt_ImportCommand("CreateObject", (void*) CreateObject, 1, 4, 7, 7, 7, 6);
	evt_ImportCommand("CreateObjectAtDummy", (void*) CreateObjectAtDummy, 1, 2, 6, 1);
	evt_ImportCommand("CreateObjectGroupAtDummy", (void*) CreateObjectGroupAtDummy, 1, 2, 6, 1);
	evt_ImportCommand("KillObject", (void*) ecmd_KillObject, 5, 1, 1);
	evt_ImportCommand("SetPos", (void*) ecmd_SetPos, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand("SetAngle", (void*) ecmd_SetAngle, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand("MoveObject", (void*) ecmd_MoveObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("RotateObject", (void*) ecmd_RotateObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("MoveObjectRelative", (void*) ecmd_MoveObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("RotateObjectRelative", (void*) ecmd_RotateObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetAmbiente", (void*) d3_SetSceneLightColor, 5, 3, 1, 1, 1);
	evt_ImportCommand("LightCalc", (void*) LightCalc, 5, 1, 1);
	evt_ImportCommand("ReplaceObject", (void*) ecmd_ReplaceObject, 1, 2, 1, 6);
	evt_ImportCommand("LoadScene", (void*) ecmd_LoadScene, 5, 1, 6);
	evt_ImportCommand("AttachAnim", (void*) AttachAnim, 1, 3, 1, 6, 1);
	evt_ImportCommand("PreloadAnim", (void*) PreloadAnim, 1, 2, 1, 6);
	evt_ImportCommand("AttachAnimLooped", (void*) AttachAnimLooped, 1, 3, 1, 6, 1);
	evt_ImportCommand("AttachAnimLoopedToAll", (void*) AttachAnimLoopedToAll, 1, 4, 6, 6, 1, 1);
	evt_ImportCommand("DetachAnimFromAll", (void*) DetachAnimFromAll, 5, 1, 6);
	evt_ImportCommand("GetObjectHandle", (void*) GetObjectHandle, 1, 1, 6);
	evt_ImportCommand("GetRndObjectHandle", (void*) GetRndObjectHandle, 1, 1, 6);
	evt_ImportCommand("GetRndSubObjectHandle", (void*) GetRndSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand("GetSubObjectHandle", (void*) ecmd_GetSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand("SetNoTextures", (void*) SetNoTextures, 5, 1, 1);
	evt_ImportCommand("SetLightSet", (void*) SetLightSet, 5, 1, 1);
	evt_ImportCommand("SetFogSet", (void*) SetFogSet, 5, 3, 1, 1, 1);
	evt_ImportCommand("CameraFlight", (void*) CameraFlight, 5, 3, 1, 6, 6);
	evt_ImportCommand("ZoomOnObject", (void*) ecmd_ZoomOnObject, 5, 2, 1, 6);
	evt_ImportCommand("CameraFlightEnhanced", (void*) CameraFlightEnhanced, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand("NewCameraFlight", (void*) NewCameraFlight, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand("ObjectFlight", (void*) ObjectFlight, 5, 7, 1, 1, 6, 6, 6, 6, 6);
	evt_ImportCommand("CreateRain", (void*) CreateRain, 1, 1, 1);
	evt_ImportCommand("DeleteRain", (void*) DeleteRain, 1, 1, 1);
	evt_ImportCommand("CreateParticle", (void*) CreateParticle, 5, 1, 1);
	evt_ImportCommand("KillParticle", (void*) ecmd_KillParticle, 5, 1, 1);
	evt_ImportCommand("SetCameraToDummy", (void*) SetCameraToDummy, 5, 1, 6);
	evt_ImportCommand("StopCameraFlight", (void*) d3_StopCameraFlight, 5, 0);
	evt_ImportCommand("RenameObject", (void*) RenameObject, 1, 2, 1, 6);
	evt_ImportCommand("SetBlocked", (void*) ecmd_SetBlocked, 1, 2, 1, 1);
	evt_ImportCommand("SetTransient", (void*) ecmd_SetTransient, 1, 2, 1, 1);
	evt_ImportCommand("CreateEmitter", (void*) CreateEmitter, 1, 7, 1, 1, 1, 1, 6, 1, 1);
	evt_ImportCommand("KillEmitter", (void*) ecmd_KillEmitter, 1, 1, 1);
	evt_ImportCommand("SetEmitterAmplitude", (void*) SetEmitterAmplitude, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterPhasespeed", (void*) SetEmitterPhasespeed, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterDirection", (void*) evt_SetEmitterDirection, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterSize", (void*) SetEmitterSize, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterVelocity", (void*) SetEmitterVelocity, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterAcceleration", (void*) SetEmitterAcceleration, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterRndVelocity", (void*) SetEmitterRndVelocity, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterPlane", (void*) SetEmitterPlane, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterTimeAndAlpha", (void*) d3_UpdateParticleTimeAndAlpha, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterColor", (void*) evt_SetEmitterColor, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterFlags", (void*) evt_SetEmitterFlags, 1, 7, 1, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterInitFill", (void*) evt_SetEmitterInitFill, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterRebirthFill", (void*) evt_SetEmitterRebirthFill, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterTextureMode", (void*) SetEmitterTextureMode, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterIsTrigger", (void*) SetEmitterIsTrigger, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterTriggerOnce", (void*) evt_SetEmitterTriggerOnce, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterMaxTrigger", (void*) SetEmitterMaxTrigger, 1, 2, 1, 1);
	evt_ImportCommand("TriggerEmitter", (void*) d3_TriggerEmitter, 1, 1, 1);
	evt_ImportCommand("SetParticlePos", (void*) SetParticlePos, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SelectAllTextureSets", (void*) SelectAllTextureSets, 1, 2, 6, 1);
}
#if defined(REBREW_GOLD)
#undef d3_TriggerEmitter
#endif
#if defined(REBREW_GOLD)
#undef evt_SetEmitterTriggerOnce
#endif
#if defined(REBREW_GOLD)
#undef evt_SetEmitterRebirthFill
#endif
#if defined(REBREW_GOLD)
#undef evt_SetEmitterInitFill
#endif
#if defined(REBREW_GOLD)
#undef evt_SetEmitterFlags
#endif
#if defined(REBREW_GOLD)
#undef evt_SetEmitterColor
#endif
#if defined(REBREW_GOLD)
#undef d3_UpdateParticleTimeAndAlpha
#endif
#if defined(REBREW_GOLD)
#undef SetEmitterSize
#endif
#if defined(REBREW_GOLD)
#undef evt_SetEmitterDirection
#endif
#if defined(REBREW_GOLD)
#undef ecmd_KillEmitter
#endif
#if defined(REBREW_GOLD)
#undef ecmd_SetTransient
#endif
#if defined(REBREW_GOLD)
#undef ecmd_SetBlocked
#endif
#if defined(REBREW_GOLD)
#undef ecmd_KillParticle
#endif
#if defined(REBREW_GOLD)
#undef CreateObject
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define CreateObject ((void (*)()) CreateObject)
#endif
#if defined(REBREW_GOLD)
#define ecmd_KillParticle ((void (*)(void)) ecmd_KillParticle)
#endif
#if !defined(REBREW_GOLD)
#define CreateObject ((void (*)(void)) CreateObject)
#endif
/* Register every script command handled by this module. */
/* ADDRESS: GOLDTL 0x00410870 */
/* ADDRESS: GOLDDETL 0x0040f670 */
void evt_RegisterSceneCommands(void)
{
	evt_ImportCommand("CreateObject", (void*) CreateObject, 1, 4, 7, 7, 7, 6);
	evt_ImportCommand("CreateObjectAtDummy", (void*) CreateObjectAtDummy, 1, 2, 6, 1);
	evt_ImportCommand("CreateObjectGroupAtDummy", (void*) CreateObjectGroupAtDummy, 1, 2, 6, 1);
	evt_ImportCommand("KillObject", (void*) ecmd_KillObject, 5, 1, 1);
	evt_ImportCommand("SetPos", (void*) ecmd_SetPos, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand("SetAngle", (void*) ecmd_SetAngle, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand("MoveObject", (void*) ecmd_MoveObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("RotateObject", (void*) ecmd_RotateObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("MoveObjectRelative", (void*) ecmd_MoveObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("RotateObjectRelative", (void*) ecmd_RotateObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetAmbiente", (void*) d3_SetSceneLightColor, 5, 3, 1, 1, 1);
	evt_ImportCommand("LightCalc", (void*) LightCalc, 5, 1, 1);
	evt_ImportCommand("ReplaceObject", (void*) ecmd_ReplaceObject, 1, 2, 1, 6);
	evt_ImportCommand("LoadScene", (void*) ecmd_LoadScene, 5, 1, 6);
	evt_ImportCommand("AttachAnim", (void*) AttachAnim, 1, 3, 1, 6, 1);
	evt_ImportCommand("PreloadAnim", (void*) PreloadAnim, 1, 2, 1, 6);
	evt_ImportCommand("AttachAnimLooped", (void*) AttachAnimLooped, 1, 3, 1, 6, 1);
	evt_ImportCommand("AttachAnimLoopedToAll", (void*) AttachAnimLoopedToAll, 1, 4, 6, 6, 1, 1);
	evt_ImportCommand("DetachAnimFromAll", (void*) DetachAnimFromAll, 5, 1, 6);
	evt_ImportCommand("GetObjectHandle", (void*) GetObjectHandle, 1, 1, 6);
	evt_ImportCommand("GetRndObjectHandle", (void*) GetRndObjectHandle, 1, 1, 6);
	evt_ImportCommand("GetRndSubObjectHandle", (void*) GetRndSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand("GetSubObjectHandle", (void*) ecmd_GetSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand("SetNoTextures", (void*) SetNoTextures, 5, 1, 1);
	evt_ImportCommand("SetLightSet", (void*) SetLightSet, 5, 1, 1);
	evt_ImportCommand("SetFogSet", (void*) SetFogSet, 5, 3, 1, 1, 1);
	evt_ImportCommand("CameraFlight", (void*) CameraFlight, 5, 3, 1, 6, 6);
	evt_ImportCommand("ZoomOnObject", (void*) ecmd_ZoomOnObject, 5, 2, 1, 6);
	evt_ImportCommand("CameraFlightEnhanced", (void*) CameraFlightEnhanced, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand("NewCameraFlight", (void*) NewCameraFlight, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand("ObjectFlight", (void*) ObjectFlight, 5, 7, 1, 1, 6, 6, 6, 6, 6);
	evt_ImportCommand("CreateRain", (void*) CreateRain, 1, 1, 1);
	evt_ImportCommand("DeleteRain", (void*) DeleteRain, 1, 1, 1);
	evt_ImportCommand("CreateParticle", (void*) CreateParticle, 5, 1, 1);
	evt_ImportCommand("KillParticle", (void*) ecmd_KillParticle, 5, 1, 1);
	evt_ImportCommand("SetCameraToDummy", (void*) SetCameraToDummy, 5, 1, 6);
	evt_ImportCommand("StopCameraFlight", (void*) d3_RemoveCameraAnim, 5, 0);
	evt_ImportCommand("RenameObject", (void*) RenameObject, 1, 2, 1, 6);
	evt_ImportCommand("SetBlocked", (void*) SetBlocked, 1, 2, 1, 1);
	evt_ImportCommand("SetTransient", (void*) SetTransient, 1, 2, 1, 1);
	evt_ImportCommand("CreateEmitter", (void*) CreateEmitter, 1, 7, 1, 1, 1, 1, 6, 1, 1);
	evt_ImportCommand("KillEmitter", (void*) KillEmitter, 1, 1, 1);
	evt_ImportCommand("SetEmitterAmplitude", (void*) SetEmitterAmplitude, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterPhasespeed", (void*) SetEmitterPhasespeed, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterDirection", (void*) SetEmitterDirection, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterSize", (void*) evt_SetEmitterSize, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterVelocity", (void*) SetEmitterVelocity, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterAcceleration", (void*) SetEmitterAcceleration, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterRndVelocity", (void*) SetEmitterRndVelocity, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterPlane", (void*) SetEmitterPlane, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterTimeAndAlpha", (void*) SetEmitterTimeAndAlpha, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterColor", (void*) SetEmitterColor, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterFlags", (void*) SetEmitterFlags, 1, 7, 1, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterInitFill", (void*) SetEmitterInitFill, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterRebirthFill", (void*) SetEmitterRebirthFill, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterTextureMode", (void*) SetEmitterTextureMode, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterIsTrigger", (void*) SetEmitterIsTrigger, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterTriggerOnce", (void*) SetEmitterTriggerOnce, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterMaxTrigger", (void*) SetEmitterMaxTrigger, 1, 2, 1, 1);
	evt_ImportCommand("TriggerEmitter", (void*) TriggerEmitter, 1, 1, 1);
	evt_ImportCommand("SetParticlePos", (void*) SetParticlePos, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SelectAllTextureSets", (void*) SelectAllTextureSets, 1, 2, 6, 1);
}
#if !defined(REBREW_GOLD)
#undef CreateObject
#endif
#if defined(REBREW_GOLD)
#undef ecmd_KillParticle
#endif
#if defined(REBREW_GOLD)
#undef CreateObject
#endif

#endif
