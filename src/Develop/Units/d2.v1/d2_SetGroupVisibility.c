/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/client_types.h"
/* clang-format on */

typedef struct FORM_WINDOWS {
	int pad0;
	int windows[0x60];
	int count;
	char pad188[0x190 - 0x188];
	int used;
	char pad194[0x19c - 0x194];
	int shown;
	char pad1a0[D2_FORM_SIZE - 0x1a0];
} FORM_WINDOWS;

#ifdef REBREW_GOLD
extern GuiObj d2_Forms[];
#else
extern D2_FORM_RECORD d2_Forms[];
#endif

/* ADDRESS: GOLDTL 0x00471a30 */
/* ADDRESS: GOLDDETL 0x00464f30 */
/* ADDRESS: GOLDDE 0x004754d0 */
void d2_SetGroupVisibility(int formId, int visible)
{
	FORM_WINDOWS* form;
	D2_GUI_WINDOW* window;
	int i;
	int j;

	form = &((FORM_WINDOWS*) d2_Forms)[formId];
	if (form->used) {
		for (i = 0; i < form->count; i++) {
			window = (D2_GUI_WINDOW*) &d2_Windows[form->windows[i]];
			for (j = 0; j < window->control_count; j++) {
				((D2_GUI_CONTROL*) d2_Controls)[window->control_ids[j]].disabled = (visible == 0);
			}
		}
		form->shown = visible;
	}
}
