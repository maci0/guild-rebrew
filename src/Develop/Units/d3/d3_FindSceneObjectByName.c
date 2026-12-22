#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, int context);
#endif
#include "Develop/Units/d3/client_scene_loader.h"
#ifdef REBREW_GOLD
#include "d3_gold_scene_visit.h"
#endif

/* ADDRESS: GOLDDETL 0x00411620 */
/* ADDRESS: GOLDDE 0x00411900 */
int d3_FindSceneObjectByName(int search_name, int flags)
{
	d3_FoundSceneObject = 0;
	if (flags & 2) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1e0, d3_MatchObjectNameCallback, search_name);
		return d3_FoundSceneObject;
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x60, d3_MatchObjectNameCallback, search_name);
	return d3_FoundSceneObject;
}
