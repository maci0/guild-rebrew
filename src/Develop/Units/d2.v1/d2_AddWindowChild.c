/* clang-format off */
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */

/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} d2_AddWindowChild_Ent;
/* SIZE 0x2f4 */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char s_67d420[];

#if defined(REBREW_GOLD)
void d2_ReorderControlInWindow(int slot, GuiWin* parent);
#else
extern Win_1015f40 d2_Windows[0x60];
void d2_InsertControlAfterWindow(int slot, D2_WIN* parent);
#endif

/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00468ce0 */
/* ADDRESS: GOLDTL 0x00465eb0 */
/* ADDRESS: GOLDDETL 0x00459ae0 */
/* ADDRESS: GOLDDE 0x00468cf0 */
int d2_AddWindowChild(int id, int win)
{
#if defined(REBREW_GOLD)
	GOLD_GUI_WINDOW* w;
	int bottom;

	if (win < 0 || win > 0x60) {
		return 0;
	}
	w = &d2_Windows[win];
	if (w->active == 0) {
		return 0;
	}
	if (w->count >= 0x180) {
		ReportClientMessage("Too many objects on window!");
		return 0;
	}
	d2_ReorderControlInWindow(id, (GuiWin*) w);
	d2_Controls[id].parent = (GuiWin*) w;
	d2_Controls[id].f40 = d2_Controls[w->id].f40;
	d2_Controls[id].f22 = w->y;
	d2_Controls[id].f24 = w->height + w->y;
	d2_Controls[id].f1e = w->x;
	d2_Controls[id].f20 = w->width + w->x;
	*(int*) ((char*) &d2_Controls[id] + 0x38) = *(int*) ((char*) &d2_Controls[w->id] + 0x38);
	bottom = d2_Controls[id].f16 + d2_Controls[id].y - w->y;
	if (bottom > w->limit) {
		w->limit = bottom + 4;
	}
	w->list[w->count] = id;
	w->count++;
	return 1;
#else
	D2_WIN* w;
	int bottom;

	if (win < 0 || win > 0x60) {
		return 0;
	}
	w = &((D2_WIN*) d2_Windows)[win];
	if (w->active == 0) {
		return 0;
	}
	if (w->count >= 0x180) {
		ReportClientMessage(s_67d420);
		return 0;
	}
	d2_InsertControlAfterWindow(id, w);
	(*(int*) &((D2_CONTROL_TL*) d2_Controls)[id].parent) = (int) w;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].value_050) = (*&((D2_CONTROL_TL*) d2_Controls)[w->slot].value_050);
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_top) = w->top;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_bottom) = w->height + w->top;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_left) = w->left;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_right) = w->width + w->left;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].value_048) = (*&((D2_CONTROL_TL*) d2_Controls)[w->slot].value_048);
	bottom = (*&((D2_CONTROL_TL*) d2_Controls)[id].height) + (*&((D2_CONTROL_TL*) d2_Controls)[id].y) - w->top;
	if (bottom > (*(int*) &w->pad3c[0x218])) {
		(*(int*) &w->pad3c[0x218]) = bottom + 4;
	}
	w->children[w->count] = id;
	w->count++;
	return 1;
#endif
}
