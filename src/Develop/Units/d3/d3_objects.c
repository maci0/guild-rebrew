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
#include "Develop/DieGildeAddOn/auxillary/bk_box.h"
/* clang-format on */

int d3_ActiveScene = (int) ((char (*)[992])(&d3_SceneCtxData.d3_Universes));
float d3_ViewportZFar;
float d3_ViewportCenterY;

/* Flag bits, fill mode and, in Gold, the largest mip filter (D3D_RENDER_OPTIONS). */
#ifdef REBREW_GOLD
int d3_DefaultRenderStateFlags[3] = {350, 3, 2};
enum {
	OBJECT_NEXT = 0x1f0,
	OBJECT_PREVIOUS = 0x1f4,
	OBJECT_PARENT = 0x1f8,
	OBJECT_CHILD = 0x1fc,
	OBJECT_SCENE = 0x208,
	OBJECT_LIST_FLAGS = 0x210,
	OBJECT_CACHE_FLAG_OFF = 0x212,
	OBJECT_CACHE_FLAG = 0x80,
	OBJECT_CACHE_FLAG2_OFF = 0x213,
	OBJECT_CACHE_FLAG2 = 0x01,
	PART_MESH = 0x10,
	PART_TEXTURES = 0x14,
	PART_MATERIAL = 0x18,
	PART_ANIMS = 0x84,
	PART_ALPHA = 0x190,
	MESH_TEXTURE_COUNT = 0x1e0,
	MESH_RELEASE = 0x1e8,
	CLONE_EXT_A = 0x954,
	CLONE_EXT_B = 0x958,
	CLONE_EXT_PARTS = 0x96c,
	CLONE_EXT_MODEL = 0x104,
	CLONE_FLAG1_MASK = 0x9f,
	D3_COLOR_OBJ_STRIDE = 0x198,
	SCENE_CONTEXT_SIZE = 0x3e0
};
#else
int d3_DefaultRenderStateFlags[2] = {7, 3};
enum {
	OBJECT_NEXT = 0x1f4,
	OBJECT_PREVIOUS = 0x1f8,
	OBJECT_PARENT = 0x1fc,
	OBJECT_CHILD = 0x200,
	OBJECT_SCENE = 0x20c,
	OBJECT_LIST_FLAGS = 0x214,
	OBJECT_CACHE_FLAG_OFF = 0x216,
	OBJECT_CACHE_FLAG = 0x20,
	OBJECT_CACHE_FLAG2_OFF = 0x216,
	OBJECT_CACHE_FLAG2 = 0x40,
	PART_MESH = 0x318,
	PART_TEXTURES = 0x31c,
	PART_MATERIAL = 0x320,
	PART_ANIMS = 0x390,
	PART_ALPHA = 0x49c,
	MESH_TEXTURE_COUNT = 0x1e4,
	MESH_RELEASE = 0x1ec,
	CLONE_EXT_A = 0x15f4,
	CLONE_EXT_B = 0x15f8,
	CLONE_EXT_PARTS = 0x163c,
	CLONE_EXT_MODEL = 0x40c,
	CLONE_FLAG1_MASK = 0xef,
	D3_COLOR_OBJ_STRIDE = 0x4a4,
	SCENE_CONTEXT_SIZE = 0x3dc
};
#endif

int d3_SceneFogMode = 4;
int d3_SceneFogFlags = 15;
char d3_EditorModeEnabled = 0;
int d3_CurrentTick = 0;
/* 4 bytes no function names in any client; type and name are unknown. */
int d3_ObjectsUnused1 = 0;
int d3_CurrentContextIndex = 0;
#if defined(REBREW_GOLD)
char* d3_ActiveCamera;
void* g_633448 = 0;
void* d3_MirrorObject = 0;
unsigned char d3_HardwareRendering = 0;
unsigned char d3_FloorNoise[256][256];
#else
char* d3_ActiveCamera = 0;
#endif
char d3_Initialized = 0;
#if !defined(REBREW_GOLD)
unsigned char d3_NoTextures = 0;
#endif
unsigned int d3_ClipOutputCount = 0;
unsigned int d3_ClipInputCount = 0;
char d3_HardwareAvailable = 0;
unsigned char d3_TexturingDisabled = 0;
int d3_ClippedTriangleCount = 0;
int d3_LastRenderedFaceCount = 0;
int d3_LastFrameFaceCount = 0;
#if defined(REBREW_GOLD)
int d3_LastFrameShadowFaceCount = 0;
#else
int d3_AuxiliaryFrameStat = 0;
int d3_LastSceneAuxStat = 0;
int d3_LastSceneStat = 0;
#endif
int d3_LastFramePolyCount = 0;
#if defined(REBREW_GOLD)
int d3_LastFrameTextureBytes = 0;
int d3_LastFrameVertexCount = 0;
int d3_LastFrameVisibleVertexCount = 0;
#else
int d3_LastRenderedVertexCount = 0;
#endif
unsigned int d3_SceneFrameRate = 0;
unsigned int d3_SceneShortFrameRate = 0;
#if defined(REBREW_GOLD)
extern int d3_FrameUpdatedObjectCount;
int d3_FrameTestedObjectCount = 0;
int d3_FrameVisibleObjectCount = 0;
#else
int d3_FrameUpdatedObjectCount = 0;
int d3_RenderedRootObjectCount = 0;
#endif
int d3_UniverseStateFlags = 0;
int d3_FogColor = 0;
char d3_FogEnabled = 0;
char d3_FloorFogClampEnabled = 0;
#if !defined(REBREW_GOLD)
void* d3_RenderNodePool = 0;
void* d3_AlphaRenderListHead = 0;
#endif
unsigned int d3_SceneLastFrameTick = 0;
unsigned int d3_SceneFrameCount = 0;
unsigned int d3_SceneLastShortTick = 0;
unsigned int d3_SceneShortFrameCount = 0;

/* --- d3_RenderSortedTrianglesHW.c --- */
#if defined(REBREW_GOLD)
void d3d_BeginScene(unsigned char fog, int color, unsigned char light);
int d3d_GetVertexBufferStorage(void** out_ptr, int* out_count);
void d3d_DrawTriangleList(int a, int b, unsigned int c);
void d3d_SetBlendAndAlphaState(unsigned char blend, unsigned char additive, unsigned char test);

/* D3DTLVERTEX, SIZE 0x20 */
typedef struct D3_SCREEN_VERTEX {
	float x;
	float y;
	float depth;
	float reciprocal_w;
	int color;
	int specular;
	float u;
	float v;
} D3_SCREEN_VERTEX;

typedef int(__stdcall* D3D_SET_TEXTURE)(void*, unsigned int, void*);

extern int d3_FrameTextureBytes;
static float d3_DepthScale;
extern float d3_TriangleDepthOffset;
extern float d3_TriangleOffsetU;
extern float d3_TriangleOffsetV;

/* Writes one screen vertex with the texture coordinates at uv. Clobbers eax, edx, esi and edi. Asm because the original
 * is (docs/handwritten-asm.md). */
__inline static void d3_EmitVertex(D3_SCREEN_VERTEX* out, D3_QUEUE_VERTEX* vertex, float* uv)
{
#ifdef NOASM
	out->x = vertex->screen_x;
	out->y = vertex->screen_y;
	*(int*) &out->reciprocal_w = vertex->reciprocal_w;
	out->color = vertex->color;
	out->specular = vertex->status.specular;
	out->depth = (vertex->z + d3_TriangleDepthOffset) * d3_DepthScale;
	out->u = uv[0] + d3_TriangleOffsetU;
	out->v = uv[1] + d3_TriangleOffsetV;
#else
	/* clang-format off */
	__asm {
		mov edi, out
		mov esi, vertex
		mov edx, uv
		mov eax, [esi+16]    ; screen x and y
		mov [edi], eax
		mov eax, [esi+20]
		mov [edi+4], eax
		mov eax, [esi+28]    ; 1 / w
		mov [edi+12], eax
		mov eax, [esi+64]    ; color
		mov [edi+16], eax
		mov eax, [esi+76]    ; specular
		mov [edi+20], eax
		fld dword ptr [esi+8]
		fadd d3_TriangleDepthOffset
		fmul d3_DepthScale
		fstp dword ptr [edi+8]
		fld dword ptr [edx]
		fadd d3_TriangleOffsetU
		fstp dword ptr [edi+24]
		fld dword ptr [edx+4]
		fadd d3_TriangleOffsetV
		fstp dword ptr [edi+28]
	}
	/* clang-format on */
#endif
}

#endif

/* --- d3_each.c --- */

/* ADDRESS: GOLD 0x00438c30 */
/* ADDRESS: GOLDTL 0x00437890 */
/* ADDRESS: GOLDDETL 0x00430ae0 */
/* ADDRESS: GOLDDE 0x00438c30 */
char* d3_GetNextSceneNode(char* node)
{
	int mode;

	mode = *(int*) (node + OBJECT_PARENT);
	node = *(char**) (node + OBJECT_NEXT);
	if (mode == 0) {
		while (node != 0 && (node[OBJECT_LIST_FLAGS] & 1) == 0) {
			node = *(char**) (node + OBJECT_NEXT);
		}
	}
	return node;
}

/* ADDRESS: GOLD 0x00438c60 */
/* ADDRESS: GOLDTL 0x004378c0 */
/* ADDRESS: GOLDDETL 0x00430b10 */
/* ADDRESS: GOLDDE 0x00438c60 */
char d3_MatchObjectTypeMask(int which, unsigned int flags)
{
	switch (which) {
	case 0:
		return (flags & 0x20) == 0x20;
	case d3_OBJECT_CAMERA:
		return (flags & 1) == 1;
	case d3_OBJECT_MODEL:
		return (flags & 0x40) == 0x40;
	case d3_OBJECT_HIDDEN:
		return (flags & 0x80) == 0x80;
	case 2:
		return (flags & 0x100) == 0x100;
	case 5:
		return (flags & 2) == 2;
	case 6:
		return (flags & 4) == 4;
	case 7:
		return (flags & 8) == 8;
	case 8:
		return (flags & 0x10) == 0x10;
	}
	return 0;
}

/* Walks a scene subtree and calls cb(node, ctx) for every node whose type
 * matches the flags; stops and returns 0 when cb returns 0. */
/* ADDRESS: GOLD 0x00438d40 */
/* ADDRESS: GOLDTL 0x004379a0 */
/* ADDRESS: GOLDDETL 0x00430bf0 */
/* ADDRESS: GOLDDE 0x00438d40 */
char(d3_VisitSceneObjects)(char* scene, char* node, unsigned int flags, char (*cb)(char*, void*), void* ctx)
{
	char* n;
	char ok;

	if (flags == 0) {
		return 0;
	}
	if (node != 0) {
		do {
			ok = 1;
			if (d3_MatchObjectTypeMask(*(int*) (node + 0x218), flags)) {
				ok = cb(node, ctx);
				if (!ok) {
					return 0;
				}
			}
			if (*(char**) (node + OBJECT_CHILD) != 0 && (ok & 0x80) == 0) {
				ok = d3_VisitSceneObjects(scene, *(char**) (node + OBJECT_CHILD), flags & ~0x200, cb, ctx);
			}
			if (!ok) {
				return 0;
			}
			if (flags & 0x200) {
				break;
			}
			node = *(char**) (node + OBJECT_NEXT);
			if (node == 0) {
				break;
			}
		} while (!(node[OBJECT_LIST_FLAGS] & 1));
	}
	else {
		if (scene == (char*) d3_ActiveScene) {
			*(int*) (scene + 0x80) =
				*(int*) &(*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4));
			*(int*) (scene + 0x84) = *(int*) &(*(char**) ((char*) d3_RootData.d3_SceneRootSentinel + 0x1f8));
			*(int*) (scene + 0xa4) = *(int*) &d3_SceneRenderListHeadSentinel.next;
			*(int*) (scene + 0xa8) =
				*(int*) &(*(char**) ((char*) d3_particle_Storage.d3_SceneRenderListTailSentinel + 0x318));
		}
		for (n = *(char**) (scene + 0x80); n != 0 && n != d3_RootData.d3_SceneRootSentinel;
			 n = *(char**) (n + OBJECT_NEXT)) {
			if (!d3_VisitSceneObjects(scene, n, flags, cb, ctx)) {
				return 0;
			}
		}
	}
	return 1;
}

/* Walks a scene subtree and calls cb for every node whose type matches the
 * flags; flag 0x200 limits the walk to the given node. */
/* ADDRESS: GOLDTL 0x00437ac0 */
/* ADDRESS: GOLDDETL 0x00430d10 */
/* ADDRESS: GOLD 0x00438e60 */
/* ADDRESS: GOLDDE 0x00438e60 */
char d3_TraverseSceneObjects(char* scene, char* node, unsigned int flags, void (*cb)(char*))
{
	char* n;

	if (flags == 0) {
		return 0;
	}
	if (node != 0) {
		do {
			if (d3_MatchObjectTypeMask(*(int*) (node + 0x218), flags)) {
				cb(node);
			}
			if (*(char**) (node + OBJECT_CHILD) != 0) {
				d3_TraverseSceneObjects(scene, *(char**) (node + OBJECT_CHILD), flags & ~0x200, cb);
			}
			if (flags & 0x200) {
				break;
			}
			node = *(char**) (node + OBJECT_NEXT);
			if (node == 0) {
				break;
			}
		} while (!(node[OBJECT_LIST_FLAGS] & 1));
	}
	else {
		if (scene == ((char*) d3_ActiveScene)) {
			*(int*) (scene + 0x80) =
				(*(int*) &(*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4)));
			*(int*) (scene + 0x84) = (*(int*) &(*(char**) ((char*) d3_RootData.d3_SceneRootSentinel + 0x1f8)));
			*(int*) (scene + 0xa4) = (*(int*) &d3_SceneRenderListHeadSentinel.next);
			*(int*) (scene + 0xa8) =
				(*(int*) &(*(char**) ((char*) d3_particle_Storage.d3_SceneRenderListTailSentinel + 0x318)));
		}
		for (n = *(char**) (scene + 0x80); n != 0 && n != d3_RootData.d3_SceneRootSentinel;
			 n = *(char**) (n + OBJECT_NEXT)) {
			d3_TraverseSceneObjects(scene, n, flags, cb);
		}
	}
	return 1;
}

/* --- d3_ProjectObjectVertices.c --- */
#ifdef REBREW_GOLD
extern char d3_FogEnabled;
extern unsigned char d3_HardwareRendering;
#if defined(REBREW_GOLD)
volatile float d3_FogVertexDistSquared;
D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
extern char d3_MirrorClipContext[];
void* d3_PolyList1;
void* d3_PolyList2;
#else
extern volatile float d3_FogVertexDistSquared;
extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
extern char d3_MirrorClipContext[];
extern void* d3_PolyList1;
extern void* d3_PolyList2;
#endif
extern char d3_HardwareAvailable;
extern void* g_633448;

/* ADDRESS: GOLD 0x00438f60 */
/* ADDRESS: GOLDDE 0x00438f60 */
void d3_ProjectObjectVertices(char* object)
{
	char* mesh;
	char* vertex;
	char* face;
	char* b;
	char* c;
	unsigned int count;
	unsigned int i;
	unsigned int color;
	unsigned char flags;
	double inverse;
	double fog;

	mesh = *(char**) (object + 0x1cc);
	count = *(unsigned int*) (mesh + 8);
	if (d3_HardwareRendering) {
		if (d3_FogEnabled) {
			vertex = *(char**) mesh;
			for (i = count; i > 0; --i, vertex += 0x50) {
				if ((vertex[0x4c] & 0x80) == 0) {
					continue;
				}
				inverse = 1.0f / *(float*) (vertex + 8);
				*(float*) (vertex + 0x10) = d3_FrameDepthBuffers.d3_ProjectionDist * *(float*) vertex * inverse +
											d3_SceneCtxData.d3_ViewportCenterX;
				*(float*) (vertex + 0x14) =
					*(volatile float*) &d3_ScanHeadStorage.d3_ProjectionScaleY * *(float*) (vertex + 4) * inverse +
					d3_ViewportCenterY;
				*(int*) (vertex + 0x40) = *(int*) (vertex + 0x44);
				*(float*) (vertex + 0x1c) = inverse;
				fog = *(float*) (vertex + 8);
				d3_FogVertexDistSquared =
					*(float*) (vertex + 4) * *(float*) (vertex + 4) + *(float*) vertex * *(float*) vertex + fog * fog;
				if (d3_FogVertexDistSquared > d3_FrameDepthBuffers.d3_FogStartSquared) {
					fog = (sqrt(d3_FogVertexDistSquared) - D3_FOG_START) * *(float*) &d3_ScanHeadStorage.d3_FogInvRange;
					if (255.0 < fog) {
						fog = 255.0;
					}
					fog = 255.0 - fog;
				}
				else {
					fog = 255.0;
				}
				*(unsigned char*) (vertex + 0x4f) = (int) fog;
			}
		}
		else {
			vertex = *(char**) mesh;
			for (i = count; i > 0; --i, vertex += 0x50) {
				if ((vertex[0x4c] & 0x80) == 0) {
					continue;
				}
				inverse = 1.0f / *(float*) (vertex + 8);
				*(float*) (vertex + 0x10) = d3_FrameDepthBuffers.d3_ProjectionDist * *(float*) vertex * inverse +
											d3_SceneCtxData.d3_ViewportCenterX;
				*(float*) (vertex + 0x14) =
					*(volatile float*) &d3_ScanHeadStorage.d3_ProjectionScaleY * *(float*) (vertex + 4) * inverse +
					d3_ViewportCenterY;
				*(int*) (vertex + 0x40) = *(int*) (vertex + 0x44);
				*(float*) (vertex + 0x1c) = inverse;
			}
		}
		if (*(int*) (object + 0x218) >= 5) {
			if (*(int*) (object + 0x218) == 8) {
				color = 0x1f1fff;
			}
			else {
				color = ((unsigned int) (unsigned char) (int) *(float*) (object + 0x5c) << 16) |
						((unsigned int) (unsigned char) (int) *(float*) (object + 0x60) << 8) |
						(unsigned char) (int) *(float*) (object + 0x64);
			}
			mesh = *(char**) (object + 0x1cc);
			vertex = *(char**) mesh;
			for (; count > 0; --count, vertex += 0x50) {
				*(unsigned int*) (vertex + 0x40) = color;
			}
		}
	}
	else {
		vertex = *(char**) mesh;
		for (i = count; i > 0; --i, vertex += 0x50) {
			if ((vertex[0x4c] & 0x80) == 0) {
				continue;
			}
			inverse = 1.0f / *(float*) (vertex + 8);
			vertex[0x42] = (unsigned char) vertex[0x46] >> 2;
			*(float*) (vertex + 0x10) = d3_FrameDepthBuffers.d3_ProjectionDist * *(float*) vertex * inverse +
										d3_SceneCtxData.d3_ViewportCenterX;
			*(float*) (vertex + 0x14) =
				*(volatile float*) &d3_ScanHeadStorage.d3_ProjectionScaleY * *(float*) (vertex + 4) * inverse +
				d3_ViewportCenterY;
			*(float*) (vertex + 0x1c) = inverse;
		}
	}
	mesh = *(char**) (object + 0x1cc);
	i = *(unsigned int*) (mesh + 0xc);
	face = *(char**) (mesh + 4);
	for (; i > 0; --i, face += 0x28) {
		flags = face[0x24];
		if (flags & 0x80) {
			vertex = *(char**) face;
			b = *(char**) (face + 4);
			c = *(char**) (face + 8);
			if (flags & 0x10) {
				flags |= 0x40;
			}
			else {
				if (!((*(float*) (vertex + 0x14) - *(float*) (c + 0x14)) *
						  (*(float*) (vertex + 0x10) - *(float*) (b + 0x10)) <
					  (*(float*) (vertex + 0x10) - *(float*) (c + 0x10)) *
						  (*(float*) (vertex + 0x14) - *(float*) (b + 0x14))) ||
					(face[0x26] & 4)) {
					continue;
				}
				flags &= 0x7f;
			}
			face[0x24] = flags;
		}
	}
}
#endif

/* --- d3_view_frustum.c --- */
#ifdef REBREW_GOLD

/* ADDRESS: GOLD 0x004391d0 */
/* ADDRESS: GOLDDE 0x004391d0 */
void d3_UpdateViewFrustum(void)
{
	typedef struct FrustumPlaneSet {
		int count;
		char flag;
		char pad05[3];
		float planes[6][4];
	} FrustumPlaneSet;
	double angle_x;
	double angle_y;
	double D3C_27_s;
	double c;
	float fc;
	float a[3];
	float m[16];
	unsigned int mask;
	unsigned int bits;
	int count;
	int n;
	FrustumPlaneSet* entry;

	angle_x = atan2((d3_SceneCtxData.d3_ViewportHalfWidth), (d3_FrameDepthBuffers.d3_ProjectionDist));
	(D3_FRUSTUM_HALF_FOV_X) = angle_x;
	D3C_27_s = sin(angle_x);
	c = cos(angle_x);
	fc = c;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[0] = fc;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[1] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[2] = D3C_27_s;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[3] = (-2e-6f);
	fc = -c;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[4] = fc;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[5] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[6] = D3C_27_s;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[7] = 2e-6f;
	angle_y = atan2((d3_SceneCtxData.d3_ViewportHalfHeight), -(d3_ScanHeadStorage.d3_ProjectionScaleY));
	(D3_FRUSTUM_HALF_FOV_Y) = angle_y;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[8] = 0.0f;
	D3C_27_s = sin(angle_y);
	c = cos(angle_y);
	fc = c;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[9] = fc;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[10] = D3C_27_s;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[11] = 2e-6f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[12] = 0.0f;
	fc = -c;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[13] = fc;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[14] = D3C_27_s;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[15] = (-2e-6f);
	a[0] = -angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_ScanHeadStorage.d3_FrustumCornerRays[0] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_ScanHeadStorage.d3_FrustumCornerRays[1] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_ScanHeadStorage.d3_FrustumCornerRays[2] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = -angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_ScanHeadStorage.d3_FrustumCornerRays[4] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_ScanHeadStorage.d3_FrustumCornerRays[5] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_ScanHeadStorage.d3_FrustumCornerRays[6] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_ScanHeadStorage.d3_FrustumCornerRays[8] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_ScanHeadStorage.d3_FrustumCornerRays[9] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_ScanHeadStorage.d3_FrustumCornerRays[10] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_ScanHeadStorage.d3_FrustumCornerRays[12] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_ScanHeadStorage.d3_FrustumCornerRays[13] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_ScanHeadStorage.d3_FrustumCornerRays[14] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	d3_ScanHeadStorage.d3_FrustumCornerRays[16] = 0.0f;
	d3_ScanHeadStorage.d3_FrustumCornerRays[17] = 0.0f;
	d3_ScanHeadStorage.d3_FrustumCornerRays[18] = 1.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[16] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[17] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[18] = 1.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[19] = (d3_SceneCtxData.d3_ViewportZNear);
	fc = -d3_ViewportZFar;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[20] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[21] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[22] = -1.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[23] = fc;

	for (mask = 0; mask < 64; ++mask) {
		entry = (FrustumPlaneSet*) &d3_FrustumPlaneSets[mask];
		count = 0;
		for (bits = mask; bits > 0; bits >>= 1) {
			if (bits & 1) {
				++count;
			}
		}
		entry->count = count;
		entry->flag = 0;
		n = 0;
		if (mask & 1) {
			entry->planes[n][0] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[0];
			entry->planes[n][1] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[1];
			entry->planes[n][2] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[2];
			entry->planes[n][3] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[3];
			++n;
		}
		if (mask & 2) {
			entry->planes[n][0] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[4];
			entry->planes[n][1] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[5];
			entry->planes[n][2] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[6];
			entry->planes[n][3] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[7];
			++n;
		}
		if (mask & 4) {
			entry->planes[n][0] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[8];
			entry->planes[n][1] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[9];
			entry->planes[n][2] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[10];
			entry->planes[n][3] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[11];
			++n;
		}
		if (mask & 8) {
			entry->planes[n][0] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[12];
			entry->planes[n][1] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[13];
			entry->planes[n][2] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[14];
			entry->planes[n][3] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[15];
			++n;
		}
		if (mask & 16) {
			entry->planes[n][0] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[16];
			entry->planes[n][1] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[17];
			entry->planes[n][2] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[18];
			entry->planes[n][3] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[19];
			++n;
		}
		if (mask & 32) {
			entry->planes[n][0] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[20];
			entry->planes[n][1] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[21];
			entry->planes[n][2] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[22];
			entry->planes[n][3] = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[23];
			++n;
		}
	}
}

