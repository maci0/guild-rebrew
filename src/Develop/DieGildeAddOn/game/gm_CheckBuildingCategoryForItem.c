/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x005c7270 */
/* ADDRESS: GOLDDETL 0x005a9110 */
/* ADDRESS: GOLDDE 0x005bb2d0 */
int gm_CheckBuildingCategoryForItem(ENTITY_SLOT* o, int type)
{
	unsigned char* p;
	BUILDING_PROTOTYPE* e;
	int idx;

	if (!(o == 0)) {
		p = o->home_building.up;
		if (p == 0) {
			goto fail;
		}
		idx = *p;
		e = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[idx];
		if (type == 0x172 || type == 0x174) {
			if (((signed char) e->category) != 4) {
				goto fail;
			}
		}
		if (type == 0x158 || type == 0x160) {
			if (((signed char) e->category) != 0x13) {
				goto fail;
			}
		}
		if (type == 0x16e || type == 0x176) {
			if (((signed char) e->category) != 0x10) {
				goto fail;
			}
		}
		return 1;

	fail:
		return 0;
	}
	else {
		goto fail;
	}
}
