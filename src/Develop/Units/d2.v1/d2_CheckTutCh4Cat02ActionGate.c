/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00565650 */
/* ADDRESS: GOLDDE 0x00577020 */
int d2_CheckTutCh4Cat02ActionGate(int* m)
{
	if (m[0] == 0x2b && m[1] != 0 &&
		((char) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) m[1]].category)) == 2 &&
		*(short*) (m[1] + 0x27) == (*(short*) &gm_LocalPlayerSlot) &&
		(m[3] == 5 || m[3] == 2 || m[3] == 0xd || m[3] == 8)) {
		return 1;
	}
	if (m[0] == 0x1a || m[0] == 0x19 || m[0] == 0x1c) {
		return 1;
	}
	return 0;
}
