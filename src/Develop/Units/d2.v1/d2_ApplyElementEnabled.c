/* clang-format off */
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

#include "Develop/Units/d2.v1/control_kinds.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00475a90 */
/* ADDRESS: GOLDDE 0x00475aa0 */
void d2_ApplyElementEnabled(int id, int flag)
{
	GuiEnt* e;
	GOLD_GUI_WINDOW* w;
	int i;
	int enabled;

	enabled = flag == 0;

	e = &((GuiEnt*) d2_Controls)[id];
	*(int*) ((char*) e + 0x38) = enabled;
	if (e->kind != d2_CONTROL_WINDOW) {
		return;
	}
	w = &d2_Windows[e->bild_offset];
	for (i = 0; i < w->count; i++) {
		d2_ApplyElementEnabled(w->list[i], flag);
	}
	if (*(int*) ((char*) w + 0x3b8) != -1) {
		d2_ApplyElementEnabled(*(int*) ((char*) w + 0x3b8), flag);
	}
	if (*(int*) ((char*) w + 0x3bc) != -1) {
		d2_ApplyElementEnabled(*(int*) ((char*) w + 0x3bc), flag);
	}
	if (*(int*) ((char*) w + 0x3c0) != -1) {
		d2_ApplyElementEnabled(*(int*) ((char*) w + 0x3c0), flag);
	}
}
