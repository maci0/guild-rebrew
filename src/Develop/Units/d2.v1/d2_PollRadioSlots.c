/* clang-format off */
#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004bdca0 */
/* ADDRESS: GOLDTL 0x004be530 */
/* ADDRESS: GOLDDETL 0x004ac0b0 */
/* ADDRESS: GOLDDE 0x004bdca0 */
void d2_PollRadioSlots(void)
{
	D2_RADIO_SLOT* tp_eintrag;

	/* The native bound comparison uses signed 32-bit addresses. */
	for (tp_eintrag = d2_RadioSlots; (int) tp_eintrag < (int) (d2_RadioSlots + 8); tp_eintrag++) {
		if (tp_eintrag->id != -1) {
			d2_PollRadioSlotControl(&tp_eintrag->id);
		}
	}
}
