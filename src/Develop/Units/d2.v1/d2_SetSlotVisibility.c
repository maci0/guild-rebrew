#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

#include "Develop/Units/d2.v1/control_kinds.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00475a90 */
/* ADDRESS: GOLDDE 0x00475aa0 */
void d2_SetSlotVisibility(int id, int flag)
{
	GuiEnt* e;
	GOLD_GUI_WINDOW* w;
	int i;
	int enabled;

	enabled = flag == 0;

	e = &((GuiEnt*) d2_Controls)[id];
	*(int*) ((char*) e + 0x38) = enabled;
	if (e->kind != d2_CONTROL_WINDOW) {
		return;
	}
	w = &d2_Windows[e->bild_offset];
	for (i = 0; i < w->count; i++) {
		d2_SetSlotVisibility(w->list[i], flag);
	}
	if (*(int*) ((char*) w + 0x3b8) != -1) {
		d2_SetSlotVisibility(*(int*) ((char*) w + 0x3b8), flag);
	}
	if (*(int*) ((char*) w + 0x3bc) != -1) {
		d2_SetSlotVisibility(*(int*) ((char*) w + 0x3bc), flag);
	}
	if (*(int*) ((char*) w + 0x3c0) != -1) {
		d2_SetSlotVisibility(*(int*) ((char*) w + 0x3c0), flag);
	}
}
#else
/* clang-format off */
#include "Develop/Units/d2.v1/control_kinds.h"
/* clang-format on */
typedef struct Slot {
	int id;
	int used;
	int value;
	char* data;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x38 - 0x24];
	int text;
	char pad3c[0x48 - 0x3c];
	int hidden;
	char pad4c[0x58 - 0x4c];
	int dirty;
	char pad5c[0x88 - 0x5c];
	int result;
	char* buf;
	char pad90[0x2f4 - 0x90];
} Slot;
/* SIZE 0x2f4 */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* SIZE 0x3cc */

/* clang-format off */
#include "Develop/client_types.h"

#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x00472170 */
/* ADDRESS: GOLDDETL 0x00465500 */
void d2_SetSlotVisibility(int slot, int flag)
{
	Slot* s;
	D2_WIN* w;
	int i;

	s = (Slot*) &((D2_CONTROL_TL*) d2_Controls)[slot];
	((D2_CONTROL_TL*) s)->value_048 = (flag == 0);
	if (((D2_CONTROL_TL*) s)->kind == d2_CONTROL_WINDOW) {
		w = &((D2_WIN*) d2_Windows)[((D2_CONTROL_TL*) s)->value_088];
		for (i = 0; i < w->count; i++) {
			d2_SetSlotVisibility(w->children[i], flag);
		}
	}
}
#endif
