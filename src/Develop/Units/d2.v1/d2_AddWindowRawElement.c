/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0046c380 */
/* ADDRESS: GOLDDE 0x0046c390 */
int d2_AddWindowRawElement(int a, int b, int c, int d, int e, int i)
{
	int base;
	int r;

	base = i * 964;
	r = d2_CreateBitmapElement(a + *(short*) (base + 0xf8f124), b + *(short*) (base + 0xf8f126), c, d, (char*) e);
	d2_AddWindowChild(r, i);
	return r;
}