/* ADDRESS: GOLD 0x00439650 */
/* ADDRESS: GOLDDE 0x00439650 */
unsigned char d3_TestBoxAgainstFrustum(float* p, float* pmin, float* pmax)
{
	union {
		unsigned char b;
		struct {
			unsigned char b0 : 1;
			unsigned char b1 : 1;
			unsigned char b2 : 1;
			unsigned char b3 : 1;
			unsigned char b4 : 1;
			unsigned char b5 : 1;
			unsigned char b6 : 1;
			unsigned char b7 : 1;
		} D3C_27_s;
	} f;
	union {
		unsigned char b;
		struct {
			unsigned char b0 : 1;
			unsigned char b1 : 1;
			unsigned char b2 : 1;
			unsigned char b3 : 1;
			unsigned char b4 : 1;
			unsigned char b5 : 1;
			unsigned char b6 : 1;
			unsigned char b7 : 1;
		} D3C_27_s;
	} common;
	union {
		unsigned char b;
		struct {
			unsigned char b0 : 1;
			unsigned char b1 : 1;
			unsigned char b2 : 1;
			unsigned char b3 : 1;
			unsigned char b4 : 1;
			unsigned char b5 : 1;
			unsigned char b6 : 1;
			unsigned char b7 : 1;
		} D3C_27_s;
	} flags;
	float lo;
	float hi;
	int i;
	float* q;

	flags.b = 0;
	common.b = 0x3f;
	q = p + 2;
	for (i = 8; i != 0; --i) {
		f.b = (q[0] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[2] +
				   q[-2] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[0] +
				   q[-1] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[1] <
			   ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[3]) &
			  1;
		f.D3C_27_s.b1 = q[0] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[6] +
							q[-2] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[4] +
							q[-1] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[5] <
						((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[7];
		f.D3C_27_s.b2 = q[0] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[10] +
							q[-2] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[8] +
							q[-1] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[9] <
						((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[11];
		f.D3C_27_s.b3 = q[0] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[14] +
							q[-2] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[12] +
							q[-1] * ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[13] <
						((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[15];
		f.D3C_27_s.b4 = (q[0] < d3_SceneCtxData.d3_ViewportZNear);
		f.D3C_27_s.b5 = (q[0] > d3_ViewportZFar);
		flags.b |= f.b;
		common.b &= f.b;
		q += 0x14;
	}
	flags.D3C_27_s.b6 = (common.b != 0);
	if ((flags.b & 0x40) == 0) {
		lo = 1e10f;
		hi = -1e10f;
		q = p + 2;
		for (i = 8; i != 0; --i) {
			if (!(q[0] > lo)) {
				double z = q[0];
				lo = (float) z;
			}
			if (!((double) q[0] < hi)) {
				hi = (double) q[0];
			}
			q += 0x14;
		}
		if (pmin) {
			*pmin = lo;
			if (!(d3_FrameDepthBuffers.d3_FrameMinDepth < lo)) {
				d3_FrameDepthBuffers.d3_FrameMinDepth = lo;
			}
		}
		if (pmax) {
			*pmax = hi;
			d3_FrameDepthBuffers.d3_FrameMaxDepth =
				d3_FrameDepthBuffers.d3_FrameMaxDepth > hi ? d3_FrameDepthBuffers.d3_FrameMaxDepth : hi;
		}
	}
	return flags.b;
}

#else
double atan2(double, double);
double sin(double);
double cos(double);

typedef struct {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} MaskBits;

typedef union {
	unsigned char b;
	MaskBits D3C_27_s;
} Mask;

/* Rebuilds the view frustum: the four side planes from the half-angles of the
 * viewport, the four corner rays and the near and far planes. */
/* ADDRESS: GOLDTL 0x00437bc0 */
/* ADDRESS: GOLDDETL 0x00430e10 */
void d3_UpdateViewFrustum(void)
{
	double angle_x;
	double angle_y;
	double D3C_27_s;
	double c;
	float fc;
	float a[3];
	float m[16];

	angle_x = atan2(d3_SceneCtxData.d3_ViewportHalfWidth, d3_FrameDepthBuffers.d3_ProjectionDist);
	D3_FRUSTUM_HALF_FOV_X = angle_x;
	D3C_27_s = sin(angle_x);
	c = cos(angle_x);
	fc = c;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[0] = fc;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[1] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[2] = D3C_27_s;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[3] = -1e-7f;
	fc = -c;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[4] = fc;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[5] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[6] = D3C_27_s;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[7] = 1e-7f;
	angle_y = atan2(d3_SceneCtxData.d3_ViewportHalfHeight, -d3_ScanHeadStorage.d3_ProjectionScaleY);
	D3_FRUSTUM_HALF_FOV_Y = angle_y;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[8] = 0.0f;
	D3C_27_s = sin(angle_y);
	c = cos(angle_y);
	fc = c;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[9] = fc;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[10] = D3C_27_s;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[11] = 1e-7f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[12] = 0.0f;
	fc = -c;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[13] = fc;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[14] = D3C_27_s;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[15] = -1e-7f;
	a[0] = -angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[0] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[1] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[2] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = -angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[4] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[5] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[6] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[8] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[9] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[10] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[16] = 0.0f;
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[17] = 0.0f;
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[18] = 1.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[16] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[17] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[18] = 1.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[19] = d3_SceneCtxData.d3_ViewportZNear;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[20] = 0.0f;
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[12] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[13] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	((float*) d3_ScanHeadStorage.d3_FrustumCornerRays)[14] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[23] = -d3_ViewportZFar;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[21] = 0.0f;
	((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[22] = -1.0f;
}

/* Tests the eight corner rays against the four side planes and the near/far
 * depths. Returns the plane mask; bit 6 marks a corner outside every plane.
 * When the ray set is not culled, stores the extreme depths. */
/* ADDRESS: GOLDTL 0x00437ee0 */
/* ADDRESS: GOLDDETL 0x00431130 */
unsigned char d3_TestBoxAgainstFrustum(float* p, float* pmin, float* pmax)
{
	Mask f;
	Mask common;
	Mask flags;
	float lo;
	float hi;
	float* q;
	int i;

	flags.b = 0;
	common.b = 0x3f;
	q = p + 2;
	for (i = 0; i < 8; i++) {
		f.b = (((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[0] * q[-2] +
				   ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[1] * q[-1] +
				   ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[2] * q[0] <
			   ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[3]) &
			  1;
		f.D3C_27_s.b1 =
			(((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[4] * q[-2] +
				 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[5] * q[-1] +
				 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[6] * q[0] <
			 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[7]);
		f.D3C_27_s.b2 =
			(((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[8] * q[-2] +
				 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[9] * q[-1] +
				 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[10] * q[0] <
			 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[11]);
		f.D3C_27_s.b3 =
			(((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[12] * q[-2] +
				 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[13] * q[-1] +
				 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[14] * q[0] <
			 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[15]);
		f.D3C_27_s.b4 = (q[0] < d3_SceneCtxData.d3_ViewportZNear);
		f.D3C_27_s.b5 = (q[0] > d3_ViewportZFar);
		flags.b |= f.b;
		common.b &= f.b;
		q += 0x14;
	}
	flags.D3C_27_s.b6 = (common.b != 0);
	if ((flags.b & 0x40) == 0) {
		lo = 1e10f;
		hi = -1e10f;
		q = p + 2;
		for (i = 0; i < 8; i++) {
			if (!(q[0] > lo)) {
				double z = q[0];
				lo = (float) z;
			}
			if (!((double) q[0] < hi)) {
				hi = (double) q[0];
			}
			q += 0x14;
		}
		if (pmin) {
			*pmin = lo;
			if (!(d3_FrameDepthBuffers.d3_FrameMinDepth < lo)) {
				d3_FrameDepthBuffers.d3_FrameMinDepth = lo;
			}
		}
		if (pmax) {
			*pmax = hi;
			d3_FrameDepthBuffers.d3_FrameMaxDepth =
				d3_FrameDepthBuffers.d3_FrameMaxDepth > hi ? d3_FrameDepthBuffers.d3_FrameMaxDepth : hi;
		}
	}
	return flags.b;
}

#endif

/* --- d3_UpdateObjectCameraTransform.c --- */
void d3_BuildViewMatrix(char* object, int a, int b, float* output);
void d3_ComposeObserverMatrix(char* obj, char* a, int b, char* m);
float* __stdcall D3DXMatrixMultiply(float* out, const float* a, const float* b);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00439870 */
/* ADDRESS: GOLDDE 0x00439870 */
void d3_UpdateObjectCameraTransform(char* object, char* parent, int force)
{
	float matrix[16];
	char* source;
	char* destination;
	char* source2;
	char* destination2;
	if (!(object[0x212] & 0x80) || (char) force != 0) {
		d3_BuildViewMatrix(object, 0, 0, (float*) (*(char**) (object + 0x1ec) + 8));
		object[0x212] |= 0x80;
	}
	if ((object[0x213] & 1) && (char) force == 0 && *(char**) (*(char**) (object + 0x1ec) + 4) == parent) {
		return;
	}
	if (parent != 0 && !(object[0x210] & 0x80)) {
		force = 0x40;
		source = *(char**) (object + 0x1ec) + 8;
		destination = (char*) matrix;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (destination);
			const char* copy_src_ = (const char*) (source);
			int copy_len_ = (int) (force);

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
		__asm {
			mov edi, destination     ; edi = destination
			mov esi, source          ; esi = source
			mov ebx, force           ; ebx = byte count
			lea ecx, [edi+edi*2]     ; ecx = 3 * destination
			and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx             ; bytes left after the head
			jle short first_copy_end ; too short for the aligned path: do it all bytewise
			rep movsb                ; copy one byte at a time
			mov ecx, ebx             ; ecx = bytes after the head
			and ebx, 3               ; ebx = tail bytes
			shr ecx, 2               ; ecx = whole dwords
			rep movsd                ; copy four bytes at a time
		first_copy_end:
			add ecx, ebx             ; ecx = remaining bytes
			rep movsb                ; copy one byte at a time
		}
#endif
		matrix[12] = matrix[12] - *(float*) (parent + 0x4c);
		matrix[13] = matrix[13] - *(float*) (parent + 0x50);
		matrix[14] = matrix[14] - *(float*) (parent + 0x54);
		matrix[12] = matrix[12] - *(float*) (parent + 0x78);
		matrix[13] = matrix[13] - *(float*) (parent + 0x7c);
		matrix[14] = matrix[14] - *(float*) (parent + 0x80);
		d3_MultiplyAffineMatrices(matrix, (float*) (parent + 0x18c), (float*) (*(char**) (object + 0x1ec) + 0x48));
	}
	else {
		force = 0x40;
		source2 = *(char**) (object + 0x1ec) + 8;
		destination2 = *(char**) (object + 0x1ec) + 0x48;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (destination2);
			const char* copy_src_ = (const char*) (source2);
			int copy_len_ = (int) (force);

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
		__asm {
			mov edi, destination2     ; edi = destination
			mov esi, source2          ; esi = source
			mov ebx, force            ; ebx = byte count
			lea ecx, [edi+edi*2]      ; ecx = 3 * destination
			and ecx, 3                ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx              ; bytes left after the head
			jle short second_copy_end ; too short for the aligned path: do it all bytewise
			rep movsb                 ; copy one byte at a time
			mov ecx, ebx              ; ecx = bytes after the head
			and ebx, 3                ; ebx = tail bytes
			shr ecx, 2                ; ecx = whole dwords
			rep movsd                 ; copy four bytes at a time
		second_copy_end:
			add ecx, ebx              ; ecx = remaining bytes
			rep movsb                 ; copy one byte at a time
		}
#endif
	}
	*(char**) (*(char**) (object + 0x1ec) + 4) = parent;
	object[0x213] |= 1;
}
#else
/* ADDRESS: GOLDTL 0x00438100 */
/* ADDRESS: GOLDDETL 0x00431350 */
void d3_UpdateObjectCameraTransform(char* obj, char* cam, char force)
{
	float m[16];
	int n;
	char* s;
	float* d;
	int n2;
	char* s2;
	char* d2;

	if (!(obj[0x216] & 0x20) || force) {
		d3_ComposeObserverMatrix(obj, 0, 0, *(char**) (obj + 0x1ec) + 8);
		obj[0x216] |= 0x20;
	}
	if ((obj[0x216] & 0x40) && !force && *(char**) (*(char**) (obj + 0x1ec) + 4) == cam) {
		return;
	}
	if (cam != 0 && !(obj[0x214] & 0x20)) {
		n = 0x40;
		s = *(char**) (obj + 0x1ec) + 8;
		d = m;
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
#endif
		m[12] -= *(float*) (cam + 0x4c);
		m[13] -= *(float*) (cam + 0x50);
		m[14] -= *(float*) (cam + 0x54);
		m[12] -= *(float*) (cam + 0x78);
		m[13] -= *(float*) (cam + 0x7c);
		m[14] -= *(float*) (cam + 0x80);
		D3DXMatrixMultiply((float*) (*(char**) (obj + 0x1ec) + 0x48), m, (float*) (cam + 0x18c));
	}
	else {
		n2 = 0x40;
		s2 = *(char**) (obj + 0x1ec) + 8;
		d2 = *(char**) (obj + 0x1ec) + 0x48;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (d2);
			const char* copy_src_ = (const char*) (s2);
			int copy_len_ = (int) (n2);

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
		__asm {
			mov edi, d2          ; edi = destination
			mov esi, s2          ; esi = source
			mov ebx, n2          ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
	}
	*(char**) (*(char**) (obj + 0x1ec) + 4) = cam;
	obj[0x216] |= 0x40;
}
#endif

/* --- d3_TestObjectFrustum.c --- */
#if defined(REBREW_GOLD)
typedef struct D3C_29_Res {
	unsigned char lo : 6;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} D3C_29_Res;

/* forward decl removed: d3_UpdateObjectCameraTransform defined above */
unsigned char d3_TestBoxAgainstFrustum(float*, float*, float*);
typedef float* (*GOLD_BOUNDS_QUERY)(char*, char*, char*);

/* ADDRESS: GOLD 0x004399e0 */
/* ADDRESS: GOLDDE 0x004399e0 */
D3C_29_Res d3_CalcObjectFrustumMask(char* object, char* model, int context)
{
	D3C_29_Res r;
	char* methods;
	float* corners;

	d3_UpdateObjectCameraTransform(object, (char*) context, 0);
	if (object[0x211] & 0x20) {
		r.lo = 0x3f;
		r.b6 = 0;
		return r;
	}
	corners = 0;
	if (model != 0 && (methods = *(char**) (model + 0x10)) != 0) {
		corners = (*(GOLD_BOUNDS_QUERY*) (methods + 0x1f4))(object, model, *(char**) (object + 0x1ec) + 0x48);
	}
	if (corners == 0) {
		r.b6 = 1;
		return r;
	}
	{
		unsigned char mask = d3_TestBoxAgainstFrustum(
			corners,
			(float*) (*(char**) (object + 0x1ec) + 0x88),
			(float*) (*(char**) (object + 0x1ec) + 0x8c)
		);
		return *(D3C_29_Res*) &mask;
	}
}
#else

/* SIZE 0x1 */
typedef struct D3C_29_Res {
	unsigned char lo : 6;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} D3C_29_Res;

typedef int (*D3_BBOX_QUERY_FN)(char*, char*, int);

unsigned char d3_TestBoxAgainstFrustum(float*, float*, float*);

/* ADDRESS: GOLDDETL 0x004314c0 */
D3C_29_Res d3_TestObjectFrustum(char* a, char* b, int c)
{
	D3C_29_Res r;
	char* t;
	int v;

	if ((a[0x215] & 0x10) != 0) {
		r.lo = 0x3f;
		r.b6 = 0;
		return r;
	}
	v = 0;
	if (b != 0 && (t = *(char**) (b + 0x318)) != 0) {
		v = (*(D3_BBOX_QUERY_FN*) (t + 0x1f0))(a, b, c);
	}
	if (v == 0) {
		r.b6 = 1;
		return r;
	}
	{
		unsigned char mask = d3_TestBoxAgainstFrustum(
			(float*) v,
			(float*) (*(char**) (a + 0x1ec) + 0x88),
			(float*) (*(char**) (a + 0x1ec) + 0x8c)
		);
		return *(D3C_29_Res*) &mask;
	}
}

#endif

#ifdef REBREW_GOLD
char d3_ClipVertices[10240];
D3_QUEUE_VERTEX* d3_ClipVertexLists[2][128];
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

/* --- d3_ClassifyMeshClipFlags.c --- */
typedef struct ClipVertex {
	float x;
	float y;
	float z;
	char pad[0x40];
	unsigned char outside_left : 1;
	unsigned char outside_right : 1;
	unsigned char outside_negative_y : 1;
	unsigned char outside_positive_y : 1;
	unsigned char outside_near : 1;
	unsigned char outside_far : 1;
	unsigned char unknown_bit_6 : 1;
	unsigned char accepted : 1;
	char pad2[3];
} ClipVertex;

typedef struct ClipVtx {
	char pad[0x4c];
	unsigned char flags;
	char pad2[3];
} ClipVtx;

typedef struct ClipFace {
	ClipVtx* vertices[3];
	char pad[0x18];
	unsigned char flags;
	char pad1;
	unsigned char flags2;
	char pad2;
} ClipFace;

/* ADDRESS: GOLD 0x00439a60 */
/* ADDRESS: GOLDDE 0x00439a60 */
void d3_ClassifyMeshClipFlags(unsigned char mask, char* vertices, int vertex_count, char* faces, int face_count)
{
	ClipVertex* vertex;
	ClipFace* face;
	ClipVtx* first_vertex;
	ClipVtx* second_vertex;
	ClipVtx* third_vertex;

	vertex = (ClipVertex*) vertices;
	while (vertex_count > 0) {
		*((char*) vertex + 0x4c) = 0;
		if (mask & 1) {
			vertex->outside_left = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[0] * vertex->x +
									   ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[2] * vertex->z <
								   ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[3];
		}
		if ((mask >> 1) & 1) {
			vertex->outside_right = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[4] * vertex->x +
										((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[6] * vertex->z <
									((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[7];
		}
		if ((mask >> 2) & 1) {
			vertex->outside_negative_y = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[9] * vertex->y +
											 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[10] * vertex->z <
										 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[11];
		}
		if ((mask >> 3) & 1) {
			vertex->outside_positive_y = ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[13] * vertex->y +
											 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[14] * vertex->z <
										 ((float*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x8))[15];
		}
		if ((mask >> 4) & 1) {
			vertex->outside_near = vertex->z < d3_SceneCtxData.d3_ViewportZNear;
		}
		if ((mask >> 5) & 1) {
			vertex->outside_far = vertex->z > d3_ViewportZFar;
		}
		vertex++;
		vertex_count--;
	}
	face = (ClipFace*) faces;
	while (face_count > 0) {
		first_vertex = face->vertices[0];
		face->flags = 0;
		if (first_vertex != 0 && !(face->flags2 & 2)) {
			second_vertex = face->vertices[1];
			third_vertex = face->vertices[2];
			if (!(first_vertex->flags & second_vertex->flags & third_vertex->flags & 0x3f)) {
				face->flags = ((first_vertex->flags | second_vertex->flags | third_vertex->flags) & 0x3f) | 0x80;
				first_vertex->flags |= 0x80;
				second_vertex->flags |= 0x80;
				third_vertex->flags |= 0x80;
			}
		}
		face++;
		face_count--;
	}
}

/* Clips the vertex list in the first list buffer against the planes of planes
 * (Sutherland-Hodgman), alternating the two list buffers at 0xfc4c60. */
/* ADDRESS: GOLD 0x00439c90 */
/* ADDRESS: GOLDDE 0x00439c90 */
int d3_ClipVertexList(unsigned int* planes)
{
	float t;
	unsigned int k;
	float* pl;
	D3_CLIP_VERTEX* tmp;
	D3_CLIP_VERTEX** cur;
	D3_CLIP_VERTEX** out;
	D3_CLIP_VERTEX* v;
	D3_CLIP_VERTEX* n;
	unsigned int pi;
	float dn;
	float delta[4];
	float alpha_delta;
	int inside;
	int next_inside;
	int channel;
	int* r1;
	int* r2;
	int* r3;
	int* r4;
	int* r5;
	float dc;

	*(int*) &d3_ClipOutputCount = 0;
	if (((unsigned int) planes + 8 | *planes | (unsigned int) planes) == 0) {
		return 0;
	}
	tmp = (D3_CLIP_VERTEX*) d3_ClipVertices;
	pi = 0;
	if (pi < *planes) {
		pl = (float*) &planes[3];
		do {
			*(int*) &d3_ClipOutputCount = 0;
			cur = (D3_CLIP_VERTEX**) ((pi & 1) * 0x200 + ((int) d3_ClipVertexLists));
			v = cur[0];
			dc = v->z * pl[1] + v->y * pl[0] + v->x * pl[-1];
			cur[*(int*) &d3_ClipInputCount] = v;
			out = (D3_CLIP_VERTEX**) (((pi - 1) & 1) * 0x200 + ((int) d3_ClipVertexLists));
			inside = dc >= pl[2];
			k = 0;
			if (k < d3_ClipInputCount) {
				do {
					v = cur[0];
					n = cur[1];
					dn = (n->y) * pl[0] + (n->x * (pl[-1]) + (n->z) * pl[1]);
					next_inside = dn >= pl[2] ? 1 : 0;
					if (inside) {
						*out++ = v;
						*(int*) &d3_ClipOutputCount = *(int*) &d3_ClipOutputCount + 1;
					}
					if (inside != next_inside) {
						t = (pl[2] - dc) / (dn - dc);
						delta[0] = (n->x) - (v->x);
						delta[1] = (n->y) - v->y;
						delta[2] = (n->z) - (v->z);
						delta[3] = (n->w) - (v->w);
						tmp->x = delta[0] * t + v->x;
						tmp->y = delta[1] * t + v->y;
						tmp->z = delta[2] * t + v->z;
						tmp->w = delta[3] * t + v->w;
						tmp->f2c = (n->f2c - v->f2c) * t + v->f2c;
						delta[0] = (float) ((int) n->b40 - (int) v->b40);
						delta[1] = (float) ((int) n->b41 - (int) v->b41);
						delta[2] = (float) ((int) n->b42 - (int) v->b42);
						delta[3] = (float) ((int) n->b43 - (int) v->b43);
						alpha_delta = (float) ((int) n->b4f - (int) v->b4f);
						r1 = &channel;
						d3_FloatToInt(r1, delta[0] * t + v->b40);
						tmp->b40 = (unsigned char) channel;
						r2 = &channel;
						d3_FloatToInt(r2, delta[1] * t + v->b41);
						tmp->b41 = (unsigned char) channel;
						r3 = &channel;
						d3_FloatToInt(r3, delta[2] * t + v->b42);
						tmp->b42 = (unsigned char) channel;
						r4 = &channel;
						d3_FloatToInt(r4, delta[3] * t + v->b43);
						tmp->b43 = (unsigned char) channel;
						r5 = &channel;
						d3_FloatToInt(r5, alpha_delta * t + v->b4f);
						tmp->b4f = (unsigned char) channel;
						*out++ = tmp;
						*(int*) &d3_ClipOutputCount = *(int*) &d3_ClipOutputCount + 1;
						tmp++;
					}
					dc = dn;
					inside = next_inside;
					k++;
					cur++;
				} while (k < d3_ClipInputCount);
			}
			*(int*) &d3_ClipInputCount = *(int*) &d3_ClipOutputCount;
			pi++;
			pl += 4;
		} while (pi < *planes);
	}
	return ((pi & 1) * 0x200 + ((int) d3_ClipVertexLists));
}
#endif

/* --- d3_SelectObjectLod.c --- */

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x0043a000 */
/* ADDRESS: GOLDDE 0x0043a000 */
char* d3_SelectObjectLod(D3_OBJECT_VIEW_GOLD* object)
{
	int count;
	char* page;
	char* model;

	page = 0;
	model = object->f_1ec.p;
	if (model != 0 && *(unsigned char*) (model + 0x96c) > 0) {
		if ((object->f_213.u8 & 0x30) == 0 && d3_ActiveCamera != 0) {
			struct {
				float x;
				float y;
				float z;
				float w;
			} D3C_30_delta;
			float lod_count;
			float level;
			int index;

			D3C_30_delta.x = *(float*) (((char*) object) + 0x4c);
			D3C_30_delta.y = *(float*) (((char*) object) + 0x50);
			D3C_30_delta.z = *(float*) (((char*) object) + 0x54);
			D3C_30_delta.x -= *(float*) (d3_ActiveCamera + 0x4c);
			D3C_30_delta.y -= *(float*) (d3_ActiveCamera + 0x50);
			D3C_30_delta.z -= *(float*) (d3_ActiveCamera + 0x54);
			count = *(unsigned char*) (object->f_1ec.p + 0x96c);
			lod_count = (float) count;
			level = (float) sqrt(
				D3C_30_delta.z * D3C_30_delta.z + D3C_30_delta.y * D3C_30_delta.y + D3C_30_delta.x * D3C_30_delta.x
			);
			level *= lod_count;
			level *= D3_INV_VIEWPORT_ZFAR;
			index = (int) level;
			if (index >= count) {
				level = lod_count - 1.0f;
			}
			else if (level < 0.0f) {
				level = 0.0f;
			}
			index = (int) level;
			page = model + 0xf4 + index * 0x198;
		}
		else {
			int selected;
			int index;

			selected = ((object->f_213.u8 >> 4) & 3) - 1;
			index = __max(0, __min(*(unsigned char*) (model + 0x96c) - 1, selected));
			page = model + 0xf4 + index * 0x198;
		}
		if (*(int*) (page + 8) == 0 || *(int*) (page + 0xc) == 0) {
			page = 0;
		}
		else if (page != object->f_1cc.p || d3_LightingUpdatePending) {
			object->f_210.c |= 0x40;
			return page;
		}
	}
	return page;
}
#else
/* ADDRESS: GOLDTL 0x004382e0 */
/* ADDRESS: GOLDDETL 0x00431530 */
int d3_SelectObjectLod(D3_OBJECT_VIEW_TL* obj)
{
	int count;
	char* entry;
	char* ext;

	entry = 0;
	ext = obj->zeichendaten.p;
	if (ext != 0 && *(unsigned char*) (ext + 0x163c) > 0) {
		if (*(unsigned char*) (ext + 0x163c) == 1) {
			entry = ext + 0xf4;
		}
		else if (((obj->rest2.u8 & 0xc) == 0) && (d3_ActiveCamera != 0)) {
			struct {
				float x;
				float y;
				float z;
				float w;
			} vec;
			float lod_count;
			float dist;
			int idx;

			vec.x = obj->positionX.f32;
			vec.y = obj->positionY.f32;
			vec.z = obj->positionZ.f32;
			vec.x -= *(float*) (d3_ActiveCamera + 0x4c);
			vec.y -= *(float*) (d3_ActiveCamera + 0x50);
			vec.z -= *(float*) (d3_ActiveCamera + 0x54);
			count = *(unsigned char*) (obj->zeichendaten.p + 0x163c);
			lod_count = (float) count;
			dist = sqrt(vec.z * vec.z + vec.y * vec.y + vec.x * vec.x);
			dist *= lod_count;
			dist *= D3_INV_VIEWPORT_ZFAR;
			idx = (int) dist;
			if (idx >= count) {
				dist = lod_count - 1.0f;
			}
			else if (dist < 0.0f) {
				dist = 0.0f;
			}
			idx = (int) dist;
			entry = ext + 0xf4 + idx * 0x4a4;
		}
		else {
			int max_idx;
			int idx;

			max_idx = (((obj->rest2.u8 >> 2) & 3) - 1);
			idx = __max(0, __min(*(unsigned char*) (ext + 0x163c) - 1, max_idx));
			entry = ext + 0xf4 + idx * 0x4a4;
		}
		if (*(int*) (entry + 0x310) == 0 || *(int*) (entry + 0x314) == 0) {
			entry = 0;
		}
		else if (entry != obj->kontext.p) {
			obj->flags0.u8 |= 0x10;
			return (int) entry;
		}
	}
	return (int) entry;
}
#endif

/* --- d3_RenderSceneObject.c --- */
#ifdef REBREW_GOLD
extern int d3s_ShadowsDrawn;

/* The state bits at object +0x210. */
typedef struct OBJECT_STATE_BITS {
	unsigned char bits01 : 2;
	unsigned char dirty : 1;
	unsigned char was_dirty : 1;
	unsigned char mirrored : 1;
	unsigned char bit5 : 1;
	unsigned char lod_switched : 1;
	unsigned char bit7 : 1;
} OBJECT_STATE_BITS;

char d3_UpdateObjectLighting(char* object);
void d3_UpdateObjectShadowMaps(char* object);
void d3_PrepareObjectMaterialClipPlane(char* object, char* context);

#if defined(REBREW_GOLD)
extern int d3_FrameTestedObjectCount;
extern int d3_FrameVisibleObjectCount;
extern int d3_SineTableReady;
int d3_FrameSubmittedVertexCount;
int* d3_PolyListWritePtr;
int d3_FrameSubmittedFaceCount;
int d3_FrameVisibleVertexCount;
int d3_PolyListCount;
int d3_TextureSwitchCount;
#else
extern int d3_FrameTestedObjectCount;
extern int d3_FrameVisibleObjectCount;
extern int d3_SineTableReady;
extern int d3_FrameSubmittedVertexCount;
extern int* d3_PolyListWritePtr;
extern int d3_FrameSubmittedFaceCount;
extern int g_fe73f8;
extern int d3_FrameVisibleVertexCount;
#endif

/* ADDRESS: GOLD 0x0043a160 */
/* ADDRESS: GOLDDE 0x0043a160 */
char d3_RenderSceneObject(char* object, void* context)
{
	char* mesh;
	char* bounds;
	char* face;
	char* resource;
	unsigned char lod_changed;
	unsigned char mask;
	int count;
	int sort_base;
	float depth;
	float scale;

	d3_FrameTestedObjectCount++;
	mesh = (char*) d3_SelectObjectLod((D3_OBJECT_VIEW_GOLD*) object);
	if (mesh) {
		bounds = *(char**) (object + 0x1ec);
		d3_FrameSubmittedFaceCount += *(int*) (mesh + 0xc);
		d3_FrameSubmittedVertexCount += *(int*) (mesh + 8);
		((OBJECT_STATE_BITS*) (object + 0x210))->mirrored = 0;
		lod_changed = ((OBJECT_STATE_BITS*) (object + 0x210))->dirty;
		((OBJECT_STATE_BITS*) (object + 0x210))->was_dirty = lod_changed;
		((OBJECT_STATE_BITS*) (object + 0x210))->dirty = 0;
		if (*(unsigned int*) (bounds + 0xb0) == d3_CurrentTick) {
			bounds[0x96d] |= 0x40;
		}
		else if (lod_changed || ((OBJECT_STATE_BITS*) (object + 0x210))->lod_switched) {
			D3C_29_Res frustum_mask = d3_CalcObjectFrustumMask(object, mesh, (int) d3_ActiveCamera);
			bounds[0x96d] = *(unsigned char*) &frustum_mask;
		}
		mask = bounds[0x96d];
		if (!(mask & 0x40)) {
			d3_FrameVisibleVertexCount += *(int*) (mesh + 8);
			d3_FrameVisibleObjectCount++;
			sort_base = 1;
			if (((OBJECT_STATE_BITS*) (object + 0x210))->lod_switched) {
				*(char**) (object + 0x1cc) = mesh;
				lod_changed = 1;
				((OBJECT_STATE_BITS*) (object + 0x210))->dirty = lod_changed;
				if (*(int*) (object + 0x218) == 4 && object != (char*) D3_FRAME_VERTEX_COUNT &&
					(*(unsigned int*) (*(char**) (object + 0x1ec) + 0x95c) < (unsigned int) LightingUpdateCount ||
					 d3_LightingUpdatePending)) {
					d3_UpdateObjectLighting(object);
				}
				((OBJECT_STATE_BITS*) (object + 0x210))->lod_switched = 0;
			}
			else if (!((OBJECT_STATE_BITS*) (object + 0x210))->dirty) {
				if (!(*(float*) (bounds + 0x88) > d3_FrameDepthBuffers.d3_FrameMinDepth)) {
					depth = *(float*) (bounds + 0x88);
					d3_FrameDepthBuffers.d3_FrameMinDepth = depth;
				}
				if (!(*(float*) (bounds + 0x8c) < d3_FrameDepthBuffers.d3_FrameMaxDepth)) {
					depth = *(float*) (bounds + 0x8c);
					d3_FrameDepthBuffers.d3_FrameMaxDepth = depth;
				}
			}
			if (((unsigned char) object[0x211] >> 2) & d3_HardwareRendering & d3d_UsedZBufferFormat.applied.shadows &
				1) {
				(*(unsigned int*) &d3s_ShadowsDrawn) = 0;
				d3_UpdateObjectShadowMaps(object);
				if ((*(unsigned int*) &d3s_ShadowsDrawn) > 0) {
					goto project;
				}
			}
			if (lod_changed || mesh[0x194]) {
			project:
				if (*(char**) (mesh + 0x10)) {
					(*(void (**)(char*, char*, char*))(*(char**) (mesh + 0x10) + 0x1f0))(object, mesh, bounds + 0x48);
				}
				else {
					d3_BlendObjectMorphVertices(object, mesh, (float*) (bounds + 0x48));
				}
				d3_ClassifyMeshClipFlags(
					mask,
					*(char**) mesh,
					*(int*) (mesh + 8),
					*(char**) (mesh + 4),
					*(int*) (mesh + 0xc)
				);
				d3_ProjectObjectVertices(object);
			}
			if (object != (char*) D3_FRAME_VERTEX_COUNT && *(int*) (object + 0x218) == 4 &&
				*(unsigned int*) (bounds + 0x95c) < (unsigned int) LightingUpdateCount &&
				(unsigned int) d3_FrameUpdatedObjectCount < (unsigned int) d3_MaxLightingUpdateVerts) {
				d3_FrameUpdatedObjectCount += *(int*) (mesh + 8);
				d3_UpdateObjectLighting(object);
			}
			d3_PrepareObjectMaterialClipPlane(object, d3_MirrorClipContext);
			if (object == (char*) D3_FRAME_VERTEX_COUNT || (unsigned char) mesh[0x190] < 0xff || (mesh[0x192] & 1)) {
				sort_base = 0x4000;
			}
#if defined(REBREW_GOLD)
			count = (*(int*) ((char*) d3_SceneCtxData.d3_InitConfig + 0x18)) - d3_PolyListCount;
#else
			count = g_fe73f8 - d3_PolyListCount;
#endif
			if (*(int*) (mesh + 0xc) < count) {
				count = *(int*) (mesh + 0xc);
			}
			if (d3_HardwareRendering) {
				face = *(char**) (mesh + 4);
				for (; count > 0; count--, face += 0x28) {
					if (!(face[0x24] & 0x80)) {
						continue;
					}
					resource = *(char**) (face + 0x14);
					d3_PolyListWritePtr[1] = (int) face;
					if (resource) {
						*d3_PolyListWritePtr = ((SCENE_RESOURCE*) resource - d3_TextureBank) + sort_base;
						*(unsigned int*) (resource + 0x54) = d3_CurrentTick;
					}
					else {
						*d3_PolyListWritePtr = 0;
					}
					*(char**) (face + 0xc) = ((char*) d3_FrustumPlaneSets) + (face[0x24] & 0x3f) * 0x68;
					d3_PolyListWritePtr += 2;
					d3_PolyListCount++;
				}
			}
			else {
				face = *(char**) (mesh + 4);
				for (; count > 0; count--, face += 0x28) {
					if (!(face[0x24] & 0x80)) {
						continue;
					}
					d3_PolyListWritePtr[1] = (int) face;
					depth = *(float*) (*(char**) face + 8);
					if (depth < *(float*) (*(char**) (face + 4) + 8)) {
						depth = *(float*) (*(char**) (face + 4) + 8);
					}
					if (depth < *(float*) (*(char**) (face + 8) + 8)) {
						depth = *(float*) (*(char**) (face + 8) + 8);
					}
					scale = D3_INV_VIEWPORT_ZFAR * 16777216.0f;
					d3_FloatToInt(d3_PolyListWritePtr, scale * depth * 3.0f);
					resource = *(char**) (face + 0x14);
					if (resource) {
						*(unsigned int*) (resource + 0x54) = d3_CurrentTick;
					}
					*(char**) (face + 0xc) = ((char*) d3_FrustumPlaneSets) + (face[0x24] & 0x3f) * 0x68;
					d3_PolyListWritePtr += 2;
					d3_PolyListCount++;
				}
			}
			return 1;
		}
		if ((((unsigned char) object[0x213] >> 1) | lod_changed) & ((unsigned char) object[0x211] >> 2) &
			d3d_UsedZBufferFormat.applied.shadows & d3_HardwareRendering & 1) {
			(*(unsigned int*) &d3s_ShadowsDrawn) = 0;
			if (lod_changed) {
				d3_ProjectNodeShadows(object);
			}
			else {
				d3_UpdateObjectShadowMaps(object);
			}
		}
		if (object != (char*) D3_FRAME_VERTEX_COUNT && *(int*) (object + 0x218) == 4 &&
			*(unsigned int*) (bounds + 0x95c) < (unsigned int) LightingUpdateCount &&
			(unsigned int) d3_SineTableReady < (unsigned int) d3_MaxGeometryUpdateVerts) {
			d3_SineTableReady += *(int*) (mesh + 8);
			object[0x210] |= 4;
			d3_UpdateObjectLighting(object);
		}
	}
	return 1;
}
#else
/* --- d3_UpdateSceneObjectLodAndBounds.c --- */

/* Object flag byte at +0x214. */
typedef struct {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char moved : 1;
	unsigned char moved_last : 1;
	unsigned char force : 1;
	unsigned char rest : 3;
} ObjFlags214;

/* forward decls removed: d3_SelectObjectLod and d3_UpdateObjectCameraTransform defined above */
D3C_29_Res d3_TestObjectFrustum(char* a0, char* a1, int a2);

/* ADDRESS: GOLDTL 0x00438450 */
/* ADDRESS: GOLDDETL 0x004316a0 */
unsigned char d3_UpdateSceneObjectLodAndBounds(char* o)
{
	unsigned char result;
	unsigned char sel;
	int transformObject;
	int p;
	int i;

	/* result is never initialized: the native ORs 0x40 into the low byte of
	   the argument slot the compiler homes it in. */
	result |= 0x40;
	d3_FrameUpdatedObjectCount = d3_FrameUpdatedObjectCount + 1;
	transformObject = d3_SelectObjectLod((D3_OBJECT_VIEW_TL*) o);
	if (transformObject != 0) {
		p = *(int*) (o + 0x1ec);
		d3_FrameDepthBuffers.d3_FrameFaceCount =
			d3_FrameDepthBuffers.d3_FrameFaceCount + ((D3_DRAW_PART_TL*) transformObject)->f_314;
		D3_FRAME_VERTEX_COUNT = D3_FRAME_VERTEX_COUNT + ((D3_DRAW_PART_TL*) transformObject)->f_310;
		sel = ((ObjFlags214*) (o + 0x214))->moved;
		*(int*) (o + 0x1cc) = transformObject;
		((ObjFlags214*) (o + 0x214))->moved_last = sel;
		((ObjFlags214*) (o + 0x214))->moved = 0;
		if (*(int*) (p + 0xb0) == d3_CurrentTick) {
			*(unsigned char*) (p + 0x163d) |= 0x40;
		}
		else if (sel != 0 || ((ObjFlags214*) (o + 0x214))->force != 0) {
			d3_UpdateObjectCameraTransform((char*) o, d3_ActiveCamera, 0);
			{
				D3C_29_Res fr = d3_TestObjectFrustum(o, (char*) transformObject, *(int*) (o + 0x1ec) + 0x48);
				*(unsigned char*) (p + 0x163d) = *(unsigned char*) &fr;
			}
			((D3_DRAW_PART_TL*) transformObject)->f_300.f32 = 0.0f;
			((D3_DRAW_PART_TL*) transformObject)->f_304.f32 = 0.0f;
			((D3_DRAW_PART_TL*) transformObject)->f_308.f32 = 0.0f;
			for (i = 0; i < 8; i++) {
				((float*) (transformObject + 0x284))[i * 4] = ((float*) (transformObject + 4))[i * 20];
				((float*) (transformObject + 0x280))[i * 4] = ((float*) transformObject)[i * 20];
				((float*) (transformObject + 0x288))[i * 4] = ((float*) (transformObject + 8))[i * 20];
				((D3_DRAW_PART_TL*) transformObject)->f_300.f32 += ((float*) (transformObject + 0x280))[i * 4];
				((D3_DRAW_PART_TL*) transformObject)->f_304.f32 += *(float*) (transformObject + 0x284 + i * 16);
				((D3_DRAW_PART_TL*) transformObject)->f_308.f32 += ((float*) (transformObject + 0x288))[i * 4];
			}
			((D3_DRAW_PART_TL*) transformObject)->f_300.f32 = ((D3_DRAW_PART_TL*) transformObject)->f_300.f32 * 0.125f;
			((D3_DRAW_PART_TL*) transformObject)->f_304.f32 = ((D3_DRAW_PART_TL*) transformObject)->f_304.f32 * 0.125f;
			((D3_DRAW_PART_TL*) transformObject)->f_308.f32 = ((D3_DRAW_PART_TL*) transformObject)->f_308.f32 * 0.125f;
		}
		return *(unsigned char*) (p + 0x163d);
	}
	return result;
}

/* --- d3_RenderRootSceneObjects.c --- */
/* Builds one renderable particle per visible entity slot: allocates the
 * pool record, fills its transform and colour fields and links it into the
 * active list, or re-submits an already lit slot through the device. */
/* The device methods this function calls. */
typedef struct D3_DEVICE_VIEW D3_DEVICE_VIEW;
typedef struct D3_DEVICE_VTABLE {
	void* methods00[37];
	long(__stdcall* SetTransform)(D3_DEVICE_VIEW*, unsigned int, void*);
	void* methods98[23];
	long(__stdcall* SetTexture)(D3_DEVICE_VIEW*, unsigned int, void*);
} D3_DEVICE_VTABLE;

struct D3_DEVICE_VIEW {
	D3_DEVICE_VTABLE* vtbl;
};

extern int d3_RenderedRootObjectCount;
typedef struct {
	char pad0[0x1dc];
	float f1dc;
	int pad1e0;
	int count;
	char pad1e8[0x7c];
	int f264;
	int f268;
	char pad26c[0x35];
	unsigned char f2a1;
} Mesh4385e0;
typedef struct {
	char pad0[0x280];
	char f280[0x90];
	int f310;
	int f314;
	Mesh4385e0* mesh;
	int* f31c;
	int pad320;
	int f324;
	char pad328[0x174];
	int f49c;
} Obj4385e0;
typedef struct {
	int f00;
	int f04;
	int f08;
	int f0c;
	float f10;
	float f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	int f28;
} Particle4385e0;
/* forward decl removed: d3_GetObjectMesh defined above */
void d3_SelectActiveObjectLights(float a, float b, char* c, void* d, void* e);

/* ADDRESS: GOLDTL 0x004385e0 */
/* ADDRESS: GOLDDETL 0x00431830 */
unsigned char d3_RenderRootSceneObjects(int scene_object)
{
	Obj4385e0* render_object;
	Mesh4385e0* m;
	int drawable_mesh;
	int alpha_chain_anchor;
	int slotIndex;
	float light_radius;
	float light_scale;
	int* rec;
	Particle4385e0* p;
	unsigned char flag;

	render_object = *(Obj4385e0**) (scene_object + 0x1cc);
	if (render_object->mesh == 0 || render_object->mesh->f264 == 0 || *(int*) (scene_object + 0x1ec) == 0) {
		goto tail;
	}
	drawable_mesh = (int) d3_GetObjectMesh((char*) render_object, &light_radius);
	alpha_chain_anchor = 0;
	flag = 0;
	if (render_object->mesh->f2a1 & 4) {
		*(int*) &d3_ModelListTables.d3_PlanarReflectionTarget = scene_object;
	}
	m = render_object->mesh;
	light_radius = light_radius + m->f1dc;
	light_scale = *(float*) (*(int*) (scene_object + 0x1ec) + 0x15f8);
	if (((D3_OBJECT*) scene_object)->scene_kind == 1) {
		light_scale = -light_scale;
	}
	for (slotIndex = 0; slotIndex < m->count; slotIndex++, m = render_object->mesh) {
		rec = (int*) render_object->f31c[m->count + slotIndex];
		if (drawable_mesh != m->f268 &&
			(*(unsigned char*) ((char*) rec + 0x58) < 0xff || (*(unsigned char*) ((char*) rec + 0x5a) & 1))) {
			p = m_PoolAlloc(&d3_RenderNodePool, 0x2c, 0x10);
			p->f00 = scene_object;
			p->f04 = *(int*) (scene_object + 0x1ec) + 0x48;
			p->f08 = drawable_mesh;
			p->f0c = (int) rec;
			p->f10 = light_radius;
			p->f14 = light_scale;
			p->f18 = slotIndex;
			p->f1c =
				(*(unsigned char*) (scene_object + 0x215) & 0x20) ? render_object->f49c : *(int*) ((char*) rec + 0x58);
			p->f20 = *(int*) ((char*) rec + 0x6c) | render_object->f324;
			p->f24 = alpha_chain_anchor;
			if (alpha_chain_anchor != 0) {
				p->f28 = *(int*) (alpha_chain_anchor + 0x28);
				alpha_chain_anchor = (int) p;
			}
			else {
				p->f28 = (int) d3_AlphaRenderListHead;
				d3_AlphaRenderListHead = p;
			}
		}
		else {
			if (!flag) {
				d3_SelectActiveObjectLights(light_radius, light_scale, render_object->f280, 0, 0);
				((D3_DEVICE_VIEW*) d3_Direct3DDevice8)
					->vtbl->SetTransform(
						(D3_DEVICE_VIEW*) d3_Direct3DDevice8,
						0x100,
						(void*) (*(int*) (scene_object + 0x1ec) + 0x48)
					);
				flag = 1;
			}
			((D3_DEVICE_VIEW*) d3_Direct3DDevice8)
				->vtbl->SetTexture((D3_DEVICE_VIEW*) d3_Direct3DDevice8, 0, (void*) rec[0x14]);
			d3_SetRenderMaterialState(
				*(unsigned char*) ((char*) rec + 0x58),
				(*(unsigned char*) ((char*) rec + 0x54) & 1) * 2 | (*(unsigned char*) ((char*) rec + 0x5a) & 1),
				*(int*) ((char*) rec + 0x6c) | render_object->f324,
				(*(unsigned char*) ((char*) rec + 0x5a) >> 1) & 1,
				(*(unsigned char*) ((char*) rec + 0x54) >> 3) & 1
			);
			(*(void(__stdcall**)(int, int))(*(int*) drawable_mesh + 0xc))(drawable_mesh, slotIndex);
		}
	}
tail:
	d3_SceneCtxData.d3_RenderedVertexCount += render_object->f310;
	d3_ModelListTables.d3_RenderedFaceCount += render_object->f314;
	d3_RenderedRootObjectCount++;
	return 1;
}
#endif

/* --- d3_fog.c --- */

void d3_SetViewport(float, float, float, float, float, float, float, int, int);
void d3_InvalidateSceneRenderCache(unsigned char);
typedef long(__stdcall* FloatRenderStateFn)(D3D_DEVICE_VIEW*, int, float);

/* ADDRESS: GOLD 0x0043a610 */
/* ADDRESS: GOLDTL 0x00438840 */
/* ADDRESS: GOLDDETL 0x00431a90 */
/* ADDRESS: GOLDDE 0x0043a610 */
void d3_SetFogRange(float a, float b)
{
	float lim;

	if (D3_FOG_START == a && D3_FOG_END == b) {
		return;
	}
	d3_ScanHeadStorage.d3_FogInvRange = 255.0f / (b - a);
	D3_FOG_START = a;
	D3_FOG_END = b;
	d3_FrameDepthBuffers.d3_FogStartSquared = a * a;
	if (d3_FogEnabled != 0) {
		lim = d3_SceneCtxData.d3_FogCutoffZ;
	}
	else {
		d3_SceneCtxData.d3_FogCutoffZ = d3_ViewportZFar;
		lim = d3_ViewportZFar;
	}
	if (b < lim) {
		d3_SetViewport(
			d3_SceneCtxData.d3_ViewportWidthF,
			d3_SceneCtxData.d3_ViewportHeightF,
			d3_SceneCtxData.d3_ViewportX,
			d3_FrameDepthBuffers.d3_ViewportY,
			d3_SceneCtxData.d3_ViewportZNear,
			b,
			d3_FrameDepthBuffers.d3_ProjectionDist,
			*(int*) &D3_VIEWPORT_SCREEN_WIDTH,
			*(int*) &D3_VIEWPORT_SCREEN_HEIGHT
		);
	}
	d3_InvalidateSceneRenderCache(0);
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x0043a6f0 */
/* ADDRESS: GOLDDE 0x0043a6f0 */
void d3_SetFog(float fog_start, float fog_end, int fog_color)
{
	char on;

	if (d3_HardwareRendering == 0 || !d3d_UsedCard.info.vertexFog) {
		return;
	}
	if (fog_start < fog_end) {
		on = 1;
		d3_SetFogRange(fog_start, fog_end);
		d3_ScanHeadStorage.d3_SceneFogStart = fog_start;
		d3_FrameDepthBuffers.d3_SceneFogEnd = fog_end;
	}
	else {
		on = 0;
		if (d3_FogEnabled != 0) {
			d3_SetViewport(
				d3_SceneCtxData.d3_ViewportWidthF,
				d3_SceneCtxData.d3_ViewportHeightF,
				d3_SceneCtxData.d3_ViewportX,
				d3_FrameDepthBuffers.d3_ViewportY,
				d3_SceneCtxData.d3_ViewportZNear,
				d3_SceneCtxData.d3_FogCutoffZ,
				d3_FrameDepthBuffers.d3_ProjectionDist,
				*(int*) &D3_VIEWPORT_SCREEN_WIDTH,
				*(int*) &D3_VIEWPORT_SCREEN_HEIGHT
			);
		}
		d3_ScanHeadStorage.d3_SceneFogStart = fog_start;
		d3_FrameDepthBuffers.d3_SceneFogEnd = fog_end;
	}
	d3_FogEnabled = on;
	d3_FogColor = fog_color;
}
#else

/* ADDRESS: GOLDTL 0x00438920 */
/* ADDRESS: GOLDDETL 0x00431b70 */
void d3_SetFog(float fog_start, float fog_end, int fog_color)
{
	char on;

	if (fog_start < fog_end) {
		on = 1;
		d3_SetFogRange(fog_start, fog_end);
		d3_ScanHeadStorage.d3_SceneFogStart = fog_start;
		d3_FrameDepthBuffers.d3_SceneFogEnd = fog_end;
		((FloatRenderStateFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			 ->vtbl->SetRenderState)((d3_Direct3DDevice8), 0x24, D3_FOG_START);
		((FloatRenderStateFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			 ->vtbl->SetRenderState)((d3_Direct3DDevice8), 0x25, D3_FOG_END);
	}
	else {
		on = 0;
		if (d3_FogEnabled != 0) {
			d3_SetViewport(
				d3_SceneCtxData.d3_ViewportWidthF,
				d3_SceneCtxData.d3_ViewportHeightF,
				d3_SceneCtxData.d3_ViewportX,
				d3_FrameDepthBuffers.d3_ViewportY,
				d3_SceneCtxData.d3_ViewportZNear,
				d3_SceneCtxData.d3_FogCutoffZ,
				d3_FrameDepthBuffers.d3_ProjectionDist,
				*(int*) &D3_VIEWPORT_SCREEN_WIDTH,
				*(int*) &D3_VIEWPORT_SCREEN_HEIGHT
			);
		}
		d3_ScanHeadStorage.d3_SceneFogStart = fog_start;
		d3_FrameDepthBuffers.d3_SceneFogEnd = fog_end;
	}
	d3_FogEnabled = on;
	d3_FogColor = fog_color;
}
#endif

#if defined(REBREW_GOLD)
/* Draws the sorted queue from the first entry to the last, one batch per texture. */
/* ADDRESS: GOLD 0x0043a7d0 */
/* ADDRESS: GOLDDE 0x0043a7d0 */
void d3_RenderSortedTrianglesHW(void)
{
	/* Writes one screen vertex of a clipped triangle; vertex_ names a pointer variable. Clobbers eax, ecx, edx, esi
	 * and edi. Asm because the original is (docs/handwritten-asm.md). A macro because native reads the caller's
	 * variable, not a copy. Order: 1 / z starts, then u, v, screen x and y, color and specular move, then 1 / z and the
	 * depth are stored. */
#ifdef NOASM
#define D3_EMIT_CLIPPED_VERTEX(out_, vertex_)                                                                          \
	do {                                                                                                               \
		D3_SCREEN_VERTEX* out = (out_);                                                                                \
		out->reciprocal_w = 1.0f / (vertex_)->z;                                                                       \
		out->u = (vertex_)->clip_u;                                                                                    \
		out->v = (vertex_)->clip_v;                                                                                    \
		out->x = (vertex_)->screen_x;                                                                                  \
		out->y = (vertex_)->screen_y;                                                                                  \
		out->color = (vertex_)->color;                                                                                 \
		out->specular = (vertex_)->status.specular;                                                                    \
		out->depth = ((vertex_)->z + d3_TriangleDepthOffset) * d3_DepthScale;                                          \
	} while (0)
#else
	/* clang-format off */
#define D3_EMIT_CLIPPED_VERTEX(out_, vertex_) \
	do { \
		float* v = &(vertex_)->clip_v; \
		float* u = &(vertex_)->clip_u; \
		D3_SCREEN_VERTEX* out = (out_); \
		__asm { mov edi, out } \
		__asm { mov esi, vertex_ } \
		__asm { mov ecx, u } \
		__asm { mov edx, v } \
		__asm { fld1 } \
		__asm { fdiv dword ptr [esi+8] } \
		__asm { mov eax, [ecx] } \
		__asm { mov [edi+24], eax } \
		__asm { mov eax, [edx] } \
		__asm { mov [edi+28], eax } \
		__asm { mov eax, [esi+16] } \
		__asm { mov [edi], eax } \
		__asm { mov eax, [esi+20] } \
		__asm { mov [edi+4], eax } \
		__asm { mov eax, [esi+64] } \
		__asm { mov [edi+16], eax } \
		__asm { mov eax, [esi+76] } \
		__asm { mov [edi+20], eax } \
		__asm { fstp dword ptr [edi+12] } \
		__asm { fld dword ptr [esi+8] } \
		__asm { fadd d3_TriangleDepthOffset } \
		__asm { fmul d3_DepthScale } \
		__asm { fstp dword ptr [edi+8] } \
	} while (0)
/* clang-format on */
#endif

	D3_SCREEN_VERTEX fan;
	D3_SCREEN_VERTEX* second;
	D3_SCREEN_VERTEX* third;
	D3_SCREEN_VERTEX* next;
	D3_QUEUE_VERTEX** list;
	D3_QUEUE_VERTEX* vertex;
	D3_QUEUE_TRIANGLE* triangle;
	D3_QUEUE_TEXTURE* texture;
	D3_CLIP_PLANES* planes;
	void* surface;
	void* buffer;
	float* triangle_uv;
	float near_depth;
	float reciprocal;
	int storage;
	int limit;
	unsigned int count;
	unsigned int k;
	int i;
	unsigned char environment;

	environment = 0;
	surface = 0;
	texture = 0;
	d3_FrameTextureBytes = 0;
	d3_TextureSwitchCount = 0;
	near_depth = d3_FrameDepthBuffers.d3_FrameMinDepth > 0.0f ? d3_FrameDepthBuffers.d3_FrameMinDepth : 0.0f;
	d3_DepthScale = 1.0f / (d3_FrameDepthBuffers.d3_FrameMaxDepth + 50.0f - near_depth);
	d3d_BeginScene(d3_FogEnabled, d3_FogColor, 1);
	storage = d3d_GetVertexBufferStorage(&buffer, &limit);
	limit -= 0x80;
	next = (D3_SCREEN_VERTEX*) buffer;
	count = 0;
	for (i = 0; i < d3_PolyListCount; i++) {
		triangle = ((D3_QUEUE_ENTRY*) d3_PolyList1)[i].triangle;
		planes = triangle->planes;
		triangle_uv = triangle->uv;
		if (texture != triangle->texture) {
			d3d_DrawTriangleList(storage, (int) buffer, count);
			storage = d3d_GetVertexBufferStorage(&buffer, &limit);
			limit -= 0x80;
			next = (D3_SCREEN_VERTEX*) buffer;
			count = 0;
			texture = triangle->texture;
			if (!d3_TexturingDisabled && texture != 0 && texture->surface != surface) {
				surface = texture->surface;
				d3d_LastResult = ((D3D_SET_TEXTURE) (*(void***) d3d_Device)[38])(d3d_Device, 0, surface);
				if (d3d_LastResult != 0) {
					d3d_LogResultError(
						"D:\\develop\\Units\\d3\\d3_engine.c",
						0x4c3,
						"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, oldtext)"
					);
				}
				d3_TextureSwitchCount++;
				if (texture->flags & 8) {
					d3_FrameTextureBytes +=
						(unsigned int) (texture->bits_per_pixel * texture->width * texture->width) >> 3;
				}
				else {
					d3_FrameTextureBytes +=
						(int) ((unsigned int) (texture->bits_per_pixel * texture->width * texture->width) *
							   (1.0f / 6.0f));
				}
			}
			if (texture != 0) {
				environment = texture->flags & 1;
				d3d_SetBlendAndAlphaState(
					texture->opacity < 0xff,
					texture->blend_flags & 1,
					(texture->blend_flags >> 1) & 1
				);
			}
		}
		if (texture != 0) {
			float scroll;

			d3_TriangleOffsetU =
				ts_texture_Globals.d3_TextureScrollVOffsets[texture->scroll_u & 0x1f] + triangle->offset_u;
			scroll = ts_texture_Globals.d3_TextureScrollUOffsets[texture->scroll_v & 0x1f];
			d3_TriangleOffsetV = scroll + triangle->offset_v;
		}
		else {
			d3_TriangleOffsetV = 0.0f;
			d3_TriangleOffsetU = 0.0f;
		}
		d3_TriangleDepthOffset = triangle->depth_offset - near_depth;
		if (((triangle->vertices[0]->status.clip_flags | triangle->vertices[2]->status.clip_flags |
			  triangle->vertices[1]->status.clip_flags) &
			 0x3f) +
				planes->mirrored ==
			0) {
			if (environment) {
				d3_EmitVertex(next++, triangle->vertices[0], &triangle->vertices[0]->env_u);
				d3_EmitVertex(next++, triangle->vertices[1], &triangle->vertices[1]->env_u);
				d3_EmitVertex(next++, triangle->vertices[2], &triangle->vertices[2]->env_u);
			}
			else {
				d3_EmitVertex(next++, triangle->vertices[0], triangle_uv);
				d3_EmitVertex(next++, triangle->vertices[1], triangle_uv + 2);
				d3_EmitVertex(next++, triangle->vertices[2], triangle_uv + 4);
			}
			count += 3;
		}
		else {
			d3_ClipVertexLists[0][0] = triangle->vertices[0];
			d3_ClipVertexLists[0][1] = triangle->vertices[1];
			d3_ClipVertexLists[0][2] = triangle->vertices[2];
			if (environment) {
				vertex = triangle->vertices[0];
				vertex->clip_u = d3_TriangleOffsetU + vertex->env_u;
				vertex->clip_v = d3_TriangleOffsetV + vertex->env_v;
				vertex = triangle->vertices[1];
				vertex->clip_u = d3_TriangleOffsetU + vertex->env_u;
				vertex->clip_v = d3_TriangleOffsetV + vertex->env_v;
				vertex = triangle->vertices[2];
				vertex->clip_u = d3_TriangleOffsetU + vertex->env_u;
				vertex->clip_v = d3_TriangleOffsetV + vertex->env_v;
			}
			else {
				vertex = triangle->vertices[0];
				vertex->clip_u = d3_TriangleOffsetU + triangle_uv[0];
				vertex->clip_v = d3_TriangleOffsetV + triangle_uv[1];
				vertex = triangle->vertices[1];
				vertex->clip_u = d3_TriangleOffsetU + triangle_uv[2];
				vertex->clip_v = d3_TriangleOffsetV + triangle_uv[3];
				vertex = triangle->vertices[2];
				vertex->clip_u = d3_TriangleOffsetU + triangle_uv[4];
				vertex->clip_v = d3_TriangleOffsetV + triangle_uv[5];
			}
			d3_ClipInputCount = 3;
			list = (D3_QUEUE_VERTEX**) d3_ClipVertexList((unsigned int*) planes);
			if (d3_ClipOutputCount >= 3) {
				d3_ClippedTriangleCount += d3_ClipOutputCount - 3;
				for (k = 0; k < d3_ClipOutputCount; k++) {
					vertex = list[k];
					if ((vertex->status.clip_flags & 0x80) == 0) {
						reciprocal = 1.0f / vertex->z;
						vertex->screen_x = d3_FrameDepthBuffers.d3_ProjectionDist * vertex->x * reciprocal +
										   d3_SceneCtxData.d3_ViewportCenterX;
						vertex->screen_y =
							d3_ScanHeadStorage.d3_ProjectionScaleY * vertex->y * reciprocal + d3_ViewportCenterY;
					}
				}
				vertex = list[0];
				D3_EMIT_CLIPPED_VERTEX(&fan, vertex);
				for (k = 1; k < d3_ClipOutputCount - 1; k++) {
					{
						int n;
						char* dst;
						char* src;
						n = sizeof(fan);
						src = (char*) &fan;
						dst = (char*) next++;
#ifdef NOASM
						{
							char* copy_dst_ = dst;
							const char* copy_src_ = src;
							int copy_len_ = (int) n;

							while (copy_len_-- > 0) {
								*copy_dst_++ = *copy_src_++;
							}
						}
#else
						/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte
						 * destination boundary, then dwords, then the tail. Clobbers ebx, ecx, esi
						 * and edi. Asm because the original likely used an inline asm copy macro,
						 * and no MSVC 6 memcpy spelling emits this sequence
						 * (docs/handwritten-asm.md). */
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
					second = next;
					vertex = list[k];
					D3_EMIT_CLIPPED_VERTEX(next++, vertex);
					third = next;
					vertex = list[k + 1];
					D3_EMIT_CLIPPED_VERTEX(next++, vertex);
					count += 3;
					if ((int) (triangle->one_sided - triangle->reversed - planes->mirrored) == 1 &&
						(fan.y - third->y) * (fan.x - second->x) < (fan.y - second->y) * (fan.x - third->x)) {
						next -= 3;
						count -= 3;
					}
				}
			}
		}
		if (count >= (unsigned int) limit) {
			d3d_DrawTriangleList(storage, (int) buffer, count);
			storage = d3d_GetVertexBufferStorage(&buffer, &limit);
			limit -= 0x80;
			next = (D3_SCREEN_VERTEX*) buffer;
			count = 0;
		}
	}
	d3d_DrawTriangleList(storage, (int) buffer, count);
	d3d_EndScene();
}
#endif

/* --- d3_RenderSortedTrianglesSW.c --- */
#if defined(REBREW_GOLD)
/* Rasterizer by mode; the renderer uses 3 for blended textures and 4 otherwise. */
void (*d3_SoftwareRasterizers[6])(D3_QUEUE_TRIANGLE* triangle);

char dd_LockDrawingBufferWithWait(void);
void dd_UnlockDrawingBuffer(void);

/* Draws the sorted queue from the last entry to the first. */
/* ADDRESS: GOLD 0x0043b080 */
/* ADDRESS: GOLDDE 0x0043b080 */
void d3_RenderSortedTrianglesSW(void)
{
	float clip_uv[14];
	D3_QUEUE_TRIANGLE clipped;
	D3_QUEUE_TRIANGLE* triangle;
	D3_QUEUE_TEXTURE* texture;
	D3_CLIP_PLANES* planes;
	D3_QUEUE_VERTEX** list;
	D3_QUEUE_VERTEX* vertex;
	float* uv;
	float reciprocal;
	unsigned int k;
	unsigned char environment;
	unsigned char clip_flags;
	int mode;
	int i;

	d3_TextureSwitchCount = 0;
	dd_LockDrawingBufferWithWait();
	for (i = d3_PolyListCount - 1; i >= 0; i--) {
		mode = 4;
#if defined(REBREW_GOLD)
		triangle = ((D3_QUEUE_ENTRY*) d3_PolyList1)[i].triangle;
#else
		triangle = g_fc2de0[i].triangle;
#endif
		environment = 0;
		texture = triangle->texture;
		planes = triangle->planes;
		uv = triangle->uv;
		if (texture != 0) {
			if (texture->opacity - (texture->blend_flags & 1) < 0xff) {
				mode = 3;
			}
			environment = texture->flags & 1;
		}
		clip_flags = triangle->vertices[0]->status.clip_flags | triangle->vertices[1]->status.clip_flags |
					 triangle->vertices[2]->status.clip_flags;
		if ((clip_flags & 0x3f) == 0 && planes->mirrored == 0) {
			if (environment) {
				vertex = triangle->vertices[0];
				uv[0] = vertex->env_u;
				uv[1] = vertex->env_v;
				vertex = triangle->vertices[1];
				uv[2] = vertex->env_u;
				uv[3] = vertex->env_v;
				vertex = triangle->vertices[2];
				uv[4] = vertex->env_u;
				uv[5] = vertex->env_v;
			}
			d3_SoftwareRasterizers[mode](triangle);
			continue;
		}
		d3_ClipVertexLists[0][0] = triangle->vertices[0];
		d3_ClipVertexLists[0][1] = triangle->vertices[1];
		d3_ClipVertexLists[0][2] = triangle->vertices[2];
		if (environment) {
			vertex = triangle->vertices[0];
			vertex->clip_u = vertex->env_u;
			vertex->clip_v = vertex->env_v;
			vertex = triangle->vertices[1];
			vertex->clip_u = vertex->env_u;
			vertex->clip_v = vertex->env_v;
			vertex = triangle->vertices[2];
			vertex->clip_u = vertex->env_u;
			vertex->clip_v = vertex->env_v;
		}
		else {
			vertex = triangle->vertices[0];
			vertex->clip_u = uv[0];
			vertex->clip_v = uv[1];
			vertex = triangle->vertices[1];
			vertex->clip_u = uv[2];
			vertex->clip_v = uv[3];
			vertex = triangle->vertices[2];
			vertex->clip_u = uv[4];
			vertex->clip_v = uv[5];
		}
		d3_ClipInputCount = 3;
		list = (D3_QUEUE_VERTEX**) d3_ClipVertexList((unsigned int*) planes);
		if (d3_ClipOutputCount < 3) {
			continue;
		}
		d3_ClippedTriangleCount += d3_ClipOutputCount - 3;
		for (k = 0; k < d3_ClipOutputCount; k++) {
			vertex = list[k];
			if ((vertex->status.clip_flags & 0x80) == 0) {
				reciprocal = 1.0f / vertex->z;
				vertex->screen_x = vertex->x * (d3_FrameDepthBuffers.d3_ProjectionDist * reciprocal) +
								   d3_SceneCtxData.d3_ViewportCenterX;
				vertex->screen_y = d3_ScanHeadStorage.d3_ProjectionScaleY * vertex->y * reciprocal + d3_ViewportCenterY;
			}
		}
		{
			int n;
			char* dst;
			n = sizeof(clipped);
			dst = (char*) &clipped;
#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) triangle;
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
				mov esi, triangle    ; esi = source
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
		vertex = list[0];
		clipped.vertices[0] = vertex;
		clipped.uv = clip_uv;
		clip_uv[0] = vertex->clip_u;
		clip_uv[1] = vertex->clip_v;
		for (k = 0; k < d3_ClipOutputCount - 2; k++) {
			vertex = list[k + 1];
			clipped.vertices[1] = vertex;
			clip_uv[2] = vertex->clip_u;
			clip_uv[3] = vertex->clip_v;
			vertex = list[k + 2];
			clipped.vertices[2] = vertex;
			clip_uv[4] = vertex->clip_u;
			clip_uv[5] = vertex->clip_v;
			d3_SoftwareRasterizers[mode](&clipped);
		}
	}
	dd_UnlockDrawingBuffer();
}

/* --- d3_RadixSortRenderEntries.c --- */
#if defined(REBREW_GOLD)
unsigned char* d3_RadixSource;
unsigned int d3_RadixHistogram[256];
unsigned char* d3_RadixDestination;
#else
extern unsigned char* d3_RadixSource;
extern unsigned int d3_RadixHistogram[256];
extern unsigned char* d3_RadixDestination;
#endif

/* ADDRESS: GOLD 0x0043b300 */
/* ADDRESS: GOLDDE 0x0043b300 */
void d3_RadixSortRenderEntries(unsigned int count, unsigned char short_keys)
{
	if (count <= 1) {
		return;
	}
	d3_RadixSource = d3_PolyList1;
	d3_RadixDestination = d3_PolyList2;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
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
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 0;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count1:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count1
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum1:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum1
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place1:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place1
		}
		/* clang-format on */
#endif
	}
	d3_RadixSource = d3_PolyList2;
	d3_RadixDestination = d3_PolyList1;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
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
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 1;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count2:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count2
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum2:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum2
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place2:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place2
		}
		/* clang-format on */
#endif
	}
	if (short_keys) {
		return;
	}
	d3_RadixSource = d3_PolyList1;
	d3_RadixDestination = d3_PolyList2;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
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
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill3         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill3:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 2;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count3:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count3
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum3:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum3
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place3:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place3
		}
		/* clang-format on */
#endif
	}
	d3_RadixSource = d3_PolyList2;
	d3_RadixDestination = d3_PolyList1;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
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
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill4         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill4:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 3;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count4:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count4
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum4:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum4
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place4:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place4
		}
		/* clang-format on */
#endif
	}
}

/* --- d3_FlushRenderQueues.c --- */

/* ADDRESS: GOLD 0x0043b600 */
/* ADDRESS: GOLDDE 0x0043b600 */
void d3_FlushRenderQueues(void)
{
	unsigned char flag = d3_HardwareRendering;

	d3_ClippedTriangleCount = 0;
	if (flag != 0) {
		d3_RadixSortRenderEntries(d3_PolyListCount, 1);
		d3_RenderSortedTrianglesHW();
	}
	else {
		d3_RadixSortRenderEntries(d3_PolyListCount, 0);
		d3_RenderSortedTrianglesSW();
	}
	d3_PolyListCount = 0;
	d3_FrameSubmittedFaceCount = 0;
	d3_FrameSubmittedVertexCount = 0;
	d3_FrameVisibleVertexCount = 0;
#if defined(REBREW_GOLD)
	d3_PolyListWritePtr = (int*) d3_PolyList1;
#else
	d3_PolyListWritePtr = (int*) g_fc2de0;
#endif
}
#endif

/* --- d3_GetLastRenderedFaceCount.c --- */
extern int d3_LastRenderedFaceCount;
extern int d3_LastFrameFaceCount;
extern int d3_LastRenderedVertexCount;
extern int d3_LastFrameVertexCount;
extern int d3_LastFramePolyCount;
extern int d3_LastSceneAuxStat;
extern int d3_LastSceneStat;
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00438a10 */
int d3_GetLastRenderedFaceCount(void)
{
	return d3_LastRenderedFaceCount;
}

/* --- d3_GetLastFrameFaceCount.c --- */
/* ADDRESS: GOLDTL 0x00438a20 */
int d3_GetLastFrameFaceCount(void)
{
	return d3_LastFrameFaceCount;
}

/* --- d3_GetAuxiliaryFrameStatistic.c --- */
/* ADDRESS: GOLDTL 0x00438a30 */
int d3_GetAuxiliaryFrameStatistic(void)
{
	return d3_AuxiliaryFrameStat;
}

/* --- d3_GetLastRenderedVertexCount.c --- */
/* ADDRESS: GOLDTL 0x00438a40 */
int d3_GetLastRenderedVertexCount(void)
{
	return d3_LastRenderedVertexCount;
}

/* --- d3_GetLastFrameStats.c --- */
/* ADDRESS: GOLDTL 0x00438a50 */
int d3_GetLastFramePolyCount(void)
{
	return d3_LastFramePolyCount;
}

/* ADDRESS: GOLDTL 0x00438a60 */
int d3_GetLastSceneAuxiliaryStatistic(void)
{
	return d3_LastSceneAuxStat;
}

/* ADDRESS: GOLDTL 0x00438a70 */
int d3_GetLastSceneStatistic(void)
{
	return d3_LastSceneStat;
}
#endif

/* --- d3_InvalidateNodeRenderCacheCallback.c --- */
/* ADDRESS: GOLD 0x0043b670 */
/* ADDRESS: GOLDTL 0x00438a80 */
/* ADDRESS: GOLDDETL 0x00431c60 */
/* ADDRESS: GOLDDE 0x0043b670 */
char d3_InvalidateNodeRenderCacheCallback(char* object, char clearBit)
{
	*(unsigned char*) (object + OBJECT_LIST_FLAGS) |= 4;
	if (clearBit != 0) {
		*(unsigned char*) (object + OBJECT_CACHE_FLAG_OFF) &= ~OBJECT_CACHE_FLAG;
	}
	*(unsigned char*) (object + OBJECT_CACHE_FLAG2_OFF) &= ~OBJECT_CACHE_FLAG2;
	return 1;
}

/* --- d3_InvalidateSubTreeFlags.c --- */
/* ADDRESS: GOLDDETL 0x00431ca0 */
/* ADDRESS: GOLDDE 0x0043b6b0 */
void d3_InvalidateSubTreeFlags(int node, int clearBit)
{
	d3_VisitSceneObjects(
		*(char**) &d3_ActiveScene,
		(char*) node,
		0x1ff,
		(char (*)(char*, void*)) d3_InvalidateNodeRenderCacheCallback,
		(void*) (clearBit & 0xff)
	);
}

/* --- d3_InvalidateSceneRenderCache.c --- */
extern int d3s_BuildingPointCount;
extern int d3s_BuildingPolyCount;
#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x0043b6e0 */
/* ADDRESS: GOLDDE 0x0043b6e0 */
void d3_InvalidateSceneRenderCache(unsigned char a)
{
	d3_VisitSceneObjects(
		*(char**) &d3_ActiveScene,
		0,
		0x1ff,
		(char (*)(char*, void*)) d3_InvalidateNodeRenderCacheCallback,
		(void*) (unsigned int) a
	);
	if (*(void**) &d3_ActiveSky != 0) {
		d3_InvalidateSkyGrid(*(void**) &d3_ActiveSky, 0);
	}
	if (*(char**) &d3_CurrentFloor != 0) {
		(*(D3_FLOOR_GOLD**) &d3_CurrentFloor)->renderFlags.c |= 1;
	}
	if (*(char**) &D3_FRAME_VERTEX_COUNT != 0 && *(char**) (*(char**) &D3_FRAME_VERTEX_COUNT + 0x1ec) != 0) {
		*(int*) (*(char**) (*(char**) &D3_FRAME_VERTEX_COUNT + 0x1ec) + 0x100) = 0;
		*(int*) (*(char**) (*(char**) &D3_FRAME_VERTEX_COUNT + 0x1ec) + 0xfc) = 0;
		(*(unsigned char**) &D3_FRAME_VERTEX_COUNT)[0x210] |= 4;
		(*(unsigned char**) &D3_FRAME_VERTEX_COUNT)[0x213] &= 0xfe;
		d3s_BuildingPolyCount = 0;
		d3s_BuildingPointCount = 0;
	}
}
#else

/* forward decl removed: d3_InvalidateNodeRenderCacheCallback defined above */
/* forward decl removed: d3_VisitSceneObjects defined above */
/* forward decl removed: d3_ResetSkyDomeNormals from d3_object.h */

/* ADDRESS: GOLDTL 0x00438af0 */
/* ADDRESS: GOLDDETL 0x00431cd0 */
void d3_InvalidateSceneRenderCache(unsigned char a)
{
	d3_VisitSceneObjects(
		(char*) d3_ActiveScene,
		0,
		0x1ff,
		(char (*)(char*, void*)) d3_InvalidateNodeRenderCacheCallback,
		(void*) (unsigned int) a
	);
	if (d3_ActiveSky != 0) {
		d3_InvalidateSkyGrid((char*) d3_ActiveSky, 0);
	}
	if (((char*) d3_CurrentFloor) != 0) {
		((D3_FLOOR_TL*) d3_CurrentFloor)->renderFlags |= 1;
	}
}

#endif

/* --- d3_SetNodePosition.c --- */

void d3_InvalidateSceneRenderCache(unsigned char a);
/* forward decl removed: d3_InvalidateSubTreeFlags defined above */
/* forward decl removed: d3_TraverseSceneObjects defined above */
/* forward decl removed: d3_ClearAuxSlotState from header */

/* ADDRESS: GOLDTL 0x00438b40 */
/* ADDRESS: GOLDDETL 0x00431d20 */
/* ADDRESS: GOLDDE 0x0043b790 */
void d3_SetNodePosition(char* p, int* v)
{
	if (p == (d3_ActiveCamera)) {
		d3_InvalidateSceneRenderCache(1);
	}
	else {
		d3_InvalidateSubTreeFlags((int) p, 1);
	}
	d3_TraverseSceneObjects((char*) d3_ActiveScene, p, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
	*(int*) (p + 0x4c) = v[0];
	*(int*) (p + 0x50) = v[1];
	*(int*) (p + 0x54) = v[2];
}

/* --- d3_SetNodePositionXYZ.c --- */
/* forward decl removed: d3_SetNodePosition defined above */

/* ADDRESS: GOLD 0x0043b7f0 */
/* ADDRESS: GOLDTL 0x00438ba0 */
/* ADDRESS: GOLDDETL 0x00431d80 */
/* ADDRESS: GOLDDE 0x0043b7f0 */
void d3_SetNodePositionXYZ(int node, int x, int y, int z)
{
	int pos[4];
	pos[0] = x;
	pos[1] = y;
	pos[2] = z;
	d3_SetNodePosition((char*) node, pos);
}

/* --- d3_SetNodeScale.c --- */

/* forward decl removed: d3_InvalidateSubTreeFlags defined above */
/* forward decl removed: d3_TraverseSceneObjects defined above */
/* forward decl removed: d3_ClearAuxSlotState from header */

/* ADDRESS: GOLDTL 0x00438bd0 */
void d3_SetNodeScale(char* p, int* v)
{
	d3_InvalidateSubTreeFlags((int) p, 1);
	d3_TraverseSceneObjects((char*) d3_ActiveScene, p, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
	*(int*) (p + 0x6c) = v[0];
	*(int*) (p + 0x70) = v[1];
	*(int*) (p + 0x74) = v[2];
}

/* --- d3_SetNodeScaleXYZ.c --- */

void d3_SetNodeScaleXYZ(int scene_node, int scale_x, int scale_y, int scale_z)
{
	int scale_xyz[4];

	scale_xyz[0] = scale_x;
	scale_xyz[1] = scale_y;
	scale_xyz[2] = scale_z;
	d3_SetNodeScale((char*) scene_node, scale_xyz);
}

/* --- d3_SetObjectPosition.c --- */

/* forward decl removed: d3_InvalidateSubTreeFlags defined above */
/* forward decl removed: d3_TraverseSceneObjects defined above */
/* forward decl removed: d3_ClearAuxSlotState from header */

/* ADDRESS: GOLDDETL 0x00431db0 */
/* ADDRESS: GOLDDE 0x0043b820 */
void d3_SetObjectOffset(char* o, int* v)
{
	d3_InvalidateSubTreeFlags((int) o, 1);
	d3_TraverseSceneObjects((char*) d3_ActiveScene, o, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
	*(int*) (o + 0x78) = v[0];
	*(int*) (o + 0x7c) = v[1];
	*(int*) (o + 0x80) = v[2];
}

/* --- d3_SetObjectPositionXYZ.c --- */
typedef struct {
	int a;
	int b;
	int c;
	int d;
} D3_OBJ_POS_ARG;

/* ADDRESS: GOLDTL 0x00438c80 */
void d3_SetObjectPositionXYZ(int a, int b, int c, int d)
{
	D3_OBJ_POS_ARG t;

	t.a = b;
	t.b = c;
	t.c = d;
	d3_SetObjectOffset((char*) a, (int*) &t);
}

/* --- d3_SetObjectRotation.c --- */

/* forward decl removed: d3_InvalidateSubTreeFlags defined above */
/* forward decl removed: d3_BuildEulerRotationMatrix defined above */
/* forward decl removed: d3_TraverseSceneObjects defined above */
/* forward decl removed: d3_ClearAuxSlotState from header */

/* ADDRESS: GOLDDETL 0x00431df0 */
/* ADDRESS: GOLDDE 0x0043b860 */
void d3_SetObjectRotation(char* o, int* v)
{
	float n[4];
	float* p;

	d3_InvalidateSubTreeFlags((int) o, 1);
	p = (float*) (o + 0x84);
	*(int*) p = v[0];
	*(int*) (o + 0x88) = v[1];
	*(int*) (o + 0x8c) = v[2];
	if (*(int*) (o + 0x218) != 3) {
		d3_BuildEulerRotationMatrix(p, (float*) (o + 0x18c));
		d3_TraverseSceneObjects((char*) d3_ActiveScene, o, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
		return;
	}
	if (o == (d3_ActiveCamera)) {
		d3_InvalidateSceneRenderCache(0);
	}
	n[0] = -p[0];
	n[1] = -*(float*) (o + 0x88);
	n[2] = -*(float*) (o + 0x8c);
	d3_BuildEulerRotationMatrix(n, (float*) (o + 0x18c));
}

/* --- d3_SetObjectEulerRotation.c --- */
/* forward decl removed: d3_SetObjectRotation defined below */

/* ADDRESS: GOLDDETL 0x00431eb0 */
/* ADDRESS: GOLDDE 0x0043b920 */
void d3_SetObjectEulerRotation(int object, int x, int y, int z)
{
	int buf[3];

	buf[0] = x;
	buf[1] = y;
	buf[2] = z;
	d3_SetObjectRotation((char*) object, (int*) buf);
}

/* --- d3_SetViewport.c --- */
#ifdef REBREW_GOLD
#if defined(REBREW_GOLD)
int d3_ViewportBottomFixed16;
float d3_ViewportAspectScale;
#else
extern int d3_ViewportBottomFixed16;
extern float d3_ViewportAspectScale;
#endif

void d3d_SetViewportProjection(float, float, float, float, float, float);
void d3_UpdateViewFrustum(void);
/* forward decl removed: d3_InvalidateSceneRenderCache defined above */
/* ADDRESS: GOLD 0x0043b950 */
/* ADDRESS: GOLDDE 0x0043b950 */
void d3_SetViewport(float w, float h, float x, float y, float znear, float zfar, float dist, int sw, int sh)
{
	int left;
	int top;
	int right;
	int bottom;

	if (d3_SceneCtxData.d3_ViewportWidthF == w && d3_SceneCtxData.d3_ViewportHeightF == h &&
		d3_RootData.d3_ViewportRect[0] == x && d3_RootData.d3_ViewportRect[1] == y &&
		d3_FrameDepthBuffers.d3_ProjectionDist == dist && d3_SceneCtxData.d3_ViewportZNear == znear &&
		d3_ViewportZFar == zfar && *(int*) &D3_VIEWPORT_SCREEN_WIDTH == sw &&
		*(int*) &D3_VIEWPORT_SCREEN_HEIGHT == sh) {
		return;
	}

	if (d3_HardwareAvailable) {
		d3d_SetViewportProjection(w, h, x, y, znear, zfar);
	}

	*(int*) &D3_VIEWPORT_SCREEN_WIDTH = sw;
	*(int*) &D3_VIEWPORT_SCREEN_HEIGHT = sh;
	d3_SceneCtxData.d3_ViewportWidthF = w;
	d3_SceneCtxData.d3_ViewportHeightF = h;
	d3_SceneCtxData.d3_ViewportCenterX = (d3_SceneCtxData.d3_ViewportHalfWidth = w * 0.5f) + x;
	d3_ViewportBottomFixed16 = (int) ((h + y) * 65536.0f);
	d3_SceneCtxData.d3_ViewportZNear = znear;
	d3_ViewportZFar = zfar;
	d3_ViewportCenterY = (d3_SceneCtxData.d3_ViewportHalfHeight = h * 0.5f) + y;
	D3_INV_VIEWPORT_ZFAR = 1.0f / zfar;
	left = (int) (x + 0.5f);
	top = (int) (y + 0.5f);
	right = (int) (w + x);
	bottom = (int) (h + y);
	if (left != d3_RootData.d3_ViewportRect[0] || right != d3_RootData.d3_ViewportRect[2] ||
		top != d3_RootData.d3_ViewportRect[1] || bottom != d3_RootData.d3_ViewportRect[3]) {
		d3_RootData.d3_ViewportRect[0] = left;
		d3_RootData.d3_ViewportRect[1] = top;
		d3_RootData.d3_ViewportRect[2] = right;
		d3_RootData.d3_ViewportRect[3] = bottom;
		dd_BackBufferCleared = 0;
		dd_BackBufferPresented = 0;
	}
	d3_SceneCtxData.d3_ViewportX = x;
	d3_FrameDepthBuffers.d3_ViewportY = y;
	d3_ViewportAspectScale = 1.0f;
	d3_ScanHeadStorage.d3_ProjectionScaleY = dist * -1.0f;
	d3_FrameDepthBuffers.d3_ProjectionDist = dist;
	d3_UpdateViewFrustum();
	d3_InvalidateSceneRenderCache(0);
}
#else
/* Sets the 3D viewport (size, origin, depth range, view distance, screen
 * mode) and rebuilds the projection when anything changed. */
/* ADDRESS: GOLDTL 0x00438da0 */
/* ADDRESS: GOLDDETL 0x00431ee0 */
void d3_SetViewport(float w, float h, float x, float y, float znear, float zfar, float dist, int sw, int sh)
{
	int left;
	int top;
	int right;
	int bottom;

	if (d3_SceneCtxData.d3_ViewportWidthF == w && d3_SceneCtxData.d3_ViewportHeightF == h &&
		d3_RootData.d3_ViewportRect[0] == x && d3_RootData.d3_ViewportRect[1] == y &&
		d3_FrameDepthBuffers.d3_ProjectionDist == dist && d3_SceneCtxData.d3_ViewportZNear == znear &&
		d3_ViewportZFar == zfar && (*(int*) &D3_VIEWPORT_SCREEN_WIDTH) == sw &&
		(*(int*) &D3_VIEWPORT_SCREEN_HEIGHT) == sh) {
		return;
	}
	(*(int*) &D3_VIEWPORT_SCREEN_WIDTH) = sw;
	(*(int*) &D3_VIEWPORT_SCREEN_HEIGHT) = sh;
	d3_SceneCtxData.d3_ViewportWidthF = w;
	d3_SceneCtxData.d3_ViewportHeightF = h;
	d3_SceneCtxData.d3_ViewportZNear = znear;
	d3_ViewportZFar = zfar;
	d3_SceneCtxData.d3_ViewportCenterX = (d3_SceneCtxData.d3_ViewportHalfWidth = w * 0.5f) + x;
	d3_SceneCtxData.d3_ViewportX = x;
	d3_FrameDepthBuffers.d3_ViewportY = y;
	d3_ViewportCenterY = (d3_SceneCtxData.d3_ViewportHalfHeight = h * 0.5f) + y;
	D3_INV_VIEWPORT_ZFAR = 1.0f / zfar;
	d3_ModelListTables.d3_ViewportAspectRatio = sh * 4.0f / (sw * 3.0f);
	d3_FrameDepthBuffers.d3_ProjectionDist = dist;
	d3_ScanHeadStorage.d3_ProjectionScaleY = d3_ModelListTables.d3_ViewportAspectRatio * dist * -1.0f;
	left = (x + 0.5f);
	top = (y + 0.5f);
	right = (w + x);
	bottom = (h + y);
	if (left != d3_RootData.d3_ViewportRect[0] || right != d3_RootData.d3_ViewportRect[2] ||
		top != d3_RootData.d3_ViewportRect[1] || bottom != d3_RootData.d3_ViewportRect[3]) {
		d3_RootData.d3_ViewportRect[0] = left;
		d3_RootData.d3_ViewportRect[1] = top;
		d3_RootData.d3_ViewportRect[2] = right;
		d3_RootData.d3_ViewportRect[3] = bottom;
	}
	d3_UpdateViewFrustum();
	d3_SetViewportAndProjection(D3_FRUSTUM_HALF_FOV_Y + D3_FRUSTUM_HALF_FOV_Y, w / h, w, h, x, y, znear, zfar);
	d3_InvalidateSceneRenderCache(0);
}
#endif

/* --- d3_SetProjectionDistance.c --- */
#if !defined(REBREW_GOLD)
/* forward decl removed: d3_InvalidateSceneRenderCache defined above */

/* ADDRESS: GOLDTL 0x00438fc0 */
void d3_SetProjectionDistance(float v)
{
	register float t;

	if (!(v > 0.0)) {
		return;
	}
	if (v == d3_FrameDepthBuffers.d3_ProjectionDist) {
		return;
	}
	t = d3_ModelListTables.d3_ViewportAspectRatio;
	d3_FrameDepthBuffers.d3_ProjectionDist = v;
	t *= v;
	d3_ScanHeadStorage.d3_ProjectionScaleY = t * -1.0f;
	d3_UpdateViewFrustum();
	d3_InvalidateSceneRenderCache(0);
}
#endif

/* --- d3_SetHardwareRendering.c --- */
#ifdef REBREW_GOLD
void d3_ResetFloorTileCache(void);
void d3_InvalidateSkyGrid(char*, char);
void UpdateSceneLighting(unsigned char);

/* Inferred name; switches between hardware and software scene rendering. */
/* ADDRESS: GOLD 0x0043bb70 */
/* ADDRESS: GOLDDE 0x0043bb70 */
void d3_SetHardwareRendering(int enabled)
{
	unsigned int old;
	unsigned char active;

	old = *(unsigned int*) &d3_HardwareRendering & 255;
	if (d3_HardwareAvailable != 0 && enabled != 0) {
		active = d3_Initialized;
		d3_HardwareRendering = 1;
		if (active != 0) {
			d3_TraverseSceneObjects(*(char**) &d3_ActiveScene, 0, 0x40, (void (*)(char*)) d3_CleanupObjectAuxSlots);
		}
		d3_ResetFloorTileCache();
		if (d3_ActiveSky != 0) {
			d3_InvalidateSkyGrid((char*) d3_ActiveSky, 1);
		}
	}
	else {
		d3_HardwareRendering = 0;
	}
	if (old != (*(unsigned int*) &d3_HardwareRendering & 255) && d3_Initialized != 0) {
		d3_InvalidateSceneRenderCache(0);
		d3_ReloadAllTextures(1, 0);
		UpdateSceneLighting(1);
	}
}
#endif

/* --- d3_Init.c --- */
#ifdef REBREW_GOLD
extern char d3_AnimListTailSentinel[360];
extern unsigned int d3s_ShadowCellCount;
extern unsigned char dd_BlueBits;
extern unsigned char dd_GreenBits;
extern unsigned char dd_RedBits;
double atan2(double, double);
#pragma intrinsic(atan2)

/* Gold renderer configuration block (0x60 bytes). */
typedef struct {
	unsigned int w;
	unsigned int h;
	int driver;
	int mode;
	int useD3D;
	unsigned char b14;
	char pad15[3];
	int polyCount;
	int texA;
	int f20;
	int texB;
	int f28;
	int f2c;
	unsigned char b30;
	char pad31[3];
	int tileShift;
	unsigned char b38;
	char pad39[3];
	unsigned char b3c;
	char pad3d[3];
	int shadowBpp;
	float x;
	float y;
	float cw;
	float ch;
	float f54;
	float f58;
	float f5c;
} D3C_52_D3_INIT_CONFIG;
/* SIZE 0x60 */

void d2_NoOp(void);
int rand(void);
char dd_SelectDirectDrawDriver(int mode, int driver, int a2, int a3);
char dd_InitDisplayMode(unsigned int w, unsigned int h, int driver, int mode, int a2, int a3, unsigned char flags);
void dd_SetSoftwareClipRect(int x0, int y0, int x1, int y1);
void d3_InitSineTable(int count, int lights);
void d3_InitFloorTileRenderer(int a, unsigned int b, unsigned char c, unsigned char d);
void d3_InitShadowSystem(int bpp, int a, int b, int c, int d, int e, int f);
void d3_AddObjectDrawData(D3_OBJECT_VIEW_GOLD* o);
void d3_AllocObjectGeometry(char* geometry);
void d3_SetHardwareRendering(int on);
void d3_SetViewport(float, float, float, float, float, float, float, int, int);
void d3_ResetRenderGeometryScratch(void);

extern char d3_ModelListTailSentinel[];
#else
#pragma intrinsic(atan2)

typedef struct {
	unsigned int w;
	unsigned int h;
	char pad8[0x18 - 8];
	int a18;
	int a1c;
	char pad20[0x28 - 0x20];
	unsigned char b28;
	char pad29[0x30 - 0x29];
	unsigned char b30;
	char pad31[3];
	unsigned char b34;
	char pad35[3];
	int bpp;
	float x;
	float y;
	float cw;
	float ch;
	float f4c;
	float f50;
	float f54;
} D3C_52_D3_INIT_CONFIG;
/* SIZE 0x58 */

void d3_SetZEnableMode(char on);
void d3_SetViewport(float, float, float, float, float, float, float, int, int);
#endif

/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary, then
 * dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi and edi it
 * sees used. Asm because the original likely used an inline asm copy macro, and no MSVC 6 memcpy
 * spelling emits this sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x0043bc20 */
/* ADDRESS: GOLDDE 0x0043bc20 */
/* ADDRESS: GOLDTL 0x00439020 */
/* ADDRESS: GOLDDETL 0x00432100 */
char d3_Init(D3C_52_D3_INIT_CONFIG* cfg, int window, int instance)
{
#ifdef REBREW_GOLD
	unsigned char* p;
	int row;
	int i;
	int pass;
	unsigned char a;
	unsigned char b;
	unsigned char t;

	d3_EditorModeEnabled = d3_HardwareAvailable = 0;
	{
		int len;

		len = 0x60;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) &d3_InitConfig;
			const char* copy_src_ = (const char*) (cfg);
			int copy_len_ = (int) (len);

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
		__asm {
			mov edi, offset d3_SceneCtxData + 0xf720    ; edi = destination
			mov esi, cfg               ; esi = source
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
	if ((*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).x +
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).cw >
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).w) {
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).x =
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).w -
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).cw;
	}
	if ((*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).y +
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).ch >
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).h) {
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).y =
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).h -
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).ch;
	}
	if (((*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).mode == 0 ||
		 (*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).mode == 2 ||
		 (*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).mode == 4) &&
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).useD3D != 0) {
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).useD3D = 0;
	}
	if ((*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).mode != 0) {
		if (!dd_SelectDirectDrawDriver(
				(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).mode,
				(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).driver,
				window,
				instance
			)) {
			return 0;
		}
		if (!(!(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).useD3D)) {
			d3_HardwareAvailable = d3d_SelectRenderDevice(
				(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).driver,
				(HWND) window,
				instance
			);
		}
		else {
			d3_HardwareAvailable = 0;
		}
	}
	if (!dd_InitDisplayMode(
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).w,
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).h,
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).driver,
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).mode,
			window,
			instance,
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).b14
		)) {
		return 0;
	}
	for (p = (unsigned char*) ((char*) d3_ClipVertices + 0x4c); (int) p < ((int) &d3_ClipVertices + 0x284c);
		 p += 0x50) {
		*p &= 0x7f;
	}
	D3_DEFAULT_EFFECT_MATERIAL = 6;
	*(char*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x4) = 0;
	*(char*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x5) = 0;
	dd_SetSoftwareClipRect(
		(int) (*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).cw,
		(int) (*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).ch,
		(int) ((*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).cw +
			   (*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).x - 1.0f),
		(int) ((*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).ch +
			   (*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).y - 1.0f)
	);
	*(void**) d3_SoftwareRasterizers = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x4) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0xc) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x8) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x10) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x14) = (void*) d2_NoOp;
	d3_PolyList1 = m_alloc((*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).polyCount * 8, "d3:PolyList1");
	d3_PolyList2 = m_alloc((*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).polyCount * 8, "d3:PolyList2");
	*(void**) &d3_PolyListWritePtr = d3_PolyList1;
	d3_PolyListCount = 0;
	*(unsigned char*) ((char*) d3_RootData.d3_SceneRootSentinel + 0x213) |= 8;
	*(unsigned char*) ((char*) &(*(char*) (&d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel)) + 0x213) |= 8;
	d3_InitSceneObject((char*) &(*(char*) (&d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel)));
	d3_InitSceneObject((char*) d3_RootData.d3_SceneRootSentinel);
	*(int*) ((char*) &(*(char*) (&d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel)) + 0x1f0) =
		(int) d3_RootData.d3_SceneRootSentinel;
	*(int*) ((char*) d3_RootData.d3_SceneRootSentinel + 0x1f4) =
		((int) &(*(char*) (&d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel)));
	*(int*) &d3_ActiveCamera = 0;
	*(int*) &(*(char**) ((char*) D3_MODEL_LIST_END_SENTINEL + 0x1f8)) = (int) D3_MODEL_LIST_SENTINEL;
	*(int*) ((char*) D3_MODEL_LIST_SENTINEL + 0x1fc) = 0;
	*(int*) (d3_ModelListTailSentinel + 0x200) = 0;
	*(int*) ((char*) D3_MODEL_LIST_SENTINEL + 0x200) = (int) d3_ModelListTailSentinel;
	*(int*) ((char*) d3_SceneCtxData.d3_AnimListSentinel + 0x160) = 0;
	*(int*) ((int) &d3_AnimListTailSentinel + 0x164) = 0;
	*(int*) &(*(char**) ((char*) d3_AnimListTailSentinel + 0x160)) = (int) d3_SceneCtxData.d3_AnimListSentinel;
	*(int*) &(*(char**) ((char*) d3_SceneCtxData.d3_AnimListSentinel + 0x164)) = ((int) d3_AnimListTailSentinel);
	d3_ObjectBasePathDir = 0;
	d3_InitSineTable(0x200, 1);
	d3_CurrentTick = 0;
	(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).f20 = 0;
	d3_InitTextures(
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).texA,
		0,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).texB,
		0x40
	);
	if (d3_HardwareAvailable) {
		d3_HardwareAvailable = d3d_CreateRenderDevice(
			8,
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).f2c,
			dd_RedBits + dd_GreenBits + dd_BlueBits,
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).f28
		);
		if (d3_HardwareAvailable) {
			d3d_ApplyRenderOptions((D3D_RENDER_OPTIONS*) d3_DefaultRenderStateFlags);
			d3_SetZEnable(1);
			d3_FogColor = 0;
			d3_TextureMipSkip = (*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).b3c;
		}
	}
	d3_InitFloorTileRenderer(
		0x400,
		0x40 >> (*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).tileShift,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).b38,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).b30
	);
	d3_InitShadowSystem(
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).shadowBpp,
		0x80,
		0x40,
		0x20,
		0,
		0x40,
		0x20
	);
	InitColorTable();
	(*(char**) &D3_FRAME_VERTEX_COUNT) = d3_SpawnObject(4, "shadow_fake");
	*(int*) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x214) = 3;
	*(unsigned char*) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x211) |= 0x20;
	d3_AddObjectDrawData((void*) (*(char**) &D3_FRAME_VERTEX_COUNT));
	*(unsigned char*) (*(char**) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x1ec) + 0x96c) = 1;
	*(char**) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x1cc) =
		*(char**) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x1ec) + 0xf4;
	*(int*) (*(char**) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x1cc) + 0x10) = 0;
	*(int*) (*(char**) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x1cc) + 8) = (d3s_ShadowCellCount >> 4) * 25;
	*(int*) (*(char**) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x1cc) + 0xc) = *(int*) &d3s_ShadowCellCount * 2;
	d3_AllocObjectGeometry(*(char**) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x1cc));
	*(int*) (*(char**) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x1cc) + 8) = 0;
	*(int*) (*(char**) ((*(char**) &D3_FRAME_VERTEX_COUNT) + 0x1cc) + 0xc) = 0;
	d3_SetHardwareRendering(*(int*) &d3_HardwareAvailable & 0xff);
	d3_Initialized = 1;
	d3_SetViewport(
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).x,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).y,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).cw,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).ch,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).f54,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).f58,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).f5c,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).w,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).h
	);
	d3_CurrentContextIndex = 0;
	d3_SceneCtxData.d3_ViewportHalfFovX =
		atan2(d3_SceneCtxData.d3_ViewportHalfWidth, d3_FrameDepthBuffers.d3_ProjectionDist);
	d3_SceneCtxData.d3_ViewportHalfFovY =
		atan2(d3_SceneCtxData.d3_ViewportHalfHeight, d3_ScanHeadStorage.d3_ProjectionScaleY);
	{
		int len;

		len = 0xf800;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_Universes;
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
		__asm {
			mov edi, offset d3_SceneCtxData    ; edi = destination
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
#endif
	}
	for (row = 0; row < 0x100; row++) {
		for (i = 0; i < 0x100; i++) {
			d3_FloorNoise[row][i] = (rand() << 8) / 0x7fff;
		}
	}
	for (pass = 15; pass != 0; pass--) {
		for (row = 0; row < 0x100; row++) {
			for (i = 0; i < 0x100; i++) {
				a = (rand() << 8) / 0x7fff;
				b = (rand() << 8) / 0x7fff;
				t = d3_FloorNoise[a][b];
				d3_FloorNoise[a][b] = d3_FloorNoise[row][i];
				d3_FloorNoise[row][i] = t;
			}
		}
	}
	d3_ResetRenderGeometryScratch();
	return 1;
#else
	unsigned int n;

	d3_EditorModeEnabled = 0;
	{
		int len;

		len = 0x58;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (&d3_InitConfig);
			const char* copy_src_ = (const char*) (cfg);
			int copy_len_ = (int) (len);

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
		__asm {
			mov edi, offset d3_SceneCtxData + 0xf720 ; edi = destination
			mov esi, cfg                  ; esi = source
			mov ebx, len                  ; ebx = byte count
			lea ecx, [edi+edi*2]          ; ecx = 3 * destination
			and ecx, 3                    ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                  ; bytes left after the head
			jle short L1                  ; too short for the aligned path: do it all bytewise
			rep movsb                     ; copy one byte at a time
			mov ecx, ebx                  ; ecx = bytes after the head
			and ebx, 3                    ; ebx = tail bytes
			shr ecx, 2                    ; ecx = whole dwords
			rep movsd                     ; copy four bytes at a time
		L1:
			add ecx, ebx                  ; ecx = remaining bytes
			rep movsb                     ; copy one byte at a time
		}
#endif
	}
	if ((*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).x +
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).cw >
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).w) {
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).x =
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).w -
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).cw;
	}
	if ((*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).y +
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).ch >
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).h) {
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).y =
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).h -
			(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).ch;
	}
	(*(char*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x4)) = 0;
	(*(char*) ((char*) &D3_DEFAULT_EFFECT_MATERIAL + 0x5)) = 0;
	d3_ModelListTables.d3_RenderedFaceCount = 0;
	D3_DEFAULT_EFFECT_MATERIAL = 6;
	(*(unsigned char*) ((char*) d3_RootData.d3_SceneRootSentinel + 0x217)) |= 2;
	(*(unsigned char*) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x217)) |= 2;
	d3_InitSceneObject((&(*(char*) (&d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel))));
	d3_InitSceneObject(d3_RootData.d3_SceneRootSentinel);
	n = d3d_DeviceCaps.MaxActiveLights;
	(*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4)) = d3_RootData.d3_SceneRootSentinel;
	(*(char**) ((char*) d3_RootData.d3_SceneRootSentinel + 0x1f8)) =
		(&(*(char*) (&d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel)));
	d3_ActiveCamera = 0;
	(*(char**) ((char*) D3_MODEL_LIST_END_SENTINEL + 0x1f8)) = D3_MODEL_LIST_SENTINEL;
	(*(int*) ((char*) D3_MODEL_LIST_SENTINEL + 0x1f8)) = 0;
	(*(int*) ((char*) D3_MODEL_LIST_END_SENTINEL + 0x1fc)) = 0;
	(*(char**) ((char*) D3_MODEL_LIST_SENTINEL + 0x1fc)) = D3_MODEL_LIST_END_SENTINEL;
	(*(int*) ((char*) d3_SceneCtxData.d3_AnimListSentinel + 0x160)) = 0;
	(*(int*) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x164)) = 0;
	(*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160)) = d3_SceneCtxData.d3_AnimListSentinel;
	(*(char**) ((char*) d3_SceneCtxData.d3_AnimListSentinel + 0x164)) = d3_RootData.d3_AnimListEndSentinel;
	d3_ObjectBasePathDir = 0;
	if (n > 8) {
		n = 8;
	}
	d3_InitLightBuffers(0x200, n);
	d3_CurrentTick = 0;
	d3_InitTextures(
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).a18,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).a1c
	);
	d3_ResetRenderStates((unsigned char*) d3_DefaultRenderStateFlags);
	d3_SetZEnableMode(1);
	d3_FogColor = 0;
	d3_TextureMipSkip = (*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).b34;
	d3_SetFloorRenderFlags(
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).b30,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).b28
	);
	d3_SelectShadowTextureFormat(
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).bpp,
		0x80,
		0x100,
		0x20,
		0,
		1,
		0x20
	);
	InitColorTable();
	d3_Initialized = 1;
	d3_SetViewport(
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).x,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).y,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).cw,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).ch,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).f4c,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).f50,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).f54,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).w,
		(*(D3C_52_D3_INIT_CONFIG*) (&d3_SceneCtxData.d3_InitConfig)).h
	);
	d3_CurrentContextIndex = 0;
	d3_SceneCtxData.d3_ViewportHalfFovX =
		atan2(d3_SceneCtxData.d3_ViewportHalfWidth, d3_FrameDepthBuffers.d3_ProjectionDist);
	d3_SceneCtxData.d3_ViewportHalfFovY =
		atan2(d3_SceneCtxData.d3_ViewportHalfHeight, d3_ScanHeadStorage.d3_ProjectionScaleY);
	{
		int len;

		len = 0xf700;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (&d3_Universes);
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
		__asm {
			mov edi, offset d3_SceneCtxData ; edi = destination
			mov ebx, len                 ; ebx = byte count
			xor eax, eax                 ; fill value 0
			lea ecx, [edi+edi*2]         ; ecx = 3 * destination
			and ecx, 3                   ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                 ; bytes left after the head
			jle short L2                 ; too short for the aligned path: do it all bytewise
			rep stosb                    ; fill one byte at a time
			mov ecx, ebx                 ; ecx = bytes after the head
			and ebx, 3                   ; ebx = tail bytes
			shr ecx, 2                   ; ecx = whole dwords
			rep stosd                    ; fill four bytes at a time
		L2:
			add ecx, ebx                 ; ecx = remaining bytes
			rep stosb                    ; fill one byte at a time
		}
#endif
	}
	d3_InitRenderVertexBuffer();
	return 1;
