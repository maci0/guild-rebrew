#include "Develop/Units/d2.v1/d2_radio_slot.h"

/* ADDRESS: GOLD 0x004bf3e0 */
/* ADDRESS: GOLDTL 0x004bfc40 */
/* ADDRESS: GOLDDETL 0x004ad7c0 */
/* ADDRESS: GOLDDE 0x004bf3e0 */
int d2_FindRadioSlotByValue(int value)
{
	int i;
	for (i = 0; i < 8; i++) {
		if (d2_RadioSlots[i].id != -1 && d2_RadioSlots[i].b == value) {
			return i;
		}
	}
	return -1;
}
unsigned char _dpad_1005820[128];
