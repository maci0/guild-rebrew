#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
void d3_SaveObjectKeyframe(void);
int d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);

#include "Develop/client_types.h"
extern VECTOR3 d3_SceneAmbientColor;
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
	t2 = *(int*) &d3_SceneAmbientColorG;
	*(int*) (base + 0x1041d80) = t1;
	t1 = *(int*) &d3_SceneAmbientColorB;
	*(int*) (base + 0x1041d84) = t2;
	t2 = *(int*) &d3_SceneLightingVec.x;
	*(int*) (base + 0x1041d88) = t1;
	t1 = *(int*) 0x6b86c8;
	*(int*) (base + 0x1041d8c) = t2;
	t2 = *(int*) 0x6b86cc;
	*(int*) (base + 0x1041d90) = t1;
	*(int*) (base + 0x1041d94) = t2;
	if (savePreset) {
		d3_SaveSceneLightingPreset(presetIndex);
	}
}
