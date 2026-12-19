/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x005373b0 */
void main_PopFrameLoopsToBase(void)
{
	int a;
	int b;

	if (gm_LocalPlayerSlot == 0xffff) {
		return;
	}
	a = main_FrameLoopDepth;
	b = main_BaseFrameLoopDepth;
	if (a > b) {
		d2_DialogCloseRequested = a - b;
	}
}
