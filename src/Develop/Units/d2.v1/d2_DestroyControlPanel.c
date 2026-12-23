/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_surface.h"
/* clang-format on */

/* ADDRESS: GOLD 0x005a8440 */
/* ADDRESS: GOLDDE 0x005a82f0 */
void d2_DestroyControlPanel(int obj)
{
	int* p;
	int n;

	*(int*) &d2_WhiteSurface = *(int*) (obj + 0x27a8);
	d2_DestroyForm(*(int*) obj);
	p = (int*) (obj + 0x18dc);
	for (n = 0x300; n != 0; n--) {
		if (*p != -1) {
			d2_DestroyElement(*p);
			*p = -1;
		}
		p++;
	}
	*(int*) obj = -1;
}
