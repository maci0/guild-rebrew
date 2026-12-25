/* clang-format off */

#if defined(REBREW_GOLD)
#define UpdateSceneLighting UpdateSceneLighting_in_header
#endif

#if !defined(REBREW_GOLD)
#define flt_inv_32767 flt_inv_32767_in_header
#endif

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_tl.h"
#endif
#include <math.h>

#if defined(REBREW_GOLD)
#include <float.h>
#include "Develop/Units/d3/d3_float_to_int.h"
#endif
#include <stdlib.h>

#if !defined(REBREW_GOLD)
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#endif
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_lighting.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_camera.h"
#endif
#include "Develop/client_types.h"

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/client_scene_loader.h"
#endif

#if defined(REBREW_GOLD)
#undef UpdateSceneLighting
#endif

#if !defined(REBREW_GOLD)
#undef flt_inv_32767
#endif
/* clang-format on */

#if defined(REBREW_GOLD)
#define RANDOM_UNIT ((float) rand() * 0.000030518509447574615f)
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#if defined(REBREW_GOLD)
typedef struct Item {
	char pad[0x40];
	union {
		unsigned int word;
		unsigned char bytes[4];
	} current, saved;
} Item;

typedef struct Entry {
	Item* item;
	int reserved;
} Entry;

typedef struct State {
	char pad[0x96d];
	unsigned char flags;
} State;

typedef struct Limit {
	char pad[8];
	int count;
} Limit;

typedef struct Owner {
	char pad1[0x1cc];
	Limit* limit;
	char pad2[0x1c];
	State* state;
} Owner;

typedef struct Node {
	int count;
	Owner* owner;
	struct Node* next;
	Entry entries[1];
} Node;

typedef struct List {
	char pad[0x198];
	Node* head;
} List;

typedef struct Context {
	char pad[0x1e8];
	List* list;
} Context;

typedef struct D3_FLICKER_VERTEX {
	char pad00[0x40];
	union {
		unsigned int value;
		struct {
			unsigned char blue;
			unsigned char green;
			unsigned char red;
		} channel;
	} color;
} D3_FLICKER_VERTEX;

typedef union D3_LIT_COLOR {
	unsigned int value;
	struct {
		unsigned char blue;
		unsigned char green;
		unsigned char red;
	} channel;
} D3_LIT_COLOR;

/* SIZE 0x08 */
typedef struct D3_LIT_VERTEX_ENTRY {
	D3_FLICKER_VERTEX* vertex;
	D3_LIT_COLOR color;
} D3_LIT_VERTEX_ENTRY;

typedef struct D3_LIGHT_NODE {
	unsigned int count;
	char* object;
	struct D3_LIGHT_NODE* next;
	D3_LIT_VERTEX_ENTRY entries[1];
} D3_LIGHT_NODE;

/* SIZE 0x38 */
typedef struct D3_LIGHT_KEY {
	char pad00[0x18];
	float range;
	char pad1c[0x1c];
} D3_LIGHT_KEY;

typedef struct D3_LIGHT_DATA {
	char pad000[0xc];
	D3_LIGHT_KEY keys[7];
	int flicker_tick;
	D3_LIGHT_NODE* nodes;
	float flicker_amount;
	unsigned int flicker_period;
} D3_LIGHT_DATA;

typedef struct D3_FLICKER_LIGHT {
	char pad000[0x58];
	float flicker_target;
	char pad05c[4];
	float range;
	char pad064[4];
	float flicker_start;
	char pad06c[0x17c];
	D3_LIGHT_DATA* data;
} D3_FLICKER_LIGHT;

typedef struct D3_LIGHT_ACCUM_QUERY {
	char* ref;
	unsigned int count;
	char** list;
	unsigned char flag;
} D3_LIGHT_ACCUM_QUERY;

typedef struct D3_LIGHT_CTX {
	void* light;
	unsigned char flag;
} D3_LIGHT_CTX;

struct Context;

typedef struct D3_LIGHT_VEC3 {
	float x;
	float y;
	float z;
} D3_LIGHT_VEC3;

typedef struct D3_LIGHT_QUERY {
	char* ref;
	int count;
	char** list;
} D3_LIGHT_QUERY;

typedef struct D3_OBJECT_LIGHT_QUERY {
	char* ref;
	unsigned int count;
	char** list;
	unsigned char flag;
} D3_OBJECT_LIGHT_QUERY;

typedef union D3_LIGHT_COLOR {
	unsigned int u;
	unsigned char b[4];
} D3_LIGHT_COLOR;

typedef struct D3_LIGHT_COLOR_d3_UpdateAnimatedObjectLighting {
	float r;
	float g;
	float b;
} D3_LIGHT_COLOR_d3_UpdateAnimatedObjectLighting;

/* SIZE 0x50 */
typedef struct D3_LIT_VERTEX {
	char pad00[0x30];
	D3_LIGHT_COLOR_d3_UpdateAnimatedObjectLighting color;
	char pad3c[8];
	unsigned char blue;
	unsigned char green;
	unsigned char red;
	char pad47[9];
} D3_LIT_VERTEX;

typedef struct D3_LIGHT_QUERY_d3_UpdateAnimatedObjectLighting {
	char* ref;
	unsigned int count;
	char** list;
	unsigned char flag;
} D3_LIGHT_QUERY_d3_UpdateAnimatedObjectLighting;

#endif

#if !defined(REBREW_GOLD)
typedef struct D3_FLICKER_ANIM {
	char pad0[0x24];
	float peak;
	char pad28[0x194 - 0x28];
	int start;
	float scale;
	unsigned int period;
	float value;
} D3_FLICKER_ANIM;

typedef struct D3_FLICKER_OBJ {
	char pad0[0x58];
	float next;
	char pad5c[4];
	float base;
	char pad64[4];
	float prev;
	char pad6c[0x1e8 - 0x6c];
	D3_FLICKER_ANIM* anim;
} D3_FLICKER_OBJ;

#endif

#if defined(REBREW_GOLD)
typedef struct D3_FLOOR_GOLD D3_FLOOR_GOLD;

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x44 */
typedef struct {
	float diffuse[4];
	float ambient[4];
	float specular[4];
	float emissive[4];
	float power;
} Material;

typedef int(__stdcall* Material450b20Fn)(D3D_DEVICE_VIEW*, Material*);

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef int(__stdcall* Fn3)(void* self, int a, int b);

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0xc */
typedef struct D3_LIGHT_SLOT {
	int a;
	int used;
	int b;
} D3_LIGHT_SLOT;

typedef struct {
	float value;
	char* e;
	int pad;
} D3_LIGHT_SORT_ENTRY;

typedef struct D3_SCENE_LIGHT_NODE D3_SCENE_LIGHT_NODE;

struct D3_SCENE_LIGHT_NODE {
	char pad0[0x5c];
	float r;
	float g;
	float b;
	char pad1[0x28];
	float range;
	float power;
	float atten;
	char pad2[0x13c];
	float x;
	float y;
	float z;
	char pad3[0xc];
	D3_SCENE_LIGHT_NODE* next;
};

typedef struct {
	float x;
	float y;
	float z;
	float w;
} D3_LIGHT_PROBE_VEC;

typedef int(__stdcall* D3D8_ENABLE_LIGHT_FN)(D3D_DEVICE_VIEW*, int, int);

typedef struct {
	float r;
	float g;
	float b;
	float a;
} D3_D3DLIGHT_COLOR;

typedef struct {
	float x;
	float y;
	float z;
} D3_D3DLIGHT_VEC3;

/* SIZE 0x68 */
typedef struct {
	unsigned int Type;
	D3_D3DLIGHT_COLOR Diffuse;
	D3_D3DLIGHT_COLOR Specular;
	D3_D3DLIGHT_COLOR Ambient;
	D3_D3DLIGHT_VEC3 Position;
	D3_D3DLIGHT_VEC3 Direction;
	float Range;
	float Falloff;
	float Attenuation0;
	float Attenuation1;
	float Attenuation2;
	float Theta;
	float Phi;
} D3_D3DLIGHT8;

typedef int(__stdcall* D3D8_SET_LIGHT_FN)(D3D_DEVICE_VIEW*, int, D3_D3DLIGHT8*);

#endif

