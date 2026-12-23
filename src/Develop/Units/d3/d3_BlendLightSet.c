/* Morphs the colour/position tables between animation slots a0 and a0+1 by
 * factor t, scales the first vector by scale, and blends the six palette
 * entries of the slot into d3_ActiveFogPalette. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"
/* Luminance of d3_SceneAmbientColor. */
extern float g_5fcc74;
/* Scene lighting vector. */
extern float g_633b1c;
extern float g_633b20;
extern float g_633b24;
/* Lighting slot last blended. */
extern int g_5fbcfc;
extern Pal_1041d20 d3_ActiveFogPalette[6];
typedef struct {
	VECTOR3 a;
	VECTOR3 b;
	Pal_1041d20 pal[6];
} Slot449de0;

void d3_VisitSceneObjects(int scene, int node, int flags, void* cb, void* context);
void UpdateSceneLighting(int a);

/* ADDRESS: GOLD 0x00449de0 */
/* ADDRESS: GOLDDE 0x00449de0 */
char d3_BlendSceneLightingPreset(unsigned int slot, float t, float scale, int updateLighting)
{
	float pos;
	Pal_1041d20* pc;
	Pal_1041d20* pn;
	Pal_1041d20* dst;
	unsigned char* rows;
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
	g_5fcc74 = d3_SceneAmbientColor.x * 0.3f + d3_SceneAmbientColor.y * 0.59f + d3_SceneAmbientColor.z * 0.11f;
	c[0] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.x - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.x;
	c[1] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.y - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.y;
	c[2] = ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].b.z - ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.z;
	g_633b1c = c[0] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.x;
	g_633b20 = c[1] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.y;
	g_633b24 = c[2] * t + ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].b.z;
	inv = 1.0f - t;
	pc = (Pal_1041d20*) ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[slot].pal;
	pn = (Pal_1041d20*) ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[n].pal;
	for (dst = d3_ActiveFogPalette; (int) dst < (int) (d3_ActiveFogPalette + 6); dst++) {
		((unsigned char*) &dst->color)[2] =
			(int) (((unsigned char*) &pc->color)[2] * inv + ((unsigned char*) &pn->color)[2] * t);
		((unsigned char*) &dst->color)[1] =
			(int) (((unsigned char*) &pn->color)[1] * t + ((unsigned char*) &pc->color)[1] * inv);
		((unsigned char*) &dst->color)[0] =
			(int) (((unsigned char*) &pc->color)[0] * inv + ((unsigned char*) &pn->color)[0] * t);
		dst->f4 = inv * pc->f4 + t * pn->f4;
		dst->f8 = inv * pc->f8 + t * pn->f8;
		pc++;
		pn++;
	}
	UpdateSceneLighting(updateLighting);
	rows = (unsigned char*) d3_ActiveSky;
	g_5fbcfc = slot;
	if (rows != 0) {
		rows[0xaa6] = (int) (((unsigned char*) d3_SceneLightingColors)[slot * 4 + 2] * inv +
							 ((unsigned char*) d3_SceneLightingColors)[n * 4 + 2] * t);
		rows[0xaa5] = (int) (((unsigned char*) d3_SceneLightingColors)[slot * 4 + 1] * inv +
							 ((unsigned char*) d3_SceneLightingColors)[n * 4 + 1] * t);
		rows[0xaa4] = (int) (((unsigned char*) d3_SceneLightingColors)[slot * 4 + 0] * inv +
							 ((unsigned char*) d3_SceneLightingColors)[n * 4 + 0] * t);
	}
	return 1;
}
