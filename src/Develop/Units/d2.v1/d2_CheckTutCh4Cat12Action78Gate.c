/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x005654a0 */
/* ADDRESS: GOLDDE 0x00576e70 */
int d2_CheckTutCh4Cat12Action78Gate(int* m)
{
	if (m[0] == 0x2b && m[1] != 0 &&
		((char) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) m[1]].category)) == 0x12 &&
		*(short*) (m[1] + 0x27) == (*(short*) &gm_LocalPlayerSlot) && (m[3] == 0x79 || m[3] == 0x7a || m[3] == 0x78)) {
		return 1;
	}
	return d2_CheckTutMsg1aNotCat12Node74(m);
}
