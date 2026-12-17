#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"

void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);
#include "Develop/Units/d3/client_lighting.h"

/* ADDRESS: GOLDDETL 0x004339c0 */
void d3_ReloadSceneResources(int mask, int b, SCENE_PROGRESS a)
{
	SCENE_PROGRESS_CONTEXT s;

	s.skip = 1;
	s.count = 0;
	s.total = 0;
	s.fn = a;
	s.id = b;
	d3_VisitSceneObjects(d3_ActiveScene, 0, mask, d3_ReloadObjectResourcesCallback, &s);
	s.skip = 0;
	d3_VisitSceneObjects(d3_ActiveScene, 0, mask, d3_ReloadObjectResourcesCallback, &s);
	d3_ReloadSceneTextureSurfaces(a);
	UpdateSceneLighting(1);
}
