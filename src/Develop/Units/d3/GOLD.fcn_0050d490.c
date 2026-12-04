extern int d3_SceneCellTree;
extern signed char init_SceneContextIndices[];
extern signed char d3_BuildingCategorySceneIndices[];

// SIZE 0x3e0
struct GOLD_SCENE_CONTEXT_SLOT {
	int p;
	char pad[0x3dc];
};

extern struct GOLD_SCENE_CONTEXT_SLOT g_fd7c50[64];


/* Twin of GOLDTL 0x510930; the GOLD slot records are 0x3e0 bytes, not 0x3dc. */

void __cdecl d3_SelectSceneContext(int, int);
void __cdecl d3_FreeQuadtreeNode(int);
void __cdecl d3_ClearScene(void);
void __cdecl d3sm_Destroy(int);

void __cdecl fcn_0050d490(void)
{
	int i;

	d3_SelectSceneContext(0, 0);
	if (d3_SceneCellTree != 0) {
		d3_FreeQuadtreeNode(d3_SceneCellTree);
		d3_SceneCellTree = 0;
	}
	d3_ClearScene();
	for (i = 0; i < 0x2dc; i++) {
		if (init_SceneContextIndices[i] > 0) {
			d3_SelectSceneContext(init_SceneContextIndices[i], 0);
			d3_ClearScene();
			init_SceneContextIndices[i] = -1;
		}
	}
	for (i = 0; i < 0x22; i++) {
		if (d3_BuildingCategorySceneIndices[i] > 0) {
			d3_SelectSceneContext(d3_BuildingCategorySceneIndices[i], 0);
			d3_ClearScene();
			d3_BuildingCategorySceneIndices[i] = -1;
		}
	}
	for (i = 0; i < 64; i++) {
		if (g_fd7c50[i].p != 0) {
			d3sm_Destroy(g_fd7c50[i].p);
			g_fd7c50[i].p = 0;
		}
	}
}
