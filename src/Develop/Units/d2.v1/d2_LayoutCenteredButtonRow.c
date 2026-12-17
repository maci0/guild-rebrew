#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"

#include <stdarg.h>
#include <string.h>

extern Win_1015f40 d2_Windows[0x60];
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif

int d2_MeasureTextWidth(char* s, int font);
int d2_AddWindowTextButton(int x, int y, int resource_id, int text, int window_id);
void d2_SetElementWidth(int element, int width);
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
/* ADDRESS: GOLDDETL 0x0051c4a0 */
void d2_LayoutCenteredButtonRow(int windowId, int y, int* button_ids, int labelCount, ...)
{
#ifdef REBREW_GOLD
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
		}
		else {
			start = (winp->width - span) / 2 + step / 2;
		}
	}
	else {
		step = q;
	}

	for (i = 0; i < labelCount; i++, start += step) {
		w = d2_AddWindowTextButton(start - maxw / 2, y, 0xc5, (int) buf[i], windowId);
		button_ids[i] = w;
		((D2_CONTROL_TL*) (d2_Controls))[w].font = 0x54;
		d2_SetElementWidth(w, maxw);
	}
#else
	D2_WIN* winp;
	va_list ap;
	char buf[32][64];
	char* src;
	int maxw;
	int i;
	int w;
	int step;
	int start;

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
	start = winp->width / (labelCount + 1);
	if (maxw > start) {
		step = maxw + 8;
		if (step * labelCount > winp->width) {
			start = (step * labelCount - winp->width) / 2 + step / 2;
		}
		else {
			start = (winp->width - step * labelCount) / 2 + step / 2;
		}
	}
	else {
		step = start;
	}
	for (i = 0; i < labelCount; i++) {
		w = d2_AddWindowTextButton(start + step * i - maxw / 2, y, 0xc5, (int) buf[i], windowId);
		button_ids[i] = w;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[w].font)) = 0x54;
		d2_SetElementWidth(w, maxw);
	}
#endif
}
