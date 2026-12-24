/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/client_types.h"
/* clang-format on */

#ifdef REBREW_GOLD
/* Offset of the frame control id of a window. */
#define WINDOW_CONTROL 0x26c
#define SCREEN_CENTER_X d2_ScreenHalfWidth
#define SCREEN_CENTER_Y d2_ScreenHalfHeight
#else
#define WINDOW_CONTROL 0x27c
#define SCREEN_CENTER_X d2_CenterX
#define SCREEN_CENTER_Y d2_DialogCenterY
#endif
extern int SCREEN_CENTER_X;
extern int SCREEN_CENTER_Y;

typedef struct FORM_WINDOWS {
	int pad0;
	int windows[0x60];
	int count;
	char pad188[D2_FORM_SIZE - 0x188];
} FORM_WINDOWS;

#ifdef REBREW_GOLD
extern GuiObj d2_Forms[];
#else
extern D2_FORM_RECORD d2_Forms[];
#endif

void d2_PositionControl(int x, int y, int slot);

/* ADDRESS: GOLDTL 0x00471b60 */
/* ADDRESS: GOLDDETL 0x00465060 */
/* ADDRESS: GOLDDE 0x00475600 */
void d2_CenterDialogWindows(int formId)
{
	FORM_WINDOWS* form;
	D2_GUI_WINDOW* window;
	int i;

	form = &((FORM_WINDOWS*) d2_Forms)[formId];
	for (i = 0; i < form->count; i++) {
		window = (D2_GUI_WINDOW*) &d2_Windows[form->windows[i]];
		if (((D2_GUI_CONTROL*) d2_Controls)[*(int*) ((char*) window + WINDOW_CONTROL)].parent == 0) {
			d2_PositionControl(
				SCREEN_CENTER_X - window->width / 2,
				SCREEN_CENTER_Y - window->height / 2,
				*(int*) ((char*) window + WINDOW_CONTROL)
			);
		}
	}
}
