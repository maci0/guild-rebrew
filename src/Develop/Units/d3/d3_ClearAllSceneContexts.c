#if defined(REBREW_GOLD)
extern int d3_SceneCellTree;
extern signed char init_SceneContextIndices[];
extern signed char d3_BuildingCategorySceneIndices[];

/* SIZE 0x3e0 */
struct GOLD_SCENE_CONTEXT_SLOT {
	int p;
	char pad[0x3dc];
};

extern struct GOLD_SCENE_CONTEXT_SLOT g_fd7c50[64];

void d3_SelectSceneContext(int, int);
void d3_FreeQuadtreeNode(int);
void d3_ClearSceneState(void);
void d3sm_Destroy(char*);

/* ADDRESS: GOLD 0x0050d490 */
/* ADDRESS: GOLDDE 0x0050d490 */
void d3_ClearAllSceneContexts(void)
{
	int i;

	d3_SelectSceneContext(0, 0);
	if (d3_SceneCellTree != 0) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = 0;
	}
	d3_ClearSceneState();
	for (i = 0; i < 0x2dc; i++) {
		if (init_SceneContextIndices[i] > 0) {
			d3_SelectSceneContext(init_SceneContextIndices[i], 0);
			d3_ClearSceneState();
			init_SceneContextIndices[i] = -1;
		}
	}
	for (i = 0; i < 0x22; i++) {
		if (d3_BuildingCategorySceneIndices[i] > 0) {
			d3_SelectSceneContext(d3_BuildingCategorySceneIndices[i], 0);
			d3_ClearSceneState();
			d3_BuildingCategorySceneIndices[i] = -1;
		}
	}
	for (i = 0; i < 64; i++) {
		if (g_fd7c50[i].p != 0) {
			d3sm_Destroy((char*) g_fd7c50[i].p);
			g_fd7c50[i].p = 0;
		}
	}
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* SIZE 0x3dc */
struct SCENE_CONTEXT_SLOT {
	int p;
	char pad[0x3d8];
};

extern char tp_ch_PathGrid[];

void d3_SelectSceneContext(int, int);
void d3_FreeQuadtreeNode(int);
void d3sm_Destroy(char*);

/* ADDRESS: GOLDDETL 0x004fb600 */
void d3_ClearAllSceneContexts(void)
{
	int i;

	d3_SelectSceneContext(0, 0);
	if (d3_SceneCellTree != 0) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = 0;
	}
	d3_ClearSceneState();
	for (i = 0; i < 0x2dc; i++) {
		if (((signed char*) init_SceneContextIndices)[i] > 0) {
			d3_SelectSceneContext(((signed char*) init_SceneContextIndices)[i], 0);
			d3_ClearSceneState();
			((signed char*) init_SceneContextIndices)[i] = -1;
		}
	}
	for (i = 0; i < 0x22; i++) {
		if (d3_BuildingCategorySceneIndices[i] > 0) {
			d3_SelectSceneContext(d3_BuildingCategorySceneIndices[i], 0);
			d3_ClearSceneState();
			d3_BuildingCategorySceneIndices[i] = -1;
		}
	}
	for (i = 0; i < 64; i++) {
		if (((struct SCENE_CONTEXT_SLOT*) tp_ch_PathGrid)[i].p != 0) {
			d3sm_Destroy((char*) ((struct SCENE_CONTEXT_SLOT*) tp_ch_PathGrid)[i].p);
			((struct SCENE_CONTEXT_SLOT*) tp_ch_PathGrid)[i].p = 0;
		}
	}
}
#endif
