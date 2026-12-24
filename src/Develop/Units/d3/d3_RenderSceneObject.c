/* clang-format off */
#include <stdlib.h>
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_floor_chunk.h"
extern int d3s_ShadowsDrawn;
extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
/* clang-format on */

#define SHADOWS_DRAWN (*(unsigned int*) &d3s_ShadowsDrawn)
#define MATERIAL_STATES ((char*) d3_FrustumPlaneSets)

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

#define OBJECT_FLAGS(o) ((OBJECT_STATE_BITS*) ((o) + 0x210))

char* d3_SelectObjectLod(char* object);
unsigned char d3_CalcObjectFrustumMask(char* object, char* mesh, char* camera);
char d3_UpdateObjectLighting(char* object);
void d3_UpdateObjectShadowMaps(char* object);
void d3_BlendObjectMorphVertices(char* object, char* mesh, float* matrix);
void d3_ProjectObjectVertices(char* object);
void d3_PrepareObjectMaterialClipPlane(char* object, char* context);

extern char* d3_ActiveCamera;
extern float d3_FrameMinDepth;
extern float d3_InvViewportZFar;
extern int d3_MaxLightingUpdateVerts;
extern int d3_MaxGeometryUpdateVerts;
extern int d3_FrameUpdatedObjectCount;
extern unsigned char g_633450;
extern int g_633494;
extern int g_633498;
extern int d3_SineTableReady;
extern char g_fb9900[];
extern int g_fc2dc4;
extern int* g_fc2dc8;
extern int g_fc2dcc;
extern int g_fc7b60;
extern int g_fe73f8;
extern int g_fe75b0;
extern unsigned char g_fe7671;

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

	g_633494++;
	mesh = d3_SelectObjectLod(object);
	if (mesh) {
		bounds = *(char**) (object + 0x1ec);
		g_fc7b60 += *(int*) (mesh + 0xc);
		g_fc2dc4 += *(int*) (mesh + 8);
		OBJECT_FLAGS(object)->mirrored = 0;
		lod_changed = OBJECT_FLAGS(object)->dirty;
		OBJECT_FLAGS(object)->was_dirty = lod_changed;
		OBJECT_FLAGS(object)->dirty = 0;
		if (*(unsigned int*) (bounds + 0xb0) == d3_CurrentTick) {
			bounds[0x96d] |= 0x40;
		}
		else if (lod_changed || OBJECT_FLAGS(object)->lod_switched) {
			bounds[0x96d] = d3_CalcObjectFrustumMask(object, mesh, d3_ActiveCamera);
		}
		mask = bounds[0x96d];
		if (!(mask & 0x40)) {
			g_fe75b0 += *(int*) (mesh + 8);
			g_633498++;
			sort_base = 1;
			if (OBJECT_FLAGS(object)->lod_switched) {
				*(char**) (object + 0x1cc) = mesh;
				lod_changed = 1;
				OBJECT_FLAGS(object)->dirty = lod_changed;
				if (*(int*) (object + 0x218) == 4 && object != d3_FrameVertexCount &&
					(*(unsigned int*) (*(char**) (object + 0x1ec) + 0x95c) < (unsigned int) LightingUpdateCount ||
					 d3_LightingUpdatePending)) {
					d3_UpdateObjectLighting(object);
				}
				OBJECT_FLAGS(object)->lod_switched = 0;
			}
			else if (!OBJECT_FLAGS(object)->dirty) {
				if (!(*(float*) (bounds + 0x88) > d3_FrameMinDepth)) {
					depth = *(float*) (bounds + 0x88);
					d3_FrameMinDepth = depth;
				}
				if (!(*(float*) (bounds + 0x8c) < d3_FrameMaxDepth)) {
					depth = *(float*) (bounds + 0x8c);
					d3_FrameMaxDepth = depth;
				}
			}
			if (((unsigned char) object[0x211] >> 2) & g_633450 & g_fe7671 & 1) {
				SHADOWS_DRAWN = 0;
				d3_UpdateObjectShadowMaps(object);
				if (SHADOWS_DRAWN > 0) {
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
			if (object != d3_FrameVertexCount && *(int*) (object + 0x218) == 4 &&
				*(unsigned int*) (bounds + 0x95c) < (unsigned int) LightingUpdateCount &&
				(unsigned int) d3_FrameUpdatedObjectCount < (unsigned int) d3_MaxLightingUpdateVerts) {
				d3_FrameUpdatedObjectCount += *(int*) (mesh + 8);
				d3_UpdateObjectLighting(object);
			}
			d3_PrepareObjectMaterialClipPlane(object, g_fb9900);
			if (object == d3_FrameVertexCount || (unsigned char) mesh[0x190] < 0xff || (mesh[0x192] & 1)) {
				sort_base = 0x4000;
			}
			count = g_fe73f8 - g_fc2dcc;
			if (*(int*) (mesh + 0xc) < count) {
				count = *(int*) (mesh + 0xc);
			}
			if (g_633450) {
				face = *(char**) (mesh + 4);
				for (; count > 0; count--, face += 0x28) {
					if (!(face[0x24] & 0x80)) {
						continue;
					}
					resource = *(char**) (face + 0x14);
					g_fc2dc8[1] = (int) face;
					if (resource) {
						*g_fc2dc8 = ((SCENE_RESOURCE*) resource - d3_TextureBank) + sort_base;
						*(unsigned int*) (resource + 0x54) = d3_CurrentTick;
					}
					else {
						*g_fc2dc8 = 0;
					}
					*(char**) (face + 0xc) = MATERIAL_STATES + (face[0x24] & 0x3f) * 0x68;
					g_fc2dc8 += 2;
					g_fc2dcc++;
				}
			}
			else {
				face = *(char**) (mesh + 4);
				for (; count > 0; count--, face += 0x28) {
					if (!(face[0x24] & 0x80)) {
						continue;
					}
					g_fc2dc8[1] = (int) face;
					depth = *(float*) (*(char**) face + 8);
					if (depth < *(float*) (*(char**) (face + 4) + 8)) {
						depth = *(float*) (*(char**) (face + 4) + 8);
					}
					if (depth < *(float*) (*(char**) (face + 8) + 8)) {
						depth = *(float*) (*(char**) (face + 8) + 8);
					}
					scale = d3_InvViewportZFar * 16777216.0f;
					d3_FloatToInt(g_fc2dc8, scale * depth * 3.0f);
					resource = *(char**) (face + 0x14);
					if (resource) {
						*(unsigned int*) (resource + 0x54) = d3_CurrentTick;
					}
					*(char**) (face + 0xc) = MATERIAL_STATES + (face[0x24] & 0x3f) * 0x68;
					g_fc2dc8 += 2;
					g_fc2dcc++;
				}
			}
			return 1;
		}
		if ((((unsigned char) object[0x213] >> 1) | lod_changed) & ((unsigned char) object[0x211] >> 2) & g_fe7671 &
			g_633450 & 1) {
			SHADOWS_DRAWN = 0;
			if (lod_changed) {
				d3_ProjectNodeShadows(object);
			}
			else {
				d3_UpdateObjectShadowMaps(object);
			}
		}
		if (object != d3_FrameVertexCount && *(int*) (object + 0x218) == 4 &&
			*(unsigned int*) (bounds + 0x95c) < (unsigned int) LightingUpdateCount &&
			(unsigned int) d3_SineTableReady < (unsigned int) d3_MaxGeometryUpdateVerts) {
			d3_SineTableReady += *(int*) (mesh + 8);
			object[0x210] |= 4;
			d3_UpdateObjectLighting(object);
		}
	}
	return 1;
}