#if defined(REBREW_GOLD)
extern unsigned char g_633450;
void d3_BuildViewMatrix(char* source, char* view, int flags, float* out);
extern float d3_MorphLightRadius;
extern double dbl_0_0;
void d3_TransformPointToRef(char*, char*, float*, float*);
int d3_TraverseSceneObjects(int, int, int, int);
void d3_RestoreItemStates(struct Context* context);
void d3_ApplyLightFlicker();
char* d3_SelectObjectLod(char* object);
#endif
extern float d3_UnitAxisVectors[3];

#if defined(REBREW_GOLD)
void d3_TransformDirectionToView(char* o, char* ref, D3_LIGHT_VEC3* v, D3_LIGHT_VEC3* out);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);
void d3_TransformMorphNormalsToView(char* object, char* mesh, char* morph_frame);
#endif

#if !defined(REBREW_GOLD)
extern char* d3_SceneLightListHead;
#endif

#if defined(REBREW_GOLD)
extern void d3_UpdateFloorLighting(D3_FLOOR_GOLD* self);
extern int d3_SineTableReady;
extern int g_633b0c;
extern int g_633b08;
extern int g_633b10;
extern float g_fb993c[];
#endif

#if !defined(REBREW_GOLD)
extern char* d3_DirectionalLightList;
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, int context);
void d3_TransformDirectionToRef(char* o, char* a, float* v, char* m);
void d3_TransformPointToRef(char* o, char* a, char* v, char* m);
void __stdcall D3DXVec3TransformCoord(D3_D3DLIGHT_VEC3*, D3_D3DLIGHT_VEC3*, float*);
void __stdcall D3DXVec3TransformNormal(D3_D3DLIGHT_VEC3*, D3_D3DLIGHT_VEC3*, float*);
#endif

#if defined(REBREW_GOLD)
char d3_FreeObjectLightNodes(char* obj, int id);
void UpdateSceneLighting(byte mode);
#endif

#if defined(REBREW_GOLD)
float d3_SceneFogDistance = 200.0f;
#endif
VECTOR3 d3_SceneAmbientColor = {200.0f, 200.0f, 200.0f};

#if !defined(REBREW_GOLD)
float d3_DefaultMaterialDiffuseR = 1.0f;
float d3_DefaultMaterialDiffuseG = 1.0f;
float d3_DefaultMaterialDiffuseB = 1.0f;
float d3_LightAtten0Base = 0.0f;
float d3_LightAtten1Base = 0.0f;
float d3_LightAtten2Base = 1.0f;
float d3_LightAtten0Scale = 0.0f;
float d3_LightAtten1Scale = 0.0f;
float d3_LightAtten2Scale = 1.0f;
float d3_DirLightPowerScale = 3.921569e-06f;
float d3_PointLightPowerScale = 0.039215688f;
char d3_DynamicLightSortEnabled = 1;
#endif

#if defined(REBREW_GOLD)
int d3_SineTableReady = 0;
int LightingUpdateCount = 0;
unsigned char d3_LightingUpdatePending = 0;
float d3_MorphLightRadius = 0;
VECTOR3 d3_SceneLightingVec = {0};
#endif
int d3_SceneRenderLock = 0;

#if defined(REBREW_GOLD)
int d3_MaxLightingUpdateVerts = 512;
#endif

#if !defined(REBREW_GOLD)
int d3_MaxLightingUpdateVerts = 0;
#endif

#if defined(REBREW_GOLD)
int d3_MaxGeometryUpdateVerts = 128;
#endif

#if !defined(REBREW_GOLD)
int d3_MaxGeometryUpdateVerts = 0;
char* d3_ShadowLightListHead = 0;
char* d3_DirectionalLightList = 0;
char* d3_SceneLightListHead = 0;
char* d3_VisibleObjectListHead = 0;
int d3_DirLightCount = 0;
int d3_PointLightCount = 0;
int d3_ShadowLightCount = 0;
int d3_MaxActiveLights = 0;
int d3_LightBufferResetSlot = 0;
int d3_MaxLightListCount = 0;
int d3_LightSortCount = 0;
void* d3_ActiveLights = 0;
#endif

#if defined(REBREW_GOLD)
int g_fb9928;
float g_fb993c[1];
#endif
float d3_FloorLightFalloffTable[1024];

#if !defined(REBREW_GOLD)
char* d3_CulledObjectListHead;
void* d3_LightSortList;
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00451e70 */
/* ADDRESS: GOLDDE 0x00451e80 */
void d3_RestoreItemStates(Context* context)
{
	Node* node;
	Owner* owner;
	State* state;
	Limit* limit;
	Entry* entry;
	Item* item;
	int count;
	int left;

	for (node = context->list->head; node; node = node->next) {
		owner = node->owner;
		if (!owner) {
			continue;
		}
		state = owner->state;
		if (!state || (state->flags & 0x40)) {
			continue;
		}
		limit = owner->limit;
		if (!limit) {
			continue;
		}
		count = node->count;
		if (limit->count < count) {
			continue;
		}
		if (g_633450) {
			entry = node->entries;
			for (left = count; left > 0; --left) {
				item = entry->item;
				++entry;
				item->current.word = item->saved.word;
			}
		}
		else {
			entry = node->entries;
			for (left = count; left > 0; --left) {
				item = entry->item;
				++entry;
				item->current.bytes[2] = item->saved.bytes[2] >> 2;
			}
		}
	}
}

/* Moves the light between random intensities and recolors the vertices lit by it.
 * In software mode each listed object receives a quarter of the previous one's strength. */
/* ADDRESS: GOLD 0x00451f00 */
/* ADDRESS: GOLDDE 0x00451f10 */
void d3_ApplyLightFlicker(D3_FLICKER_LIGHT* light)
{
	D3_LIGHT_NODE* node;
	D3_FLICKER_VERTEX* vertex;
	D3_LIT_VERTEX_ENTRY* entry;
	D3_LIT_COLOR color;
	unsigned int elapsed;
	unsigned int period;
	int shade;
	unsigned int k;
	float strength;
	float amount;
	float phase;
	float range;
	float red;
	float green;
	float blue;
	float peak;
	char* object;
	int tick;
	int i;
	int* out;

	tick = gm_GameTicks;
	period = light->data->flicker_period;
	elapsed = tick - light->data->flicker_tick;
	if (elapsed >= period) {
		range = light->range;
		for (i = 0; i < 7; i++) {
			range = MAX(range, light->data->keys[i].range);
		}
		amount = light->data->flicker_amount * light->range;
		amount /= range;
		if (light->data->flicker_tick == 0) {
			light->flicker_start = 2.0f * (amount * RANDOM_UNIT) - amount + 1.0f;
		}
		else {
			light->flicker_start = light->flicker_target;
		}
		light->flicker_target = 2.0f * (amount * RANDOM_UNIT) - amount + 1.0f;
		light->data->flicker_tick = tick;
		elapsed = 0;
	}
	phase = (float) elapsed / period;
	strength = (1.0f - phase) * light->flicker_start + phase * light->flicker_target;
	for (node = light->data->nodes; node != 0; node = node->next) {
		object = node->object;
		if (object == 0 || *(char**) (object + 0x1ec) == 0 || (*(char**) (object + 0x1ec))[0x96d] & 0x40 ||
			*(char**) (object + 0x1cc) == 0 || *(int*) (*(char**) (object + 0x1cc) + 8) < (int) node->count) {
			continue;
		}
		if (g_633450) {
			entry = node->entries;
			for (k = node->count; k > 0; k--, entry++) {
				vertex = entry->vertex;
				if ((vertex->color.value & 0xffffff) != 0xffffff) {
					color = entry->color;
					red = color.channel.red * strength + vertex->color.channel.red;
					green = color.channel.green * strength + vertex->color.channel.green;
					blue = color.channel.blue * strength + vertex->color.channel.blue;
					peak = MAX(MAX(red, green), blue);
					if (peak <= 255.0f) {
						d3_FloatToInt(&shade, red);
						vertex->color.channel.red = (unsigned char) shade;
						d3_FloatToInt(&shade, green);
						vertex->color.channel.green = (unsigned char) shade;
						d3_FloatToInt(&shade, blue);
						vertex->color.channel.blue = (unsigned char) shade;
					}
					else {
						peak = 255.0f / peak;
						red *= peak;
						d3_FloatToInt(&shade, red);
						vertex->color.channel.red = (unsigned char) shade;
						d3_FloatToInt(&shade, green * peak);
						vertex->color.channel.green = (unsigned char) shade;
						d3_FloatToInt(&shade, blue * peak);
						vertex->color.channel.blue = (unsigned char) shade;
					}
				}
			}
		}
		else {
			strength *= 0.25;
			entry = node->entries;
			for (k = node->count; k > 0; k--, entry++) {
				vertex = entry->vertex;
				if (vertex->color.channel.red != 0x3f) {
					color = entry->color;
					out = &shade;
					d3_FloatToInt(out, color.channel.red * strength);
					vertex->color.channel.red = (unsigned char) ((unsigned int) shade < 0x3f ? shade : 0x3f);
				}
			}
		}
	}
}

