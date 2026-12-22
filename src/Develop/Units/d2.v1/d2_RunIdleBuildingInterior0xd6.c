#include "Develop/Units/d2.v1/d2_gui.h"
int main_RunFrameLoop(int, int);

/* ADDRESS: GOLDDETL 0x005841a0 */
/* ADDRESS: GOLD 0x00596140 */
/* ADDRESS: GOLDDE 0x00596060 */
void d2_RunIdleBuildingInterior0xd6(void)
{
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunIdleBuildingInterior0xd6, 0x67fff) != 0) {
	}
}