#endif
}

/* --- d3_ResetScene.c --- */
/* SIZE 0x3dc */

typedef void (*D3_NODE_CLEANUP_FN)(char* node);

extern char* d3_MegaCamera;

void d3_SelectSceneContext(int a, int b);
#ifdef REBREW_GOLD
void d3_DisposeObject(D3_OBJECT_VIEW_GOLD* obj);
void d3_ReleaseRenderDeviceContext(D3_FLOOR_GOLD* a);
#else
void d3_DisposeObject(D3_OBJECT_VIEW_TL* obj);
void d3_ReleaseRenderDeviceContext(D3_FLOOR_TL* a);
#endif
/* forward decl removed: d3_FreeSkyDome from d3_object.h */

#if defined(REBREW_GOLD)
/* /OPT:REF-discarded literal-placement evidence: in GOLD/GOLDDE orig,
 * "d3d_D3D->lpVtbl->EvictManagedTextures(d3d_D3D)" (0x5fb64c, 0x30 B)
 * is emitted by d3_objects.c.obj between "d3:PolyList1" and
 * "d3:SpawnObject(lightinfo)"; its only live xref is d3_interface.c
 * (0x447e34). No surviving copy exists in any of the 6 binaries. */
void d3_EvictManagedTexturesDiscarded(void)
{
	extern void* d3d_D3D;

	d3d_LastResult = (*(int(__stdcall**)(void*))(*(char**) d3d_D3D + 0x2c))(d3d_D3D);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(0, 0, "d3d_D3D->lpVtbl->EvictManagedTextures(d3d_D3D)");
	}
}
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004392c0 */
void d3_ResetScene(void)
{
	int saved;
	int i;

	if (d3_Initialized == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	for (i = 0; i < 64; i++) {
		if (i != saved && ((D3_SCENE_CONTEXT_SLOT*) ((char*) d3_SceneCtxData.d3_Universes + 0x80))[i].used != 0) {
			d3_SelectSceneContext(i, 1);
			while ((*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4)) !=
				   d3_RootData.d3_SceneRootSentinel) {
				d3_DisposeObject((void*) (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4)));
			}
			d3_MegaCamera = 0;
			while (d3_SceneRenderListHeadSentinel.next != d3_particle_Storage.d3_SceneRenderListTailSentinel) {
				d3_FreeMeshObject(d3_SceneRenderListHeadSentinel.next);
			}
			if (d3_CurrentFloor != 0) {
				d3_ReleaseRenderDeviceContext((void*) d3_CurrentFloor);
				d3_CurrentFloor = 0;
			}
			if (d3_ActiveSky != 0) {
				d3_FreeSkyDome((char*) d3_ActiveSky);
				d3_ActiveSky = 0;
			}
			if (*(void**) (((char*) d3_ActiveScene) + 0x3c8) != 0) {
				m_FreeTracked(*(void**) (((char*) d3_ActiveScene) + 0x3c8));
				*(void**) (((char*) d3_ActiveScene) + 0x3c8) = 0;
			}
		}
	}
	if (saved != d3_CurrentContextIndex) {
		d3_SelectSceneContext(saved, 1);
	}
	while ((*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4)) !=
		   d3_RootData.d3_SceneRootSentinel) {
		d3_DisposeObject((void*) (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4)));
	}
	if (d3_CurrentFloor != 0) {
		d3_ReleaseRenderDeviceContext((void*) d3_CurrentFloor);
		d3_CurrentFloor = 0;
	}
	if (d3_ActiveSky != 0) {
		d3_FreeSkyDome((char*) d3_ActiveSky);
		d3_ActiveSky = 0;
	}
	if (*(void**) (((char*) d3_ActiveScene) + 0x3c8) != 0) {
		m_FreeTracked(*(void**) (((char*) d3_ActiveScene) + 0x3c8));
		*(void**) (((char*) d3_ActiveScene) + 0x3c8) = 0;
	}
	d3_ReleaseRenderVertexBuffer();
	d3_InitRenderVertexBuffer();
	while ((*(char**) ((char*) D3_MODEL_LIST_END_SENTINEL + 0x1f8)) != D3_MODEL_LIST_SENTINEL) {
		(*(D3_NODE_CLEANUP_FN*) ((*(char**) ((char*) D3_MODEL_LIST_END_SENTINEL + 0x1f8)) +
								 0x1ec))((*(char**) ((char*) D3_MODEL_LIST_END_SENTINEL + 0x1f8)));
	}
	while ((*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160)) != d3_SceneCtxData.d3_AnimListSentinel) {
		d3_ReleaseAnim((*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160)), 1);
	}
	d3_ShutdownTextures();
}
#endif

