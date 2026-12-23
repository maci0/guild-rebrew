/* Collects the flagged objects of the active scene. */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_FlaggedObjectCount;
int d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);
int d3_CollectFlaggedObjectCallback(); /* GOLD 0x0045c9b0, GOLDDE 0x0045c9c0 */

/* ADDRESS: GOLDDE 0x0045c9f0 */
void d3_CollectFlaggedObjects(void)
{
	int self;

	self = d3_ActiveScene;
	d3_FlaggedObjectCount = 0;
	d3_VisitSceneObjects(self, 0, 0x10, (int) d3_CollectFlaggedObjectCallback, 0);
}
