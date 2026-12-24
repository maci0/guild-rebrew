/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/Error/error_message.h"
/* clang-format on */

/* Offsets of the scroll position and of the flag of a window in use. */
#ifdef REBREW_GOLD
#define WINDOW_SCROLL 0x248
#define WINDOW_ACTIVE 0x280
#else
#define WINDOW_SCROLL 0x258
#define WINDOW_ACTIVE 0x290
#endif

/* ADDRESS: GOLD 0x0046a950 */
/* ADDRESS: GOLDTL 0x004677e0 */
/* ADDRESS: GOLDDETL 0x0045b210 */
/* ADDRESS: GOLDDE 0x0046a960 */
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win)
{
	D2_GUI_WINDOW* window;
	int id;

	if (win < 0 || win > 0x60) {
		return -1;
	}
	window = (D2_GUI_WINDOW*) &d2_Windows[win];
	if (*(int*) ((char*) window + WINDOW_ACTIVE) == 0) {
		return -1;
	}
	if (window->control_count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	id = d2_CreateValueGauge(
		window->x + x,
		window->y - *(int*) ((char*) window + WINDOW_SCROLL) + y,
		barLength,
		value,
		maxValue,
		resourceId,
		flags
	);
	d2_AddWindowChild(id, win);
	return id;
}
