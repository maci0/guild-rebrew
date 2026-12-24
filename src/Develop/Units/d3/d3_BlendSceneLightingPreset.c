#ifdef REBREW_GOLD
/* Morphs the colour/position tables between animation slots a0 and a0+1 by
 * factor t, scales the first vector by scale, and blends the six palette
 * entries of the slot into d3_ActiveFogPalette. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"
/* Luminance of d3_SceneAmbientColor. */
extern float d3_SceneFogDistance;
/* Scene lighting vector. */
extern VECTOR3 d3_SceneLightingVec;
/* Lighting slot last blended. */
extern int g_5fbcfc;
extern Pal_1041d20 d3_ActiveFogPalette[6];
typedef struct {
	unsigned char c0;
	unsigned char c1;
	unsigned char c2;
	unsigned char c3;
	float f4;
	float f8;
} Pal;
typedef struct {
	VECTOR3 a;
	VECTOR3 b;
	Pal pal[6];
} Slot449de0;
typedef struct {
	unsigned char c0;
	unsigned char c1;
	unsigned char c2;
	unsigned char c3;
} Col;
typedef struct {
	char pad0[0xaa4];
	Col color;
} Sky449de0;

void d3_VisitSceneObjects(int scene, int node, int flags, void* cb, void* context);
void UpdateSceneLighting(int a);

