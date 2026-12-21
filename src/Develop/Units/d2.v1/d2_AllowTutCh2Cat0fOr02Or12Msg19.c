/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00564cb0 */
/* ADDRESS: GOLDDE 0x00576680 */
int d2_AllowTutCh2Cat0fOr02Or12Msg19(int* msg)
{
	unsigned char* e;
	char* t;

	if (*msg == 0x19) {
		e = (unsigned char*) msg[1];
		if (e != 0) {
			t = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e];
			if (((char) (((BUILDING_PROTOTYPE*) t)->category)) != 0xf &&
				((char) (((BUILDING_PROTOTYPE*) t)->category)) != 2 &&
				((char) (((BUILDING_PROTOTYPE*) t)->category)) != 0x12) {
				return 0;
			}
		}
	}
	return 1;
}
