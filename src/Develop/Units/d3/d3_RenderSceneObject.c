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
extern char* g_633448;
extern unsigned char g_633450;
extern int g_633494;
extern int g_633498;
extern int g_633b08;
extern char g_fb9900[];
extern int g_fc2dc4;
extern int* g_fc2dc8;
extern int g_fc2dcc;
extern float g_fc5338;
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
	unsigned char flags;
	int count;
	int sort_base;
	int visible;
	float depth;

	g_633494++;
	mesh = d3_SelectObjectLod(object);
	if (mesh == 0) {
		return 1;
	}
	bounds = *(char**) (object + 0x1ec);
	g_fc7b60 += *(int*) (mesh + 0xc);
	g_fc2dc4 += *(int*) (mesh + 8);
	flags = (unsigned char) object[0x210] & 0xef;
	object[0x210] = flags;
	lod_changed = (flags >> 2) & 1;
	flags = ((lod_changed & 1) << 3) ^ (flags & 0xf3);
	object[0x210] = flags;
	if (*(unsigned int*) (bounds + 0xb0) == d3_CurrentTick) {
		bounds[0x96d] |= 0x40;
	}
	else if (lod_changed || (flags & 0x40)) {
		bounds[0x96d] = d3_CalcObjectFrustumMask(object, mesh, d3_ActiveCamera);
	}
	mask = bounds[0x96d];
	if (!(mask & 0x40)) {
		g_fe75b0 += *(int*) (mesh + 8);
		g_633498++;
		visible = 1;
		flags = object[0x210];
		if (flags & 0x40) {
			*(char**) (object + 0x1cc) = mesh;
			lod_changed = 1;
			object[0x210] = (flags & 0xfb) ^ 4;
			if (*(int*) (object + 0x218) == 4 && object != g_633448 &&
				(*(unsigned int*) (*(char**) (object + 0x1ec) + 0x95c) < (unsigned int) LightingUpdateCount ||
				 d3_LightingUpdatePending)) {
				d3_UpdateObjectLighting(object);
			}
			object[0x210] &= 0xbf;
		}
		else if (!(flags & 4)) {
			d3_FrameMinDepth =
				*(float*) (bounds + 0x88) > d3_FrameMinDepth ? d3_FrameMinDepth : *(float*) (bounds + 0x88);
			g_fc5338 = *(float*) (bounds + 0x8c) < g_fc5338 ? g_fc5338 : *(float*) (bounds + 0x8c);
		}
		if (((unsigned char) object[0x211] >> 2) & g_fe7671 & g_633450 & 1) {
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
		if (object != g_633448 && *(int*) (object + 0x218) == 4 &&
			*(unsigned int*) (bounds + 0x95c) < (unsigned int) LightingUpdateCount &&
			(unsigned int) d3_FrameUpdatedObjectCount < (unsigned int) d3_MaxLightingUpdateVerts) {
			d3_FrameUpdatedObjectCount += *(int*) (mesh + 8);
			d3_UpdateObjectLighting(object);
		}
		d3_PrepareObjectMaterialClipPlane(object, g_fb9900);
		if (object == g_633448 || (unsigned char) mesh[0x190] < 0xff || (mesh[0x192] & 1)) {
			sort_base = 0x4000;
		}
		else {
			sort_base = visible;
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
				depth = __max(*(float*) (*(char**) (face + 4) + 8), *(float*) (*(char**) face + 8));
				if (depth < *(float*) (*(char**) (face + 8) + 8)) {
					depth = *(float*) (*(char**) (face + 8) + 8);
				}
				d3_FloatToInt(g_fc2dc8, (d3_InvViewportZFar * 16777216.0f) * 3.0f * depth);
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
	if (object != g_633448 && *(int*) (object + 0x218) == 4 &&
		*(unsigned int*) (bounds + 0x95c) < (unsigned int) LightingUpdateCount &&
		(unsigned int) g_633b08 < (unsigned int) d3_MaxGeometryUpdateVerts) {
		g_633b08 += *(int*) (mesh + 8);
		object[0x210] |= 4;
		d3_UpdateObjectLighting(object);
	}
	return 1;
}
