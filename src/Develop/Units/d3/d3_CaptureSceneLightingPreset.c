void __cdecl d3_SaveObjectKeyframe(void);
int __cdecl d3_VisitSceneObjects(int, int, int, int, int);
void __cdecl d3_SaveSceneLightingPreset(int);

extern int d3_ActiveScene;
extern char d3_SceneAmbientColor[];
extern float d3_SceneAmbientColorB;
extern float d3_SceneAmbientColorG;
extern float d3_SceneLightingVec;
/* ADDRESS: GOLDTL 0x00445ec0 */
void __cdecl d3_CaptureSceneLightingPreset(unsigned idx, int arg, char flag)
{
	int base;
	int t1;
	int t2;

	if (idx >= 7) {
		return;
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, arg, (int) d3_SaveObjectKeyframe, idx);
	base = idx * 96;
	t1 = *(int*) d3_SceneAmbientColor;
	t2 = *(int*) &d3_SceneAmbientColorG;
	*(int*) (base + 0x1041d80) = t1;
	t1 = *(int*) &d3_SceneAmbientColorB;
	*(int*) (base + 0x1041d84) = t2;
	t2 = *(int*) &d3_SceneLightingVec;
	*(int*) (base + 0x1041d88) = t1;
	t1 = *(int*) 0x6b86c8;
	*(int*) (base + 0x1041d8c) = t2;
	t2 = *(int*) 0x6b86cc;
	*(int*) (base + 0x1041d90) = t1;
	*(int*) (base + 0x1041d94) = t2;
	if (flag) {
		d3_SaveSceneLightingPreset(idx);
	}
}
