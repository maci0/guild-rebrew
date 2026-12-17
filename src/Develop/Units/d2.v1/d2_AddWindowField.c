/* clang-format off */
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */
extern char str_Too_many_objects_on_window[28];

/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} D2_WIN_FIELD_ENT;
/* SIZE 0x2f4 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef Tex_102d278 D2_WIN_FIELD_TEX;
/* SIZE 0x160 */

#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern Tex_102d278 g_102d278[];
extern char s_67d420[];

/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */
#ifdef REBREW_GOLD
extern int d2_Windows[96];
#endif
#if !defined(REBREW_GOLD)
void d2_InsertControlAfterWindow(int slot, D2_WIN* parent);
#endif
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#if defined(REBREW_GOLD)
typedef struct {
	char pad00[4];
	short left;
	short top;
	char pad08[0x10];
	int* children;
	short count;
	char pad1e[0x226];
	int max_y;
	int scroll_y;
	char pad24c[0x20];
	int slot;
	char pad270[0xc];
	short f27c;
	short pad27e;
	int active;
	char pad284[0x3c4 - 0x284];
} D2_WIN_GOLD;

extern D2_WIN_FIELD_TEX g_fa6158[];
void d2_ReorderControlInWindow(int slot, D2_WIN_GOLD* parent);
#endif
/* ADDRESS: GOLDTL 0x00466ee0 */
/* ADDRESS: GOLDDETL 0x0045aa60 */
/* ADDRESS: GOLD 0x00469ed0 */
int d2_AddWindowField(int x, int y, int def, int flags, int win)
{
#if defined(REBREW_GOLD)
	D2_WIN_GOLD* w;
	int id;

	w = &((D2_WIN_GOLD*) d2_Windows)[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportClientMessage(str_Too_many_objects_on_window);
		return -1;
	}
	id = d2_CreateField(w->left + x, w->top - w->scroll_y + y, def, flags);
	d2_ReorderControlInWindow(id, w);
	*(int*) ((char*) &d2_Controls[id] + 0x30) = (int) w;
	*(int*) ((char*) &d2_Controls[id] + 0x40) = *(int*) ((char*) &d2_Controls[w->slot] + 0x40);
	g_fa6158[*(int*) ((char*) &d2_Controls[id] + 0x78)].i[0] = w->f27c;
	w->children[w->count] = id;
	w->count++;
	if (y > w->max_y) {
		w->max_y = y + 4;
	}
	return id;
#else
	D2_WIN* w;
	int id;

	w = &((D2_WIN*) d2_Windows)[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportClientMessage(s_67d420);
		return -1;
	}
	id = d2_CreateField(w->left + x, w->top - (*(int*) &w->pad3c[0x21c]) + y, def, flags);
	d2_InsertControlAfterWindow(id, w);
	*(int*) (&((D2_CONTROL_TL*) d2_Controls)[id].parent) = (int) w;
	((D2_CONTROL_TL*) d2_Controls)[id].value_050 = ((D2_CONTROL_TL*) d2_Controls)[w->slot].value_050;
	g_102d278[((D2_CONTROL_TL*) d2_Controls)[id].value_088].i[0] = (*(int*) &w->pad280[12]);
	w->children[w->count] = id;
	w->count++;
	if (y > (*(int*) &w->pad3c[0x218])) {
		(*(int*) &w->pad3c[0x218]) = y + 4;
	}
	return id;
#endif
}
