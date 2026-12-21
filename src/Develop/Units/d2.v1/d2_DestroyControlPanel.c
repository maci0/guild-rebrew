/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLD 0x005a8440 */
/* ADDRESS: GOLDDE 0x005a82f0 */
void d2_DestroyControlPanel(int obj)
{
	int* p;
	int n;

	*(int*) 0x6ed930 = *(int*) (obj + 0x27a8);
	d2_FreeWindowSlot(*(int*) obj);
	p = (int*) (obj + 0x18dc);
	for (n = 0x300; n != 0; n--) {
		if (*p != -1) {
			d2_DestroyGuiElement(*p);
			*p = -1;
		}
		p++;
	}
	*(int*) obj = -1;
}
