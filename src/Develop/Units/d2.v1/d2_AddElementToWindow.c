#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
#include "Develop/Units/Error/error_message.h"

#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[];
#endif
#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
extern char s_67d420[];

void __cdecl d2_ReorderControlInWindow(int, char*);
void __cdecl d2_GetWindowBorderSize(void*, int*, int*);
int __cdecl d2_CreateElement(int x, int y, int a3);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004731c0 */
int __cdecl d2_AddElementToWindow(short x, short y, int image, int window)
{
    GOLD_GUI_WINDOW* owner;
    int index;
    int height;

    owner = &d2_Windows[window];
    window = 0;
    if (!owner->active) return -1;
    if (owner->count >= 0x180) {
        ReportClientMessage("Too many objects on window!");
        return -1;
    }
    owner->list[owner->count] = d2_CreateElementAt(
        x + owner->x - *(short*) ((char*) owner + 0x258),
        y + owner->y - (short) owner->scroll, image);
    index = owner->list[owner->count];
    if (index != -1) {
        d2_ReorderControlInWindow(index, (char*) owner);
        d2_Controls[index].parent = (void*) owner;
        d2_Controls[index].f22 = 0;
        d2_Controls[index].f24 = d2_ScreenHeight;
        d2_Controls[index].f1e = 0;
        d2_Controls[index].f20 = d2_ViewportWidth;
        d2_Controls[index].f40 = d2_Controls[owner->id].f40;
        *(int*) ((char*) &d2_Controls[index] + 0x38) =
            *(int*) ((char*) &d2_Controls[owner->id] + 0x38);
        ++owner->count;
        d2_GetWindowBorderSize(owner, &window, &image);
        height = d2_Controls[index].f16;
        if (y + height > *(int*) ((char*) owner + 0x244)) {
            *(int*) ((char*) owner + 0x244) = y + window * 2 + height;
        }
    }
    return index;
}
#else
/* ADDRESS: GOLDTL 0x0046f740 */
/* ADDRESS: GOLDDE 0x00462ca0 */
int __cdecl d2_AddElementToWindow(int x, int y, int a3, int win)
{
	D2_WIN* w;
	int id;

	w = &((D2_WIN*)d2_Windows)[win];
	if (!w->active) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportClientMessage(s_67d420);
		return -1;
	}
	w->children[w->count] = d2_CreateElement(w->left - (*(int*) &w->pad3c[0x22c]) + x, w->top - (*(int*) &w->pad3c[0x21c]) + y, a3);
	id = w->children[w->count];
	if (id != -1) {
		d2_AddWindowChild(id, win);
	}
	return id;
}
#endif
