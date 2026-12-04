#include <stdarg.h>
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"

#include "Develop/Units/d2.v1/d2_win_view_tl.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gui.h"
#include "gold_window.h"
extern GOLD_GUI_WINDOW g_00f8f120[0x60];
#else
extern Win_1015f40 d2_Windows[0x60];
extern char* d2_Controls;
#endif

int __cdecl d2_MeasureTextWidth(char* s, int font);
int __cdecl d2_AddWindowTextButton(int a1, int a2, int a3, int a4, int i);
void __cdecl d2_SetElementWidth(int a1, int a2);
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gui.h"
#endif
/* ADDRESS: GOLDTL 0x00533a60 */
/* ADDRESS: GOLDDE 0x0051c350 */
void __cdecl d2_CreateButtonRow(int windowId, int y, int* outIds, int labelCount, ...)
{
#ifdef REBREW_GOLD
	GuiWin* winp;
#else
	D2_WIN* winp;
#endif
	va_list ap;
	char buf[32][64];
	char* src;
	int maxw;
	int i;
	int w;
	int step;
	int start;

#ifdef REBREW_GOLD
	winp = &((GuiWin*) g_00f8f120)[windowId];
#else
	winp = &((D2_WIN*) d2_Windows)[windowId];
#endif
	maxw = 0;
	va_start(ap, labelCount);
	for (i = 0; i < labelCount; i++) {
		src = va_arg(ap, char*);
		strcpy(buf[i], src);
#ifdef REBREW_GOLD
		w = d2_MeasureTextWidth(src, winp->font) + 0x20;
#else
		w = d2_MeasureTextWidth(src, ((D2_WIN_VIEW_TL*) winp)->f_28c) + 0x20;
#endif
		if (w > maxw) {
			maxw = w;
		}
	}
	va_end(ap);
	start = winp->width / (labelCount + 1);
	if (maxw > start) {
		step = maxw + 8;
		if (step * labelCount > winp->width) {
			start = (step * labelCount - winp->width) / 2 + step / 2;
		} else {
			start = (winp->width - step * labelCount) / 2 + step / 2;
		}
	} else {
		step = start;
	}
	for (i = 0; i < labelCount; i++) {
		w = d2_AddWindowTextButton(start + step * i - maxw / 2, y, 0xbf, (int) buf[i], windowId);
		outIds[i] = w;
#ifdef REBREW_GOLD
		g_00f8f080[w].font = 0x53;
#else
		*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[w].font)) = 0x53;
#endif
		d2_SetElementWidth(w, maxw);
	}
}
