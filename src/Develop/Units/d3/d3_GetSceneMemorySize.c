#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_object.h"

/* SIZE 0x8 */
typedef struct Count {
	int n;
	int flags;
} Count;

void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);
int d3sm_GetMemorySize(int);

int d3_GetSceneMemorySize(int mask, int flags, char keep)
{
	Count c;
	int r;

	if (keep == 0) {
		d3_ResetMemoryCountFlags(0);
	}
	c.flags = flags | 0x114;
	c.n = 0;
	d3_VisitSceneObjects(d3_ActiveScene, 0, mask, d3_AccumulateObjectMemorySize, &c);
	if ((flags & 0x200) != 0 && d3_CurrentFloor != 0) {
		c.n += d3_GetTerrainMemorySize((D3_TERRAIN_TEX*) d3_CurrentFloor, 1);
		r = c.n;
	}
	else {
		r = c.n;
	}
	if ((flags & 0x400) != 0 && *(int*) (d3_ActiveScene + 0xb0) != 0) {
		r += d3sm_GetMemorySize(*(int*) (d3_ActiveScene + 0xb0));
	}
	return r;
}
