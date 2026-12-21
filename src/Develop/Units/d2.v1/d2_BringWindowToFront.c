/* clang-format off */
#include "d2_capacity.h"
#include <string.h>

#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

typedef struct {
	int id;
	char pad04[0x40 - 0x4];
	struct D2_WIN* parent;
	char pad44[0x2f4 - 0x44];
} D2_ZORDER_ELEMENT;

#ifdef REBREW_GOLD
#endif
#ifdef REBREW_GOLD
extern GuiEnt** d2_ZOrderStack;
#endif
#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
#ifndef REBREW_GOLD
extern void** d2_ZOrderStack;
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00472fc0 */
/* ADDRESS: GOLDDE 0x00472fd0 */
void d2_BringWindowToFront(int win)
{
	GOLD_GUI_WINDOW* w;
	GuiEnt* tmp[0x181];
	int i;
	int first;
	int last;
	int n;

	first = -1;
	last = -1;
	w = &d2_Windows[win];
	for (i = 0x2ff; i >= 0; i--) {
		if (d2_ZOrderStack[i] != 0 && d2_ZOrderStack[i]->id == w->id) {
			last = i;
			break;
		}
		if (d2_ZOrderStack[i] != 0 && d2_ZOrderStack[i]->parent == (void*) w && first == -1) {
			first = i;
		}
	}
	if (first == -1) {
		first = last;
	}
	n = (first - last) * 4 + 4;
	memcpy(tmp, &d2_ZOrderStack[last], n);
	memmove(&d2_ZOrderStack[last], &d2_ZOrderStack[first + 1], 0xbf8 - first * 4);
	for (i = 0x2ff; i >= 0; i--) {
		if (d2_ZOrderStack[i] != 0) {
			break;
		}
	}
	memcpy(&d2_ZOrderStack[i + 1], tmp, n);
	for (i = 0; i < w->count; i++) {
		d2_ReorderControlStack(w->list[i]);
	}
}
#else
/* ADDRESS: GOLDTL 0x0046f540 */
/* ADDRESS: GOLDDETL 0x00462aa0 */
void d2_BringWindowToFront(int win)
{
	D2_WIN* w;
	D2_ZORDER_ELEMENT* tmp[0x181];
	int i;
	int first;
	int last;
	int n;

	first = -1;
	last = -1;
	w = &((D2_WIN*) d2_Windows)[win];
	for (i = d2_ELEMENT_CAPACITY - 1; i >= 0; i--) {
		if (((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i] != 0 &&
			((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i]->id == w->slot) {
			last = i;
			break;
		}
		if (((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i] != 0 && ((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i]->parent == w &&
			first == -1) {
			first = i;
		}
	}
	if (first == -1) {
		first = last;
	}
	n = (first - last) * 4 + 4;
	memcpy(tmp, &((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[last], n);
	memmove(
		&((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[last],
		&((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[first + 1],
		(d2_ELEMENT_CAPACITY - 2) * 4 - first * 4
	);
	for (i = d2_ELEMENT_CAPACITY - 1; i >= 0; i--) {
		if (((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i] != 0) {
			break;
		}
	}
	memcpy(&((D2_ZORDER_ELEMENT**) d2_ZOrderStack)[i + 1], tmp, n);
	for (i = 0; i < w->count; i++) {
		d2_ReorderControlStack(w->children[i]);
	}
}
#endif
