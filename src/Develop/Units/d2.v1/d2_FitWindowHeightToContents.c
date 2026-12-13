#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLDTL 0x0046f060 */
void d2_FitWindowHeightToContents(int win)
{
	D2_WIN* p;
	char* e;
	int v;
	int n;
	int y;
	int a;
	int b;

	p = &((D2_WIN*) d2_Windows)[win];
	if (p->active == 0) {
		return;
	}
	if (*(unsigned char*) &p->pad14[0] & 0x10) {
		v = *(int*) &p->pad3c[0x218];
	}
	n = p->count;
	if (n > 0) {
		e = d2_Controls + 0x14;
		y = p->top;
		while (n > 0) {
			b = *(int*) e;
			a = *(int*) (e + 8);
			if (a + b > y + v) {
				v = (a - y) + b + 8;
			}
			e += 0x2f4;
			n--;
		}
	}
	d2_ResizeWindow(*(short*) &p->width, (short) v, win);
}
