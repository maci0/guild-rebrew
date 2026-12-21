/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00564c30 */
/* ADDRESS: GOLDDE 0x00576600 */
int d2_AllowTutCh2RathausMsg19(int* msg)
{
	unsigned char* e;

	if (*msg == 0x19) {
		e = (unsigned char*) msg[1];
		if (e != 0 && ((char) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category)) != 0xf) {
			return 0;
		}
	}
	return 1;
}
