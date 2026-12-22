/* d3_UpdateSceneOverlayObjects -- d3_TraverseSceneObjects([0x5fb5b0],0,4,0x451e70); d3_TraverseSceneObjects([0x5fb5b0],0,4,0x451f00). */

#include "Develop/DieGildeAddOn/game/game_data.h"
int d3_TraverseSceneObjects(int, int, int, int);

/* ADDRESS: GOLDDE 0x00452e10 */
void d3_UpdateSceneOverlayObjects(void)
{
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 4, 0x451e70);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 4, 0x451f00);
}
