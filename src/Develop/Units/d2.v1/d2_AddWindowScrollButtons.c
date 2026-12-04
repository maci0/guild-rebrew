#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"

// SIZE 0x3cc

typedef struct
{
	int i[0x2f4 / 4];
} D2_SCROLL_BTN_ENT;
// SIZE 0x2f4

#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[]; /* 0x00f8f120 */
#endif
#ifdef REBREW_GOLD
extern GuiEnt* d2_Controls; /* 0x00f8f080 */
#endif
#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif

int __cdecl d2_AddElementToWindow(int x, int y, int id, int win);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00472260 */
void __cdecl d2_AddWindowScrollButtons(int x, int y, int win, int target, int id)
{
	int wo;

	wo = win * sizeof(GOLD_GUI_WINDOW);
	if (x == -1 && y == -1) {
		x = *(short*) ((char*) d2_Windows + wo + 0x8) - 0x20;
		y = *(short*) ((char*) d2_Windows + wo + 0xa) - 0x20;
	}
	*(int*) ((char*) d2_Windows + wo + 0x3ac) = d2_AddElementToWindow(x, y, id, win);
	d2_Controls[*(int*) ((char*) d2_Windows + wo + 0x3ac)].target = target;
	d2_Controls[*(int*) ((char*) d2_Windows + wo + 0x3ac)].flags = 3;
	x -= 0x20;
	*(int*) ((char*) d2_Windows + wo + 0x3a8) = d2_AddElementToWindow(x, y, id + 1, win);
	d2_Controls[*(int*) ((char*) d2_Windows + wo + 0x3a8)].target = target;
	d2_Controls[*(int*) ((char*) d2_Windows + wo + 0x3a8)].flags = 3;
	*(int*) ((char*) d2_Windows + wo + 0x248) = 0;
	d2_Windows[target].step = 0x30;
}
#else
/* ADDRESS: GOLDTL 0x0046e830 */
/* ADDRESS: GOLDDE 0x00461e60 */
void __cdecl d2_AddWindowScrollButtons(int x, int y, int win, int target, int id)
{
	int wo;
	short sy;

	wo = win * sizeof(D2_WIN);
	if (x == -1 && y == -1) {
		x = ((D2_WIN*)((char*)d2_Windows + wo))->width - 0x20;
		y = ((D2_WIN*)((char*)d2_Windows + wo))->height - 0x20;
	}
	sy = y;
	*(int*) &((D2_WIN*)((char*)d2_Windows + wo))->pad3a8[0x14] = d2_AddElementToWindow((short) x, sy, id, win);
	(*&((D2_CONTROL_TL*)d2_Controls)[*(int*) &((D2_WIN*)((char*)d2_Windows + wo))->pad3a8[0x14]].value_1f0) = target;
	(*&((D2_CONTROL_TL*)d2_Controls)[*(int*) &((D2_WIN*)((char*)d2_Windows + wo))->pad3a8[0x14]].flags_1d0) = 3;
	x -= 0x20;
	*(int*) &((D2_WIN*)((char*)d2_Windows + wo))->pad3a8[0x10] = d2_AddElementToWindow((short) x, sy, id + 1, win);
	(*&((D2_CONTROL_TL*)d2_Controls)[*(int*) &((D2_WIN*)((char*)d2_Windows + wo))->pad3a8[0x10]].value_1f0) = target;
	(*&((D2_CONTROL_TL*)d2_Controls)[*(int*) &((D2_WIN*)((char*)d2_Windows + wo))->pad3a8[0x10]].flags_1d0) = 3;
	*(int*) &((D2_WIN*)((char*)d2_Windows + wo))->pad3c[0x21c] = 0;
	*(int*) &((D2_WIN*) d2_Windows)[target].pad3c[0x238] = 0x30;
}
#endif