/* --- d3_Shutdown.c --- */
void d3_ShutdownShadowSystem(void);
#if defined(REBREW_GOLD)
char* d3_SceneRenderListHead;
char d3_ModelListTailSentinel[516];
char d3_AnimListTailSentinel[360];
int d3_SceneResourceCount;
void* d3_SceneResourceTable;
#else
extern char* d3_SceneRenderListHead;
extern char d3_ModelListTailSentinel[516];
extern char d3_AnimListTailSentinel[360];
extern int d3_SceneResourceCount;
extern void* d3_SceneResourceTable;
#endif
#ifdef REBREW_GOLD
void d3_SelectSceneContext(int, int);
void d3_FreeMeshObject(char*);
void d3_DestroyFloor(char*);
void d3_FreeSkyDome(char*);
void d3_DestroyAllEffects(void);
void d3_DestroySkySystem(void);
void d3_ShutdownFloorTiles(void);
void d3_ResetGeometryScratchState(void);
void d3d_ReleaseRenderDevice(void);
void dd_ReleaseDisplayResources(void);

/* ADDRESS: GOLD 0x0043c240 */
/* ADDRESS: GOLDDE 0x0043c240 */
void d3_Shutdown(void)
{
	int saved;
	int i;
	char* context;
	char* temp;

	if (d3_Initialized == 0) {
		return;
	}
	d3_Initialized = 0;
	saved = d3_CurrentContextIndex;
	(*(int**) ((char*) g_633448 + 0x1ec))[0x3f] = (d3s_ShadowCellCount >> 4) * 25;
	(*(int**) ((char*) g_633448 + 0x1ec))[0x40] = d3s_ShadowCellCount * 2;
	d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) g_633448);
	g_633448 = 0;
	i = 0;
	context = (char*) d3_SceneCtxData.d3_Universes + 0x80;
	do {
		if (i != saved && *(int*) context != 0) {
			d3_SelectSceneContext(i, 1);
			while ((temp = (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4))) !=
				   d3_RootData.d3_SceneRootSentinel) {
				d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) temp);
			}
			d3_MegaCamera = 0;
			while ((temp = d3_SceneRenderListHead) != d3_particle_Storage.d3_SceneRenderListTailSentinel) {
				d3_FreeMeshObject(temp);
			}
			temp = (char*) d3_CurrentFloor;
			if (temp != 0) {
				d3_DestroyFloor(temp);
				d3_CurrentFloor = 0;
			}
			temp = (char*) d3_ActiveSky;
			if (temp != 0) {
				d3_FreeSkyDome(temp);
				d3_ActiveSky = 0;
			}
			temp = *(char**) (d3_ActiveScene + 0x3c8);
			if (temp != 0) {
				m_FreeTracked(temp);
				*(char**) (d3_ActiveScene + 0x3c8) = 0;
			}
		}
		context += 0x3e0;
		i++;
	} while ((int) context < (int) ((char*) d3_SceneCtxData.d3_InitConfig + 0x40));
	if (saved != d3_CurrentContextIndex) {
		d3_SelectSceneContext(saved, 1);
	}
	while ((temp = (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4))) !=
		   d3_RootData.d3_SceneRootSentinel) {
		d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) temp);
	}
	temp = (char*) d3_CurrentFloor;
	if (temp != 0) {
		d3_DestroyFloor(temp);
		d3_CurrentFloor = 0;
	}
	temp = (char*) d3_ActiveSky;
	if (temp != 0) {
		d3_FreeSkyDome(temp);
		d3_ActiveSky = 0;
	}
	d3_DestroyAllEffects();
	temp = *(char**) (d3_ActiveScene + 0x3c8);
	if (temp != 0) {
		m_FreeTracked(temp);
		*(char**) (d3_ActiveScene + 0x3c8) = 0;
	}
	while ((temp = *(char**) (d3_ModelListTailSentinel + 0x1fc)) != D3_MODEL_LIST_SENTINEL) {
		(*(void (**)(char*))(temp + 0x1e8))(temp);
	}
	while ((temp = *(char**) (d3_AnimListTailSentinel + 0x160)) != d3_SceneCtxData.d3_AnimListSentinel) {
		d3_ReleaseAnim(temp, 1);
	}
	if (*(int*) d3_MirrorClipContext != 0 && (temp = (char*) d3_SceneResourceTable) != 0) {
		m_FreeTracked(temp);
		d3_SceneResourceTable = 0;
		*(int*) d3_MirrorClipContext = 0;
		d3_SceneResourceCount = 0;
	}
	m_FreeTracked(d3_PolyList1);
	d3_PolyList1 = 0;
	m_FreeTracked(d3_PolyList2);
	d3_PolyList2 = 0;
	d3_DestroySkySystem();
	d3_ShutdownShadowSystem();
	d3_ShutdownFloorTiles();
	d3_ReleaseAllRenderTextures();
	d3_ResetGeometryScratchState();
	d3_ObjectBasePathDir = 0;
	if (d3_HardwareAvailable != 0) {
		d3d_ReleaseRenderDevice();
	}
	dd_ReleaseDisplayResources();
}
#else
typedef struct {
	int used;
	char pad4[0x3d8];
} Slot_439490;
/* SIZE 0x3dc */