/* ADDRESS: GOLD 0x004522a0 */
/* ADDRESS: GOLDDE 0x004522b0 */
char d3_AccumulateObjectLights(char* o, void* qArg)
{
	D3_LIGHT_ACCUM_QUERY* q = (D3_LIGHT_ACCUM_QUERY*) qArg;
	int* mesh;
	unsigned int i;
	unsigned int k;
	int j;
	unsigned int n;
	char* light;
	float* vert;
	float* normSrc;
	char* ltBase;
	float* face;
	float falloff;
	float intensity;
	float radiusSq;
	float distSq;
	float dot;
	float att;
	float center[4];
	float invScale;
	int idx;
	float vec[4];
	float delta[4];
	float mat[16];
	float accum[4];
	float normal[4];

	mesh = *(int**) (o + 0x1cc);
	if (mesh == 0) {
		return 1;
	}
	for (i = 0; i < q->count; i++) {
		light = q->list[i];
		if (*(int*) (light + 0x218) == 7) {
			continue;
		}
		intensity = *(float*) (*(char**) (o + 0x1ec) + 0x958) * *(float*) (light + 0x94) * 10.0f;
		falloff = *(float*) (light + 0x98);
		radiusSq = *(float*) (light + 0x90) * *(float*) (light + 0x90);
		if (q->flag != 0) {
			vert = (float*) mesh[0];
			for (j = 0; j < mesh[2]; j++, vert += 20) {
				vec[0] = vert[0] - *(float*) (light + 0x1d8);
				vec[1] = vert[1] - *(float*) (light + 0x1dc);
				vec[2] = vert[2] - *(float*) (light + 0x1e0);
				distSq = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
				if (distSq < radiusSq) {
					d3_NormalizeVector(vec);
					dot = vec[2] * vert[10] + vec[1] * vert[9] + vec[0] * vert[8];
					if (dot < 0.0) {
						d3_FloatToInt(&idx, dot * -1023.0f);
						att = (1.0f / (distSq * falloff)) * intensity;
						att *= d3_FloorLightFalloffTable[idx];
						delta[0] = att * *(float*) (light + 0x5c);
						delta[1] = att * *(float*) (light + 0x60);
						delta[2] = att * *(float*) (light + 0x64);
						vert[12] += delta[0];
						vert[13] += delta[1];
						vert[14] += delta[2];
					}
				}
			}
		}
		else {
			vert = (float*) mesh[0];
			for (j = 0; j < mesh[2]; j++, vert += 20) {
				vec[0] = vert[0] - *(float*) (light + 0x1d8);
				vec[1] = vert[1] - *(float*) (light + 0x1dc);
				vec[2] = vert[2] - *(float*) (light + 0x1e0);
				distSq = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
				if (distSq < radiusSq) {
					att = (1.0f / (distSq * falloff)) * intensity;
					delta[0] = att * *(float*) (light + 0x5c);
					delta[1] = att * *(float*) (light + 0x60);
					delta[2] = att * *(float*) (light + 0x64);
					vert[12] += delta[0];
					vert[13] += delta[1];
					vert[14] += delta[2];
				}
			}
		}
	}
	for (i = 0; i < q->count; i++) {
		if (*(int*) (q->list[i] + 0x218) == 7) {
			break;
		}
	}
	if (i < q->count) {
		if (((D3_OBJECT*) o)->scene_kind == 1) {
			d3_BuildViewMatrix(
				o,
				(char*) ((unsigned int) d3_ActiveCamera & ~((*(unsigned char*) (o + 0x210) & 0x80) ? -1 : 0)),
				1,
				mat
			);
			invScale = 20.0f / *(float*) (mesh[4] + 0x1d4);
			center[1] = *(float*) (mesh[4] + 0x6c);
			for (k = i; k < q->count; k++) {
				light = q->list[k];
				if (*(int*) (light + 0x218) != 7) {
					continue;
				}
				intensity = *(float*) (*(char**) (o + 0x1ec) + 0x958) * *(float*) (light + 0x94) * 0.01f;
				normal[0] = *(float*) (*(char**) (light + 0x1e8) + 0x188);
				normal[1] = *(float*) (*(char**) (light + 0x1e8) + 0x18c);
				normal[2] = *(float*) (*(char**) (light + 0x1e8) + 0x190);
				vert = (float*) mesh[0];
				for (j = 0; j < mesh[2]; j++, vert += 20) {
					normSrc = *(float**) (vert + 18);
					vec[0] = normSrc[0];
					vec[1] = normSrc[1];
					vec[2] = normSrc[2];
					vec[1] = (vec[1] - center[1]) * invScale;
					delta[0] = mat[0] * vec[0] + mat[4] * vec[1] + mat[8] * vec[2];
					delta[1] = mat[1] * vec[0] + mat[5] * vec[1] + mat[9] * vec[2];
					delta[2] = mat[2] * vec[0] + mat[6] * vec[1] + mat[10] * vec[2];
					d3_NormalizeVector(delta);
					dot = normal[2] * delta[2] + normal[1] * delta[1] + normal[0] * delta[0];
					if (dot < 0.0) {
						d3_FloatToInt(&idx, dot * -1023.0f);
						att = intensity * d3_FloorLightFalloffTable[idx];
						delta[0] = att * *(float*) (light + 0x5c);
						delta[1] = att * *(float*) (light + 0x60);
						delta[2] = att * *(float*) (light + 0x64);
						vert[12] += delta[0];
						vert[13] += delta[1];
						vert[14] += delta[2];
					}
				}
			}
		}
		else {
			face = (float*) mesh[1];
			for (j = 0; j < mesh[3]; j++, face += 10) {
				d3_CalculateTriangleNormal(*(float**) face, *(float**) (face + 1), *(float**) (face + 2), normal);
				accum[0] = 0.0f;
				accum[1] = 0.0f;
				accum[2] = 0.0f;
				for (k = i; k < q->count; k++) {
					light = q->list[k];
					if (*(int*) (light + 0x218) == 7) {
						intensity = *(float*) (*(char**) (o + 0x1ec) + 0x958) * *(float*) (light + 0x94) * 0.001f;
						ltBase = *(char**) (light + 0x1e8);
						dot = normal[2] * *(float*) (ltBase + 0x190) + normal[1] * *(float*) (ltBase + 0x18c) +
							  normal[0] * *(float*) (ltBase + 0x188);
						if (dot < 0.0f) {
							d3_FloatToInt(&idx, dot * -1023.0f);
							att = intensity * d3_FloorLightFalloffTable[idx];
							delta[0] = att * *(float*) (light + 0x5c);
							delta[1] = att * *(float*) (light + 0x60);
							delta[2] = att * *(float*) (light + 0x64);
							accum[0] += delta[0];
							accum[1] += delta[1];
							accum[2] += delta[2];
						}
					}
				}
				for (n = 0; n < 3; n++) {
					*(float*) (*(char**) (face + n) + 0x30) += accum[0];
					*(float*) (*(char**) (face + n) + 0x34) += accum[1];
					*(float*) (*(char**) (face + n) + 0x38) += accum[2];
				}
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x00452930 */
/* ADDRESS: GOLDDE 0x00452940 */
char d3_CollectObjectPointLighting(char* object, char* context)
{
	char *mesh, *light, *vertex, *node, *tail, *entry;
	float delta[4];
	float range_squared, attenuation, strength, distance_squared;
	float dot, factor, maximum;
	float color[4];
	int index;
	int i, count, normals;
	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0) {
		return 1;
	}
	d3_TransformPointToRef(object, d3_ActiveCamera, (float*) (object + 0x4c), (float*) (object + 0x1d8));

	range_squared = d3_MorphLightRadius;
	*(float*) (object + 0x1e4) = (range_squared + *(float*) (*(char**) (mesh + 0x10) + 0x1d4)) *
								 (range_squared + *(float*) (*(char**) (mesh + 0x10) + 0x1d4));
	count = 0;
	light = *(char**) context;
	delta[0] = *(float*) (object + 0x1d8) - *(float*) (light + 0x1d8);
	delta[1] = *(float*) (object + 0x1dc) - *(float*) (light + 0x1dc);
	delta[2] = *(float*) (object + 0x1e0) - *(float*) (light + 0x1e0);
	if (!(sqrt(delta[2] * delta[2] + delta[1] * delta[1] + delta[0] * delta[0]) <
		  *(float*) (light + 0x1e4) + *(float*) (object + 0x1e4))) {
		return 1;
	}
	range_squared = *(float*) (light + 0x90) * *(float*) (light + 0x90);
	strength = *(float*) (*(char**) (object + 0x1ec) + 0x958) * *(float*) (light + 0x94);
	attenuation = *(float*) (light + 0x98);
	normals = context[4] != 0;
	if (normals) {
		vertex = *(char**) mesh;
		for (i = 0; i < *(int*) (mesh + 8); ++i, vertex += 0x50) {
			vertex[0x4c] &= 0x7f;
			delta[0] = *(float*) vertex - *(float*) (light + 0x1d8);
			delta[1] = *(float*) (vertex + 4) - *(float*) (light + 0x1dc);
			delta[2] = *(float*) (vertex + 8) - *(float*) (light + 0x1e0);
			distance_squared = delta[2] * delta[2] + delta[1] * delta[1] + delta[0] * delta[0];
			if (!(distance_squared < range_squared)) {
				continue;
			}
			d3_NormalizeVector(delta);
			dot = delta[2] * *(float*) (vertex + 0x28) + delta[1] * *(float*) (vertex + 0x24) +
				  delta[0] * *(float*) (vertex + 0x20);
			if (!(dot < dbl_0_0)) {
				continue;
			}
			vertex[0x4c] |= 0x80;
			d3_FloatToInt(&index, dot * -1023.0f);
			factor = attenuation;
			factor *= distance_squared;
			factor = 1.0f / factor;
			factor *= strength;
			factor *= 10.0f;
			factor *= d3_FloorLightFalloffTable[index];
			++count;
			*(float*) (vertex + 0x30) = factor * *(float*) (light + 0x5c);
			*(float*) (vertex + 0x34) = factor * *(float*) (light + 0x60);
			*(float*) (vertex + 0x38) = factor * *(float*) (light + 0x64);
		}
	}
	else {
		vertex = *(char**) mesh;
		for (i = 0; i < *(int*) (mesh + 8); ++i, vertex += 0x50) {
			vertex[0x4c] &= 0x7f;
			delta[0] = *(float*) vertex - *(float*) (light + 0x1d8);
			delta[1] = *(float*) (vertex + 4) - *(float*) (light + 0x1dc);
			delta[2] = *(float*) (vertex + 8) - *(float*) (light + 0x1e0);
			distance_squared = delta[2] * delta[2] + delta[1] * delta[1] + delta[0] * delta[0];
			if (distance_squared < range_squared) {
				vertex[0x4c] |= 0x80;
				factor = 1.0f / (attenuation * distance_squared);
				factor *= strength;
				factor *= 10.0f;
				++count;
				*(float*) (vertex + 0x30) = factor * *(float*) (light + 0x5c);
				*(float*) (vertex + 0x34) = factor * *(float*) (light + 0x60);
				*(float*) (vertex + 0x38) = factor * *(float*) (light + 0x64);
			}
		}
	}
	if (count == 0) {
		return 1;
	}
	if (*(char**) (*(char**) (light + 0x1e8) + 0x198) != 0) {
		tail = *(char**) (*(char**) (light + 0x1e8) + 0x198);
		while (*(char**) (tail + 8) != 0) {
			tail = *(char**) (tail + 8);
		}
		node = m_alloc(count * 8 + 12, "d3_light:rlight_object");
		*(char**) (tail + 8) = node;
	}
	else {
		*(void**) (*(char**) (light + 0x1e8) + 0x198) = m_alloc(count * 8 + 12, "d3_light:rlight_object");
		node = *(char**) (*(char**) (light + 0x1e8) + 0x198);
	}
	*(int*) node = count;
	*(char**) (node + 4) = object;
	entry = node + 12;
	vertex = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); ++i, vertex += 0x50) {
		if (((unsigned char) vertex[0x4c] & 0x80) == 0) {
			continue;
		}
		*(char**) entry = vertex;
		color[0] = *(float*) (vertex + 0x30);
		color[1] = *(float*) (vertex + 0x34);
		color[2] = *(float*) (vertex + 0x38);
		maximum = color[0];
		if (color[1] > maximum) {
			maximum = color[1];
		}
		if (color[2] > maximum) {
			maximum = color[2];
		}
		if (maximum > 255.0f) {
			factor = 255.0f / maximum;
			color[0] *= factor;
			color[1] *= factor;
			color[2] *= factor;
		}
		if (g_633450) {
			entry[6] = (int) color[0];
			entry[5] = (int) color[1];
			entry[4] = (int) color[2];
		}
		else {
			entry[6] = (int) ((color[2] * 0.11f + color[1] * 0.59f) + color[0] * 0.3f);
		}
		entry += 8;
	}
	return 1;
}

/* ADDRESS: GOLD 0x00452d80 */
/* ADDRESS: GOLDDE 0x00452d90 */
char d3_UpdateChildObjectLightCallback(char* light, char* obj)
{
	D3_LIGHT_CTX ctx;

	ctx.light = light;
	ctx.flag = (*(unsigned char*) (obj + 0x210) >> 5) & 1;
	d3_FreeObjectLightNodes(light, obj);
	if (*(float*) (light + 0x94) != 0.0) {
		d3_TransformPointToRef(light, *(void**) &d3_ActiveCamera, light + 0x4c, light + 0x1d8);
		*(float*) (light + 0x1e4) = *(float*) (light + 0x90) * *(float*) (light + 0x90);
		d3_CollectObjectPointLighting(obj, &ctx);
	}
	return 1;
}

/* GOLD 0x00451f00, GOLDDE 0x00451f10 */
/* ADDRESS: GOLDDE 0x00452e10 */
void d3_UpdateSceneOverlayObjects(void)
{
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 4, (int) d3_RestoreItemStates);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 4, (int) d3_ApplyLightFlicker);
}

