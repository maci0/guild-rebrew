/* clang-format off */
#include "Develop/Units/d2.v1/control_kinds.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00475a90 */
/* ADDRESS: GOLDTL 0x00472170 */
/* ADDRESS: GOLDDETL 0x00465500 */
/* ADDRESS: GOLDDE 0x00475aa0 */
void d2_SetSlotVisibility(int id, int visible)
{
	D2_GUI_CONTROL* control;
	D2_GUI_WINDOW* window;
	int i;

	control = &((D2_GUI_CONTROL*) d2_Controls)[id];
	control->value_048 = (visible == 0);
	if (control->kind == d2_CONTROL_WINDOW) {
		window = (D2_GUI_WINDOW*) &d2_Windows[control->value_088];
		for (i = 0; i < window->control_count; i++) {
			d2_SetSlotVisibility(window->control_ids[i], visible);
		}
#ifdef REBREW_GOLD
		if (((int*) ((char*) window + 0x3b8))[0] != -1) {
			d2_SetSlotVisibility(((int*) ((char*) window + 0x3b8))[0], visible);
		}
		if (((int*) ((char*) window + 0x3b8))[1] != -1) {
			d2_SetSlotVisibility(((int*) ((char*) window + 0x3b8))[1], visible);
		}
		if (((int*) ((char*) window + 0x3b8))[2] != -1) {
			d2_SetSlotVisibility(((int*) ((char*) window + 0x3b8))[2], visible);
		}
#endif
	}
}
