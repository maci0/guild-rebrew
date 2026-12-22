#include "Develop/DieGildeAddOn/game/game_data.h"
void d3_UpdateObjectLodMesh(void);

/* d3_UpdateAllObjectLods -- d3_TraverseSceneObjects(*0x5fb5b0, 0, 0x40, 0x43d7c0). */

void d3_TraverseSceneObjects(int, int, int, void*);

/* ADDRESS: GOLDDE 0x0043d840 */
void d3_UpdateAllObjectLods(void)
{
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x40, (void*) d3_UpdateObjectLodMesh);
}
