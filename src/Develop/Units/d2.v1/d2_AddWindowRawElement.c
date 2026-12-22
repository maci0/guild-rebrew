/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
/* clang-format on */

/* ADDRESS: GOLD 0x0046c380 */
/* ADDRESS: GOLDDE 0x0046c390 */
int d2_AddWindowRawElement(int a, int b, int c, int d, int e, int i)
{
	int base;
	int r;

	base = i * 964;
	r = d2_CreateBitmapElement(
		a + *(short*) (base + ((int) d2_Windows + 0x4)),
		b + *(short*) (base + ((int) d2_Windows + 0x6)),
		c,
		d,
		(char*) e
	);
	d2_AddWindowChild(r, i);
	return r;
}
