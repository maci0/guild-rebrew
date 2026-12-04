#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"


void __cdecl d3_VisitSceneObjects(int, int, int, void*, int);
#include "Develop/Units/d3/client_scene_loader.h"

/* ADDRESS: GOLDDE 0x00411620 */
int __cdecl d3_FindSceneObjectByName(int a1, int flags)
{
	d3_FoundSceneObject = 0;
	if (flags & 2) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1e0, d3_MatchObjectNameCallback, a1);
		return d3_FoundSceneObject;
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x60, d3_MatchObjectNameCallback, a1);
	return d3_FoundSceneObject;
}
