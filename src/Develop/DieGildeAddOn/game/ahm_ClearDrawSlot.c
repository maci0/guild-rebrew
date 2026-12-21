#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

/* ADDRESS: GOLDDETL 0x004da4c0 */
/* ADDRESS: GOLDDE 0x004ec2f0 */
void ahm_ClearDrawSlot(ALCHEMY_DRAW_SLOT* slot)
{
	int i;

	for (i = 0; i < 3; i++) {
		if (&ahm_DrawSlots[i] == slot) {
			ahm_DrawSlots[i].is_active = 0;
			return;
		}
	}
}
