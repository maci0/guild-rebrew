#include "Develop/Units/d2.v1/d2_gui.h"

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0046bf00 */
/* ADDRESS: GOLDDE 0x0046bf10 */
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId)
{
	int windowOffset;
	int buttonId;

	windowOffset = windowId * 964;
	buttonId = d2_CreateTextButton(
		offsetX + *(short*) (windowOffset + 0xf8f124),
		offsetY + *(short*) (windowOffset + 0xf8f126),
		resourceId,
		text
	);
	d2_AddWindowChild(buttonId, windowId);
	return buttonId;
}
#else
#include "Develop/Units/d2.v1/d2_window_view.h"

/* ADDRESS: GOLDTL 0x00468df0 */
/* ADDRESS: GOLDDETL 0x0045c770 */
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int win)
{
	int buttonId;

	buttonId = d2_CreateTextButton(
		((D2_WIN*) d2_Windows)[win].left + offsetX,
		((D2_WIN*) d2_Windows)[win].top + offsetY,
		resourceId,
		text
	);
	d2_AddWindowChild(buttonId, win);
	return buttonId;
}
#endif
