/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int gm_GetSeasonTreasury(int, char);
int gm_AmountToUnits(int, char);

/* ADDRESS: GOLDTL 0x004b47a0 */
/* ADDRESS: GOLDDETL 0x004a2a90 */
/* ADDRESS: GOLDDE 0x004b4630 */
int gm_HasMinEntityGold(int entity, char* spec)
{
	return gm_AmountToUnits(
			   gm_GetSeasonTreasury(entity, (*(char*) &gm_ActiveTownIndex)),
			   (*(char*) &gm_ActiveTownIndex)
		   ) >= *(int*) (spec + 0x14);
}
