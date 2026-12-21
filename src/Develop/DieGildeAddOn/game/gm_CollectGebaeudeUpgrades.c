/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00511120 */
/* ADDRESS: GOLDDE 0x00522ec0 */
void gm_CollectGebaeudeUpgrades(unsigned char* e)
{
	int t;
	int v;

	t = gm_GetBuildingTypeCategory(*e);
	if (t == 3) {
		d2_HudTreasuryCitySlot = 1;
		return;
	}
	if (t == 5 && gm_GetBuildingCategorySlot(*e, &v)) {
		d2_HudTreasuryCitySlot = v;
	}
}
