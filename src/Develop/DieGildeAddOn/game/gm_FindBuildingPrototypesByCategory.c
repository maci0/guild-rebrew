/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x00504ef0 */
/* ADDRESS: GOLDDETL 0x004f0270 */
/* ADDRESS: GOLDDE 0x005020a0 */
int gm_FindBuildingPrototypesByCategory(int type, int* out)
{
	int n;
	int i;

	n = 0;
	for (i = 0; i < 0x58; i++) {
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[i].category == type) {
			out[n] = i;
			n++;
		}
	}
	return n;
}
