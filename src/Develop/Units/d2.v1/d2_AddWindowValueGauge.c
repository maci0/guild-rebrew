/* clang-format off */
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */

/* SIZE 0x3cc */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];
extern char s_67d420[];

/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004677e0 */
/* ADDRESS: GOLDDETL 0x0045b210 */
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win)
{
	D2_WIN* window;
	int id;

	if (win < 0 || win > 0x60) {
		return -1;
	}
	window = &((D2_WIN*) d2_Windows)[win];
	if (window->active == 0) {
		return -1;
	}
	if (window->count >= 0x180) {
		ReportClientMessage(s_67d420);
		return -1;
	}
	id = d2_CreateValueGauge(
		window->left + x,
		window->top - (*(int*) &window->pad3c[0x21c]) + y,
		barLength,
		value,
		maxValue,
		resourceId,
		flags
	);
	d2_AddWindowChild(id, win);
	return id;
}
