#include "Develop/Units/d2.v1/d2_gui.h"
int main_RunFrameLoop(int, int);

/* ADDRESS: GOLDDETL 0x00591e70 */
/* ADDRESS: GOLD 0x005a4040 */
/* ADDRESS: GOLDDE 0x005a3ef0 */
void d2_RunIdleBuildingInterior0xbb(void)
{
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunIdleBuildingInterior0xbb, 0x67fff) != 0) {
	}
}
