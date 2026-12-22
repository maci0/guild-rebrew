extern char d2_Forms[];
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */

#define FORM_WINDOWS(i) ((char*) &((GuiObj*) d2_Forms)[i])
#define FORM_WINDOW_CONTROL(i) (((GOLD_GUI_WINDOW*) d2_Windows)[i].id)
#define FORM_CONTROL_HAS_PARENT(i) (d2_Controls[i].parent != 0)
#define FORM_POSITION_WINDOW d2_CenterWindowAxes
#else
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char d2_Forms[];
void d2_PositionWindow(int, int);

#define FORM_WINDOWS(i) ((char*) ((int) &d2_Forms + (i) * 0x2bc))
#define FORM_WINDOW_CONTROL(i) (*(int*) (((int) &d2_Controls + 0x31c) + (i) * 0x3cc))
#define FORM_CONTROL_HAS_PARENT(i) (*(int*) (*(int*) &d2_Controls + (i) * 756 + 0x40) != 0)
#define FORM_POSITION_WINDOW d2_PositionWindow
#endif

/* ADDRESS: GOLDTL 0x00471db0 */
/* ADDRESS: GOLDDETL 0x004652b0 */
/* ADDRESS: GOLDDE 0x00475870 */
void d2_PositionFormWindows(int groupIndex, int a1)
{
	char* base;
	int i;
	int id;
	int t;

	base = FORM_WINDOWS(groupIndex);
	for (i = 0; i < *(int*) (base + 0x184); i++) {
		id = *(int*) (base + 4 + i * 4);
		t = FORM_WINDOW_CONTROL(id);
		if (!FORM_CONTROL_HAS_PARENT(t)) {
			FORM_POSITION_WINDOW(id, a1);
		}
	}
}
