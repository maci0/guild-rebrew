/* Runs d3_RestoreItemStates, then the unnamed callback at GOLD 0x451f00, over the active scene. */

#include "Develop/DieGildeAddOn/game/game_data.h"
int d3_TraverseSceneObjects(int, int, int, int);
struct Context;
void d3_RestoreItemStates(struct Context* context);

/* ADDRESS: GOLDDE 0x00452e10 */
void d3_UpdateSceneOverlayObjects(void)
{
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 4, (int) d3_RestoreItemStates);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 4, 0x451f00);
}
