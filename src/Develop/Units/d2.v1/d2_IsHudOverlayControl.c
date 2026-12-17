/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_HudUnusedBtnId;
extern int d2_HudTreasuryLabelId;

/* ADDRESS: GOLDTL 0x00527240 */
int d2_IsHudOverlayControl(int x)
{
	if (d2_HudFamilyTreeButtonId == x) {
		return 1;
	}
	if (d2_HudRankingButtonId == x) {
		return 1;
	}
	if (d2_HudCityStatsButtonId == x) {
		return 1;
	}
	if (d2_HudInventoryButtonId == x) {
		return 1;
	}
	if (d2_HudPlayerStatsButtonId == x) {
		return 1;
	}
	if (d2_HudUnusedBtnId == x) {
		return 1;
	}
	if (d2_HudCityMapButtonId == x) {
		return 1;
	}
	if (d2_HudCompassButtonId == x) {
		return 1;
	}
	if (d2_HudPlayerTitleButtonId == x) {
		return 1;
	}
	return d2_HudTreasuryLabelId == x;
}
