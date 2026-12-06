#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/Error/error_message.h"

/* SIZE 0x3cc */
typedef struct
{
	int i[0x2f4 / 4];
} D2_WIN_IMAGE_ENT;
/* SIZE 0x2f4 */

#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[];
#endif
#ifdef REBREW_GOLD
extern GuiEnt* d2_Controls;
#endif
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
extern char s_67d420[];

void d2_ReorderControlInWindow(int, GuiWin*);
void d2_GetWindowBorderSize(GuiWin*, int*, int*);
int d2_CreateElement(int x, int y, int a3);
void d2_InsertControlAfterWindow(int slot, void* parent);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00473340 */
int d2_AddWindowImage(int x, int y, int image, int window_id, int context)
{
    GOLD_GUI_WINDOW* window;
    int element;

    window = &d2_Windows[window_id];
    if (window->active == 0) {
        return -1;
    }
    if (window->count >= 0x180) {
        ReportClientMessage("Too many objects on window!");
        return -1;
    }
    window->list[window->count] = d2_CreateElementAt((window->x + x), (window->y - (short) window->scroll + y), image);
    element = window->list[window->count];
    if (element != -1) {
        d2_ReorderControlInWindow(element, (void*) window);
        d2_Controls[element].parent = (void*) window;
        d2_Controls[element].f22 = 0;
        d2_Controls[element].f24 = d2_ScreenHeight;
        d2_Controls[element].f1e = 0;
        d2_Controls[element].f20 = d2_ViewportWidth;
        d2_Controls[element].f40 = d2_Controls[window->id].f40;
        *(int*)((char*)&d2_Controls[element] + 0x38) = *(int*)((char*)&d2_Controls[window->id] + 0x38);
        d2_SetElementScale(element, context);
        window->count++;
        d2_GetWindowBorderSize((void*) window, &x, &window_id);
        if ((short)y + d2_Controls[element].f16 > *(int*)((char*)window + 0x244)) {
            *(int*)((char*)window + 0x244) = (short)y + x * 2 + d2_Controls[element].f16;
        }
    }
    return element;
}
#else
/* ADDRESS: GOLDTL 0x0046f7e0 */
/* ADDRESS: GOLDDE 0x00462d40 */
int d2_AddWindowImage(int x, int y, int resourceId, int win, int scaleType)
{
	D2_WIN* w;
	int id;

	w = &((D2_WIN*)d2_Windows)[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportClientMessage(s_67d420);
		return -1;
	}
	w->children[w->count] = d2_CreateElement((short) (w->left + x), (short) (w->top - (*(int*) &w->pad3c[0x21c]) + y), resourceId);
	id = w->children[w->count];
	if (id != -1) {
		d2_InsertControlAfterWindow(id, w);
		(*(int*)&((D2_CONTROL_TL*)d2_Controls)[id].parent) = (int) w;
		(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_top) = 0;
		(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_bottom) = d2_ScreenHeight;
		(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_left) = 0;
		(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_right) = d2_ViewportWidth;
		(*&((D2_CONTROL_TL*)d2_Controls)[id].value_050) = (*&((D2_CONTROL_TL*)d2_Controls)[w->slot].value_050);
		(*&((D2_CONTROL_TL*)d2_Controls)[id].value_048) = (*&((D2_CONTROL_TL*)d2_Controls)[w->slot].value_048);
		d2_SetElementScale(id, scaleType);
		w->count++;
		if ((*&((D2_CONTROL_TL*)d2_Controls)[id].height) + y > (*(int*) &w->pad3c[0x218])) {
			(*(int*) &w->pad3c[0x218]) = (*&((D2_CONTROL_TL*)d2_Controls)[id].height) + y;
		}
	}
	return id;
}
#endif
