/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0046f060 */
void d2_FitWindowHeightToContents(int win)
{
	unsigned char _mk_28 = 8;
	D2_WIN* p;
	char* e;
	int v;
	int n;
	int y;

	p = &((D2_WIN*) d2_Windows)[win];
	if (p->active == 0) {
		return;
	}
	if (*(unsigned char*) &p->pad14[0] & 0x10) {
		v = *(int*) &p->pad3c[0x218];
	}
	n = (p)->count;
	if (n > 0) {
		e = d2_Controls + 0x14;
		y = p->top;
		while (n > 0) {
			if (*(int*) (e + _mk_28) + *(int*) e > y + v) {
				v = (*(int*) (e + 8) - y) + *(int*) e + 8;
			}
			e = e + 0x2f4;
			--n;
		}
	}
	d2_ResizeWindow(*(short*) &p->width, (short) v, win);
}
