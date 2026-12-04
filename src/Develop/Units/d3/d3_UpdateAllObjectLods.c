#include "Develop/DieGildeAddOn/game/game_data.h"
void __cdecl d3_UpdateObjectLodMesh(void);

// d3_UpdateAllObjectLods — d3_VisitSceneNodes(*0x5fb5b0, 0, 0x40, 0x43d7c0).

void __cdecl d3_VisitSceneNodes(int, int, int, void*);

void __cdecl d3_UpdateAllObjectLods(void)
{
	d3_VisitSceneNodes(d3_ActiveScene, 0, 0x40, (void*) d3_UpdateObjectLodMesh);
}
