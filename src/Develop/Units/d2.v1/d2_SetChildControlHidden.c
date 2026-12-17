/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x004721e0 */
int* d2_SetChildControlHidden(int a, int b, int c)
{
	int n;
	int value;
	int count;
	D2_WIN* win;
	int* arr;
	int idx;
	int flag;

	n = d2_CurrentFormIndex;
	value = d2_FormPageWindows[n].i[b];
	win = &((D2_WIN*) d2_Windows)[value];
	count = win->count;
	if (a > count - 1) {
		return (int*) win;
	}
	arr = win->children;
	idx = arr[a];
	flag = (c == 0);
	((D2_CONTROL_TL*) d2_Controls)[idx].value_048 = flag; /* no return: native leaves the base in eax, no callers */
}
