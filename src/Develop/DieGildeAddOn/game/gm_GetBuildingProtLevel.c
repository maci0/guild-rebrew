/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x0050c4e0 */
/* ADDRESS: GOLDDETL 0x004f7280 */
/* ADDRESS: GOLDDE 0x005090b0 */
int gm_GetBuildingProtLevel(unsigned char* arg)
{
	BUILDING_PROTOTYPE* p;

	p = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*arg];
	switch (p->category) {
	case 2:
		return p->level;
	case 4:
	case 11:
	case 12:
	case 13:
	case 16:
	case 19:
		return p->level;
	case 5:
	case 7:
		return p->level;
	}
	return p->level;
}