/* Frees the light node with the given id from the object's list at
 * +0x1e8 -> +0x198 (next at +8, id at +4); id 0 frees the whole list. */
/* ADDRESS: GOLD 0x00452e30 */
/* ADDRESS: GOLDDE 0x00452e40 */
char d3_FreeObjectLightNodes(char* obj, int id)
{
	char* n;
	char* next;

	if (obj == 0 || *(char**) (obj + 0x1e8) == 0) {
		return 1;
	}
	if (id == 0) {
		n = *(char**) (*(char**) (obj + 0x1e8) + 0x198);
		while (n != 0) {
			next = *(char**) (n + 8);
			m_FreeTracked(n);
			n = next;
		}
		*(char**) (*(char**) (obj + 0x1e8) + 0x198) = 0;
		return 1;
	}
	n = *(char**) (*(char**) (obj + 0x1e8) + 0x198);
	if (n == 0) {
		return 1;
	}
	if (*(int*) (n + 4) == id) {
		*(char**) (*(char**) (obj + 0x1e8) + 0x198) = *(char**) (n + 8);
		m_FreeTracked(n);
		return 1;
	}
	do {
		next = *(char**) (n + 8);
		if (next != 0 && *(int*) (next + 4) == id) {
			*(char**) (n + 8) = *(char**) (next + 8);
			m_FreeTracked(next);
			return 1;
		}
		n = next;
	} while (next != 0);
	return 1;
}

