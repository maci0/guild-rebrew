#include "Develop/Units/d2.v1/d2_gui.h"
int main_RunFrameLoop(int, int);

/* ADDRESS: GOLDDETL 0x00592ed0 */
/* ADDRESS: GOLD 0x005a50a0 */
/* ADDRESS: GOLDDE 0x005a4f50 */
void d2_RunIdleBuildingInterior0x4d(void)
{
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunIdleBuildingInterior0x4d, 0x67fff) != 0) {
	}
}
