#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
void d3_SaveObjectKeyframe(void);
int d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);

#include "Develop/client_types.h"
extern VECTOR3 d3_SceneLightingVec;
/* ADDRESS: GOLDTL 0x00445ec0 */
void d3_CaptureSceneLightingPreset(unsigned presetIndex, int visitFilter, char savePreset)
{
	int base;
	int t1;
	int t2;

	if (presetIndex >= 7) {
		return;
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, visitFilter, (int) d3_SaveObjectKeyframe, presetIndex);
	base = presetIndex * 96;
	t1 = *(int*) &d3_SceneAmbientColor.x;
	t2 = *(int*) &d3_SceneAmbientColor.y;
	*(int*) (base + ((int) d3_CurrentLightingPreset)) = t1;
	t1 = *(int*) &d3_SceneAmbientColor.z;
	*(int*) (base + ((int) d3_CurrentLightingPreset + 0x4)) = t2;
	t2 = *(int*) &d3_SceneLightingVec.x;
	*(int*) (base + ((int) d3_CurrentLightingPreset + 0x8)) = t1;
	t1 = *(int*) ((char*) &d3_SceneLightingVec + 0x4);
	*(int*) (base + ((int) d3_CurrentLightingPreset + 0xc)) = t2;
	t2 = *(int*) ((char*) &d3_SceneLightingVec + 0x8);
	*(int*) (base + ((int) d3_CurrentLightingPreset + 0x10)) = t1;
	*(int*) (base + ((int) d3_CurrentLightingPreset + 0x14)) = t2;
	if (savePreset) {
		d3_SaveSceneLightingPreset(presetIndex);
	}
}