/* ADDRESS: GOLD 0x00452ee0 */
/* ADDRESS: GOLDDE 0x00452ef0 */
void d3_UpdateObjectLodAndLighting(char* o)
{
	float len;
	char* rec;
	char* vt;

	len = 0.0f;
	if (*(int*) (o + 0x1cc) == 0) {
		*(char**) (o + 0x1cc) = d3_SelectObjectLod(o);
		if (*(int*) (o + 0x1cc) == 0) {
			return;
		}
	}
	d3_TransformPointToRef(o, d3_ActiveCamera, (float*) (o + 0x4c), (float*) (o + 0x1d8));
	rec = *(char**) (o + 0x1cc);
	vt = *(char**) (rec + 0x10);
	if (vt != 0) {
		len = ((float (*)(char*, char*)) * (void**) (vt + 0x1f8))(o, rec);
	}
	*(float*) (o + 0x1e4) = len * len;
	if (o[0x210] & 4) {
		d3_UpdateObjectLodMesh(o);
	}
	if (o[0x210] & 0x20) {
		rec = *(char**) (o + 0x1cc);
		vt = *(char**) (rec + 0x10);
		if (vt != 0) {
			((void (*)(char*, char*)) * (void**) (vt + 0x1ec))(o, rec);
		}
	}
}

/* ADDRESS: GOLD 0x00452f90 */
/* ADDRESS: GOLDDE 0x00452fa0 */
void d3_ApplyMaterialVertexColors(char* mesh, char* obj)
{
	unsigned char flags;
	unsigned char b211;
	unsigned char low;
	unsigned char high;
	register char* vert;
	register int i;
	char* p;
	unsigned int col;
	float scale;
	float bias;
	float v;
	int c;
	char* dst;
	int out;
	unsigned char bc;
	unsigned int rep;

	flags = *(unsigned char*) (mesh + 0x212);
	b211 = *(unsigned char*) (mesh + 0x211);
	low = (unsigned char) ~flags & 1;
	high = (unsigned char) ~b211 >> 7;
	if (flags & 2) {
		return;
	}
	vert = *(char**) (obj + 4);
	i = 0;
	if (i < *(int*) (obj + 0xc)) {
		do {
			p = *(char**) (vert + 0x14);
			if (p != 0) {
				if (low) {
					*(unsigned char*) (vert + 0x26) =
						((((*(unsigned char*) (p + 0x68) >> 2) ^ *(unsigned char*) (vert + 0x26)) & 4) ^
						 *(unsigned char*) (vert + 0x26));
				}
				if (high) {
					col = *(unsigned int*) (p + 0x6c);
				}
				else {
					col = *(unsigned int*) (obj + 0x190);
				}
				if (((unsigned char*) &col)[2] & 1) {
					c = 0;
					bias = (float) ((unsigned char*) &col)[1];
					scale = (float) ((unsigned char*) &col)[0];
					for (; c < 3; c++) {
						dst = *(char**) (vert + c * 4);
						v = (((float*) dst)[0xc] * 0.30f + ((float*) dst)[0xd] * 0.59f + ((float*) dst)[0xe] * 0.11f +
							 bias) *
							0.00390625f;
						v *= scale;
						d3_FloatToInt(&out, 255.0f < v ? 255.0f : v);
						bc = (unsigned char) out;
						((unsigned char*) &rep)[3] = bc;
						((unsigned char*) &rep)[0] = bc;
						((unsigned char*) &rep)[1] = bc;
						((unsigned char*) &rep)[2] = bc;
						*(unsigned int*) (dst + 0x40) = rep;
						*(unsigned int*) (dst + 0x44) = rep;
					}
				}
				else if ((bc = ((unsigned char*) &col)[0]) < 0xff) {
					for (c = 0; c < 3; c++) {
						dst = *(char**) (vert + c * 4);
						*(unsigned char*) (dst + 0x43) = bc;
						*(unsigned char*) (dst + 0x47) = bc;
					}
				}
			}
			i++;
			vert += 0x28;
		} while (i < *(int*) (obj + 0xc));
	}
}

/* ADDRESS: GOLD 0x00453100 */
/* ADDRESS: GOLDDE 0x00453110 */
char d3_CollectAffectingLights(char* o, D3_LIGHT_QUERY* q)
{
	char* ref;
	float dx;
	float dy;
	float dz;
	float d;

	if (q->list == 0) {
		*(*(char**) (o + 0x1e8) + 0x1a8) = 0;
		d3_TransformPointToRef(o, d3_ActiveCamera, (float*) (o + 0x4c), (float*) (o + 0x1d8));
		if (*(int*) (o + 0x218) == 7) {
			if (*(float*) (o + 0x94) != dbl_0_0 && (*(unsigned char*) (o + 0x211) & 0x10) == 0) {
				d3_TransformDirectionToView(
					o,
					d3_ActiveCamera,
					(D3_LIGHT_VEC3*) d3_UnitAxisVectors,
					(D3_LIGHT_VEC3*) (*(char**) (o + 0x1e8) + 0x188)
				);
				q->count++;
				return *(*(char**) (o + 0x1e8) + 0x1a8) = 1;
			}
		}
		else {
			*(float*) (o + 0x1e4) = *(float*) (o + 0x90);
			ref = q->ref;
			dx = *(float*) (o + 0x1d8) - *(float*) (ref + 0x1d8);
			dy = *(float*) (o + 0x1dc) - *(float*) (ref + 0x1dc);
			dz = *(float*) (o + 0x1e0) - *(float*) (ref + 0x1e0);
			if (*(float*) (o + 0x94) != dbl_0_0) {
				d = sqrt(dx * dx + dy * dy + dz * dz);
				if (d < *(float*) (o + 0x1e4) + *(float*) (ref + 0x1e4)) {
					q->count++;
					return *(*(char**) (o + 0x1e8) + 0x1a8) = 1;
				}
			}
		}
	}
	else if (*(*(char**) (o + 0x1e8) + 0x1a8) != 0) {
		q->list[q->count] = o;
		q->count++;
	}
	return 1;
}

/* ADDRESS: GOLD 0x00453270 */
/* ADDRESS: GOLDDE 0x00453280 */
char d3_UpdateObjectLighting(char* o)
{
	char* mesh;
	char* p;
	D3_OBJECT_LIGHT_QUERY q;
	D3_LIGHT_COLOR color;
	int i;
	int tmp;
	float v[4];
	float m;
	float s;

	if (*(int*) (o + 0x1cc) == 0) {
		*(char**) (o + 0x1cc) = d3_SelectObjectLod(o);
	}
	mesh = *(char**) (o + 0x1cc);
	if (mesh == 0 || (o[0x212] & 2)) {
		return 0;
	}
	color.u = 0;
	color.b[0] = 0xff;
	d3_SceneRenderLock++;
	d3_UpdateObjectLodAndLighting(o);
	d3_MorphLightRadius = 0.0f;
	p = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++, p += 0x50) {
		*(int*) (p + 0x30) = *(int*) &d3_SceneAmbientColor.x;
		*(int*) (p + 0x34) = *(int*) &d3_SceneAmbientColor.y;
		*(int*) (p + 0x38) = *(int*) &d3_SceneAmbientColor.z;
	}
	q.count = 0;
	q.list = 0;
	q.ref = o;
	q.flag = ((unsigned char) o[0x210] >> 5) & 1;
	d3_VisitSceneObjects(*(char**) (o + 0x208), 0, 10, (char (*)(char*, void*)) d3_CollectAffectingLights, &q);
	if (q.count > 0) {
		q.list = m_alloc(q.count * 4, "d3_light:cache");
		q.count = 0;
		d3_VisitSceneObjects(*(char**) (o + 0x208), 0, 10, (char (*)(char*, void*)) d3_CollectAffectingLights, &q);
		d3_AccumulateObjectLights(o, &q);
		m_FreeTracked(q.list);
		q.list = 0;
	}
	if (g_633450) {
		for (i = 0, p = *(char**) mesh; i < *(int*) (mesh + 8); i++, p += 0x50) {
			v[0] = *(float*) (p + 0x30);
			v[1] = *(float*) (p + 0x34);
			v[2] = *(float*) (p + 0x38);
			m = v[0];
			if (!(m > v[1])) {
				m = v[1];
			}
			if (!(m > v[2])) {
				m = v[2];
			}
			if (m > 255.0f) {
				s = 255.0f / m;
				v[0] = v[0] * s;
				v[1] = v[1] * s;
				v[2] = v[2] * s;
			}
			d3_FloatToInt(&tmp, v[0]);
			p[0x46] = tmp;
			d3_FloatToInt(&tmp, v[1]);
			p[0x45] = tmp;
			d3_FloatToInt(&tmp, v[2]);
			p[0x44] = tmp;
			*(int*) (p + 0x40) = *(int*) (p + 0x44);
		}
	}
	else {
		for (i = 0, p = *(char**) mesh; i < *(int*) (mesh + 8); i++, p += 0x50) {
			v[0] = *(float*) (p + 0x30);
			v[1] = *(float*) (p + 0x34);
			v[2] = *(float*) (p + 0x38);
			d3_FloatToInt(&tmp, v[0] * 0.3f + v[1] * 0.59f + v[2] * 0.11f);
			p[0x46] = (unsigned int) tmp < 0xff ? tmp : 0xff;
			*(int*) (p + 0x40) = *(int*) (p + 0x44);
		}
	}
	((void (*)(char*, char*, int, unsigned int)) d3_ApplyMaterialVertexColors)(o, mesh, 0, color.u);
	d3_VisitSceneObjects(*(char**) (o + 0x208), 0, 4, d3_UpdateChildObjectLightCallback, o);
	d3_MorphLightRadius = 0.0f;
	o[0x210] |= 4;
	*(int*) (o + 0x44) = gm_GameTicks;
	*(int*) (*(char**) (o + 0x1ec) + 0x95c) = LightingUpdateCount;
	d3_SceneRenderLock--;
	return 1;
}

