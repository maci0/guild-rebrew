#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

/* ADDRESS: GOLD 0x004ec2d0 */
/* ADDRESS: GOLDTL 0x004ee060 */
/* ADDRESS: GOLDDETL 0x004da4a0 */
/* ADDRESS: GOLDDE 0x004ec2d0 */
ALCHEMY_DRAW_SLOT* ahm_GetDrawSlot(int i)
{
	if (i < 0 || i >= 3) {
		return 0;
	}
	return &ahm_DrawSlots[i];
}
