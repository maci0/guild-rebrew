/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00564bc0 */
/* ADDRESS: GOLDDE 0x00576590 */
int d2_CheckTutCh2RathausAction110(int* msg)
{
	unsigned char* e;

	if (*msg == 0x19) {
		e = (unsigned char*) msg[1];
		if (e != 0 && ((char) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category) == 0xf && msg[3] == 0x110) {
			return 1;
		}
	}
	return 0;
}