/* ADDRESS: GOLDDE 0x00453580 */
void d3_UpdateObjectHierarchyLighting(char* a)
{
	if (a != 0) {
		d3_TraverseSceneObjects(*(int*) (a + 0x208), (int) a, 0x240, (int) d3_UpdateObjectLighting);
	}
}

/* Relights the current mesh of an animated object with the lights around it. */
/* ADDRESS: GOLD 0x004535a0 */
/* ADDRESS: GOLDDE 0x004535b0 */
void d3_UpdateAnimatedObjectLighting(char* object, char* morph_frame)
{
	char* mesh;
	D3_LIT_VERTEX* vertex;
	D3_LIGHT_QUERY_d3_UpdateAnimatedObjectLighting query;
	float color[4];
	float radius;
	float peak;
	int grey;
	int i;

	if (object[0x212] & 2) {
		return;
	}
	if (*(char**) (object + 0x1cc) == 0) {
		*(char**) (object + 0x1cc) = d3_SelectObjectLod(object);
		if (*(char**) (object + 0x1cc) == 0) {
			return;
		}
	}
	mesh = *(char**) (object + 0x1cc);
	d3_SceneRenderLock++;
	d3_TransformPointToRef(object, d3_ActiveCamera, (float*) (object + 0x4c), (float*) (object + 0x1d8));
	if (morph_frame != 0) {
		d3_MorphLightRadius = *(float*) (morph_frame + 0x38);
	}
	else {
		d3_MorphLightRadius = 0.0f;
	}
	radius = d3_MorphLightRadius + *(float*) (*(char**) (mesh + 0x10) + 0x1d4);
	*(float*) (object + 0x1e4) = radius * radius;
	d3_TransformMorphNormalsToView(object, mesh, morph_frame);
	vertex = *(D3_LIT_VERTEX**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++, vertex++) {
		vertex->color.r = ((float*) &d3_SceneAmbientColor)[0];
		vertex->color.g = ((float*) &d3_SceneAmbientColor)[1];
		vertex->color.b = ((float*) &d3_SceneAmbientColor)[2];
	}
	query.count = 0;
	query.list = 0;
	query.ref = object;
	query.flag = ((unsigned char) object[0x210] >> 5) & 1;
	d3_VisitSceneObjects(*(char**) (object + 0x208), 0, 0xe, d3_CollectAffectingLights, &query);
	if (query.count > 0) {
		query.list = m_alloc(query.count * sizeof(char*), "d3_light:cache");
		query.count = 0;
		d3_VisitSceneObjects(*(char**) (object + 0x208), 0, 0xe, d3_CollectAffectingLights, &query);
		d3_AccumulateObjectLights(object, &query);
		m_FreeTracked(query.list);
		query.list = 0;
	}
	if (g_633450) {
		vertex = *(D3_LIT_VERTEX**) mesh;
		for (i = 0; i < *(int*) (mesh + 8); i++, vertex++) {
			color[0] = vertex->color.r;
			color[1] = vertex->color.g;
			color[2] = vertex->color.b;
			peak = color[0];
			if (!(color[0] > color[1])) {
				peak = color[1];
			}
			if (!(peak > color[2])) {
				peak = color[2];
			}
			if (peak > 255.0) {
				peak = 255.0f / peak;
				color[0] *= peak;
				color[1] *= peak;
				color[2] *= peak;
			}
			d3_FloatToInt(&grey, color[0]);
			vertex->red = (unsigned char) grey;
			d3_FloatToInt(&grey, color[1]);
			vertex->green = (unsigned char) grey;
			d3_FloatToInt(&grey, color[2]);
			vertex->blue = (unsigned char) grey;
		}
	}
	else {
		vertex = *(D3_LIT_VERTEX**) mesh;
		for (i = 0; i < *(int*) (mesh + 8); i++, vertex++) {
			color[0] = vertex->color.r;
			color[1] = vertex->color.g;
			color[2] = vertex->color.b;
			d3_FloatToInt(&grey, color[0] * 0.3f + color[1] * 0.59f + color[2] * 0.11f);
			vertex->red = (unsigned char) ((unsigned int) grey < 0xff ? grey : 0xff);
		}
	}
	*(int*) (object + 0x44) = gm_GameTicks;
	*(int*) (*(char**) (object + 0x1ec) + 0x95c) = LightingUpdateCount;
	d3_SceneRenderLock--;
}

#endif

#if !defined(REBREW_GOLD)
static const float flt_inv_32767 = 3.051851e-5f;

/* ADDRESS: GOLDTL 0x004508a0 */
/* ADDRESS: GOLDDETL 0x004464c0 */
void d3_UpdateLightFlicker(D3_FLICKER_OBJ* o)
{
	D3_FLICKER_ANIM* a;
	float* p;
	double m;
	float s;
	float f;
	unsigned int t;
	unsigned int period;
	int now;
	int i;

	now = *(int*) &gm_GameTicks;
	a = o->anim;
	period = a->period;
	t = now - a->start;
	if (t >= period) {
		m = o->base;
		p = &a->peak;
		for (i = 7; i != 0; i--) {
			if (!(m > *p)) {
				m = *p;
			}
			p += 14;
		}
		s = (o->base * a->scale / m);
		if (a->start == 0) {
			f = rand() * *&flt_inv_32767 * s;
			o->prev = f + f - s + 1.0f;
		}
		else {
			o->prev = o->next;
		}
		f = rand() * *&flt_inv_32767 * s;
		o->next = f + f - s + 1.0f;
		o->anim->start = now;
		t = 0;
	}
	f = (float) t / (float) period;
	o->anim->value = f * o->next + (1.0f - f) * o->prev;
}

/* ADDRESS: GOLDTL 0x004509c0 */
/* ADDRESS: GOLDDETL 0x004465e0 */
void d3_UpdateSceneLightFlickers(void)
{
	char* p;

	for (p = d3_SceneLightListHead; p != 0 && d3_LightSortCount < d3_MaxLightListCount; p = *(char**) (p + 0x1f0)) {
		if (*(int*) (p + 0x218) == 6) {
			d3_UpdateLightFlicker(p);
		}
	}
}

#if !defined(REBREW_GOLD)
#define d3_UpdateFloorLighting ((void (*)(int)) d3_UpdateFloorLighting)
#endif
/* The TL build ignores the flag; Gold has native flag-dependent work. */
/* ADDRESS: GOLDTL 0x00450a00 */
/* ADDRESS: GOLDDETL 0x00446620 */
void UpdateSceneLighting(unsigned char flag)
{
	d3_SceneRenderLock++;
	if (d3_CurrentFloor != 0) {
		d3_UpdateFloorLighting(d3_CurrentFloor);
	}
	d3_SceneRenderLock--;
}
#if !defined(REBREW_GOLD)
#undef d3_UpdateFloorLighting
#endif

#endif