typedef void (*node_fn_439490)(char* node);

void d3_SelectSceneContext(int a, int b);
void d3_FreeMeshObject(char* p);
void m_FreeTracked(void* p);
void d3_ReleaseRenderVertexBuffer(void);
void d3_DestroySkySystem(void);
void d3_ShutdownNoop(void);
void d3_ReleaseAllRenderTextures(void);
void d3_ResetLightBuffers(void);
void d3_ShutdownFinalNoop(void);

/* ADDRESS: GOLDTL 0x00439490 */
/* ADDRESS: GOLDDETL 0x004323a0 */
void d3_Shutdown(void)
{
	int saved;
	int i;

	if (d3_Initialized == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	d3_Initialized = 0;
	for (i = 0; i < 64; i++) {
		if (i != saved &&
			((Slot_439490*) ((D3_SCENE_CONTEXT_SLOT*) ((char*) d3_SceneCtxData.d3_Universes + 0x80)))[i].used != 0) {
			d3_SelectSceneContext(i, 1);
			while ((*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4)) !=
				   d3_RootData.d3_SceneRootSentinel) {
				d3_DisposeObject((void*) (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4)));
			}
			d3_MegaCamera = 0;
			while (d3_SceneRenderListHeadSentinel.next != d3_particle_Storage.d3_SceneRenderListTailSentinel) {
				d3_FreeMeshObject(d3_SceneRenderListHeadSentinel.next);
			}
			if (d3_CurrentFloor != 0) {
				d3_ReleaseRenderDeviceContext((void*) d3_CurrentFloor);
				d3_CurrentFloor = 0;
			}
			if (d3_ActiveSky != 0) {
				d3_FreeSkyDome((char*) d3_ActiveSky);
				d3_ActiveSky = 0;
			}
			if (*(void**) (((char*) d3_ActiveScene) + 0x3c8) != 0) {
				m_FreeTracked(*(void**) (((char*) d3_ActiveScene) + 0x3c8));
				*(void**) (((char*) d3_ActiveScene) + 0x3c8) = 0;
			}
		}
	}
	if (saved != d3_CurrentContextIndex) {
		d3_SelectSceneContext(saved, 1);
	}
	while ((*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4)) !=
		   d3_RootData.d3_SceneRootSentinel) {
		d3_DisposeObject((void*) (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4)));
	}
	if (d3_CurrentFloor != 0) {
		d3_ReleaseRenderDeviceContext((void*) d3_CurrentFloor);
		d3_CurrentFloor = 0;
	}
	if (d3_ActiveSky != 0) {
		d3_FreeSkyDome((char*) d3_ActiveSky);
		d3_ActiveSky = 0;
	}
	d3_ReleaseRenderVertexBuffer();
	if (*(void**) (((char*) d3_ActiveScene) + 0x3c8) != 0) {
		m_FreeTracked(*(void**) (((char*) d3_ActiveScene) + 0x3c8));
		*(void**) (((char*) d3_ActiveScene) + 0x3c8) = 0;
	}
	while ((*(char**) ((char*) D3_MODEL_LIST_END_SENTINEL + 0x1f8)) != D3_MODEL_LIST_SENTINEL) {
		(*(node_fn_439490*) ((*(char**) ((char*) D3_MODEL_LIST_END_SENTINEL + 0x1f8)) +
							 0x1ec))((*(char**) ((char*) D3_MODEL_LIST_END_SENTINEL + 0x1f8)));
	}
	while ((*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160)) != d3_SceneCtxData.d3_AnimListSentinel) {
		d3_ReleaseAnim((*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160)), 1);
	}
	m_pool_free_all((void*) &d3_RenderNodePool);
	d3_DestroySkySystem();
	d3s_ReleaseCache();
	d3_ShutdownNoop();
	d3_ReleaseAllRenderTextures();
	d3_ResetLightBuffers();
	d3_ObjectBasePathDir = 0;
	d3_ShutdownFinalNoop();
}
#endif

