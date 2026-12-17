#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

extern int ahm_DrawSlotYCursor;
extern int ahm_DrawSlotYStep;
extern int ahm_DrawSlotXCursor;
extern int ahm_DrawSlotXStep;
extern int ahm_PlayerPrototypeDrawIdx;
extern int ahm_AlchemyRngSeed;

#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLD 0x004ec140 */
/* ADDRESS: GOLDTL 0x004edec0 */
/* ADDRESS: GOLDDETL 0x004da310 */
int ls_LoadAlchemyDrawSlots(void* file)
{
	int drawSlotIndex;

	if (!ls_ReadVfsDataChecked(&ahm_DrawSlotYCursor, 4, 1, file)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&ahm_DrawSlotYStep, 4, 1, file)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&ahm_DrawSlotXCursor, 4, 1, file)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&ahm_DrawSlotXStep, 4, 1, file)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&ahm_PlayerPrototypeDrawIdx, 4, 1, file)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&ahm_AlchemyRngSeed, 2, 1, file)) {
		return 0;
	}
	for (drawSlotIndex = 0; drawSlotIndex < 3; drawSlotIndex++) {
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].is_active, 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].screen_y, 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].screen_x, 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.essence_0, 1, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.essence_1, 1, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.essence_2, 1, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.essence_3, 1, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.alchemist_kind, 1, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&ahm_DrawSlots[drawSlotIndex].player_prototype.recipe_object_id, 4, 1, file)) {
			return 0;
		}
	}
	ahm_ResetAlchemyState(0);
	return 1;
}
