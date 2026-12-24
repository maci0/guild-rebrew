#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */

extern GuiObj d2_Forms[];       /* 0x00fb1020 */
extern int d2_ScreenHalfHeight; /* 0x00f8f088 */
extern int d2_ScreenHalfWidth;  /* 0x00f8f08c */

void d2_PositionControl(int x, int y, int slot);

/* ADDRESS: GOLDDE 0x00475600 */
void d2_CenterDialogWindows(int k)
{
	GuiObj* o;
	GOLD_GUI_WINDOW* w;
	int i;

	o = &d2_Forms[k];
	for (i = 0; i < o->count; i++) {
		w = &d2_Windows[o->wins[i]];
		if (d2_Controls[w->id].parent == 0) {
			d2_PositionControl(d2_ScreenHalfWidth - w->width / 2, d2_ScreenHalfHeight - w->height / 2, w->id);
		}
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
	char pad0[0x40];
	void* link;
	char pad44[0x2f4 - 0x44];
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
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_PositionControl(int x, int y, int slot);

/* ADDRESS: GOLDTL 0x00471b60 */
/* ADDRESS: GOLDDETL 0x00465060 */
void d2_CenterDialogWindows(int k)
{
	Obj* o;
	D2_WIN* w;
	int i;

	o = &((Obj*) d2_Forms)[k];
	for (i = 0; i < o->count; i++) {
		w = &((D2_WIN*) d2_Windows)[o->wins[i]];
		if ((*&((D2_CONTROL_TL*) d2_Controls)[w->slot].parent) == 0) {
			d2_PositionControl(d2_CenterX - w->width / 2, d2_DialogCenterY - w->height / 2, w->slot);
		}
	}
}
#endif
