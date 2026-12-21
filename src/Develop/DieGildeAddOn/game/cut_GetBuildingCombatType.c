/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

typedef struct {
	char type;
	char pad[0x24c];
} Tile;
/* SIZE 0x24d */

/* ADDRESS: GOLDDETL 0x004c23a0 */
/* ADDRESS: GOLDDE 0x004d4050 */
int cut_GetBuildingCombatType(unsigned char* building)
{
	BUILDING_PROTOTYPE* tile;

	tile = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[building[0]];
	if (((char) tile->category) == 0x13) {
		return 0;
	}
	if (((char) tile->category) == 0x10) {
		return 1;
	}
	return ((char) tile->category) == 4 ? 2 : 0;
}
