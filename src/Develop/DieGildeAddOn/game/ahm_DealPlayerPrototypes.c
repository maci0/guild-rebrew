#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern ALCHEMY_PLAYER_PROTOTYPE* ahm_PlayerPrototypes;

/* ADDRESS: GOLDDETL 0x004d8e30 */
/* ADDRESS: GOLDDE 0x004eac60 */
void ahm_DealPlayerPrototypes(void)
{
	int i;

	if (ahm_PlayerPrototypeCount == 0) {
		return;
	}
	for (i = 0; i < 3; i++) {
		ahm_DrawSlots[i].player_prototype = ahm_PlayerPrototypes[ahm_PlayerPrototypeDrawIdx % ahm_PlayerPrototypeCount];
		ahm_PlayerPrototypeDrawIdx++;
		ahm_DrawSlots[i].is_active = 1;
		ahm_DrawSlots[i].screen_x = ahm_DrawSlotXCursor;
		ahm_DrawSlots[i].screen_y = ahm_DrawSlotYCursor;
		ahm_DrawSlotXCursor = (ahm_DrawSlotXStep + ahm_DrawSlotXCursor) % 25;
		ahm_DrawSlotYCursor = (ahm_DrawSlotYStep + ahm_DrawSlotYCursor) % 25;
	}
	if (ahm_PlayerPrototypeDrawIdx >= ahm_PlayerPrototypeCount) {
		ahm_ResetAlchemyState(1);
	}
}
