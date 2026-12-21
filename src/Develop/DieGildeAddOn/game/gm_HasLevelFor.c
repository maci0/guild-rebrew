/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004f72f0 */
/* ADDRESS: GOLDDE 0x00509120 */
int gm_HasLevelFor(unsigned char* e, unsigned char* x)
{
	BUILDING_PROTOTYPE* t;
	int n;
	int lvl;

	t = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[e[0]];
	lvl = 0;
	n = gm_GetBuildingProtLevel(x);
	if (t->level == 1) {
		lvl = 1;
	}
	else if (t->level == 2) {
		lvl = 2;
	}
	else if (t->level == 3) {
		lvl = 7;
	}
	return lvl >= n;
}
