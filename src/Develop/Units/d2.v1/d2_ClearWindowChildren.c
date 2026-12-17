#include "Develop/Units/d2.v1/d2_win.h"
/* SIZE 0x3cc */

#include "Develop/Units/d2.v1/control_kinds.h"
typedef struct Slot {
	char pad0[0x20];
	int type;
	char pad24[0x2f4 - 0x24];
} Slot;
/* SIZE 0x2f4 */

#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"
#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif

#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#endif

/* ADDRESS: GOLDTL 0x0046f2c0 */
/* ADDRESS: GOLDDETL 0x00462850 */
int d2_ClearWindowChildren(int win, int keep)
{
	int i;

#if defined(REBREW_GOLD)
	if (win > 0x60) {
		return 0;
	}
	if (!((GOLD_GUI_WINDOW*) d2_Windows)[win].active) {
		return 0;
	}
	for (i = ((GOLD_GUI_WINDOW*) d2_Windows)[win].count - 1; i >= 0; i--) {
		if (((GOLD_GUI_WINDOW*) d2_Windows)[win].list[i] == ((GOLD_GUI_WINDOW*) d2_Windows)[win].child[0]) {
			((GOLD_GUI_WINDOW*) d2_Windows)[win].child[0] = -1;
		}
		else if (((GOLD_GUI_WINDOW*) d2_Windows)[win].list[i] == ((GOLD_GUI_WINDOW*) d2_Windows)[win].child[1]) {
			((GOLD_GUI_WINDOW*) d2_Windows)[win].child[1] = -1;
		}
		else if (((GOLD_GUI_WINDOW*) d2_Windows)[win].list[i] == ((GOLD_GUI_WINDOW*) d2_Windows)[win].child[2]) {
			((GOLD_GUI_WINDOW*) d2_Windows)[win].child[2] = -1;
		}
		if (d2_Controls[((GOLD_GUI_WINDOW*) d2_Windows)[win].list[i]].kind != d2_CONTROL_WINDOW || keep) {
			d2_DestroyElement(((GOLD_GUI_WINDOW*) d2_Windows)[win].list[i]);
		}
	}
	if (((GOLD_GUI_WINDOW*) d2_Windows)[win].text_buffer) {
		(((GOLD_GUI_WINDOW*) d2_Windows)[win].text_buffer)[0] = 0;
	}
	((GOLD_GUI_WINDOW*) d2_Windows)[win].scroll = 0;
	((GOLD_GUI_WINDOW*) d2_Windows)[win].limit = 0;
	*(int*) &((GOLD_GUI_WINDOW*) d2_Windows)[win].scroll_state[4] = 0;
	*(int*) &((GOLD_GUI_WINDOW*) d2_Windows)[win].scroll_state[0] = 0;
	return 1;
#else
	if (win > 0x60) {
		return 0;
	}
	if (!((D2_WIN*) d2_Windows)[win].active) {
		return 0;
	}
	for (i = ((D2_WIN*) d2_Windows)[win].count - 1; i >= 0; i--) {
		if (((D2_WIN*) d2_Windows)[win].children[i] == ((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 0]) {
			((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 0] = -1;
		}
		else if (((D2_WIN*) d2_Windows)[win].children[i] == ((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 1]) {
			((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 1] = -1;
		}
		else if (((D2_WIN*) d2_Windows)[win].children[i] == ((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 2]) {
			((int*) ((D2_WIN*) d2_Windows)[win].pad3a8)[4 + 2] = -1;
		}
		if (((D2_CONTROL_TL*) d2_Controls)[((D2_WIN*) d2_Windows)[win].children[i]].kind != d2_CONTROL_WINDOW || keep) {
			d2_DestroyElement(((D2_WIN*) d2_Windows)[win].children[i]);
		}
	}
	if ((*(char**) &((D2_WIN*) d2_Windows)[win].pad3c[0])) {
		(*(char**) &((D2_WIN*) d2_Windows)[win].pad3c[0])[0] = 0;
	}
	*(int*) &((D2_WIN*) d2_Windows)[win].pad3c[0x220] = -1;
	*(int*) &((D2_WIN*) d2_Windows)[win].pad3c[0x21c] = 0;
	*(int*) &((D2_WIN*) d2_Windows)[win].pad3c[0x218] = 0;
	return 1;
#endif
}