#if defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define d3_UpdateFloorLighting ((void (*)(int)) d3_UpdateFloorLighting)
#endif
#if defined(REBREW_GOLD)
#define d3_TraverseSceneObjects ((char (*)(char*, char*, unsigned int, void*)) d3_TraverseSceneObjects)
#endif
#if defined(REBREW_GOLD)
#define d3_FreeObjectLightNodes ((char (*)(char*, void*)) d3_FreeObjectLightNodes)
#endif
#if defined(REBREW_GOLD)
#define d3_UpdateObjectLighting ((void (*)(char*)) d3_UpdateObjectLighting)
#endif
/* ADDRESS: GOLD 0x00453890 */
/* ADDRESS: GOLDDE 0x004538a0 */
void UpdateSceneLighting(byte mode)
{
	d3_SceneRenderLock = d3_SceneRenderLock + 1;
	LightingUpdateCount = LightingUpdateCount + 1;

	if (mode == 0) {
		if (d3_EditorModeEnabled == 0) {
			goto lDone;
		}
	}
	else if (mode > 1) {
		d3_TraverseSceneObjects((char*) d3_ActiveScene, (char*) 0, 0x40, d3_UpdateObjectLighting);
		goto lDone;
	}

	d3_VisitSceneObjects((char*) d3_ActiveScene, (char*) 0, 2, d3_FreeObjectLightNodes, (void*) 0);
	d3_LightingUpdatePending = 1;

lDone:
	if (d3_CurrentFloor != 0) {
		d3_UpdateFloorLighting((D3_FLOOR_GOLD*) d3_CurrentFloor);
	}

	d3_SceneRenderLock = d3_SceneRenderLock - 1;
	return;
}
#if defined(REBREW_GOLD)
#undef d3_UpdateObjectLighting
#endif
#if defined(REBREW_GOLD)
#undef d3_FreeObjectLightNodes
#endif
#if defined(REBREW_GOLD)
#undef d3_TraverseSceneObjects
#endif
#if !defined(REBREW_GOLD)
#undef d3_UpdateFloorLighting
#endif

/* ADDRESS: GOLD 0x00453910 */
/* ADDRESS: GOLDDE 0x00453920 */
void d3_InitSineTable(int param_1, int param_2)
{
	int i;

	for (i = 0; i < 0x400; i++) {
		g_fb993c[i + 1] = 1.0f - (float) acos((float) i * 0.0009765625f) * 0.636619747f;
	}

	d3_MaxLightingUpdateVerts = param_1;
	d3_MaxGeometryUpdateVerts = param_2;
	g_633b0c = 0;
	g_633b08 = 0;
	g_633b10 = 0;
}

