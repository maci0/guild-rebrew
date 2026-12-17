#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3_SummerAmbientColorPresets[7][4];
extern float d3_WinterAmbientColorPresets[7][4];
#include "Develop/DieGildeAddOn/game/hourly_weather.h"
extern float d3_SceneAmbientColorG;
extern float d3_SceneAmbientColorB;
#include "Develop/Units/d3/d3_object.h"
/* SIZE 0x60 */
struct s_1041d80 {
	float v[3];
	char pad[0x54];
};

extern char d3_CurrentLightingPreset[];

void d3_VisitSceneObjects(char* scene, int node, int flags, void* callback, void* context);
#include "Develop/Units/d3/d3_gold_scene_visit.h"

/* ADDRESS: GOLDDETL 0x005139e0 */
void d3_ApplySceneLightingPreset(void)
{
	float (*src)[4];
	int i;

	if (*(int*) (((char*) d3_ActiveScene) + 0xac) != 0) {
		d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 8, (void*) d3_ApplyLightingVectorsToObject, 0);
		if (gm_HourlyWeatherSlots.snow_mode == 0) {
			src = d3_SummerAmbientColorPresets;
		}
		else {
			src = d3_WinterAmbientColorPresets;
		}
		for (i = 0; i < 7; i++) {
			*(float*) (((char*) d3_ActiveScene) + i * 0x60 + 0x128) = src[i][0];
			*(float*) (((char*) d3_ActiveScene) + i * 0x60 + 0x12c) = src[i][1];
			*(float*) (((char*) d3_ActiveScene) + i * 0x60 + 0x130) = src[i][2];
			(*(float*) &d3_SceneAmbientColor) = src[i][0];
			d3_SceneAmbientColorG = src[i][1];
			d3_SceneAmbientColorB = src[i][2];
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.x = src[i][0];
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.y = src[i][1];
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a.z = src[i][2];
		}
	}
}