/* --- d3_ConfigureSceneRenderQuality.c --- */
#ifdef REBREW_GOLD
/* --- d3_SetTextureQuality.c --- */
/* Inferred name; sets floor texture options, shadows and texture detail. */
/* ADDRESS: GOLD 0x0043c4e0 */
/* ADDRESS: GOLDDE 0x0043c4e0 */
void d3_SetTextureQuality(
	int floorMode,
	unsigned int resolution,
	unsigned char detail,
	unsigned char shadows,
	SCENE_PROGRESS progress
)
{
	if (d3d_UsedZBufferFormat.applied.shadows != shadows || d3_TextureMipSkip != detail) {
		d3d_UsedZBufferFormat.applied.shadows = shadows;
		d3_TraverseSceneObjects(*(char**) &d3_ActiveScene, 0, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
	}
	d3_SetFloorTextureMode(floorMode);
	d3_SetFloorTextureResolution(resolution & 255);
	if (d3_TextureMipSkip != detail) {
		d3_ResetFloorTileCache();
		d3_TextureMipSkip = detail;
		d3_ReloadAllTextures(1, progress);
	}
}

/* --- d3_SpawnObject.c --- */
/* ADDRESS: GOLD 0x0043c570 */
/* ADDRESS: GOLDDE 0x0043c570 */
char* d3_SpawnObject(int kind, char* name)
{
	char* o;

	o = m_alloc(0x228, "d3:SpawnObject");
	if (kind >= 5) {
		((D3_OBJECT_VIEW_GOLD*) o)->f_1e8.p = m_alloc(0x1ac, "d3:SpawnObject(lightinfo)");
	}
	d3_InitSceneObject(o);
	if (kind >= 5) {
		switch (name[0]) {
		case 'p':
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 7;
			break;
		case 'r':
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 6;
			break;
		case 's':
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 8;
			break;
		default:
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 5;
			break;
		}
		if (d3_EditorModeEnabled != 0 && ((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 == 6) {
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 5;
		}
	}
	else {
		((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = kind;
	}
	switch (((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32) {
	case 6:
		*(int*) (((D3_OBJECT_VIEW_GOLD*) o)->f_1e8.p + 0x194) = 0;
		break;
	case 8:
		o[0x211] |= 4;
		break;
	}
	((D3_OBJECT_VIEW_GOLD*) o)->f_21c = ((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32;
	strncpy(o, name, 0x40);
	*(int*) (o + 0x208) = (int) d3_ActiveScene;
	return o;
}
#else
/* SIZE 0x3dc */
typedef struct Player {
	int active;
	char rest[0x3d8];
} Player;

void d3_SelectSceneContext(int, int);

/* ADDRESS: GOLDDETL 0x004325a0 */
void d3_ConfigureSceneRenderQuality(
	unsigned char floor_mipmapping,
	int unused,
	unsigned char texture_mip_skip,
	unsigned int requested_shadow_texture_size,
	SCENE_PROGRESS progress
)
{
	int previous_context;
	unsigned int context_index;
	unsigned int max_shadow_texture_size;

	previous_context = d3_CurrentContextIndex;
	d3_ResetSceneAuxSlots();
	for (context_index = 0; context_index < 64; context_index++) {
		if (context_index != (unsigned int) previous_context &&
			((Player*) ((D3_SCENE_CONTEXT_SLOT*) ((char*) d3_SceneCtxData.d3_Universes + 0x80)))[context_index]
					.active != 0) {
			d3_SelectSceneContext(context_index, 1);
			d3_ResetSceneAuxSlots();
		}
	}
	d3_SelectSceneContext(previous_context, 1);
	max_shadow_texture_size = d3_shadow_Globals.d3_ShadowMaxTextureSize;
	d3_ReleaseAllShadowTextures();
	d3_d3d_Storage.d3_RenderQualityFlags.shadows = requested_shadow_texture_size > 0;
	d3_ShadowTextureSize = max_shadow_texture_size < requested_shadow_texture_size ? max_shadow_texture_size
																				   : requested_shadow_texture_size;
	d3_AllocShadowTextures();
	d3_SetFloorMipmapping(floor_mipmapping);
	if (d3_TextureMipSkip != texture_mip_skip) {
		d3_TextureMipSkip = texture_mip_skip;
		d3_ReloadAllTextures(progress);
	}
}

/* ADDRESS: GOLDTL 0x00439750 */
/* ADDRESS: GOLDDETL 0x00432660 */
char* d3_SpawnObject(int kind, char* name)
{
	char* o;

	o = m_alloc(0x228, "d3:SpawnObject");
	if (kind >= 5) {
		((D3_OBJECT_VIEW_TL*) o)->f_1e8.p = m_alloc(0x1ac, "d3:SpawnObject(lightinfo)");
		*(float*) (((D3_OBJECT_VIEW_TL*) o)->f_1e8.p + 0x1a0) = 1.0f;
	}
	d3_InitSceneObject(o);
	if (kind >= 5) {
		switch (name[0]) {
		case 'p':
			((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = 7;
			break;
		case 'r':
			((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = 6;
			break;
		case 's':
			((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = 8;
			break;
		default:
			((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = 5;
			break;
		}
		if (d3_EditorModeEnabled != 0 && ((D3_OBJECT_VIEW_TL*) o)->flags2.s32 == 6) {
			((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = 5;
		}
	}
	else {
		((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = kind;
	}
	switch (((D3_OBJECT_VIEW_TL*) o)->flags2.s32) {
	case 6:
		*(int*) (((D3_OBJECT_VIEW_TL*) o)->f_1e8.p + 0x194) = 0;
		break;
	case 8:
		o[0x215] |= 1;
		break;
	}
	((D3_OBJECT_VIEW_TL*) o)->art = ((D3_OBJECT_VIEW_TL*) o)->flags2.s32;
	strncpy(o, name, 0x40);
	((D3_OBJECT_VIEW_TL*) o)->f_20c.s32 = d3_ActiveScene;
	return o;
}
#endif

/* --- d3_CleanupObjectResources.c --- */
#ifdef REBREW_GOLD
char d3_FreeObjectLightNodes(char*, int);
/* forward decl removed: d3_VisitSceneObjects defined above */
char d3_ClearMatchingAuxSlot(char* this, int id);

/* ADDRESS: GOLD 0x0043c670 */
/* ADDRESS: GOLDDE 0x0043c670 */
void d3_CleanupObjectResources(D3_OBJECT_VIEW_GOLD* o)
{
	char* scene;

	if (o == 0) {
		return;
	}
	scene = o->f_208;
	if (*(char**) d3_MirrorClipContext == ((char*) o)) {
		if (d3_SceneResourceTable != 0) {
			m_FreeTracked(d3_SceneResourceTable);
			d3_SceneResourceTable = 0;
		}
		*(char**) d3_MirrorClipContext = 0;
		d3_SceneResourceCount = 0;
	}
	if (o->f_218.s32 == 1 && o->f_21c != 1) {
		o->f_218.s32 = o->f_21c;
	}
	if (o->f_1ec.p != 0 && *(int*) (o->f_1ec.p + 0x968) != 0) {
		if (*(void**) (o->f_1ec.p + 0x960) != 0) {
			m_FreeTracked(*(void**) (o->f_1ec.p + 0x960));
			*(void**) (o->f_1ec.p + 0x960) = 0;
		}
		if (*(void**) (o->f_1ec.p + 0x964) != 0) {
			m_FreeTracked(*(void**) (o->f_1ec.p + 0x964));
			*(void**) (o->f_1ec.p + 0x964) = 0;
		}
	}
	if (o->f_218.s32 == 6 || (o->f_218.s32 == 5 && o->f_0 == 'r')) {
		d3_FreeObjectLightNodes((char*) o, 0);
	}
	d3_VisitSceneObjects(scene, 0, 7, (char (*)(char*, void*)) d3_FreeObjectLightNodes, o);
	if (o->f_218.s32 == 8) {
		d3_VisitSceneObjects(scene, 0, 0x40, (char (*)(char*, void*)) d3_ClearMatchingAuxSlot, o);
	}
	if ((o->f_211.c & 4) != 0) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) o);
	}
	d3_CleanupObjectDrawData((D3_OBJECT*) o);
}
#else
char d3_ClearMatchingAuxSlot(char* this, int id);

/* ADDRESS: GOLDDETL 0x00432770 */
void d3_CleanupObjectResources(D3_OBJECT_VIEW_TL* o)
{
	int h;

	if (o == 0) {
		return;
	}
	h = o->f_20c.s32;
	if (o->flags2.s32 == 1 && o->art != d3_OBJECT_HIDDEN) {
		o->flags2.s32 = o->art;
	}
	if (o->flags2.s32 == 8) {
		d3_VisitSceneObjects((char*) h, 0, 0x40, (char (*)(char*, void*)) d3_ClearMatchingAuxSlot, (char*) o);
	}
	if ((o->zusatz_flag.c & 1) != 0) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) (o));
	}
	d3_CleanupObjectDrawData((D3_OBJECT*) (o));
}

#endif

/* --- d3_DisposeObject.c --- */

typedef void (*dispose_fn_4398d0)(char* obj);

/* Kept to preserve MSVC6 stack-slot parity in GOLDDETL 0x00433050 (d3_CloneObject). */
void d3_FreeObjectAnimation(char* obj);

void d3snd_StopSourceVoiceSafe(int a);

#ifdef REBREW_GOLD

/* ADDRESS: GOLD 0x0043c7a0 */
/* ADDRESS: GOLDDE 0x0043c7a0 */
void d3_DisposeObject(D3_OBJECT_VIEW_GOLD* obj)
{
	char* u;
	char* p;
	char* next;
	int state;
	int saved;
	int idx;
	char msg[0x400];

	if (obj == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	u = obj->f_208;
	idx = -1;
	if (*(char**) &d3_ActiveScene != u) {
		sprintf(msg, "d3_DisposeObject(): invalid universe by object %s", obj);
		idx = (unsigned int) (u - (char*) ((char (*)[992])(&d3_SceneCtxData.d3_Universes))) / 0x3e0;
		d3_SelectSceneContext(idx, 1);
	}
	if (*(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0 && **(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0) {
		(**(dispose_fn_4398d0**) (((char*) obj) + 0x1ec))((char*) obj);
	}
	if (obj->f_1d4.vp != 0) {
		m_FreeTracked(obj->f_1d4.vp);
		obj->f_1d4.vp = 0;
	}
	if (obj->f_218.s32 == 1 && obj->f_21c != 1) {
		obj->f_218.s32 = obj->f_21c;
	}
	if (*(char**) d3_MirrorClipContext == ((char*) obj)) {
		p = *(char**) &d3_SceneResourceTable;
		if (p != 0) {
			m_FreeTracked(p);
			d3_SceneResourceTable = 0;
		}
		*(void**) d3_MirrorClipContext = 0;
		*(void**) &d3_SceneResourceCount = 0;
	}
	for (p = *(char**) (u + 0xa4); p != (char*) d3_particle_Storage.d3_SceneRenderListTailSentinel; p = next) {
		next = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e0) == ((char*) obj)) {
			d3_FreeMeshObject(p);
		}
	}
	if (obj->f_1d0 != 0) {
		d3_FreeObjectAnimation((char*) obj);
	}
	if (obj->f_210.u8 & 2) {
		d3_RemoveObjectFromList((D3_OBJECT*) obj);
	}
	if (obj->f_1ec.p != 0 && *(int*) (obj->f_1ec.p + 0x968) != 0) {
		if (*(void**) (obj->f_1ec.p + 0x960) != 0) {
			m_FreeTracked(*(void**) (obj->f_1ec.p + 0x960));
			*(void**) (obj->f_1ec.p + 0x960) = 0;
		}
		if (*(void**) (obj->f_1ec.p + 0x964) != 0) {
			m_FreeTracked(*(void**) (obj->f_1ec.p + 0x964));
			*(void**) (obj->f_1ec.p + 0x964) = 0;
		}
	}
	state = obj->f_218.s32;
	if (state == 6 || (state == 5 && obj->f_0 == 'r')) {
		d3_FreeObjectLightNodes((char*) obj, 0);
	}
	d3_VisitSceneObjects(u, 0, 0x87, (char (*)(char*, void*)) d3_FreeObjectLightNodes, obj);
	if (obj->f_218.s32 == 8) {
		d3_VisitSceneObjects(u, 0, 0xc0, (char (*)(char*, void*)) d3_ClearMatchingAuxSlot, obj);
	}
	if (obj->f_211.u8 & 4) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) obj);
	}
	if (obj->f_1e8.vp != 0) {
		m_FreeTracked(obj->f_1e8.vp);
		obj->f_1e8.vp = 0;
	}
	if (obj->f_1fc.p != 0) {
		d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) obj->f_1fc.p);
	}
	if (obj->f_1f0.p != 0 && !(*(unsigned char*) (obj->f_1f0.p + 0x210) & 1)) {
		d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) obj->f_1f0.p);
	}
	d3snd_StopSourceVoiceSafe(obj->f_20c);
	d3_CleanupObjectDrawData((D3_OBJECT*) obj);
	m_FreeTracked(obj);
	if (idx != -1) {
		d3_SelectSceneContext(saved, 1);
	}
}
#else
/* Disposes a scene object and its children, switching to its universe first. */
/* ADDRESS: GOLDTL 0x004398d0 */
/* ADDRESS: GOLDDETL 0x004327e0 */
void d3_DisposeObject(D3_OBJECT_VIEW_TL* obj)
{
	char* u;
	char* p;
	char* next;
	int saved;
	int idx;
	char msg[0x400];

	if (obj == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	u = obj->f_20c.p;
	idx = -1;
	if (((char*) d3_ActiveScene) != u) {
		sprintf(msg, "d3_DisposeObject(): invalid universe by object %s", obj);
		idx = (unsigned int) (u - (char*) ((char (*)[992])(&d3_SceneCtxData.d3_Universes))) / 0x3dc;
		d3_SelectSceneContext(idx, 1);
	}
	if (*(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0 && **(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0) {
		(**(dispose_fn_4398d0**) (((char*) obj) + 0x1ec))((char*) obj);
	}
	if (obj->f_1d4.vp != 0) {
		m_FreeTracked(obj->f_1d4.vp);
		obj->f_1d4.vp = 0;
	}
	if (obj->flags2.s32 == 1 && obj->art != d3_OBJECT_HIDDEN) {
		obj->flags2.s32 = obj->art;
	}
	for (p = *(char**) (u + 0xa4); p != d3_particle_Storage.d3_SceneRenderListTailSentinel; p = next) {
		next = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e4) == ((char*) obj)) {
			d3_FreeMeshObject(p);
		}
	}
	if (obj->f_1d0.s32 != 0) {
		d3_FreeObjectAnimation((char*) obj);
	}
	if (obj->flags0.u8 & 2) {
		d3_RemoveObjectFromList((D3_OBJECT*) obj);
	}
	if (obj->flags2.s32 == 8) {
		d3_VisitSceneObjects(u, 0, 0xc0, (char (*)(char*, void*)) d3_ClearMatchingAuxSlot, (char*) obj);
	}
	if (obj->zusatz_flag.u8 & 1) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) (obj));
	}
	if (obj->f_1e8.vp != 0) {
		m_FreeTracked(obj->f_1e8.vp);
		obj->f_1e8.vp = 0;
	}
	if (obj->kinder.p != 0) {
		d3_DisposeObject((D3_OBJECT_VIEW_TL*) obj->kinder.p);
	}
	if (obj->naechstes.p != 0 && !(*(unsigned char*) (obj->naechstes.p + 0x214) & 1)) {
		d3_DisposeObject((D3_OBJECT_VIEW_TL*) obj->naechstes.p);
	}
	d3snd_StopSourceVoiceSafe(obj->f_210.s32);
	d3_CleanupObjectDrawData((D3_OBJECT*) (obj));
	m_FreeTracked(obj);
	if (idx != -1) {
		d3_SelectSceneContext(saved, 1);
	}
}
#endif

/* --- d3_RegisterSceneObject.c --- */

/* ADDRESS: GOLD 0x0043ca20 */
/* ADDRESS: GOLDDETL 0x004329b0 */
/* ADDRESS: GOLDDE 0x0043ca20 */
void d3_RegisterSceneObject(char* object)
{
	if (*(int*) (object + 0x218) == 3 && d3_ActiveCamera == 0) {
		d3_SetActiveCamera(object);
		d3_SetObjectRotation(object, (int*) (object + 0x84));
	}
	if (*(int*) (object + 0x218) != 0) {
		*(char**) (object + OBJECT_PREVIOUS) = (*(char**) ((char*) d3_RootData.d3_SceneRootSentinel + 0x1f8));
		*(char**) (object + OBJECT_NEXT) = d3_RootData.d3_SceneRootSentinel;
		*(char**) ((*(char**) ((char*) d3_RootData.d3_SceneRootSentinel + 0x1f8)) + OBJECT_NEXT) = object;
		(*(char**) ((char*) d3_RootData.d3_SceneRootSentinel + 0x1f8)) = object;
		object[OBJECT_LIST_FLAGS] |= 3;
	}
	*(int*) (object + OBJECT_SCENE) = d3_ActiveScene;
}

/* --- d3_object.c --- */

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

void d3_ReleaseObjectResources(char*);

/* Inferred name and placement; this removes a list node, not its hierarchy. */
/* ADDRESS: GOLDDETL 0x00432a40 */
/* ADDRESS: GOLDDE 0x0043cab0 */
void d3_RemoveObjectFromList(D3_OBJECT* object)
{
	switch (object->art) {
	case 3:
		if (d3_ActiveCamera == (char*) object) {
			d3_ActiveCamera = 0;
		}
	case 1:
	case 2:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
		object->naechstes->voriges = object->voriges;
		object->voriges->naechstes = object->naechstes;
		break;
	}
	object->flags0 &= ~2;
}

/* --- d3_AppendObjectSibling.c --- */
typedef struct D3C_61_D3_SCENE_NODE {
	char pad0[OBJECT_NEXT];
	struct D3C_61_D3_SCENE_NODE* nextSibling;
	struct D3C_61_D3_SCENE_NODE* previousSibling;
	struct D3C_61_D3_SCENE_NODE* parent;
	struct D3C_61_D3_SCENE_NODE* firstChild;
	char pad204[0x10];
	unsigned char isRoot : 1;
} D3C_61_D3_SCENE_NODE;
/* SIZE 0x218 */

/* ADDRESS: GOLD 0x0043cb20 */
/* ADDRESS: GOLDTL 0x00439ba0 */
/* ADDRESS: GOLDDETL 0x00432ab0 */
/* ADDRESS: GOLDDE 0x0043cb20 */
void d3_AppendObjectSibling(D3C_61_D3_SCENE_NODE* a, D3C_61_D3_SCENE_NODE* b)
{
	D3C_61_D3_SCENE_NODE* p;

	b->isRoot = a->parent == 0;
	b->parent = a->parent;
	p = a;
	while (p->nextSibling != 0) {
		p = p->nextSibling;
	}
	p->nextSibling = b;
	b->previousSibling = p;
}

/* --- d3_AttachSceneNode.c --- */
typedef struct D3C_62_D3_SCENE_NODE {
	char pad0[OBJECT_NEXT];
	struct D3C_62_D3_SCENE_NODE* nextSibling;
	struct D3C_62_D3_SCENE_NODE* previousSibling;
	struct D3C_62_D3_SCENE_NODE* parent;
	struct D3C_62_D3_SCENE_NODE* firstChild;
	char pad204[0x10];
	unsigned char isRoot : 1;
} D3C_62_D3_SCENE_NODE;
/* SIZE 0x218 */

/* forward decl removed: d3_AppendObjectSibling and d3_RegisterSceneObject defined above */

/* ADDRESS: GOLDTL 0x00439c00 */
/* ADDRESS: GOLDDETL 0x00432b10 */
/* ADDRESS: GOLDDE 0x0043cb80 */
void d3_AttachSceneNode(D3C_62_D3_SCENE_NODE* a, D3C_62_D3_SCENE_NODE* b)
{
	b->isRoot = a == 0;
	if (a != 0) {
		if (a->firstChild != 0) {
			d3_AppendObjectSibling((D3C_61_D3_SCENE_NODE*) a->firstChild, (D3C_61_D3_SCENE_NODE*) b);
			b->parent = a;
			return;
		}
		a->firstChild = b;
		b->parent = a;
		return;
	}
	d3_RegisterSceneObject((char*) b);
}

/* --- d3_SetActiveCamera.c --- */

/* ADDRESS: GOLDDETL 0x00432b70 */
/* ADDRESS: GOLDDE 0x0043cbe0 */
void d3_SetActiveCamera(char* camera)
{
	if (camera == d3_ActiveCamera) {
		return;
	}
	if (*(int*) (camera + 0x218) != 3) {
		return;
	}
	d3_ActiveCamera = camera;
	d3_InvalidateSceneRenderCache(0);
}

/* --- d3_AllocObjectGeometry.c --- */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043cc10 */
/* ADDRESS: GOLDDE 0x0043cc10 */
void d3_AllocObjectGeometry(char* p)
{
	int a;
	int n;

	if (*(int*) (p + 8) == 0) {
		return;
	}
	if (*(int*) (p + 0xc) == 0) {
		return;
	}
	a = *(int*) (p + 4);
	if (a != 0) {
		m_FreeTracked((void*) a);
		*(int*) (p + 4) = 0;
	}
	*(int*) (p + 4) = (int) m_alloc(*(int*) (p + 0xc) * 40, "d3:AllocObjectPolys");
	a = *(int*) p;
	if (a != 0) {
		m_FreeTracked((void*) a);
		*(int*) p = 0;
	}
	n = *(int*) (p + 8) + 8;
	*(int*) p = (int) m_alloc(n * 80, "d3:AllocObjectPoints");
}
#endif

typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char f0 : 1;
	unsigned char f1 : 7;
	unsigned char x;
} V43a3f0;
void d3_ChangeObjectTransparency(char* a, char* b, V43a3f0 c);

/* ADDRESS: GOLD 0x0043cc90 */
/* ADDRESS: GOLDTL 0x00439c90 */
/* ADDRESS: GOLDDETL 0x00432ba0 */
/* ADDRESS: GOLDDE 0x0043cc90 */
void d3_ReleaseObjectResources(char* part)
{
	D3_RELEASE_COL color;
	D3_RELEASE_SLOT* anims;
	int i;

	if (*(unsigned char*) (part + PART_ALPHA) < 0xff || (part[PART_ALPHA + 2] & 1) != 0) {
		*(int*) &color = 0;
		color.c = 0;
		color.a = 0xff;
		d3_ChangeObjectTransparency(*(char**) (part + PART_MATERIAL), part, *(V43a3f0*) &color);
	}
#ifdef REBREW_GOLD
	if (*(int*) (part + 8) > 0 && *(void**) part != 0) {
		m_FreeTracked(*(void**) part);
		*(void**) part = 0;
		*(int*) (part + 8) = 0;
	}
	if (*(int*) (part + 0xc) > 0 && *(void**) (part + 4) != 0) {
		m_FreeTracked(*(void**) (part + 4));
		*(void**) (part + 4) = 0;
		*(int*) (part + 0xc) = 0;
	}
#else
	*(int*) (part + 0x310) = 0;
	*(int*) (part + 0x314) = 0;
#endif
	if (*(int**) (part + PART_TEXTURES) != 0) {
		if (*(char**) (part + PART_MESH) != 0) {
			for (i = 0; i < *(int*) (*(char**) (part + PART_MESH) + MESH_TEXTURE_COUNT); i++) {
				if ((*(int**) (part + PART_TEXTURES))[i] != 0) {
#ifdef REBREW_GOLD
					d3_ReleaseTexture((SCENE_RESOURCE*) (*(int**) (part + PART_TEXTURES))[i]);
#else
					d3_ReleaseTexture((*(int**) (part + PART_TEXTURES))[i]);
#endif
				}
			}
		}
		m_FreeTracked(*(int**) (part + PART_TEXTURES));
		*(int**) (part + PART_TEXTURES) = 0;
	}
	if (*(char**) (part + PART_MESH) != 0) {
		(*(D3_MODEL_RELEASE_FN*) (*(char**) (part + PART_MESH) + MESH_RELEASE))(*(char**) (part + PART_MESH));
		*(char**) (part + PART_MESH) = 0;
	}
	anims = (D3_RELEASE_SLOT*) (part + PART_ANIMS);
	for (i = 0; i < 3; i++) {
		if (anims[i].name != 0) {
			d3_ReleaseAnim(anims[i].name, 0);
			anims[i].name = 0;
		}
	}
}

/* Inferred name and placement; native draw-part providers remain separate. */
/* ADDRESS: GOLDDETL 0x00432c90 */
/* ADDRESS: GOLDDE 0x0043cd80 */
void d3_CleanupObjectDrawData(D3_OBJECT* object)
{
	int i;

	if (object->zeichendaten != 0) {
		for (i = 0; i < object->zeichendaten->teile_anzahl; i++) {
			d3_ReleaseObjectResources((char*) &object->zeichendaten->teile[i]);
		}
		d3_ReleaseObjectResources((char*) &object->zeichendaten->teile[3]);
		object->zeichendaten->teile_anzahl = 0;
		m_FreeTracked(object->zeichendaten);
		object->zeichendaten = 0;
	}
	object->kontext = 0;
}

/* --- d3_ResetMorphExt.c --- */
typedef struct D3_MORPH_SLOT_STATE {
	int f0;
	int f4;
	char pad8[0x5c];
	int f64;
	int f68;
	int f6c;
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	char pad71[0xb];
} D3_MORPH_SLOT_STATE;
/* SIZE 0x7c */

/* ADDRESS: GOLDTL 0x00439e10 */
/* ADDRESS: GOLDDETL 0x00432d20 */
void d3_ResetMorphExt(char* a, int v)
{
	int i;
	D3_MORPH_SLOT_STATE* e;

	*(int*) (a + 0x49c) = 0;
	a[0x49c] = 0xff;
	*(int*) (a + 0x324) = 0;
	*(int*) (a + 0x310) = 0;
	*(int*) (a + 0x314) = 0;
	*(int*) (a + 0x318) = 0;
	*(int*) (a + 0x320) = v;
	e = (D3_MORPH_SLOT_STATE*) (a + 0x32c);
	for (i = 3; i != 0; i--) {
		e->b1 = 0;
		e->f64 = 0;
		e->f0 = 0;
		e->f4 = 0;
		((int*) e)[-1] = 0;
		e->f68 = 0;
		e++;
	}
}

/* --- d3_ResetObjectAnimationContext.c --- */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043ce10 */
/* ADDRESS: GOLDDE 0x0043ce10 */
void d3_ResetObjectAnimationContext(unsigned char* a, int b)
{
	unsigned char* p;
	int i;

	*(int*) (a + 0x190) = 0;
	a[0x190] = 0xff;
	*(int*) (a + 0) = 0;
	*(int*) (a + 8) = 0;
	*(int*) (a + 4) = 0;
	*(int*) (a + 0xc) = 0;
	*(int*) (a + 0x10) = 0;
	*(int*) (a + 0x18) = b;
	p = a + 0x20;
	for (i = 3; i != 0; i--) {
		p[0x70] &= 0xfd;
		*(int*) (p + 0x64) = 0;
		*(int*) (p + 0) = 0;
		*(int*) (p + 4) = 0;
		*(int*) (p - 4) = 0;
		*(int*) (p + 0x68) = 0;
		p += 0x7c;
	}
}
#endif

/* --- d3_InitSceneObject.c --- */
typedef struct {
	int v[6];
} D3_OBJ_MORPH_SLOT;
/* SIZE 0x18 */

typedef struct {
	float f;
	int n;
	char pad08[0x38 - 0x8];
} D3_ANIM_LEVEL_DESC;
/* SIZE 0x38 */

typedef struct {
	char pad000[0x30];
	D3_ANIM_LEVEL_DESC lvl[7];
} D3_OBJ_ANIM_BANK;
/* SIZE 0x1b8 */

typedef struct {
	char pad000[0x9c];
	D3_OBJ_MORPH_SLOT rec[10];
} D3_OBJ_INIT_VIEW;
/* SIZE 0x18c */

/* forward decl removed: d3_SetObjectEulerRotation defined above */

/* ADDRESS: GOLDTL 0x00439e70 */
/* ADDRESS: GOLDDETL 0x00432d80 */
/* ADDRESS: GOLD 0x0043ce60 */
/* ADDRESS: GOLDDE 0x0043ce60 */
void d3_InitSceneObject(char* o)
{
	int i;
	unsigned int j;
#ifdef REBREW_GOLD
	unsigned char b0, b1, b2, b3;
	char* anim;
#endif

	for (i = 0; i < 10; i++) {
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[0] = 0;
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[1] = 0;
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[2] = 0;
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[3] = 0;
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[4] = 0;
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[5] = 0;
	}
#ifdef REBREW_GOLD
	b1 = (o[0x211] & 0xa2) | 2;
	b0 = o[0x210] & 0x18;
	b2 = o[0x212] & 0xc1;
	b3 = o[0x213] & 0xcf;
	o[0x211] = b1;
	anim = *(char**) (o + 0x1e8);
	*(int*) (o + 0x214) = 0;
	*(int*) (o + 0x1f4) = 0;
	*(int*) (o + 0x1f0) = 0;
	*(int*) (o + 0x1fc) = 0;
	*(int*) (o + 0x1f8) = 0;
	*(int*) (o + 0x20c) = 0;
	o[0x212] = b2;
	o[0x210] = b0 | 0x65;
	o[0x213] = b3;
#else
	*(int*) (o + 0x1f8) = 0;
	*(int*) (o + 0x1f4) = 0;
	*(int*) (o + 0x200) = 0;
	*(int*) (o + 0x1fc) = 0;
	*(int*) (o + 0x210) = 0;
	o[0x215] &= 0x78;
	o[0x216] &= 0xf0;
	o[0x214] = (o[0x214] & 8) | 0x95;
	o[0x217] &= 0xf3;
#endif
	*(int*) (o + 0x218) = 1;
	((D3_OBJECT*) o)->scene_kind = 0;
	((D3_OBJECT*) o)->pick_mask = 0;
	*(int*) (o + 0x40) = 0;
	*(int*) (o + 0x1d0) = 0;
	*(int*) (o + 0x1d4) = 0;
	*(int*) (o + 0x44) = 0;
#ifdef REBREW_GOLD
	if (anim != 0) {
		*(int*) (anim + 0x198) = 0;
		*(int*) (*(char**) (o + 0x1e8) + 0x1a0) = 15;
		*(float*) (*(char**) (o + 0x1e8) + 0x19c) = 0.3f;
#else
	if (*(char**) (o + 0x1e8) != 0) {
		*(int*) (*(char**) (o + 0x1e8) + 0x19c) = 15;
		*(float*) (*(char**) (o + 0x1e8) + 0x198) = 0.3f;
#endif
		*(int*) (*(char**) (o + 0x1e8) + 0x1a4) = 0;
#ifdef REBREW_GOLD
		for (j = 0; j < 0x188; j += 0x38) {
			((D3_ANIM_LEVEL_DESC*) (j + *(unsigned int*) (o + 0x1e8) + 0x30))->n = 15;
			((D3_ANIM_LEVEL_DESC*) (j + *(unsigned int*) (o + 0x1e8) + 0x30))->f = 0.3f;
		}
#else
		for (j = 0; j < 7; j++) {
			(*(D3_OBJ_ANIM_BANK**) (o + 0x1e8))->lvl[j].n = 15;
			(*(D3_OBJ_ANIM_BANK**) (o + 0x1e8))->lvl[j].f = 0.3f;
		}
#endif
	}
	*(int*) (o + 0x6c) = 0;
	*(int*) (o + 0x70) = 0;
	*(int*) (o + 0x74) = 0;
	*(int*) (o + 0x78) = 0;
	*(int*) (o + 0x7c) = 0;
	*(int*) (o + 0x80) = 0;
	d3_SetObjectEulerRotation((int) o, 0, 0, 0);
	d3_SetNodePositionXYZ((int) o, 0, 0, 0);
}

/* --- d3_AddObjectDrawData.c --- */
#ifdef REBREW_GOLD
void d3_ResetObjectAnimationContext(unsigned char*, int);

/* ADDRESS: GOLD 0x0043cfb0 */
/* ADDRESS: GOLDDE 0x0043cfb0 */
void d3_AddObjectDrawData(D3_OBJECT_VIEW_GOLD* o)
{
	int i;

	if (o->f_1ec.p == 0) {
		o->f_1ec.p = m_alloc(0x970, "d3:AddObjectDrawData");
		for (i = 0; i <= 3; ++i) {
			d3_ResetObjectAnimationContext((unsigned char*) (o->f_1ec.p + i * 0x198 + 0xf4), (int) o);
		}
		for (i = 0; i < 4; ++i) {
			*(int*) (o->f_1ec.p + i * 0x80 + 0x76c) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x770) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x774) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x758) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x754) = 0;
		}
		*(unsigned char*) (o->f_1ec.p + 0x96c) = 0;
		*o->f_1ec.ip = 0;
		*(int*) (o->f_1ec.p + 0x960) = 0;
		*(int*) (o->f_1ec.p + 0x964) = 0;
		*(int*) (o->f_1ec.p + 0x968) = 0;
		*(int*) (o->f_1ec.p + 0x954) = 0;
		*(float*) (o->f_1ec.p + 0x958) = 1.0f;
		*(int*) (o->f_1ec.p + 0x95c) = 0;
		*(int*) (o->f_1ec.p + 0xb0) = -1;
		*(unsigned char*) (o->f_1ec.p + 0x96d) |= 0x40;
	}
}
#else
/* ADDRESS: GOLDDETL 0x00432eb0 */
void d3_AddObjectDrawData(D3_OBJECT_VIEW_TL* o)
{
	int i;

	if (o->zeichendaten.p == 0) {
		o->zeichendaten.p = m_alloc(0x1640, "d3:AddObjectDrawData");
		for (i = 0; i <= 3; i++) {
			d3_ResetMorphExt(o->zeichendaten.p + i * 0x4a4 + 0xf4, (int) (char*) o);
		}
		for (i = 0; i < 4; i++) {
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x13a0) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x13a4) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x13a8) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x138c) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x1384) = 0;
		}
		*(unsigned char*) (o->zeichendaten.p + 0x163c) = 0;
		*o->zeichendaten.ip = 0;
		*(int*) (o->zeichendaten.p + 0x15f4) = 0;
		*(float*) (o->zeichendaten.p + 0x15f8) = 1.0f;
		*(int*) (o->zeichendaten.p + 0xb0) = -1;
		*(unsigned char*) (o->zeichendaten.p + 0x163d) |= 0x40;
	}
}

#endif

/* ADDRESS: GOLDDETL 0x00432fb0 */
/* ADDRESS: GOLDDE 0x0043d0e0 */
void d3_UnlinkObject(D3_OBJECT* object)
{
	if (object->naechstes != 0) {
		object->naechstes->voriges = object->voriges;
		if (object->voriges != 0) {
			object->voriges->naechstes = object->naechstes;
		}
		else if (object->eltern->kinder == object) {
			object->eltern->kinder = object->naechstes;
		}
	}
	else {
		if (object->voriges != 0) {
			object->voriges->naechstes = 0;
		}
		else if (object->eltern->kinder == object) {
			object->eltern->kinder = 0;
		}
	}
	object->eltern = 0;
	object->voriges = 0;
	object->naechstes = 0;
	object->flags0 &= ~2;
}

/* --- d3_CloneObject.c --- */

typedef struct V8 {
	float v[8];
} V8;

typedef struct V6 {
	float v[6];
} V6;

typedef struct Obj {
	char name[0x4c];
	V8 a;
	V6 b;
	V6 c;
	char body[0xf0];
	char pad18c[0x1cc - 0x18c];
	int f1cc;
	int f1d0;
	char pad1d4[0x1e8 - 0x1d4];
	char* light;
	char* ext;
	char pad1f0[OBJECT_LIST_FLAGS - 0x1f0];
	unsigned char flags[0x228 - OBJECT_LIST_FLAGS];
} Obj;
/* SIZE 0x228 */

