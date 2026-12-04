#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#if defined(REBREW_GOLD)
#define d3sm_3D2SuperMap d3_SampleHeightmap
#define d3_GetContextIndex d3_GetSceneContextIndex
#endif

void __cdecl d3_TransformPoint(char* src, char* pos, float* out);
char* __cdecl d3sm_GetSceneSuperMap(char* p);
char __cdecl d3sm_3D2SuperMap(char* g, float* v, int* a, int* b, int* c);
int __cdecl d3_GetContextIndex(char* p);
char* __cdecl ch_CreateAction(char* e, int kind, int a, int b, int c);

/* ADDRESS: GOLDDE 0x0040a630 */
/* ADDRESS: GOLD 0x0040a900 */
char* __cdecl ch_QueueWalkToDummy(char* owner, char* e)
{
#if defined(REBREW_GOLD)
#define CH_WALK_DUMMY_SCENE 0x208
#else
#define CH_WALK_DUMMY_SCENE 0x20c
#endif
	char* result;
	char* g;
	float v[4];
	int a;
	int b;
	int c;

	result = 0;
	d3_TransformPoint(e, e + 0x4c, v);
	g = *(char**) (*(char**) (e + CH_WALK_DUMMY_SCENE) + 0xb0);
	if (g == 0) {
		g = d3sm_GetSceneSuperMap(*(char**) (e + CH_WALK_DUMMY_SCENE));
	}
	if (d3sm_3D2SuperMap(g, v, &a, &b, &c)) {
		result = ch_CreateAction(owner, 0x2d, a, b, d3_GetContextIndex(*(char**) (e + CH_WALK_DUMMY_SCENE)));
		if (result != 0) {
			((CH_ACTION_RECORD*) result)->f_160 |= 0x10;
			((CH_ACTION_RECORD*) result)->f_144 = v[0];
			((CH_ACTION_RECORD*) result)->f_148 = v[1];
			((CH_ACTION_RECORD*) result)->f_14c = v[2];
		}
	}
	return result;
#undef CH_WALK_DUMMY_SCENE
}
#if defined(REBREW_GOLD)
#undef d3sm_3D2SuperMap
#undef d3_GetContextIndex
#endif
