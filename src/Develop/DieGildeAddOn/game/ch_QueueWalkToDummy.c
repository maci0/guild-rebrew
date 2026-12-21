#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#if defined(REBREW_GOLD)
#define d3sm_3D2SuperMap d3_SampleHeightmap
#define d3_GetContextIndex d3_GetSceneContextIndex
#endif

void d3_TransformPoint(char* src, char* pos, float* out);
char* d3sm_GetSceneSuperMap(char* p);
char d3sm_3D2SuperMap(char* g, float* v, int* a, int* b, int* c);
int d3_GetContextIndex(char* p);
char* ch_CreateAction(char* e, int kind, int a, int b, int c);

/* ADDRESS: GOLDDETL 0x0040a630 */
/* ADDRESS: GOLD 0x0040a900 */
/* ADDRESS: GOLDDE 0x0040a900 */
char* ch_QueueWalkToDummy(char* owner, char* target_object)
{
#if defined(REBREW_GOLD)
#define CH_WALK_DUMMY_SCENE 0x208
#else
#define CH_WALK_DUMMY_SCENE 0x20c
#endif
	char* walk_action;
	char* supermap;
	float world_position[4];
	int grid_x;
	int grid_y;
	int c;

	walk_action = 0;
	d3_TransformPoint(target_object, target_object + 0x4c, world_position);
	supermap = *(char**) (*(char**) (target_object + CH_WALK_DUMMY_SCENE) + 0xb0);
	if (supermap == 0) {
		supermap = d3sm_GetSceneSuperMap(*(char**) (target_object + CH_WALK_DUMMY_SCENE));
	}
	if (d3sm_3D2SuperMap(supermap, world_position, &grid_x, &grid_y, &c)) {
		walk_action = ch_CreateAction(
			owner,
			0x2d,
			grid_x,
			grid_y,
			d3_GetContextIndex(*(char**) (target_object + CH_WALK_DUMMY_SCENE))
		);
		if (walk_action != 0) {
			((CH_ACTION_RECORD*) walk_action)->f_160 |= 0x10;
			((CH_ACTION_RECORD*) walk_action)->f_144 = world_position[0];
			((CH_ACTION_RECORD*) walk_action)->f_148 = world_position[1];
			((CH_ACTION_RECORD*) walk_action)->f_14c = world_position[2];
		}
	}
	return walk_action;
#undef CH_WALK_DUMMY_SCENE
}
#if defined(REBREW_GOLD)
#undef d3sm_3D2SuperMap
#undef d3_GetContextIndex
#endif