/* ADDRESS: GOLD 0x0043d180 */
/* ADDRESS: GOLDTL 0x0043a140 */
/* ADDRESS: GOLDDETL 0x00433050 */
/* ADDRESS: GOLDDE 0x0043d180 */
Obj* d3_CloneObject(Obj* src)
{
	Obj* o = 0;
	Obj* r;
	unsigned char* p;

	r = 0;
	if (src) {
		o = m_alloc(0x228, "d3:CloneObject");
		if (*(int*) ((char*) src + 0x218) >= 5) {
			o->light = m_alloc(0x1ac, "d3:CloneObject(lightinfo)");
		}
		d3_InitSceneObject((char*) o);
		strcpy(o->name, src->name);
		strcat(o->name, "_");
		o->a.v[0] = src->a.v[0];
		o->a.v[1] = src->a.v[1];
		o->a.v[2] = src->a.v[2];
		o->a.v[3] = src->a.v[3];
		o->a.v[4] = src->a.v[4];
		o->a.v[5] = src->a.v[5];
		o->a.v[6] = src->a.v[6];
		o->a.v[7] = src->a.v[7];
		o->c.v[0] = src->c.v[0];
		o->c.v[1] = src->c.v[1];
		o->c.v[2] = src->c.v[2];
		o->c.v[3] = src->c.v[3];
		o->c.v[4] = src->c.v[4];
		o->c.v[5] = src->c.v[5];
		o->b.v[0] = src->b.v[0];
		o->b.v[1] = src->b.v[1];
		o->b.v[2] = src->b.v[2];
		o->b.v[3] = src->b.v[3];
		o->b.v[4] = src->b.v[4];
		o->b.v[5] = src->b.v[5];
		o->f1d0 = 0;
		o->f1cc = 0;
		if (src->light) {
			char* d;
			char* s;
			int n;

			n = 0x188;
			s = src->light;
			d = o->light;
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
#endif
		}
		{
			char* d;
			char* s;
			int n;

			n = 0xf0;
			s = src->body;
			d = o->body;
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
		__asm {
			mov edi, d           ; edi = destination
			mov esi, s           ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
		}
		{
			unsigned char* d;
			unsigned char* s;
			int n;

			n = sizeof(o->flags);
			s = src->flags;
			d = p = o->flags;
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
		__asm {
			mov edi, d           ; edi = destination
			mov esi, s           ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L3         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L3:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
		}
		if (src->ext) {
			d3_AddObjectDrawData((void*) o);
			*(int*) (o->ext + CLONE_EXT_A) = *(int*) (src->ext + CLONE_EXT_A);
			*(int*) (o->ext + CLONE_EXT_B) = *(int*) (src->ext + CLONE_EXT_B);
			if (*(unsigned char*) (src->ext + CLONE_EXT_PARTS) > 0) {
				d3_AttachCachedModelParts((char*) o, 0, (char*) *(int*) (src->ext + CLONE_EXT_MODEL));
			}
		}
		{
			unsigned char a;
			unsigned char b;

			a = p[0];
			b = o->flags[1];
			o->flags[1] = b & CLONE_FLAG1_MASK;
			p[0] = (a & 0xfc) | 4;
		}
		d3_SetNodePosition((char*) o, (int*) &o->a);
		d3_SetObjectRotation((char*) o, (int*) &o->c);
		r = o;
	}
	return r;
}

/* --- d3_ChangeObjectTransparency.c --- */
/* V43a3f0 defined above */

typedef struct Tex Tex;
void* d3_DetachAndReleaseTexture(Tex* t, char all);
int d3_CloneTextureIfOpaque(int h, V43a3f0 c, int flag);

/* forward decl removed: m_alloc from m_alloc.h */
void m_FreeTracked(void*);
void d3_ApplyMaterialVertexColors();
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043d430 */
/* ADDRESS: GOLDDE 0x0043d430 */
void d3_ChangeObjectTransparency(char* a, char* b, V43a3f0 c)
{
	int* tbl;
	int n;
	int i;
	int j;
	int tex;

	if (a == 0 || b == 0) {
		return;
	}
	if (*(int*) (*(char**) (b + 0x10) + 0x1e0) < 0) {
		return;
	}
	if (c.r >= 0xff && !c.f0) {
		tbl = (int*) m_alloc(*(int*) (*(char**) (b + 0x10) + 0x1e0) * 8, "!d3:ChangeObjectTransparency()");
		a[0x211] &= 0x7f;
		*(int*) (b + 0x190) = 0;
		((V43a3f0*) (b + 0x190))->r = 0xff;
		((V43a3f0*) (b + 0x190))->f0 = 0;
		n = 0;
		for (i = 0; i < *(int*) (b + 0xc); i++) {
			tex = *(int*) (*(char**) (b + 4) + i * 0x28 + 0x14);
			if (tex != 0) {
				for (j = 0; j < n; j++) {
					if (tbl[j * 2] == tex) {
						break;
					}
				}
				if (j == n) {
					tbl[j * 2] = tex;
					tbl[j * 2 + 1] = (int) d3_DetachAndReleaseTexture((Tex*) tex, 1);
					n++;
				}
				*(int*) (*(char**) (b + 4) + i * 0x28 + 0x14) = tbl[j * 2 + 1];
			}
		}
		m_FreeTracked(tbl);
		d3_ApplyMaterialVertexColors(a, b, 0, c);
		return;
	}
	if (((V43a3f0*) (b + 0x190))->r == 0xff && !((V43a3f0*) (b + 0x190))->f0) {
		a[0x211] |= 0x80;
		tbl = (int*) m_alloc(*(int*) (*(char**) (b + 0x10) + 0x1e0) << 3, "!d3:ChangeObjectTransparency()");
		n = 0;
		for (i = 0; i < *(int*) (b + 0xc); i++) {
			tex = *(int*) (*(char**) (b + 4) + i * 0x28 + 0x14);
			if (tex != 0) {
				for (j = 0; j < n; j++) {
					if (tbl[j * 2] == tex) {
						break;
					}
				}
				if (j == n) {
					tbl[j * 2] = tex;
					tbl[j * 2 + 1] = d3_CloneTextureIfOpaque(tex, c, 1);
					n++;
				}
				*(int*) (*(char**) (b + 4) + i * 0x28 + 0x14) = tbl[j * 2 + 1];
			}
		}
		m_FreeTracked(tbl);
	}
	*(V43a3f0*) (b + 0x190) = c;
	d3_ApplyMaterialVertexColors(a, b, 1, c);
}
#else
/* ADDRESS: GOLDTL 0x0043a3f0 */
/* ADDRESS: GOLDDETL 0x00433300 */
void d3_ChangeObjectTransparency(char* a, char* b, V43a3f0 c)
{
	int i;
	int x;
	V43a3f0* v;
	int* h;

	if (a == 0 || b == 0 || *(int*) (*(char**) (b + 0x318) + 0x1e4) < 0) {
		return;
	}
	v = (V43a3f0*) (b + 0x49c);
	if (c.r >= 0xff && !c.f0) {
		a[0x215] &= ~0x20;
		*(int*) v = 0;
		v->f0 = 0;
		v->r = 0xff;
		for (i = 0; i < *(int*) (*(char**) (b + 0x318) + 0x1e4); i++) {
			h = *(int**) (b + 0x31c);
			x = (int) d3_DetachAndReleaseTexture((Tex*) h[i], 1);
			(*(int**) (b + 0x31c))[*(int*) (*(char**) (b + 0x318) + 0x1e4) + i] = x;
			(*(int**) (b + 0x31c))[i] = x;
		}
		return;
	}
	if (v->r == 0xff && !v->f0) {
		a[0x215] |= 0x20;
		for (i = 0; i < *(int*) (*(char**) (b + 0x318) + 0x1e4); i++) {
			x = d3_CloneTextureIfOpaque((*(int**) (b + 0x31c))[i], c, 1);
			(*(int**) (b + 0x31c))[*(int*) (*(char**) (b + 0x318) + 0x1e4) + i] = x;
			(*(int**) (b + 0x31c))[i] = x;
		}
	}
	*v = c;
}
#endif

/* --- d3_SetObjectColorCallback.c --- */

/* ADDRESS: GOLDTL 0x0043a540 */
/* ADDRESS: GOLDDETL 0x00433450 */
/* ADDRESS: GOLDDE 0x0043d630 */
char d3_SetObjectColorCallback(char* a, int* v)
{
	unsigned int i;

	if (*(char**) (a + 0x1ec) != 0) {
		for (i = 0; i < *(unsigned char*) (*(char**) (a + 0x1ec) + CLONE_EXT_PARTS); i++) {
			d3_ChangeObjectTransparency(a, *(char**) (a + 0x1ec) + i * D3_COLOR_OBJ_STRIDE + 0xf4, *(V43a3f0*) v);
		}
	}
	return 1;
}

/* --- d3_VisitObjectAttachments.c --- */
/* ADDRESS: GOLD 0x0043d690 */
/* ADDRESS: GOLDDE 0x0043d690 */
/* ADDRESS: GOLDTL 0x0043a5a0 */
/* ADDRESS: GOLDDETL 0x004334b0 */
void d3_VisitObjectAttachments(int objectHandle, int callbackContext)
{
	if (objectHandle != 0) {
		d3_VisitSceneObjects(
			(char*) d3_ActiveScene,
			(char*) objectHandle,
			0x240,
			(char (*)(char*, void*)) d3_SetObjectColorCallback,
			(void*) callbackContext
		);
	}
}

/* --- d3_AccumulateObjectBounds.c --- */
typedef float* (*D3_ACCUM_BOUNDS_FN)(char*, char*, char*);

/* forward decl removed: d3_UpdateObjectCameraTransform defined above */

char d3_AccumulateObjectBounds(char* o, float* bb)
{
	float* p;
	float* row;
	int j;
	int k;

	if (*(char**) (o + 0x1cc) != 0 && *(char**) (o + 0x1ec) != 0) {
		if ((o[0x216] & 0x20) == 0) {
			d3_UpdateObjectCameraTransform(o, d3_ActiveCamera, 0);
		}
		p = (*(D3_ACCUM_BOUNDS_FN*) (*(char**) (*(char**) (o + 0x1cc) + 0x318) +
									 0x1f0))(o, *(char**) (o + 0x1cc), *(char**) (o + 0x1ec) + 8);
		for (j = 0; j < 8; j++) {
			row = p + j * 20;
			for (k = 0; k < 3; k++) {
				bb[k] = (double) bb[k] < row[k] ? bb[k] : row[k];
				bb[k + 4] = (double) bb[k + 4] > row[k] ? bb[k + 4] : row[k];
			}
		}
	}
	return 1;
}

/* --- d3_ComputeSceneBoundingBox.c --- */

/* forward decl removed: d3_VisitSceneObjects defined above */

void d3_ComputeSceneBoundingBox(float* mn, float* mx)
{
	float bb[8];

	bb[0] = 1.0e10f;
	bb[1] = 1.0e10f;
	bb[2] = 1.0e10f;
	bb[4] = -1.0e10f;
	bb[5] = -1.0e10f;
	bb[6] = -1.0e10f;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0x40, (char (*)(char*, void*)) d3_AccumulateObjectBounds, bb);
	mn[0] = bb[0];
	mn[1] = bb[1];
	mn[2] = bb[2];
	mx[0] = bb[4];
	mx[1] = bb[5];
	mx[2] = bb[6];
}

/* --- d3_StartChildAnimByName.c --- */

typedef struct D3_ANIM_LIST_ENTRY {
	char name[0x58];
} D3_ANIM_LIST_ENTRY;

typedef struct D3_ANIM_LIST {
	char pad0[0x74];
#if defined(REBREW_GOLD)
	D3_ANIM_LIST_ENTRY items[4];
	char pad1d4[0x208 - 0x1d4];
#else
	D3_ANIM_LIST_ENTRY items[6];
	char pad284[0x2a0 - 0x284];
#endif
	unsigned char count;
} D3_ANIM_LIST;

typedef struct D3_ANIM_OV {
	char pad0[0xb4];
	char name[0x40];
#if defined(REBREW_GOLD)
	char padf4[0x104 - 0xf4];
#else
	char padf4[0x40c - 0xf4];
#endif
	D3_ANIM_LIST* list;
} D3_ANIM_OV;

typedef struct D3_ANIM_OBJ {
	char pad0[0x1ec];
	D3_ANIM_OV* ov;
#if defined(REBREW_GOLD)
	char pad1f0[0x1f8 - 0x1f0];
#else
	char pad1f0[0x1fc - 0x1f0];
#endif
	struct D3_ANIM_OBJ* parent;
} D3_ANIM_OBJ;

/* forward decl removed: d3_UpdateObjectAnimPose defined above */

/* ADDRESS: GOLD 0x0043d6c0 */
/* ADDRESS: GOLDTL 0x0043a720 */
/* ADDRESS: GOLDDETL 0x004334e0 */
/* ADDRESS: GOLDDE 0x0043d6c0 */
char d3_AttachChildToParentPoint(D3_ANIM_OBJ* o, char* name)
{
	D3_ANIM_OBJ* p;
	D3_ANIM_LIST* l;
	int i;

	if (o != 0 && name != 0 && o->parent != 0 && o->ov != 0) {
		o->ov->name[0] = ""[0];
		p = o->parent;
		if (p->ov != 0) {
			l = p->ov->list;
			if (l != 0) {
				for (i = 0; i < l->count; i++) {
					if (strcmp(l->items[i].name, name) == 0) {
						break;
					}
				}
				if (i < l->count) {
					strcpy(o->ov->name, name);
					d3_BindAnimTrackNodes((char*) p);
					d3_UpdateObjectAnimPose((int) p);
					return 1;
				}
			}
		}
	}
	return 0;
}

/* --- d3_UpdateObjectLodMesh.c --- */
#ifdef REBREW_GOLD
/* ADDRESS: GOLDDE 0x0043d7c0 */
void d3_UpdateObjectLodMesh(void* obj)
{
	void* r;
	char buf1[0x40];
	typedef int (*method_t)(void*, void*, void*);

	r = (void*) d3_SelectObjectLod((D3_OBJECT_VIEW_GOLD*) obj);
	if (r != 0) {
		if ((int) r != *(int*) ((char*) obj + 0x1cc)) {
			*(int*) ((char*) obj + 0x1cc) = (int) r;
		}
		d3_BuildViewMatrix(
			(char*) obj,
			(*(unsigned char*) ((char*) obj + 0x210) & 0x80) ? 0 : (int) d3_ActiveCamera,
			0,
			(float*) buf1
		);
		((method_t) (*(void**) (((D3_DRAW_PART_GOLD*) r)->f_10 + 0x1f0)))(obj, r, buf1);
		*(unsigned char*) ((char*) obj + 0x210) |= 4;
	}
}

/* --- d3_UpdateAllObjectLods.c --- */
/* d3_UpdateAllObjectLods: d3_TraverseSceneObjects(*0x5fb5b0, 0, 0x40, 0x43d7c0). */
/* ADDRESS: GOLDDE 0x0043d840 */
void d3_UpdateAllObjectLods(void)
{
	d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0x40, (void (*)(char*)) d3_UpdateObjectLodMesh);
}
#endif

/* --- d3_GetObjectBoundingSphere.c --- */
/* The squared distance goes through dx/dy/dz statements; written as one */
/* expression c2 orders the CSE'd differences y before x. */

typedef struct D3_SPHERE_VEC4 {
	float x;
	float y;
	float z;
	float w;
} D3_SPHERE_VEC4;
/* SIZE 0x10 */

typedef struct D3_BOUNDING_CORNER {
	float x;
	float y;
	float z;
	char padc[0x50 - 0xc];
} D3_BOUNDING_CORNER;

typedef struct D3_BOUNDING_OBJ D3_BOUNDING_OBJ;

typedef struct D3_BOUNDING_API {
#ifdef REBREW_GOLD
	char pad0[0x1f4];
#else
	char pad0[0x1f0];
#endif
	D3_BOUNDING_CORNER* (*query)(D3_BOUNDING_OBJ* o, void* ctx, char* data);
} D3_BOUNDING_API;

typedef struct D3_BOUNDING_CTX {
	char pad0[PART_MESH];
	D3_BOUNDING_API* api;
} D3_BOUNDING_CTX;

struct D3_BOUNDING_OBJ {
	char pad0[0x4c];
	int x4c;
	char pad50[0x68 - 0x50];
	float radius;
	char pad6c[0x1cc - 0x6c];
	D3_BOUNDING_CTX* ctx;
	char pad1d0[0x1ec - 0x1d0];
	char* ov;
	char pad1f0[0x218 - 0x1f0];
	int x218;
};

void d3_TransformPointToRef(D3_BOUNDING_OBJ* o, char* arg, int* p, D3_SPHERE_VEC4* out);

/* ADDRESS: GOLD 0x0043d860 */
/* ADDRESS: GOLDDE 0x0043d860 */
/* ADDRESS: GOLDTL 0x0043a820 */
/* ADDRESS: GOLDDETL 0x004335e0 */
char d3_GetObjectBoundingSphere(D3_BOUNDING_OBJ* o, char* arg, D3_SPHERE_VEC4* out, float* radius)
{
	D3_BOUNDING_CTX* ctx;
	D3_BOUNDING_CORNER* b;
	D3_BOUNDING_CORNER* q;
	D3_SPHERE_VEC4 c;
	float r;
	float d;
	float* pz;
	float dx;
	float dy;
	float dz;
	char ok;
	int i;

	ok = 0;
	if (o != 0 && (out != 0 || radius != 0)) {
		if (o->x218 == 0) {
			d3_TransformPointToRef(o, arg, &o->x4c, &c);
			r = o->radius;
			goto done;
		}
		ctx = o->ctx;
		if (ctx != 0 && ctx->api != 0) {
			d3_UpdateObjectCameraTransform((char*) o, (char*) arg, 0);
			b = ctx->api->query(o, ctx, o->ov + 0x48);
			if (b != 0) {
				c.x = b->x;
				c.y = b->y;
				pz = &b->z;
				c.z = *pz;
				for (q = b + 1, i = 7; i != 0; i--, q++) {
					c.x += q->x;
					c.y += q->y;
					c.z += q->z;
				}
				c.x = c.x * 0.125f;
				c.y = c.y * 0.125f;
				c.z = c.z * 0.125f;
				r = 0.0f;
				for (i = 8; i != 0; i--, pz += 20) {
					dx = c.x - pz[-2];
					dy = c.y - pz[-1];
					dz = c.z - pz[0];
					d = dx * dx + dy * dy + dz * dz;
					if (!(r > d)) {
						r = d;
					}
				}
				r = sqrt(r);
			done:
				ok = 1;
				if (radius != 0) {
					*radius = r;
				}
				if (out != 0) {
					out->x = c.x;
					out->y = c.y;
					out->z = c.z;
				}
			}
		}
	}
	return ok;
}

/* --- d3_FreeObjectInflatedBanks.c --- */
#if defined(REBREW_GOLD)
char d3_FreeObjectLightNodes(char*, int);

/* Inferred: release the four inflated geometry banks. */
/* ADDRESS: GOLD 0x0043da00 */
/* ADDRESS: GOLDDE 0x0043da00 */
void d3_FreeObjectInflatedBanks(char* object)
{
	int i;
	char* bank;
	unsigned char changed;
	V43a3f0 transparency;
	if (object == 0 || ((D3_OBJECT*) object)->zeichendaten == 0) {
		return;
	}
	changed = 0;
	for (i = 0; i <= 3; i++) {
		bank = (char*) ((D3_OBJECT*) object)->zeichendaten + i * 0x198;
		if (*(int*) (bank + 0xfc) > 0) {
			changed = 1;
			if (*(unsigned char*) (bank + 0x284) < 255 || (bank[0x286] & 1)) {
				memset(&transparency, 0, sizeof(transparency));
				transparency.f0 = 0;
				transparency.r = 255;
				d3_ChangeObjectTransparency(object, bank + 0xf4, transparency);
			}
			(*(int*) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0x100)) = 0;
			(*(int*) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xfc)) = 0;
			if (*(void**) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf4)) {
				m_FreeTracked(*(void**) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf4));
				(*(int*) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf4)) = 0;
			}
			if (*(void**) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf8)) {
				m_FreeTracked(*(void**) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf8));
				(*(int*) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf8)) = 0;
			}
		}
	}
	((D3_OBJECT*) object)->kontext = 0;
	if (changed) {
		d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0x86, (char (*)(char*, void*)) d3_FreeObjectLightNodes, object);
	}
}
#endif

/* --- d3_DeinitUniverse.c --- */

int sprintf(char*, const char*, ...);
#ifdef REBREW_GOLD
void d3_ReleaseFloorGeometryBuffers(char* p);
/* forward decl removed: d3_TraverseSceneObjects defined above */
void d3_FreeObjectInflatedBanks(char* object);
#else
void d3_UniverseCleanupNoop(int);
/* forward decl removed: d3_ReleaseTerrainSurfaces defined above */
#endif

/* ADDRESS: GOLDDETL 0x00433780 */
/* ADDRESS: GOLD 0x0043db30 */
/* ADDRESS: GOLDDE 0x0043db30 */
char d3_DeinitUniverse(int flags)
{
	char buf[0x100];

	sprintf(
		buf,
		"du %i %s (%i df: %i) -> %i",
		d3_CurrentTick,
		d3_ActiveScene,
		d3_CurrentContextIndex,
		d3_UniverseStateFlags,
		flags
	);
#ifdef REBREW_GOLD
	if ((flags & 2) != 0 && d3_CurrentFloor != 0) {
		d3_ReleaseFloorGeometryBuffers((char*) d3_CurrentFloor);
	}
	if ((flags & 1) != 0) {
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0x1ff, (void*) d3_FreeObjectInflatedBanks);
	}
#else
	if (d3_CurrentFloor != 0) {
		if ((flags & 2) != 0) {
			d3_UniverseCleanupNoop((int) d3_CurrentFloor);
		}
		d3_ReleaseTerrainSurfaces((char*) d3_CurrentFloor);
	}
#endif
	d3_UniverseStateFlags = flags;
	return 1;
}

/* --- d3_InflateObject.c --- */
#if defined(REBREW_GOLD)
typedef struct {
	char prefix[0x40];
	unsigned int diffuse;
	unsigned int specular;
	char* point;
	unsigned char flags;
	unsigned char mode;
	char tail[2];
} INFLATED_VERTEX;

typedef struct {
	INFLATED_VERTEX* vertex[3];
	int unknown0c;
	char* source;
	char* material;
	int field18;
	int field1c;
	int field20;
	unsigned char field24;
	unsigned char field25;
	unsigned char flags;
	unsigned char field27;
} INFLATED_FACE;

typedef struct {
	INFLATED_VERTEX* vertices;
	INFLATED_FACE* faces;
	int vertex_count;
	int face_count;
	char* source;
	char** materials;
} INFLATED_BANK;

typedef union {
	unsigned int u32;
	struct {
		unsigned char b;
		unsigned char g;
		unsigned char r;
		unsigned char a;
	} bgra;
} COLOR32;

/* ADDRESS: GOLD 0x0043dbc0 */
/* ADDRESS: GOLDDE 0x0043dbc0 */
void d3_InflateObject(char* object)
{
	INFLATED_BANK* bank;
	INFLATED_FACE* face;
	char* source;
	SCENE_RESOURCE* material;
	int* mapping;
	int group;
	unsigned char fresh_faces;
	int count;
	int i;
	int j;
	int material_index;
	int next_material;
	COLOR32 color;
	int fill;
	int len;

	count = (object == 0 || *(void**) (object + 0x1ec) == 0);
	if (count) {
		return;
	}
	object[0x210] |= 4;
	d3_ClearAuxSlotState(object);
	for (group = 0; group <= 3; group++) {
		bank = (INFLATED_BANK*) (*(char**) (object + 0x1ec) + 0xf4 + group * 0x198);
		source = bank->source;
		if (source == 0) {
			continue;
		}
		fresh_faces = 0;
		if (bank->faces == 0 && 0 < (count = *(int*) (source + 0x4c))) {
			bank->face_count = count;
			bank->faces = m_alloc(count * 0x28, "d3:InflateObject(allpolys)");
			fresh_faces = 1;
		}
		if (bank->vertices == 0 && (count = *(int*) (source + 0x44)) > 0) {
			bank->vertex_count = count;
			bank->vertices = m_alloc((count + 8) * 0x50, "d3:InflateObject(allpoints)");
		}
		else if (!fresh_faces) {
			continue;
		}
		color.u32 = 0xffffffffU;
		if (*(int*) (source + 0x44) > 0) {
			for (i = 0; i < bank->vertex_count + 8; i++) {
				bank->vertices[i].point = *(char**) (source + 0x40) + i * 0x18;
				bank->vertices[i].diffuse = color.u32;
				bank->vertices[i].specular = color.u32;
			}
		}
		mapping = m_alloc(D3_TEXTURE_BANK_COUNT * 4, "d3:!InflateObject(mat)");
		fill = -1;
		len = D3_TEXTURE_BANK_COUNT * 4;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (mapping);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = (char) (fill);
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
            mov edi, mapping      ; edi = destination
            mov eax, fill         ; eax = fill value
            mov ebx, len          ; ebx = byte count
            mov ah, al            ; replicate the fill byte into ah
            shl eax, 0x10         ; move the two fill bytes to the high word
            mov ecx, eax          ; copy them
            shr ecx, 0x10         ; back down to the low word
            add eax, ecx          ; eax = fill byte in all four bytes
            lea ecx, [edi+edi*2]  ; ecx = 3 * destination
            and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
            sub ebx, ecx          ; bytes left after the head
            jle short FillMapTail ; too short for the aligned path: do it all bytewise
            rep stosb             ; fill one byte at a time
            mov ecx, ebx          ; ecx = bytes after the head
            and ebx, 3            ; ebx = tail bytes
            shr ecx, 2            ; ecx = whole dwords
            rep stosd             ; fill four bytes at a time
        FillMapTail:
            add ecx, ebx          ; ecx = remaining bytes
            rep stosb             ; fill one byte at a time
        }
		/* clang-format on */
#endif
		next_material = 0;
		face = bank->faces;
		for (i = 0; i < bank->face_count; i++, face++) {
			face->field20 = 0;
			face->flags &= 0xfe;
			face->field1c = 0;
			face->field18 = face->field1c;
			face->source = *(char**) (source + 0x48) + i * 0x38;
			for (j = 0; j < 3; j++) {
				face->vertex[j] = bank->vertices + *(int*) (face->source + 0x18 + j * 4);
				face->vertex[j]->flags |= 0x80;
			}
			face->field24 = 0;
			if (*(int*) (face->source + 0x24) >= 0) {
				material_index = mapping[*(int*) (face->source + 0x24)];
				if (material_index < 0) {
					material_index = (SCENE_RESOURCE*) bank->materials[next_material++] - d3_TextureBank;
					mapping[*(int*) (face->source + 0x24)] = material_index;
				}
				face->material = (char*) (d3_TextureBank + material_index);
				material = (SCENE_RESOURCE*) face->material;
				if (material->alpha < 0xff || (material->color_flags & 3)) {
					color.bgra.a = material->alpha;
					if (material->color_flags & 1) {
						color.bgra.b = material->alpha;
						color.bgra.g = material->alpha;
						color.bgra.r = material->alpha;
					}
					else {
						color.bgra.b = 0xff;
						color.bgra.g = 0xff;
						color.bgra.r = 0xff;
					}
					for (j = 0; j < 3; j++) {
						face->vertex[j]->diffuse = color.u32;
						face->vertex[j]->specular = color.u32;
					}
				}
				face->flags = (face->flags & 0xf7) | ((material->flags & 1) << 3);
				for (j = 0; j < 3; j++) {
					face->vertex[j]->mode = material->flags & 1;
				}
			}
			else {
				face->material = 0;
			}
		}
		m_FreeTracked(mapping);
	}
}
#endif

/* --- d3_InitUniverse.c --- */

extern int* d3_InteriorSupermap;

#ifdef REBREW_GOLD
void d3_InitFloorGeometryBuffers(D3_FLOOR_GOLD* floor);
/* forward decl removed: d3_TraverseSceneObjects defined above */
/* forward decl removed: d3_InflateObject defined above */
#else
void d3_RebuildFloorMeshes(char* floor);
void d3_UniverseFloorInitNoop(int floor);
#endif
void d3sm_Rebuild(int map, int floor);

/* ADDRESS: GOLD 0x0043deb0 */
/* ADDRESS: GOLDDETL 0x004337f0 */
/* ADDRESS: GOLDDE 0x0043deb0 */
char d3_InitUniverse(int flags)
{
	char buffer[0x100];

	sprintf(
		buffer,
		"iu %i %s (%i df: %i) -> %i",
		d3_CurrentTick,
		d3_ActiveScene,
		d3_CurrentContextIndex,
		d3_UniverseStateFlags,
		flags
	);
#ifdef REBREW_GOLD
	if ((flags & 2) != 0 && d3_CurrentFloor != 0) {
		d3_InitFloorGeometryBuffers((D3_FLOOR_GOLD*) d3_CurrentFloor);
	}
	if ((flags & 1) != 0) {
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0x1ff, (void (*)(char*)) d3_InflateObject);
	}
#else
	if (d3_CurrentFloor != 0) {
		d3_RebuildFloorMeshes((char*) d3_CurrentFloor);
		if ((flags & 2) != 0) {
			d3_UniverseFloorInitNoop((int) d3_CurrentFloor);
		}
	}
#endif
	d3_UniverseStateFlags = ~flags & 3;
	if (d3_UniverseStateFlags == 0 && d3_InteriorSupermap != 0 && d3_CurrentFloor == 0) {
		d3sm_Rebuild((int) d3_InteriorSupermap, 0);
	}
	return 1;
}

/* --- d3_RefreshObjectMesh.c --- */
#if defined(REBREW_GOLD)
int d3_LoadModel(char* a, char* b);
void d3_AttachCachedModelParts(char* o, int a, char* name);
/* ADDRESS: GOLD 0x0043df60 */
/* ADDRESS: GOLDDE 0x0043df60 */
char d3_RefreshObjectMesh(char* object, int* state)
{
	char mesh_name[256];
	char* suffix;
	int len;
	int index;

	if (*(int*) (object + 0x1ec) == 0) {
		return 1;
	}

	if (*(int*) (*(int*) (object + 0x1ec) + 0x104) == 0) {
		return 1;
	}

	if (((D3_OBJECT_VIEW_GOLD*) object)->scene_kind != state[1]) {
		return 1;
	}

	if (*(char*) ((char*) state + 0x10) != 0) {
		state[2] = state[2] + 1;
		return 1;
	}

	if (state[0] != 0) {
		index = state[3];
		state[3] = index + 1;
		((void (*)(int, int, int)) state[0])(0, index, state[2]);
	}

	strcpy(mesh_name, *(char**) (*(int*) (object + 0x1ec) + 0x104));

	len = (int) strlen(mesh_name);
	if (len > 2) {
		suffix = mesh_name + len - 2;
		if (strcmp(suffix, "_0") == 0 || strcmp(suffix, "_1") == 0 || strcmpi(suffix, "_S") == 0) {
			*suffix = '\0';
		}
	}

	d3_CleanupObjectResources((D3_OBJECT_VIEW_GOLD*) object);

	if (d3_LoadModel(mesh_name, mesh_name) != 0) {
		d3_AttachCachedModelParts(object, 0, mesh_name);
	}

	d3_InvalidateSubTreeFlags((int) object, 1);

	return 1;
}
#endif

/* --- d3_ReloadObjectResourcesCallback.c --- */

/* forward decl removed: d3_CleanupObjectResources defined above */
int d3_LoadModel(char* a, char* b);
void d3_AttachCachedModelParts(char* o, int a, char* name);
/* forward decl removed: d3_InvalidateSubTreeFlags defined above */

/* ADDRESS: GOLDTL 0x0043aad0 */
/* ADDRESS: GOLDDETL 0x00433890 */
char d3_ReloadObjectResourcesCallback(char* o, SCENE_PROGRESS_CONTEXT* cb)
{
	char* ext;
	int len;
	int n;
	char buf[0x100];

	if (*(char**) (o + 0x1ec) == 0 || *(char**) (*(char**) (o + 0x1ec) + 0x40c) == 0 ||
		((D3_OBJECT*) o)->scene_kind != cb->id) {
		return 1;
	}
	if (cb->skip) {
		cb->total++;
		return 1;
	}
	if (cb->fn != 0) {
		n = cb->count;
		cb->count = n + 1;
		cb->fn(0, n, cb->total);
	}
	strcpy(buf, *(char**) (*(char**) (o + 0x1ec) + 0x40c));
	len = strlen(buf);
	if (len > 2) {
		ext = buf + len - 2;
		if (!strcmp(ext, "_0") || !strcmp(ext, "_1") || strcmpi(ext, "_S") == 0) {
			*ext = 0;
		}
	}
	d3_CleanupObjectResources((void*) o);
	if (d3_LoadModel(buf, buf)) {
		d3_AttachCachedModelParts(o, 0, buf);
	}
	d3_InvalidateSubTreeFlags((int) o, 1);
	return 1;
}

