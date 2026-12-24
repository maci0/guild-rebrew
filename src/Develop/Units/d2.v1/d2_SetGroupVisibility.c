#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

extern GuiObj d2_Forms[]; /* 0x00fb1020 */

/* ADDRESS: GOLDDE 0x004754d0 */
void d2_SetGroupVisibility(int k, int flag)
{
	GuiObj* o;
	GOLD_GUI_WINDOW* w;
	int i;
	int j;

	o = &d2_Forms[k];
	if (o->used) {
		for (i = 0; i < o->count; i++) {
			w = &d2_Windows[o->wins[i]];
			for (j = 0; j < w->count; j++) {
				d2_Controls[w->list[j]].hidden = (flag == 0);
			}
		}
		o->shown = flag;
	}
}
#else
/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
/* clang-format on */

/* SIZE 0x3cc */
typedef struct Obj {
	int pad0;
	int wins[0x60];
	int count;
	char pad188[0x190 - 0x188];
	int used;
	char pad194[0x19c - 0x194];
	int shown;
	int active;
	char pad1a4[0x2bc - 0x1a4];
} Obj;
/* SIZE 0x2bc */

typedef struct Slot {
	char pad0[0x4c];
	int hidden;
	char pad50[0x2f4 - 0x50];
} Slot;
/* SIZE 0x2f4 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00471a30 */
/* ADDRESS: GOLDDETL 0x00464f30 */
void d2_SetGroupVisibility(int k, int flag)
{
	Obj* o;
	D2_WIN* w;
	int i;
	int j;

	o = &((Obj*) d2_Forms)[k];
	if (o->used) {
		for (i = 0; i < o->count; i++) {
			w = &((D2_WIN*) d2_Windows)[o->wins[i]];
			for (j = 0; j < w->count; j++) {
				(*&((D2_CONTROL_TL*) d2_Controls)[w->children[j]].disabled) = (flag == 0);
			}
		}
		o->shown = flag;
	}
}
#endif