/* ADDRESS: GOLD 0x00449de0 */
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
	d3_SceneFogDistance =
		d3_SceneAmbientColor.x * 0.3f + d3_SceneAmbientColor.y * 0.59f + d3_SceneAmbientColor.z * 0.11f;
	c[0] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.x - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.x;
	c[1] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.y - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.y;
	c[2] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.z - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.z;
	light = &d3_SceneLightingVec;
	light->x = c[0] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.x;
	light->y = c[1] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.y;
	light->z = c[2] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.z;
	inv = 1.0f - t;
	for (i = 0; i < 6; i++) {
		((Pal*) d3_ActiveFogPalette)[i].c2 = (int) (((Slot449de0*) d3_CurrentLightingPreset)[slot].pal[i].c2 * inv +
													((Slot449de0*) d3_CurrentLightingPreset)[n].pal[i].c2 * t);
		((Pal*) d3_ActiveFogPalette)[i].c1 = (int) (((Slot449de0*) d3_CurrentLightingPreset)[slot].pal[i].c1 * inv +
													((Slot449de0*) d3_CurrentLightingPreset)[n].pal[i].c1 * t);
		((Pal*) d3_ActiveFogPalette)[i].c0 = (int) (((Slot449de0*) d3_CurrentLightingPreset)[slot].pal[i].c0 * inv +
													((Slot449de0*) d3_CurrentLightingPreset)[n].pal[i].c0 * t);
		((Pal*) d3_ActiveFogPalette)[i].f4 = ((Slot449de0*) d3_CurrentLightingPreset)[slot].pal[i].f4 * inv +
											 ((Slot449de0*) d3_CurrentLightingPreset)[n].pal[i].f4 * t;
		((Pal*) d3_ActiveFogPalette)[i].f8 = ((Slot449de0*) d3_CurrentLightingPreset)[slot].pal[i].f8 * inv +
											 ((Slot449de0*) d3_CurrentLightingPreset)[n].pal[i].f8 * t;
	}
	UpdateSceneLighting(updateLighting);
	g_5fbcfc = slot;
	if (d3_ActiveSky != 0) {
		f = ((Col*) d3_SceneLightingColors)[n].c2 * t;
		f += ((Col*) d3_SceneLightingColors)[slot].c2 * inv;
		((Sky449de0*) d3_ActiveSky)->color.c2 = (int) f;
		f = ((Col*) d3_SceneLightingColors)[n].c1 * t;
		f += ((Col*) d3_SceneLightingColors)[slot].c1 * inv;
		((Sky449de0*) d3_ActiveSky)->color.c1 = (int) f;
		f = ((Col*) d3_SceneLightingColors)[n].c0 * t;
		f += ((Col*) d3_SceneLightingColors)[slot].c0 * inv;
		((Sky449de0*) d3_ActiveSky)->color.c0 = (int) f;
	}
	return 1;
}
#else
/* Morphs the colour/position tables between animation slots a0 and a0+1 by
 * factor t, scales the first vector by scale, and blends the six palette
 * entries of the slot into d3_ActiveFogPalette. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"
extern VECTOR3 d3_SceneLightingVec;
extern Pal_1041d20 d3_ActiveFogPalette[6];
#if defined(REBREW_GOLDDETL)
#define g_67a95c g_62553c
#endif
int g_67a95c = -1;
typedef struct {
	unsigned char c0;
	unsigned char c1;
	unsigned char c2;
	unsigned char c3;
	float f4;
	float f8;
} Pal;
typedef struct {
	VECTOR3 a;
	VECTOR3 b;
	Pal pal[6];
} Slot445f50;
typedef struct {
	unsigned char c0;
	unsigned char c1;
	unsigned char c2;
	unsigned char c3;
} Col;
typedef struct {
	int f0;
	int f4;
	Col color;
} Sky445f50;

void d3_VisitSceneObjects(int scene, int node, int flags, void* cb, void* context);
void UpdateSceneLighting(int a);

/* ADDRESS: GOLDTL 0x00445f50 */
/* ADDRESS: GOLDDETL 0x0043daf0 */
char d3_BlendSceneLightingPreset(unsigned int slot, float t, float scale, int updateLighting)
{
	float pos;
	int i;
	VECTOR3* light;
	float inv;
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
	c[0] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.x - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.x;
	c[1] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.y - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.y;
	c[2] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.z - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.z;
	light = &d3_SceneLightingVec;
	light->x = c[0] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.x;
	light->y = c[1] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.y;
	light->z = c[2] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.z;
	inv = 1.0f - t;
	for (i = 0; i < 6; i++) {
		((Pal*) d3_ActiveFogPalette)[i].c2 = (int) (((Slot445f50*) d3_CurrentLightingPreset)[slot].pal[i].c2 * inv +
													((Slot445f50*) d3_CurrentLightingPreset)[n].pal[i].c2 * t);
		((Pal*) d3_ActiveFogPalette)[i].c1 = (int) (((Slot445f50*) d3_CurrentLightingPreset)[slot].pal[i].c1 * inv +
													((Slot445f50*) d3_CurrentLightingPreset)[n].pal[i].c1 * t);
		((Pal*) d3_ActiveFogPalette)[i].c0 = (int) (((Slot445f50*) d3_CurrentLightingPreset)[slot].pal[i].c0 * inv +
													((Slot445f50*) d3_CurrentLightingPreset)[n].pal[i].c0 * t);
		((Pal*) d3_ActiveFogPalette)[i].f4 = ((Slot445f50*) d3_CurrentLightingPreset)[slot].pal[i].f4 * inv +
											 ((Slot445f50*) d3_CurrentLightingPreset)[n].pal[i].f4 * t;
		((Pal*) d3_ActiveFogPalette)[i].f8 = ((Slot445f50*) d3_CurrentLightingPreset)[slot].pal[i].f8 * inv +
											 ((Slot445f50*) d3_CurrentLightingPreset)[n].pal[i].f8 * t;
	}
	UpdateSceneLighting(updateLighting);
	g_67a95c = slot;
	if (d3_ActiveSky != 0) {
		((Sky445f50*) d3_ActiveSky)->color.c2 =
			(int) (((Col*) d3_SceneLightingColors)[slot].c2 * inv + ((Col*) d3_SceneLightingColors)[n].c2 * t);
		((Sky445f50*) d3_ActiveSky)->color.c1 =
			(int) (((Col*) d3_SceneLightingColors)[slot].c1 * inv + ((Col*) d3_SceneLightingColors)[n].c1 * t);
		((Sky445f50*) d3_ActiveSky)->color.c0 =
			(int) (((Col*) d3_SceneLightingColors)[slot].c0 * inv + ((Col*) d3_SceneLightingColors)[n].c0 * t);
	}
	return 1;
}
#endif
