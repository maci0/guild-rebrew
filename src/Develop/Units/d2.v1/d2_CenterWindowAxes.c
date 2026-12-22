/* clang-format off */
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */
extern int d2_ScreenHalfWidth;
extern int d2_ScreenHalfHeight;
void d2_PositionControl(int, int, int);

/* ADDRESS: GOLD 0x004756a0 */
/* ADDRESS: GOLDDE 0x004756b0 */
void d2_CenterWindowAxes(int index, unsigned char flags)
{
	GOLD_GUI_WINDOW* window;
	int x;
	int y;
	window = &d2_Windows[index];
	if (flags & 1) {
		x = d2_ScreenHalfWidth - window->width / 2;
	}
	else {
		x = window->x;
	}
	if (flags & 2) {
		y = d2_ScreenHalfHeight - window->height / 2;
	}
	else {
		y = window->y;
	}
	d2_PositionControl(x, y, window->id);
}
