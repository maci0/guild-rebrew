#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

extern int ahm_DrawSlotYCursor;
extern int ahm_DrawSlotYStep;
extern int ahm_DrawSlotXCursor;
extern int ahm_DrawSlotXStep;
extern int ahm_PlayerPrototypeDrawIdx;
extern ALCHEMY_DRAW_SLOT ahm_DrawSlots[3];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern ALCHEMY_PLAYER_PROTOTYPE* ahm_PlayerPrototypes;


/* ADDRESS: GOLDDE 0x004d8e30 */
void __cdecl ahm_DealPlayerPrototypes(void)
{
	int i;

	if (ahm_PlayerPrototypeCount == 0) {
		return;
	}
	for (i = 0; i < 3; i++) {
		ahm_DrawSlots[i].v = ahm_PlayerPrototypes[ahm_PlayerPrototypeDrawIdx % ahm_PlayerPrototypeCount];
		ahm_PlayerPrototypeDrawIdx++;
		ahm_DrawSlots[i].active = 1;
		ahm_DrawSlots[i].x = ahm_DrawSlotXCursor;
		ahm_DrawSlots[i].y = ahm_DrawSlotYCursor;
		ahm_DrawSlotXCursor = (ahm_DrawSlotXStep + ahm_DrawSlotXCursor) % 25;
		ahm_DrawSlotYCursor = (ahm_DrawSlotYStep + ahm_DrawSlotYCursor) % 25;
	}
	if (ahm_PlayerPrototypeDrawIdx >= ahm_PlayerPrototypeCount) {
		ahm_ResetAlchemyState(1);
	}
}
