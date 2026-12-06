#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0046bf00 */
int d2_AddWindowTextButton(int a, int b, int c, int d, int i)
{
	int base;
	int r;

	base = i * 964;
	r = d2_CreateTextButton(
		a + *(short *)(base + 0xf8f124),
		b + *(short *)(base + 0xf8f126),
		c,
		d);
	d2_AddWindowChild(r, i);
	return r;
}
#else
#include "Develop/Units/d2.v1/d2_window_view.h"

/* ADDRESS: GOLDTL 0x00468df0 */
/* ADDRESS: GOLDDE 0x0045c770 */
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int win)
{
	int r;

	r = d2_CreateTextButton(((D2_WIN*)d2_Windows)[win].left + offsetX, ((D2_WIN*)d2_Windows)[win].top + offsetY, resourceId, text);
	d2_AddWindowChild(r, win);
	return r;
}
#endif
