/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/client_types.h"
/* clang-format on */

/* Offsets of the scroll position, scroll step and scroll controls of a window. */
#ifdef REBREW_GOLD
#define WINDOW_SCROLL 0x248
#define WINDOW_SCROLL_STEP 0x264
#define WINDOW_SCROLL_CONTROLS 0x3a8
#else
#define WINDOW_SCROLL 0x258
#define WINDOW_SCROLL_STEP 0x274
#define WINDOW_SCROLL_CONTROLS 0x3b8
#endif

extern char str_empty[];

int d2_AddElementToWindow(int x, int y, int kind, int owner);

/* ADDRESS: GOLDDETL 0x0051c830 */
/* ADDRESS: GOLDDE 0x0052e860 */
int d2_CreateWindowScrollbar(int x, int y, int owner, int other, int step, int* id2, int* id1, int* id3)
{
	char* window;

	window = (char*) &d2_Windows[other];
	*id1 = d2_AddElementToWindow(x, y, 3, owner);
	((int*) ((char*) &d2_Windows[owner] + WINDOW_SCROLL_CONTROLS))[0] = *id1;
	((D2_GUI_CONTROL*) d2_Controls)[*id1].value_05c = 1;
	((D2_GUI_CONTROL*) d2_Controls)[*id1].flags_1d0 = 3;
	*id2 = d2_AddElementToWindow(x, y + 0x2a, 4, owner);
	((int*) ((char*) &d2_Windows[owner] + WINDOW_SCROLL_CONTROLS))[1] = *id2;
	((D2_GUI_CONTROL*) d2_Controls)[*id2].value_05c = 1;
	((D2_GUI_CONTROL*) d2_Controls)[*id2].flags_1d0 = 3;
	((D2_GUI_CONTROL*) d2_Controls)[*id2].value_1f0 = other;
	((D2_GUI_CONTROL*) d2_Controls)[*id1].value_1f0 = other;
	*id3 = d2_ShowTxt(x - 0x13, y + 0x19, str_empty, owner);
	((int*) ((char*) &d2_Windows[owner] + WINDOW_SCROLL_CONTROLS))[2] = *id3;
	((D2_GUI_CONTROL*) d2_Controls)[*id3].font = 0x54;
	((D2_GUI_CONTROL*) d2_Controls)[*id3].value_06c = 1;
	((D2_GUI_CONTROL*) d2_Controls)[*id3].width = 0x30;
	*(int*) (window + WINDOW_SCROLL) = 0;
	*(int*) (window + WINDOW_SCROLL_STEP) = step;
	return 1;
}
