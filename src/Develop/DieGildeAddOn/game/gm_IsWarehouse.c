/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x00505340 */
/* ADDRESS: GOLDDETL 0x004f06c0 */
/* ADDRESS: GOLDDE 0x005024f0 */
int gm_IsWarehouse(unsigned char* e)
{
	return ((char) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category) == 10;
}