/* --- d3_ReloadSceneResources.c --- */

#ifdef REBREW_GOLD
char d3_RefreshObjectMesh(char* object, int* state);
#endif

/* ADDRESS: GOLD 0x0043e090 */
/* ADDRESS: GOLDDE 0x0043e090 */
/* ADDRESS: GOLDDETL 0x004339c0 */
void d3_ReloadSceneResources(int mask, int b, SCENE_PROGRESS a)
{
	SCENE_PROGRESS_CONTEXT s;

	s.skip = 1;
	s.count = 0;
	s.total = 0;
	s.fn = a;
	s.id = b;
#ifdef REBREW_GOLD
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, mask, (char (*)(char*, void*)) d3_RefreshObjectMesh, &s);
	s.skip = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, mask, (char (*)(char*, void*)) d3_RefreshObjectMesh, &s);
	d3_ReloadAllTextures(0, a);
#else
	d3_VisitSceneObjects(
		(char*) d3_ActiveScene,
		0,
		mask,
		(char (*)(char*, void*)) d3_ReloadObjectResourcesCallback,
		&s
	);
	s.skip = 0;
	d3_VisitSceneObjects(
		(char*) d3_ActiveScene,
		0,
		mask,
		(char (*)(char*, void*)) d3_ReloadObjectResourcesCallback,
		&s
	);
	d3_ReloadAllTextures(a);
#endif
	UpdateSceneLighting(1);
}

/* --- d3_ToggleObjectHighlightCallback.c --- */

#ifdef REBREW_GOLD
char d3_FreeObjectLightNodes(char* object, int flags);
#endif

/* ADDRESS: GOLD 0x0043e110 */
/* ADDRESS: GOLDTL 0x0043ac80 */
/* ADDRESS: GOLDDETL 0x00433a40 */
/* ADDRESS: GOLDDE 0x0043e110 */
char d3_ToggleObjectHighlightCallback(char* object, char on)
{
	if (on) {
		if (*(int*) (object + 0x218) == 5 && *object == 'r') {
			*(int*) (object + 0x218) = 6;
			*(int*) (object + 0x40) = gm_GameTicks;
			d3_InvalidateSubTreeFlags((int) object, 0);
			return 1;
		}
	}
	else if (*(int*) (object + 0x218) == 6) {
		*(int*) (object + 0x218) = 5;
#ifdef REBREW_GOLD
		d3_FreeObjectLightNodes(object, 0);
#endif
		d3_InvalidateSubTreeFlags((int) object, 0);
	}
	return 1;
}

/* --- d3_SetHighlightMode.c --- */

/* ADDRESS: GOLD 0x0043e180 */
/* ADDRESS: GOLDTL 0x0043ace0 */
/* ADDRESS: GOLDDETL 0x00433aa0 */
/* ADDRESS: GOLDDE 0x0043e180 */
void d3_SetHighlightMode(unsigned char a)
{
	d3_VisitSceneObjects(
		(char*) d3_ActiveScene,
		0,
		6,
		(char (*)(char*, void*)) d3_ToggleObjectHighlightCallback,
		(void*) (unsigned int) a
	);
	UpdateSceneLighting(1);
}

/* --- d3_ResetSceneState.c --- */
#if defined(REBREW_GOLD)
typedef struct ResetState {
	unsigned char padding[0xfc];
	unsigned int vert_count;
	unsigned int face_count;
} ResetState;

typedef struct ResetOwner {
	unsigned char padding[0x1ec];
	ResetState* state;
} ResetOwner;

/* ADDRESS: GOLD 0x0043e1b0 */
/* ADDRESS: GOLDDE 0x0043e1b0 */
void d3_ResetSceneState(char increment)
{
	if (increment != 0) {
		++d3_CurrentTick;
	}
	d3_LightingUpdatePending = 0;
	((ResetOwner*) g_633448)->state->face_count = 0;
	((ResetOwner*) g_633448)->state->vert_count = 0;
	d3s_BuildingPolyCount = 0;
	d3s_BuildingPointCount = 0;
}
#else
/* ADDRESS: GOLDTL 0x0043ad10 */
/* ADDRESS: GOLDDETL 0x00433ad0 */
void d3_IncrementScenePass(char a)
{
	if (a) {
		++d3_CurrentTick;
	}
}
#endif

/* --- d3_RenderScene.c --- */
float d3_CalcFloorFogDistance();
void d3_SetFogRange(float, float);

typedef void (*MaterialStateFn)(unsigned char, unsigned char, int, unsigned char, unsigned char);
typedef void (*BeginPassFn)(unsigned char, int, char);
#ifdef REBREW_GOLD

void d3_ClearViewport(void);
void d3_ClearSoftwareViewport(void*, unsigned char, unsigned char, unsigned char);
typedef struct FLOOR FLOOR;
void d3_RenderFloor(FLOOR* floor, unsigned char animate);
void d3_CollectFlaggedObjects(void);
char d3_RenderSceneObject(char*, void*);
char d3_RenderMirroredObject(char*, void*);
void d3_UpdateAndRenderEffect(char*);
void d3_UpdateAndRenderSky(void*);
void d3_UpdateSceneOverlayObjects(void);
void d3_FlushRenderQueues(void);

extern unsigned char d3_MirrorRenderFlags;
extern void* d3_MirrorObject;
#if defined(REBREW_GOLD)
extern int d3_LastFrameVisibleVertexCount;
extern int d3_LastFrameShadowFaceCount;
extern int d3_LastFrameTextureBytes;
extern int d3_LastFrameVertexCount;
#else
extern int d3_LastFrameVisibleVertexCount, d3_LastFrameShadowFaceCount, d3_LastFrameTextureBytes;
#endif
extern int d3_FrameTextureBytes;
/* ADDRESS: GOLD 0x0043e200 */
/* ADDRESS: GOLDDE 0x0043e200 */
void d3_RenderScene(unsigned int pass, int overlay)
{
	char* p;
	char* next;
	char* object;
	unsigned char hardware;
	float distance;
	float density;
	if (d3_SceneRenderLock < 0) {
		d3_SceneRenderLock = 0;
	}
	if (!d3_Initialized || d3_SceneRenderLock || !d3_ActiveCamera) {
		return;
	}
	hardware = d3_HardwareRendering;
	d3_SceneRenderLock = 1;
	if (hardware) {
		((void (*)(void*)) d3_ClearViewport)(d3_RootData.d3_ViewportRect);
	}
	else {
		d3_ClearSoftwareViewport(
			d3_RootData.d3_ViewportRect,
			((unsigned int) d3_FogColor >> 16) & 0xff,
			((unsigned int) d3_FogColor >> 8) & 0xff,
			d3_FogColor & 0xff
		);
	}
	object = g_633448;
	d3_SineTableReady = 0;
	d3_FrameUpdatedObjectCount = 0;
	d3_FrameDepthBuffers.d3_FrameMaxDepth = 0.0f;
	d3_FrameDepthBuffers.d3_FrameMinDepth = 10000000000.0f;
	*(int*) (*(char**) (object + 0x1ec) + 0x100) = 0;
	object = g_633448;
	*(int*) (*(char**) (object + 0x1ec) + 0xfc) = 0;
	if ((void*) d3_CurrentFloor) {
		if (d3_FogEnabled && d3_FloorFogClampEnabled) {
			object = d3_ActiveCamera;
			distance = d3_CalcFloorFogDistance((void*) d3_CurrentFloor, object + 0x4c, object + 0x18c);
			if (distance < d3_FrameDepthBuffers.d3_SceneFogEnd) {
				density =
					(1.0f - (d3_FrameDepthBuffers.d3_SceneFogEnd - distance) / d3_FrameDepthBuffers.d3_SceneFogEnd) *
					d3_ScanHeadStorage.d3_SceneFogStart;
				d3_SetFogRange(density, distance);
			}
			else {
				d3_SetFogRange(d3_ScanHeadStorage.d3_SceneFogStart, d3_FrameDepthBuffers.d3_SceneFogEnd);
			}
		}
		d3_RenderFloor((FLOOR*) d3_CurrentFloor, overlay);
	}
	d3_MirrorObject = 0;
	d3_CollectFlaggedObjects();
	d3_FrameVisibleObjectCount = 0;
	d3_FrameTestedObjectCount = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, pass, d3_RenderSceneObject, 0);
	object = g_633448;
	if (*(int*) (*(char**) (object + 0x1ec) + 0x100) > 0 && d3d_UsedZBufferFormat.applied.shadows) {
		d3_RenderSceneObject(object, 0);
	}
	p = d3_SceneRenderListHeadSentinel.next;
	if (p != d3_particle_Storage.d3_SceneRenderListTailSentinel) {
		do {
			next = *(char**) (p + 0x314);
			d3_UpdateAndRenderEffect(p);
			p = next;
		} while (next != d3_particle_Storage.d3_SceneRenderListTailSentinel);
	}
	if (d3_ActiveSky) {
		d3_UpdateAndRenderSky((void*) d3_ActiveSky);
	}
	if ((unsigned char) overlay) {
		d3_UpdateSceneOverlayObjects();
	}
	if (d3d_UsedZBufferFormat.applied.mirrors == 1 && d3_MirrorObject && d3_SceneResourceCount &&
		d3_SceneResourceTable && (d3_MirrorRenderFlags & 1)) {
		d3_VisitSceneObjects((char*) d3_ActiveScene, 0, pass, d3_RenderMirroredObject, d3_MirrorClipContext);
	}
	if (d3_FrameDepthBuffers.d3_FrameMinDepth == 10000000000.0f) {
		d3_FrameDepthBuffers.d3_FrameMinDepth = 0.0f;
	}
	d3_LastRenderedFaceCount = d3_PolyListCount;
	d3_LastFrameVisibleVertexCount = d3_FrameVisibleVertexCount;
	d3_LastFrameFaceCount = d3_FrameSubmittedFaceCount;
	d3_LastFrameVertexCount = d3_FrameSubmittedVertexCount;
	object = *(char**) ((char*) g_633448 + 0x1cc);
	d3_LastFrameShadowFaceCount = *(int*) (object + 0xc);
	d3_FlushRenderQueues();
	d3_LastFrameTextureBytes = d3_FrameTextureBytes;
	d3_LastFramePolyCount = d3_TextureSwitchCount;
	--d3_SceneRenderLock;
}
#else
int m_pool_clear();
void d3_EndScenePass(void);
void d3_SetRenderMaterialState(
	unsigned char alpha,
	unsigned char flags,
	int color,
	unsigned char test,
	unsigned char cull
);
unsigned char d3_RenderRootSceneObjects(int scene_object);
void d3_RenderWaterFloorCells(char* floor, char update_animated_materials);
typedef struct Terrain Terrain;
void d3_RenderFloorTerrain(Terrain* terrain);
int d3_UpdateFloorVisibility();
void d3_BeginScenePass(unsigned char fog, int color, char light);
void d3_CollectSceneRenderLists(int ctx, unsigned char mask);
void d3_UpdateSceneLightFlickers(void);
void d3_SelectActiveObjectLights(float a, float b, char* c, void* d, void* e);
int d3_RenderPlanarReflections();
int d3_RenderSceneList();
int d3_BuildSceneShadows();
int d3_RenderShadowPatches();
int d3_UpdateAndRenderSky();

typedef struct D3_SCENE_DEVICE D3_SCENE_DEVICE;
typedef struct D3_SCENE_DEVICE_VTBL {
	char pad0[0x90];
	int(__stdcall* Clear)(D3_SCENE_DEVICE* self, int count, void* rects, int flags, int color, float z, int stencil);
	int(__stdcall* SetTransform)(D3_SCENE_DEVICE* self, int state, void* m);
	char pad98[0xc8 - 0x98];
	int(__stdcall* SetRenderState)(D3_SCENE_DEVICE* self, int state, int value);
	char padcc[0xf4 - 0xcc];
	int(__stdcall* SetTexture)(D3_SCENE_DEVICE* self, int stage, int tex);
} D3_SCENE_DEVICE_VTBL;
struct D3_SCENE_DEVICE {
	D3_SCENE_DEVICE_VTBL* vtbl;
};

typedef struct D3_SCENE_MESH D3_SCENE_MESH;
typedef struct D3_SCENE_MESH_VTBL {
	void* QueryInterface;
	void* AddRef;
	void* Release;
	int(__stdcall* DrawSubset)(D3_SCENE_MESH* self, int i);
} D3_SCENE_MESH_VTBL;
struct D3_SCENE_MESH {
	D3_SCENE_MESH_VTBL* vtbl;
};

/* Non-Gold d3_RenderScene externs (header-covered ones removed). */
/* ADDRESS: GOLDTL 0x0043ad20 */
/* ADDRESS: GOLDDETL 0x00433ae0 */
void d3_RenderScene(unsigned int pass, int update_animated_materials)
{
	int node;
	int cull_mode;
	int* outer;
	int* drawNode;
	float fogDistance;

	if (d3_SceneRenderLock < 0) {
		d3_SceneRenderLock = 0;
	}
	if (d3_Initialized && !d3_SceneRenderLock && *(int*) &d3_ActiveCamera) {
		cull_mode = 3;
		d3_SceneRenderLock = 1;
		((D3_SCENE_DEVICE*) d3_Direct3DDevice8)
			->vtbl
			->Clear((D3_SCENE_DEVICE*) d3_Direct3DDevice8, 1, d3_RootData.d3_ViewportRect, 3, d3_FogColor, 1.0f, 0);
		d3_FrameDepthBuffers.d3_FrameMaxDepth = 0.0f;
		d3_FrameDepthBuffers.d3_FrameMinDepth = 10000000000.0f;
		if (*(int*) &d3_CurrentFloor) {
			d3_UpdateFloorVisibility(*(int*) &d3_CurrentFloor);
		}
		*(int*) &d3_ModelListTables.d3_PlanarReflectionTarget = 0;
		d3_CollectSceneRenderLists(*(int*) &d3_ActiveCamera, d3_d3d_Storage.d3_RenderQualityFlags.shadows != 0);
		if ((char) update_animated_materials) {
			d3_UpdateSceneLightFlickers();
		}
		if (d3_d3d_Storage.d3_RenderQualityFlags.shadows) {
			d3_BuildSceneShadows();
		}
		if (*(int*) &d3_CurrentFloor) {
			if (d3_FogEnabled && d3_FloorFogClampEnabled) {
				fogDistance = d3_CalcFloorFogDistance(
					*(int*) &d3_CurrentFloor,
					*(int*) &d3_ActiveCamera + 0x4c,
					*(int*) &d3_ActiveCamera + 0x18c
				);
				if (fogDistance < d3_FrameDepthBuffers.d3_SceneFogEnd) {
					d3_SetFogRange(
						(1.0f -
						 (d3_FrameDepthBuffers.d3_SceneFogEnd - fogDistance) / d3_FrameDepthBuffers.d3_SceneFogEnd) *
							d3_ScanHeadStorage.d3_SceneFogStart,
						fogDistance
					);
				}
				else {
					d3_SetFogRange(d3_ScanHeadStorage.d3_SceneFogStart, d3_FrameDepthBuffers.d3_SceneFogEnd);
				}
			}
			((D3_SCENE_DEVICE*) d3_Direct3DDevice8)
				->vtbl->SetRenderState((D3_SCENE_DEVICE*) d3_Direct3DDevice8, 0x24, *(int*) &D3_FOG_START);
			((D3_SCENE_DEVICE*) d3_Direct3DDevice8)
				->vtbl->SetRenderState((D3_SCENE_DEVICE*) d3_Direct3DDevice8, 0x25, *(int*) &D3_FOG_END);
		}
		((D3_SCENE_DEVICE*) d3_Direct3DDevice8)->vtbl->SetRenderState((D3_SCENE_DEVICE*) d3_Direct3DDevice8, 0x8b, -1);
		((BeginPassFn) d3_BeginScenePass)(d3_FogEnabled, d3_FogColor, 1);
		if (d3_ActiveSky) {
			d3_UpdateAndRenderSky(d3_ActiveSky);
		}
		if (*(int*) &d3_CurrentFloor) {
			d3_RenderFloorTerrain((Terrain*) *(int*) &d3_CurrentFloor);
		}
		*(int*) &d3_RenderedRootObjectCount = 0;
		d3_FrameUpdatedObjectCount = 0;
		((D3_SCENE_DEVICE*) d3_Direct3DDevice8)->vtbl->SetRenderState((D3_SCENE_DEVICE*) d3_Direct3DDevice8, 0x89, 1);
		node = (int) d3_VisibleObjectListHead;
		while (node) {
			((unsigned char (*)(int, int)) d3_RenderRootSceneObjects)(node, 0);
			node = *(int*) (node + 0x1f0);
		}
		if (*(int*) &d3_ModelListTables.d3_PlanarReflectionTarget) {
			d3_RenderPlanarReflections(*(int*) &d3_ModelListTables.d3_PlanarReflectionTarget);
		}
		for (outer = d3_AlphaRenderListHead; outer; outer = (int*) outer[10]) {
			((D3_SCENE_DEVICE*) d3_Direct3DDevice8)
				->vtbl->SetTransform((D3_SCENE_DEVICE*) d3_Direct3DDevice8, 0x100, (void*) outer[1]);
			if ((outer[6] & 0x80000000) != 0) {
				d3_SelectActiveObjectLights(
					*(float*) &outer[4],
					*(float*) &outer[5],
					(char*) (*(int*) (*outer + 0x1cc) + 0x280),
					(void*) d3_mirror_reflection_Storage.d3_ReflectionMatrix,
					(void*) d3_mirror_reflection_Storage.d3_ReflectionNormalMatrix
				);
			}
			else {
				d3_SelectActiveObjectLights(
					*(float*) &outer[4],
					*(float*) &outer[5],
					(char*) (*(int*) (*outer + 0x1cc) + 0x280),
					0,
					0
				);
			}
			drawNode = outer;
			do {
				node = drawNode[3];
				((D3_SCENE_DEVICE*) d3_Direct3DDevice8)
					->vtbl->SetTexture((D3_SCENE_DEVICE*) d3_Direct3DDevice8, 0, *(int*) (node + 0x50));
				((MaterialStateFn) d3_SetRenderMaterialState)(
					((unsigned char*) drawNode)[0x1c],
					((*(unsigned char*) (node + 0x54) & 1) << 1) | (((unsigned char*) drawNode)[0x1e] & 1),
					drawNode[8],
					(((unsigned char*) drawNode)[0x1e] >> 1) & 1,
					(*(unsigned char*) (node + 0x54) >> 3) & 1
				);
				if (!(*(unsigned char*) (node + 0x54) & 8) &&
					((unsigned int) drawNode[6] >> 0x1b & 1) != (unsigned int) (cull_mode == 2)) {
					cull_mode = (~drawNode[6] & 0x8000000U | 0x10000000) >> 0x1b;
					((D3_SCENE_DEVICE*) d3_Direct3DDevice8)
						->vtbl->SetRenderState((D3_SCENE_DEVICE*) d3_Direct3DDevice8, 0x16, cull_mode);
				}
				((D3_SCENE_MESH*) drawNode[2])->vtbl->DrawSubset((D3_SCENE_MESH*) drawNode[2], drawNode[6] & 0x7ffffff);
				drawNode = (int*) drawNode[9];
			} while (drawNode);
		}
		((D3_SCENE_DEVICE*) d3_Direct3DDevice8)
			->vtbl->SetRenderState((D3_SCENE_DEVICE*) d3_Direct3DDevice8, 0x16, (d3_CullDisabled == 0) * 2 + 1);
		((D3_SCENE_DEVICE*) d3_Direct3DDevice8)->vtbl->SetRenderState((D3_SCENE_DEVICE*) d3_Direct3DDevice8, 0x89, 0);
		if (d3_d3d_Storage.d3_RenderQualityFlags.shadows) {
			d3_RenderShadowPatches(*(int*) &d3_ActiveCamera);
		}
		if (*(int*) &d3_CurrentFloor) {
			d3_RenderWaterFloorCells((char*) *(int*) &d3_CurrentFloor, update_animated_materials);
		}
		m_pool_clear((int) &d3_RenderNodePool);
		d3_AlphaRenderListHead = 0;
		d3_RenderSceneList();
		d3_EndScenePass();
		if (d3_FrameDepthBuffers.d3_FrameMinDepth == 1.0e10f) {
			d3_FrameDepthBuffers.d3_FrameMinDepth = 0.0f;
		}

		d3_LastRenderedFaceCount = d3_ModelListTables.d3_RenderedFaceCount;
		d3_LastRenderedVertexCount = d3_SceneCtxData.d3_RenderedVertexCount;
		d3_LastFrameFaceCount = d3_FrameDepthBuffers.d3_FrameFaceCount;
		d3_LastFramePolyCount = D3_FRAME_VERTEX_COUNT;
		d3_LastSceneStat = d3_ModelListTables.d3_CurrentSceneStat;
		d3_AuxiliaryFrameStat = 0;
		d3_LastSceneAuxStat = d3_SceneCtxData.d3_CurrentSceneAuxStat;
		d3_SceneRenderLock--;
	}
}
#endif

/* --- d3_UpdateScene.c --- */
extern unsigned int d3_SceneFrameRate;
extern unsigned int d3_SceneShortFrameRate;
extern unsigned int d3_SceneFrameCount;
extern unsigned int d3_SceneLastFrameTick;
extern unsigned int d3_SceneLastShortTick;
extern unsigned int d3_SceneShortFrameCount;
#ifdef REBREW_GOLD
char d3_UpdateSceneObjectAnimCallback(char* object, void* ctx);
#endif

typedef struct {
	char* node;
	char pad[SCENE_CONTEXT_SIZE - 4];
} D3_SCENE_CTX_ENTRY;

/* Flushes cached timing and walks the scene tree, then refreshes both
 * frame-rate counters. Re-entrant calls return before the mode hook. */
/* ADDRESS: GOLD 0x0043e4d0 */
/* ADDRESS: GOLDTL 0x0043b170 */
/* ADDRESS: GOLDDETL 0x00433f30 */
/* ADDRESS: GOLDDE 0x0043e4d0 */
void d3_UpdateScene(unsigned int flags, char force, unsigned int mode, char deep)
{
	if (d3_SceneRenderLock < 0) {
		d3_SceneRenderLock = 0;
	}
	if (!d3_Initialized || d3_SceneRenderLock != 0 || !d3_ActiveCamera) {
		return;
	}
	d3_SceneRenderLock = 1;
	if (force) {
		unsigned int now;
		unsigned int elapsed;
		unsigned int frames;
		unsigned int elapsed2;
		unsigned int frames2;
		unsigned int fl;
		int i;
		D3_SCENE_CTX_ENTRY* entry;
		char* node;

		now = gm_GameTicks;
		d3_UpdateTextureScrollOffsets(now);
		fl = flags | 0x181;
		d3_VisitSceneObjects((char*) d3_ActiveScene, 0, fl, d3_UpdateSceneObjectAnimCallback, (void*) now);
		if (deep) {
			i = 0;
			entry = (D3_SCENE_CTX_ENTRY*) ((int) ((char (*)[992])(&d3_SceneCtxData.d3_Universes)) + 0x80);
			do {
				if (i != d3_CurrentContextIndex) {
					node = entry->node;
					if (node != 0 && node != d3_RootData.d3_SceneRootSentinel) {
						do {
							d3_VisitSceneObjects(
								(char*) d3_ActiveScene,
								node,
								fl,
								d3_UpdateSceneObjectAnimCallback,
								(void*) (now | 0x80000000)
							);
							node = *(char**) (node + OBJECT_NEXT);
						} while (node != d3_RootData.d3_SceneRootSentinel);
					}
				}
				i++;
				entry++;
#ifdef REBREW_GOLD
			} while ((int) entry < ((int) ((char (*)[64][992])(&d3_SceneCtxData.d3_Universes)) + 0xf880));
#else
			} while ((int) entry < (int) d3_SceneCtxData.d3_AnimListSentinel);
#endif
		}
		frames = ++d3_SceneFrameCount;
		elapsed = now - d3_SceneLastFrameTick;
		node = (char*) tb_TimerDelay;
		if (elapsed > 60 && elapsed > 0) { /* NOLINT(misc-redundant-expression) */
			d3_SceneFrameCount = 0;
			d3_SceneLastFrameTick = now;
			d3_SceneFrameRate = frames * 1000 / (elapsed * (unsigned int) node);
		}
		frames2 = ++d3_SceneShortFrameCount;
		elapsed2 = now - d3_SceneLastShortTick;
		if (elapsed2 > 10 && elapsed2 > 0) { /* NOLINT(misc-redundant-expression) */
			d3_SceneShortFrameCount = 0;
			d3_SceneLastShortTick = now;
			d3_SceneShortFrameRate = frames2 * 1000 / (elapsed2 * (unsigned int) node);
		}
	}
#ifdef REBREW_GOLD
	d3_ResetSceneState(mode);
#else
	d3_IncrementScenePass(mode);
#endif
	d3_SceneRenderLock--;
}

/* --- d3_RenderFrame.c --- */

/* forward decl removed: d3_RenderScene defined above */
/* forward decl removed: d3_UpdateScene defined above */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043e680 */
/* ADDRESS: GOLDDE 0x0043e680 */
void d3_RenderFrame(int pass, int overlay, int mode)
{
	d3_RenderScene((unsigned int) pass, overlay);
	d3_UpdateScene((unsigned int) pass, overlay, mode, 1);
}
#else
/* ADDRESS: GOLDTL 0x0043b320 */
/* ADDRESS: GOLDDETL 0x004340e0 */
void d3_RenderFrame(void* renderPass, void* overlay, int mode)
{
	d3_RenderScene((unsigned int) renderPass, (int) overlay);
	d3_ModelListTables.d3_RenderedFaceCount = 0;
	d3_FrameDepthBuffers.d3_FrameFaceCount = 0;
	D3_FRAME_VERTEX_COUNT = 0;
	d3_SceneCtxData.d3_RenderedVertexCount = 0;
	d3_UpdateScene((unsigned int) renderPass, (int) overlay, mode, 1);
}
#endif

/* --- d3_ResetDeviceObjects.c --- */
#if !defined(REBREW_GOLD)
typedef struct IRes IRes;
/* SIZE 0xc */
typedef struct {
	void* slots[2];
	unsigned long(__stdcall* Release)(IRes*);
} IResVtbl;
/* SIZE 0x4 */
struct IRes {
	IResVtbl* v;
};

void d3_ReleaseSkyDomeBuffers(int a);
void d3_SelectSceneContext(int a, int b);
/* forward decl removed: d3_RebuildFloorMeshes defined above */
void d3_CreateSkyDomeBuffers(int a);

/* ADDRESS: GOLDTL 0x0043b360 */
/* ADDRESS: GOLDDETL 0x00434120 */
char d3_ResetDeviceObjects(void)
{
	char* o;
	int saved;
	int i;
	char r;

	r = 0;
	d3_ReleaseVertexBufferPtr();
	for (o = (*(char**) ((char*) D3_MODEL_LIST_END_SENTINEL + 0x1f8)); o != D3_MODEL_LIST_SENTINEL;
		 o = *(char**) (o + 0x1f8)) {
		if (((D3_MESH*) o)->blendedMesh != 0) {
			d8_vesa_Storage.d3_LastReleaseRefCount =
				((IRes*) ((D3_MESH*) o)->blendedMesh)->v->Release((IRes*) ((D3_MESH*) o)->blendedMesh);
			((D3_MESH*) o)->blendedMesh = 0;
		}
	}
	if (d3_CurrentFloor != 0) {
		d3_ReleaseTerrainSurfaces((char*) d3_CurrentFloor);
	}
	if (d3_ActiveSky != 0) {
		d3_ReleaseSkyDomeBuffers(d3_ActiveSky);
	}
	d3_ResetSceneAuxSlots();
	saved = d3_CurrentContextIndex;
	for (i = 0; i < 0x40; i++) {
		if (i != saved) {
			d3_SelectSceneContext(i, 1);
			if (d3_CurrentFloor != 0) {
				d3_ReleaseTerrainSurfaces((char*) d3_CurrentFloor);
			}
			if (d3_ActiveSky != 0) {
				d3_ReleaseSkyDomeBuffers(d3_ActiveSky);
			}
			d3_ResetSceneAuxSlots();
		}
	}
	d3_SelectSceneContext(saved, 1);
	d3_ReleaseAllShadowTextures();
	d3_InvalidateDeviceResources();
	d3_ResetGraphicsDevice();
	if (d3_TestCooperativeLevel() == 0) {
		d3_RestoreDeviceResources();
		d3_ResetRenderStates(0);
		d3_AllocRenderVertexBuffer();
		if (d3_CurrentFloor != 0) {
			d3_RebuildFloorMeshes((char*) d3_CurrentFloor);
		}
		if (d3_ActiveSky != 0) {
			d3_CreateSkyDomeBuffers((int) d3_ActiveSky);
		}
		d3_AllocShadowTextures();
		for (i = 0; i < 0x40; i++) {
			if (i != saved) {
				d3_SelectSceneContext(i, 1);
				if (d3_CurrentFloor != 0) {
					d3_RebuildFloorMeshes((char*) d3_CurrentFloor);
					UpdateSceneLighting(1);
				}
				if (d3_ActiveSky != 0) {
					d3_CreateSkyDomeBuffers(d3_ActiveSky);
				}
			}
		}
		d3_SelectSceneContext(saved, 1);
		UpdateSceneLighting(1);
		r = 1;
	}
	return r;
}
#endif

D3_ROOTDATA d3_RootData;
D3_SCANHEADSTORAGE d3_ScanHeadStorage;
#if defined(REBREW_GOLD)
float d3_InvViewportZFar;
float d3_FogEnd;
float d3_ViewportScreenHeight;
float d3_ViewportScreenWidth;
float d3_FogStart;
float d3_FrustumHalfFovX;
char d3_ModelListSentinel[516];
float d3_FrustumHalfFovY;
int d3_DefaultEffectMaterial[26];
#else
D3_MODELLISTTABLES d3_ModelListTables;
#endif
int d3_ScanVertexX[3];
int d3_ScanVertexY[3];
D3_FRAMEDEPTHBUFFERS d3_FrameDepthBuffers;
D3_SCENECTXDATA d3_SceneCtxData;
