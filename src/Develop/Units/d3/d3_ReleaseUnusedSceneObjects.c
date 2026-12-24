int d3_CollectUnusedSceneObjects(int, int*);
#include "Develop/DieGildeAddOn/game/client_placement.h"

/* ADDRESS: GOLDDETL 0x0057dcc0 */
/* ADDRESS: GOLDDE 0x0058fb60 */
void d3_ReleaseUnusedSceneObjects(void)
{
	int ids[0x100];
	int n;
	int i;

	n = d3_CollectUnusedSceneObjects(0, ids);
	for (i = 0; i < n; i++) {
		if (ids[i] != 0) {
			lc_UpdateBuildingVegetation((char*) ids[i]);
		}
	}
}
