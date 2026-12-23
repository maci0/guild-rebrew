/* Runs d3_RestoreItemStates, then d3_ApplyLightFlicker, over the active scene. */

#include "Develop/DieGildeAddOn/game/game_data.h"
int d3_TraverseSceneObjects(int, int, int, int);
struct Context;
void d3_RestoreItemStates(struct Context* context);
void d3_ApplyLightFlicker(); /* GOLD 0x00451f00, GOLDDE 0x00451f10 */

/* ADDRESS: GOLDDE 0x00452e10 */
void d3_UpdateSceneOverlayObjects(void)
{
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 4, (int) d3_RestoreItemStates);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 4, (int) d3_ApplyLightFlicker);
}
