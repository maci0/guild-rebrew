#include <stdarg.h>
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"

extern Win_1015f40 d2_Windows[0x60];
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif

int __cdecl d2_MeasureTextWidth(char* s, int font);
int __cdecl d2_AddWindowTextButton(int a1, int a2, int a3, int a4, int i);
void __cdecl d2_SetElementWidth(int a1, int a2);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} D2_WIN;
typedef struct D2_CONTROL_TL {
	char pad00[0x74];
	short font;
	char pad76[0x2ec - 0x76];
} D2_CONTROL_TL;
#endif
/* ADDRESS: GOLDTL 0x00533bb0 */
/* ADDRESS: GOLDDE 0x0051c4a0 */
void __cdecl d2_LayoutCenteredButtonRow(int windowId, int a1, int* a2, int labelCount, ...)
{
	D2_WIN* winp;
	int maxw;
	char buf[32][64];
	va_list ap;
	char* src;
	int i;
	int w;
	int q;
	int step;
	int start;
	int span;

	winp = &((D2_WIN*) d2_Windows)[windowId];
	maxw = 0;
	va_start(ap, labelCount);
	for (i = 0; i < labelCount; i++) {
		src = va_arg(ap, char*);
		strcpy(buf[i], src);
		w = d2_MeasureTextWidth(src, 0x54) + 0x20;
		if (w > maxw) {
			maxw = w;
		}
	}
	va_end(ap);
	q = winp->width / (labelCount + 1);
	start = q;
	if (maxw > q) {
		step = maxw + 8;
		span = step * labelCount;
		if (span > winp->width) {
			start = (span - winp->width) / 2 + step / 2;
		} else {
			start = (winp->width - span) / 2 + step / 2;
		}
	} else {
		step = q;
	}

	for (i = 0; i < labelCount; i++, start += step) {
		w = d2_AddWindowTextButton(start - maxw / 2, a1, 0xc5, (int) buf[i], windowId);
		a2[i] = w;
		((D2_CONTROL_TL*) (d2_Controls))[w].font = 0x54;
		d2_SetElementWidth(w, maxw);
	}
}
