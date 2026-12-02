extern int g_6f1c28;
extern signed char g_76faa0[];
extern signed char g_76fa60[];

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
	if (g_6f1c28 != 0) {
		d3_FreeQuadtreeNode(g_6f1c28);
		g_6f1c28 = 0;
	}
	d3_ClearScene();
	for (i = 0; i < 0x2dc; i++) {
		if (g_76faa0[i] > 0) {
			d3_SelectSceneContext(g_76faa0[i], 0);
			d3_ClearScene();
			g_76faa0[i] = -1;
		}
	}
	for (i = 0; i < 0x22; i++) {
		if (g_76fa60[i] > 0) {
			d3_SelectSceneContext(g_76fa60[i], 0);
			d3_ClearScene();
			g_76fa60[i] = -1;
		}
	}
	for (i = 0; i < 64; i++) {
		if (g_fd7c50[i].p != 0) {
			d3sm_Destroy(g_fd7c50[i].p);
			g_fd7c50[i].p = 0;
		}
	}
}
