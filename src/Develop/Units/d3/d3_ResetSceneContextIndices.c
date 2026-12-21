#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x0050d460 */
/* ADDRESS: GOLDTL 0x00510900 */
/* ADDRESS: GOLDDETL 0x004fb5d0 */
/* ADDRESS: GOLDDE 0x0050d460 */
char d3_ResetSceneContextIndices(void)
{
	int i;

	for (i = 0; i < 0xb7; i++) {
		((int*) init_SceneContextIndices)[i] = -1;
	}
	for (i = 0; i < 17; i++) {
		((short*) d3_BuildingCategorySceneIndices)[i] = -1;
	}
	return 0;
}
