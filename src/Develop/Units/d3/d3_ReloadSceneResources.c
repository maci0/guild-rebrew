#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"

#ifdef REBREW_GOLD
char d3_RefreshObjectMesh(char* object, int* state);
#define RELOAD_OBJECT ((void*) d3_RefreshObjectMesh)
#else
#define RELOAD_OBJECT d3_ReloadObjectResourcesCallback
#endif

void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);
#include "Develop/Units/d3/client_lighting.h"

/* ADDRESS: GOLD 0x0043e090 */
/* ADDRESS: GOLDDE 0x0043e090 */
/* ADDRESS: GOLDDETL 0x004339c0 */
void d3_ReloadSceneResources(int mask, int b, SCENE_PROGRESS a)
{
	SCENE_PROGRESS_CONTEXT s;

	s.skip = 1;
	s.count = 0;
	s.total = 0;
	s.fn = a;
	s.id = b;
	d3_VisitSceneObjects(d3_ActiveScene, 0, mask, RELOAD_OBJECT, &s);
	s.skip = 0;
	d3_VisitSceneObjects(d3_ActiveScene, 0, mask, RELOAD_OBJECT, &s);
#ifdef REBREW_GOLD
	d3_ReloadAllTextures(0, a);
#else
	d3_ReloadSceneTextureSurfaces(a);
#endif
	UpdateSceneLighting(1);
}