/* ADDRESS: GOLD 0x00453980 */
/* ADDRESS: GOLDDE 0x00453990 */
int d3_ResetGeometryScratchState(void)
{
	int zero = 0;

	d3_MaxGeometryUpdateVerts = zero;
	d3_MaxLightingUpdateVerts = zero;
	d3_FrameUpdatedObjectCount = zero;
	d3_SineTableReady = zero;
	LightingUpdateCount = zero;
	return zero;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00450a30 */
/* ADDRESS: GOLDDETL 0x00446650 */
void d3_InitLightBuffers(int nlist, int nactive)
{
	int i;

	d3_SceneRenderLock = 0;
	for (i = 0; i < 0x400; i++) {
		d3_FloorLightFalloffTable[i] = 1.0f - (float) acos(i * 0.0009765625f) * 0.63661975f;
	}
	d3_MaxActiveLights = nactive;
	d3_LightBufferResetSlot = 0;
	d3_ActiveLights = m_alloc(nactive * 12, "d3l:ActiveLights");
	d3_MaxLightListCount = nlist;
	d3_LightSortCount = 0;
	d3_LightSortList = m_alloc(nlist * 12, "d3l:LightList");
}

/* ADDRESS: GOLDDETL 0x004466f0 */
void d3_ResetLightBuffers(void)
{
	d3_LightSortCount = 0;
	d3_MaxLightListCount = 0;
	m_FreeTracked((*(int*) &d3_LightSortList));
	(*(int*) &d3_LightSortList) = 0;
	d3_LightBufferResetSlot = 0;
	d3_MaxActiveLights = 0;
	m_FreeTracked((*(int*) &d3_ActiveLights));
	(*(int*) &d3_ActiveLights) = 0;
	d3_SceneRenderLock = 0;
}

/* ADDRESS: GOLDTL 0x00450b20 */
/* ADDRESS: GOLDDETL 0x00446740 */
void d3_SetScaledMaterial(float scale, float* v, unsigned int color, char tint)
{
	Material m;

	m.diffuse[0] = d3_DefaultMaterialDiffuseR;
	m.diffuse[1] = d3_DefaultMaterialDiffuseG;
	m.diffuse[2] = d3_DefaultMaterialDiffuseB;
	m.diffuse[3] = scale;
	m.ambient[0] = scale * v[0] * (1.0f / 255.0f);
	m.ambient[1] = scale * v[1] * (1.0f / 255.0f);
	m.ambient[2] = scale * v[2] * (1.0f / 255.0f);
	if (tint) {
		m.diffuse[0] *= scale;
		m.diffuse[1] *= scale;
		m.diffuse[2] *= scale;
	}
	m.ambient[3] = 1.0f;
	m.emissive[0] = (float) ((color >> 16) & 0xff) * scale * (1.0f / 255.0f);
	m.emissive[1] = (float) ((color >> 8) & 0xff) * scale * (1.0f / 255.0f);
	m.emissive[2] = (float) (color & 0xff) * scale * (1.0f / 255.0f);
	m.emissive[3] = 0.0f;
	m.specular[3] = 0.0f;
	m.specular[2] = 0.0f;
	m.specular[1] = 0.0f;
	m.specular[0] = 0.0f;
	m.power = 0.0f;
	((Material450b20Fn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->before_render_state[4])(
		(d3_Direct3DDevice8),
		&m
	);
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00450c70 */
void d3_DisableAllLights(void)
{
	int i;

	for (i = 0; i < d3_MaxActiveLights; i++) {
		((Fn3) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			 ->vtbl->before_render_state[8])(((void**) d3_Direct3DDevice8), i, 0);
		*(int*) (((char*) d3_ActiveLights) + i * 0xc + 4) = 0;
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00446890 */
void d3_CollectSceneLights(int ctx, unsigned char mask)
{
	int i;

	for (i = 0; i < d3_MaxActiveLights; i++) {
		((D3_LIGHT_SLOT*) d3_ActiveLights)[i].used = 0;
	}
	d3_LightBufferResetSlot = 0;
	(*(int*) &d3_CulledObjectListHead) = 0;
	(*(int*) &d3_VisibleObjectListHead) = 0;
	(*(int*) &d3_SceneLightListHead) = 0;
	(*(int*) &d3_DirectionalLightList) = 0;
	(*(int*) &d3_ShadowLightListHead) = 0;
	d3_ShadowLightCount = 0;
	d3_PointLightCount = 0;
	d3_DirLightCount = 0;
	d3_VisitSceneObjects(d3_ActiveScene, 0, (mask << 4) | 0x4e, d3_ClassifySceneLightNode, ctx);
}

/* ADDRESS: GOLDTL 0x00450d40 */
/* ADDRESS: GOLDDETL 0x00446920 */
char d3_ClassifySceneLightNode(char* node, char* cam)
{
	if (*(int*) (node + 0x218) == 4) {
		if (!(d3_UpdateSceneObjectLodAndBounds(node) & 0x40)) {
			*(char**) (node + 0x1f0) = d3_VisibleObjectListHead;
			d3_VisibleObjectListHead = node;
			return 1;
		}
		*(char**) (node + 0x1f0) = d3_CulledObjectListHead;
		d3_CulledObjectListHead = node;
		return 1;
	}
	if (*(int*) (node + 0x218) == 8) {
		if ((node[0x215] & 1) && *(float*) (node + 0x94) > 0.0f && d3_ShadowLightCount < 4) {
			*(char**) (node + 0x1f0) = d3_ShadowLightListHead;
			d3_ShadowLightListHead = node;
			d3_ShadowLightCount++;
		}
		return 1;
	}
	if (*(int*) (node + 0x218) == 7) {
		if (*(float*) (node + 0x94) > 0.0f && !(node[0x215] & 4)) {
			d3_TransformDirectionToRef(node, cam, d3_UnitAxisVectors, node + 0x1d8);
			*(char**) (node + 0x1f0) = d3_DirectionalLightList;
			d3_DirectionalLightList = node;
			d3_DirLightCount++;
		}
		return 1;
	}
	if (*(float*) (node + 0x94) > 0.0f) {
		d3_TransformPointToRef(node, cam, node + 0x4c, node + 0x1d8);
		*(char**) (node + 0x1f0) = d3_SceneLightListHead;
		d3_SceneLightListHead = node;
		d3_PointLightCount++;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00450e90 */
/* ADDRESS: GOLDDETL 0x00446a70 */
void d3_SelectActiveObjectLights(float radius, float scale, char* probes, float* dirMat, float* posMat)
{
	D3_SCENE_LIGHT_NODE* light;
	D3_LIGHT_PROBE_VEC* probe;
	float acc;
	float dist;
	float dx;
	float dy;
	float dz;
	float v;
	int sign;
	int i;
	int n;

	sign = (scale < 0.0f) ? (int) 0x80000000 : 0;
	if (!(scale > -scale)) {
		scale = -scale;
	}
	if (!d3_DynamicLightSortEnabled) {
		return;
	}
	d3_LightSortCount = 0;
	for (light = ((void*) d3_DirectionalLightList); light != 0 && d3_LightSortCount < d3_MaxLightListCount;
		 light = light->next) {
		((D3_LIGHT_SORT_ENTRY*) d3_LightSortList)[d3_LightSortCount].e = (char*) light;
		((D3_LIGHT_SORT_ENTRY*) d3_LightSortList)[d3_LightSortCount].value =
			d3_DirLightPowerScale * light->power * scale + 3.402823466e+38F;
		((D3_LIGHT_SORT_ENTRY*) d3_LightSortList)[d3_LightSortCount].pad = 0;
		d3_LightSortCount++;
	}
	probe = (D3_LIGHT_PROBE_VEC*) probes;
	for (light = ((void*) d3_SceneLightListHead); light != 0 && d3_LightSortCount < d3_MaxLightListCount;
		 light = light->next) {
		acc = 0.0f;
		for (i = 0; i < 9; i++) {
			dx = probe[i].x - light->x;
			dy = probe[i].y - light->y;
			dz = probe[i].z - light->z;
			dist = sqrt(dx * dx + dy * dy + dz * dz);
			if (i == 8) {
				dist -= 0.5f * radius;
			}
			if (1.0f > dist) {
				dist = 1.0f;
			}
			if (dist <= light->range) {
				v = 1.0f / (dist * light->atten);
				v = v * light->power;
				v = v * d3_PointLightPowerScale;
				v = v * scale;
				v = v * (light->b + light->g + light->r);
				acc += v * 0.0013071895809844136f;
			}
		}
		if (acc > 0.0f) {
			((D3_LIGHT_SORT_ENTRY*) d3_LightSortList)[d3_LightSortCount].e = (char*) light;
			((D3_LIGHT_SORT_ENTRY*) d3_LightSortList)[d3_LightSortCount].value = acc;
			((D3_LIGHT_SORT_ENTRY*) d3_LightSortList)[d3_LightSortCount].pad = 0;
			d3_LightSortCount++;
		}
	}
	qsort(
		(D3_LIGHT_SORT_ENTRY*) d3_LightSortList,
		d3_LightSortCount,
		0xc,
		(int (*)(const void*, const void*)) d3_CompareLightWeightDesc
	);
	if (d3_LightSortCount < d3_MaxActiveLights) {
		n = d3_LightSortCount;
	}
	else {
		n = d3_MaxActiveLights;
	}
	for (i = n; i < d3_MaxActiveLights; i++) {
		((D3D8_ENABLE_LIGHT_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			 ->vtbl->before_render_state[8])(d3_Direct3DDevice8, i, 0);
	}
	for (i = 0; i < n; i++) {
		d3_SetupD3DLight(sign + i, ((D3_LIGHT_SORT_ENTRY*) d3_LightSortList)[i].e, scale, dirMat, posMat);
		((D3D8_ENABLE_LIGHT_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			 ->vtbl->before_render_state[8])(d3_Direct3DDevice8, i, 1);
	}
}

/* ADDRESS: GOLDTL 0x00451120 */
/* ADDRESS: GOLDDETL 0x00446d00 */
int d3_CompareLightWeightDesc(float* lhs, float* rhs)
{
	if (*rhs > *lhs) {
		return 1;
	}
	if (*lhs > *rhs) {
		return -1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00451150 */
/* ADDRESS: GOLDDETL 0x00446d30 */
char d3_SetupD3DLight(int index, char* e, float scale, float* m4, float* m7)
{
	D3_D3DLIGHT8 light;
	float power;

	light.Ambient.b = 0.0f;
	light.Ambient.g = 0.0f;
	light.Ambient.r = 0.0f;
	light.Ambient.a = 1.0f;
	if (((D3_OBJECT_VIEW_TL*) e)->flags2.s32 == 7) {
		light.Type = 3;
		light.Direction.x = ((D3_OBJECT_VIEW_TL*) e)->lightVectorX;
		light.Direction.y = ((D3_OBJECT_VIEW_TL*) e)->lightVectorY;
		light.Direction.z = ((D3_OBJECT_VIEW_TL*) e)->lightVectorZ;
		if (m7 != 0) {
			D3DXVec3TransformNormal(&light.Direction, &light.Direction, m7);
		}
		light.Range = sqrt(3.4028234663852886e38);
		power = d3_DirLightPowerScale * ((D3_OBJECT_VIEW_TL*) e)->lightIntensity.f32 * scale;
		if (index & 0x80000000) {
			light.Ambient.r = (power * ((D3_OBJECT_VIEW_TL*) e)->lightColorRed.f32) * 0.6f;
			light.Ambient.g = (power * ((D3_OBJECT_VIEW_TL*) e)->lightColorGreen.f32) * 0.6f;
			light.Ambient.b = (power * ((D3_OBJECT_VIEW_TL*) e)->lightColorBlue.f32) * 0.6f;
			power *= 0.4f;
		}
	}
	else {
		light.Type = 1;
		light.Position.x = ((D3_OBJECT_VIEW_TL*) e)->lightVectorX;
		light.Position.y = ((D3_OBJECT_VIEW_TL*) e)->lightVectorY;
		light.Position.z = ((D3_OBJECT_VIEW_TL*) e)->lightVectorZ;
		if (m4 != 0) {
			D3DXVec3TransformCoord(&light.Position, &light.Position, m4);
		}
		light.Range = ((D3_OBJECT_VIEW_TL*) e)->lightRange.f32;
		if (((D3_OBJECT_VIEW_TL*) e)->f_1e8.vp != 0) {
			power = *(float*) (((D3_OBJECT_VIEW_TL*) e)->f_1e8.p + 0x1a0) *
					((D3_OBJECT_VIEW_TL*) e)->lightIntensity.f32 * d3_PointLightPowerScale;
		}
		else {
			power = d3_PointLightPowerScale * ((D3_OBJECT_VIEW_TL*) e)->lightIntensity.f32;
		}
		power *= scale;
		light.Attenuation0 = d3_LightAtten0Scale * ((D3_OBJECT_VIEW_TL*) e)->lightAttenuationScale.f32 + 1.1920929e-7f +
							 d3_LightAtten0Base;
		light.Attenuation1 = d3_LightAtten1Scale * ((D3_OBJECT_VIEW_TL*) e)->lightAttenuationScale.f32 +
							 d3_LightAtten1Base + 1.1920929e-7f;
		light.Attenuation2 = d3_LightAtten2Scale * ((D3_OBJECT_VIEW_TL*) e)->lightAttenuationScale.f32 +
							 d3_LightAtten2Base + 1.1920929e-7f;
	}
	light.Diffuse.r = power * ((D3_OBJECT_VIEW_TL*) e)->lightColorRed.f32;
	light.Diffuse.g = power * ((D3_OBJECT_VIEW_TL*) e)->lightColorGreen.f32;
	light.Diffuse.b = power * ((D3_OBJECT_VIEW_TL*) e)->lightColorBlue.f32;
	light.Diffuse.a = 1.0f;
	((D3D8_SET_LIGHT_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		 ->vtbl->before_render_state[6])((d3_Direct3DDevice8), index & 0x7fffffff, &light);
	return 1;
}

#endif
