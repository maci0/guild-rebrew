#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

void __cdecl d2_CenterWindowAxes(int index, unsigned char flags);

#define FORM_WINDOWS(i) ((char*) &((GuiObj*) 0xfb1020)[i])
#define FORM_WINDOW_CONTROL(i) (((GOLD_GUI_WINDOW*) 0xf8f120)[i].id)
#define FORM_CONTROL_HAS_PARENT(i) (g_00f8f080[i].parent != 0)
#define FORM_POSITION_WINDOW d2_CenterWindowAxes
#else
extern char d2_Forms[];
extern char d2_Controls[];
void __cdecl d2_PositionWindow(int, int);

#define FORM_WINDOWS(i) ((char*) ((int) &d2_Forms + (i) * 0x2bc))
#define FORM_WINDOW_CONTROL(i) (*(int*) (((int) &d2_Controls + 0x31c) + (i) * 0x3cc))
#define FORM_CONTROL_HAS_PARENT(i) (*(int*) (*(int*) &d2_Controls + (i) * 756 + 0x40) != 0)
#define FORM_POSITION_WINDOW d2_PositionWindow
#endif

/* ADDRESS: GOLDTL 0x00471db0 */
/* ADDRESS: GOLDDE 0x004652b0 */
void __cdecl d2_PositionFormWindows(int groupIndex, int a1)
{
	char* base;
	int i;
	int id;
	int t;

	i = 0;
	base = FORM_WINDOWS(groupIndex);
	if (*(int*) (base + 0x184) <= 0)
		return;
	for (; i < *(int*) (base + 0x184); i++) {
		id = *(int*) (base + 4 + i * 4);
		t = FORM_WINDOW_CONTROL(id);
		if (!FORM_CONTROL_HAS_PARENT(t)) {
			FORM_POSITION_WINDOW(id, a1);
		}
	}
}
